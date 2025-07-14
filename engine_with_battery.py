import time
from pymavlink import mavutil
import math

class GelişmişDroneKontrolcüsü:
    def __init__(self):
        self.master = None
        self.motor_arizasi_aktif = False
        self.ariza_zamani = 0
        self.baslangic_konumu = None
        self.hedef_yukseklik = 40  # metre
        self.yatay_ariza_tetik_uzakligi = 5  # metre
        self.motor_kanali = 2  # 3 numaralı motor için
        self.pwm_ariza_degeri = 900
        self.batarya_uyari_seviyesi = 20  # %20 batarya uyarı seviyesi

    def baglan(self):
        """Drone ile bağlantı kurar"""
        self.master = mavutil.mavlink_connection("127.0.0.1:14550")
        self.master.wait_heartbeat()
        print("Drone ile bağlantı kuruldu")

    def ucus_modu_ayarla(self, mod):
        """Uçuş modunu değiştirir"""
        mod_id = self.master.mode_mapping()[mod]
        self.master.mav.set_mode_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
            mod_id
        )
        print(f"Uçuş modu {mod} olarak ayarlandı")

    def arm_et(self):
        """Drone'u arm eder (hazır hale getirir)"""
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
            0, 1, 0, 0, 0, 0, 0, 0
        )
        self.master.motors_armed_wait()
        print("Drone hazır (arm edildi)")

    def kalkis(self, yukseklik):
        """Belirtilen yüksekliğe kalkış yapar"""
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
            0, 0, 0, 0, 0, 0, 0, yukseklik
        )
        print(f"{yukseklik}m yüksekliğe kalkış başlatıldı")

    def konum_bilgisi_al(self):
        """Anlık konum ve hız bilgilerini alır"""
        pos = self.master.recv_match(type='LOCAL_POSITION_NED', blocking=True)
        alt = self.master.recv_match(type='GLOBAL_POSITION_INT', blocking=True)
        vfr = self.master.recv_match(type='VFR_HUD', blocking=False)
        batarya = self.master.recv_match(type='SYS_STATUS', blocking=False)
        
        return {
            'x': pos.x, 'y': pos.y, 'z': -pos.z,
            'irtifa': alt.relative_alt / 1000.0,
            'vx': pos.vx, 'vy': pos.vy, 'vz': pos.vz,
            'yer_hizi': vfr.groundspeed if vfr else 0,
            'hava_hizi': vfr.airspeed if vfr else 0,
            'batarya_voltaji': batarya.voltage_battery / 1000.0 if batarya else 0,
            'batarya_yuzdesi': batarya.battery_remaining if batarya else 100
        }

    def motor_arizasi_tetikle(self):
        """Motor arızası senaryosunu başlatır"""
        print("\n!!! MOTOR ARIZASI TETIKLENDI !!!")
        
        # Servo PWM ile motoru kapat
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_DO_SET_SERVO,
            0, self.motor_kanali, self.pwm_ariza_degeri, 0, 0, 0, 0, 0
        )
        
        # Uçuş parametrelerini optimize et
        self.ariza_sonrasi_optimizasyon()
        
        self.motor_arizasi_aktif = True
        self.ariza_zamani = time.time()
        self.baslangic_konumu = self.konum_bilgisi_al()

    def ariza_sonrasi_optimizasyon(self):
        """Motor arızası sonrası PID ve hız ayarlarını optimize eder"""
        # Daha yumuşak kontrol için PID kazançlarını ayarla
        parametreler = {
            'ATC_RAT_RLL_P': 0.12,  # Roll P kazancı
            'ATC_RAT_PIT_P': 0.12,  # Pitch P kazancı
            'WPNAV_SPEED': 600,     # Maksimum yatay hız (cm/s)
            'PSC_VELXY_P': 1.2      # Pozisyon kontrol hız P kazancı
        }
        
        for isim, deger in parametreler.items():
            self.master.mav.param_set_send(
                self.master.target_system,
                self.master.target_component,
                isim.encode(),
                deger,
                mavutil.mavlink.MAV_PARAM_TYPE_REAL32
            )

    def pid_performans_kontrol(self, pos):
        """PID performansını detaylı kontrol eder"""
        if not self.motor_arizasi_aktif:
            return True
            
        gecen_sure = time.time() - self.ariza_zamani
        irtifa_hatasi = abs(pos['irtifa'] - self.hedef_yukseklik)
        yatay_hatasi = math.sqrt(pos['x']**2 + pos['y']**2) - self.yatay_ariza_tetik_uzakligi
        
        # Performans kriterleri
        stabil_irtifa = irtifa_hatasi < 1.0  # 1m irtifa kaybı
        stabil_yatay = abs(yatay_hatasi) < 3.0  # 3m sapma
        
        if gecen_sure < 20:  # İlk 20 saniye
            return stabil_irtifa and stabil_yatay
        else:
            return stabil_irtifa  # Sonrasında sadece irtifa kontrolü

    def konuma_git(self, x, y, z, zaman_asimi=120):
        """Belirtilen konuma gitmek için geliştirilmiş fonksiyon"""
        baslangic_zamani = time.time()
        son_yazdirma = 0
        
        while time.time() - baslangic_zamani < zaman_asimi:
            simdiki_zaman = time.time()
            pos = self.konum_bilgisi_al()
            
            # Batarya kontrolü
            if pos['batarya_yuzdesi'] < self.batarya_uyari_seviyesi:
                print(f"\nDÜŞÜK BATARYA UYARISI! Kalan: %{pos['batarya_yuzdesi']}")
                self.ucus_modu_ayarla("LAND")
                return False
            
            # Her 0.5 saniyede bir durum güncellemesi
            if simdiki_zaman - son_yazdirma > 0.5:
                self.gelismis_durum_raporu(pos)
                son_yazdirma = simdiki_zaman
            
            # Motor arıza kontrolü
            if not self.motor_arizasi_aktif:
                mesafe = math.sqrt(pos['x']**2 + pos['y']**2)
                if mesafe > self.yatay_ariza_tetik_uzakligi:
                    self.motor_arizasi_tetikle()
            
            # PID performans kontrolü
            pid_uygun = self.pid_performans_kontrol(pos)
            if self.motor_arizasi_aktif and not pid_uygun:
                ariza_suresi = time.time() - self.ariza_zamani
                if ariza_suresi > 60:  # 60 saniye sonra
                    print("\nPID stabilizasyonu başarısız! İniş başlatılıyor...")
                    self.ucus_modu_ayarla("LAND")
                    return False
            
            # Hedefe yakınlık kontrolü
            hedef_mesafe = math.sqrt((pos['x']-x)**2 + (pos['y']-y)**2)
            if hedef_mesafe < 2.0:  # 2m tolerans
                print("\nHedef konuma ulaşıldı!")
                return True
            
            # Konum güncelleme
            self.master.mav.set_position_target_local_ned_send(
                0, self.master.target_system, self.master.target_component,
                mavutil.mavlink.MAV_FRAME_LOCAL_NED,
                0b110111111000,  # pozisyon kontrol
                x, y, -z, 0, 0, 0, 0, 0, 0, 0, 0
            )
            
            time.sleep(0.1)
        
        print("\nZaman aşımı! İniş başlatılıyor...")
        self.ucus_modu_ayarla("LAND")
        return False

    def gelismis_durum_raporu(self, pos):
        """Gelişmiş durum raporu"""
        durum = f"""
        {'-'*70}
        | {'PARAMETRE':<15} | {'DEGER':<10} | {'BIRIM':<8} | {'DURUM':<20} |
        {'-'*70}
        | {'Pozisyon X':<15} | {pos['x']:<10.2f} | {'m':<8} | {'':<20} |
        | {'Pozisyon Y':<15} | {pos['y']:<10.2f} | {'m':<8} | {'':<20} |
        | {'Irtifa':<15} | {pos['irtifa']:<10.2f} | {'m':<8} | {'':<20} |
        | {'Batarya':<15} | {pos['batarya_yuzdesi']:<10} | {'%':<8} | {'':<20} |
        | {'Voltaj':<15} | {pos['batarya_voltaji']:<10.2f} | {'V':<8} | {'':<20} |"""
        
        if self.motor_arizasi_aktif:
            ucus_suresi = time.time() - self.ariza_zamani
            durum += f"""
        | {'Motor Durumu':<15} | {'ARIZALI':<10} | {'':<8} | {'KANAL:{self.motor_kanali}':<20} |
        | {'Ariza Süresi':<15} | {ucus_suresi:<10.1f} | {'s':<8} | {'':<20} |"""
            
            pid_durumu = "STABIL" if self.pid_performans_kontrol(pos) else "KARARSIZ"
            durum += f"""
        | {'PID Durumu':<15} | {pid_durumu:<10} | {'':<8} | {'':<20} |"""
        
        durum += f"""
        {'-'*70}"""
        print(durum)

    def inis_ve_disarm(self):
        """Güvenli iniş ve disarm işlemi"""
        print("\nİniş prosedürü başlatılıyor...")
        self.ucus_modu_ayarla("LAND")
        
        while True:
            pos = self.konum_bilgisi_al()
            self.gelismis_durum_raporu(pos)
            
            if pos['irtifa'] < 0.5:
                print("\nİniş tamamlandı. Disarm ediliyor...")
                self.master.mav.command_long_send(
                    self.master.target_system,
                    self.master.target_component,
                    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
                    0, 0, 0, 0, 0, 0, 0, 0
                )
                print("Drone disarm edildi")
                break
                
            time.sleep(1)

    def gorevi_calistir(self):
        try:
            # Başlangıç
            self.baglan()
            self.ucus_modu_ayarla("GUIDED")
            self.arm_et()
            self.kalkis(self.hedef_yukseklik)
            
            # Kalkışı bekle
            while True:
                pos = self.konum_bilgisi_al()
                self.gelismis_durum_raporu(pos)
                if pos['irtifa'] >= self.hedef_yukseklik - 1.0:
                    break
                time.sleep(0.5)
            
            # Yatay uçuş (50m ileri)
            print("\nYatay uçuş başlatılıyor: X:50m Y:0m")
            basari = self.konuma_git(50, 0, self.hedef_yukseklik)
            
            if basari:
                print("\nGörev başarıyla tamamlandı!")
            else:
                print("\nGörev güvenlik inişi ile tamamlandı")
            
            # İniş
            self.inis_ve_disarm()
            
        except Exception as hata:
            print(f"\nHata oluştu: {str(hata)}")
            self.inis_ve_disarm()

if __name__ == "__main__":
    kontrolcu = GelişmişDroneKontrolcüsü()
    kontrolcu.gorevi_calistir()

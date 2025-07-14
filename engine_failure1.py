import time
from pymavlink import mavutil
import sys
import math

class DroneController:
    def __init__(self):
        self.master = None
        self.motor_failure_triggered = False
        self.failure_time = 0
        self.initial_position = None
        self.target_altitude = 40
        self.horizontal_distance_threshold = 5  # Yatayda 5m gidince motor arızası
        self.motor_channel = 2  # Motor #3 için kanal
        self.pwm_fail_value = 900  # Motoru kapatmak için PWM değeri

    def connect(self):
        """MAVLink bağlantısını kurar"""
        self.master = mavutil.mavlink_connection("127.0.0.1:14550")
        self.master.wait_heartbeat()
        print("Bağlantı başarılı. Sistem ID:", self.master.target_system, " Bileşen ID:", self.master.target_component)

    def set_mode(self, mode):
        """Uçuş modunu ayarlar"""
        if mode not in self.master.mode_mapping():
            print(f'Bilinmeyen mod: {mode}')
            print('Kullanılabilir modlar:', list(self.master.mode_mapping().keys()))
            sys.exit(1)
        mode_id = self.master.mode_mapping()[mode]
        self.master.mav.set_mode_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
            mode_id
        )
        print(f"{mode} moduna geçildi")

    def arm(self):
        """Drone'u armer"""
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
            0, 1, 0, 0, 0, 0, 0, 0
        )
        print("Arm işlemi bekleniyor...")
        self.master.motors_armed_wait()
        print("ARMED: Motorlar çalışmaya hazır")

    def takeoff(self, altitude):
        """Kalkış yaptırır"""
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
            0, 0, 0, 0, 0, 0, 0, altitude
        )
        print(f"{altitude} metreye kalkış başlatıldı")

    def get_position(self):
        """Anlık pozisyon bilgilerini alır"""
        pos = self.master.recv_match(type='LOCAL_POSITION_NED', blocking=True)
        alt = self.master.recv_match(type='GLOBAL_POSITION_INT', blocking=True)
        vfr = self.master.recv_match(type='VFR_HUD', blocking=False)
        
        return {
            'x': pos.x,
            'y': pos.y,
            'z': -pos.z,  # NED'den normal yüksekliğe çeviriyoruz
            'alt': alt.relative_alt / 1000.0,
            'vx': pos.vx,
            'vy': pos.vy,
            'vz': pos.vz,
            'ground_speed': vfr.groundspeed if vfr else 0,
            'airspeed': vfr.airspeed if vfr else 0
        }

    def print_status(self, pos):
        """Anlık durumu yazdırır"""
        print(f"\nPOS: X:{pos['x']:.2f}m Y:{pos['y']:.2f}m Z:{pos['z']:.2f}m ALT:{pos['alt']:.2f}m")
        print(f"VEL: X:{pos['vx']:.2f}m/s Y:{pos['vy']:.2f}m/s Z:{pos['vz']:.2f}m/s")
        print(f"SPD: Yer:{pos['ground_speed']:.2f}m/s Hava:{pos['airspeed']:.2f}m/s")
        
        if self.motor_failure_triggered:
            print("!!! MOTOR ARRIZA DURUMU: Motor #3 ÇALIŞMIYOR !!!")
            print(f"PID Dengeleme Süresi: {time.time() - self.failure_time:.1f}s")

    def check_motor_failure_condition(self, pos):
        """Motor arıza koşulunu kontrol eder"""
        if not self.motor_failure_triggered:
            distance = math.sqrt(pos['x']**2 + pos['y']**2)
            if distance >= self.horizontal_distance_threshold:
                self.trigger_motor_failure()
                self.initial_position = {'x': pos['x'], 'y': pos['y']}
                return True
        return False

    def trigger_motor_failure(self):
        """Motor arızası simüle eder"""
        print("\n!!! MOTOR ARRIZA TETIKLENIYOR !!!")
        
        # Servo PWM ile motoru kapat
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_DO_SET_SERVO,
            0, self.motor_channel, self.pwm_fail_value, 0, 0, 0, 0, 0
        )
        
        # Alternatif yöntem
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_DO_MOTOR_TEST,
            0, self.motor_channel-1,  # Motor numarası 0-based
            mavutil.mavlink.MOTOR_TEST_THROTTLE_PERCENT,
            0, 0, 0, 0, 0
        )
        
        self.motor_failure_triggered = True
        self.failure_time = time.time()
        print(f"Motor #3 (Kanal:{self.motor_channel}) {self.pwm_fail_value} PWM ile kapatıldı")

    def check_pid_performance(self, pos):
        """PID performansını kontrol eder"""
        if self.motor_failure_triggered:
            # İrtifa kaybı oranı
            alt_loss_rate = abs(pos['vz'])  # m/s cinsinden
            
            # Yatay sapma miktarı
            if self.initial_position:
                deviation = math.sqrt(
                    (pos['x'] - self.initial_position['x'])**2 + 
                    (pos['y'] - self.initial_position['y'])**2
                )
            else:
                deviation = 0
            
            print(f"PID Performans: İrtifa Kaybı Oranı: {alt_loss_rate:.2f}m/s | Yatay Sapma: {deviation:.2f}m")
            
            # PID başarı kriterleri
            if alt_loss_rate < 0.5 and deviation < 2.0:
                print("PID BAŞARILI: Drone dengede tutuluyor")
                return True
            else:
                print("PID ZORLANIYOR: Dengeleme yapılamıyor")
                return False

    def goto_position(self, x, y, z, acceptance_radius=2.0):
        """Belirtilen konuma git"""
        print(f"\nHedef konuma ilerleniyor: X:{x}m Y:{y}m Z:{z}m")
        
        while True:
            pos = self.get_position()
            self.print_status(pos)
            
            # Motor arıza kontrolü
            self.check_motor_failure_condition(pos)
            
            # PID performans kontrolü
            if self.motor_failure_triggered:
                pid_ok = self.check_pid_performance(pos)
                if not pid_ok and (time.time() - self.failure_time > 60):
                    print("\nPID stabilizasyon başarısız! Acil iniş başlatılıyor...")
                    self.land()
                    return False
            
            # Hedefe uzaklık kontrolü
            distance = math.sqrt((pos['x'] - x)**2 + (pos['y'] - y)**2)
            if distance <= acceptance_radius:
                print("\nHedef konuma ulaşıldı!")
                return True
            
            # Konum güncelleme
            self.master.mav.set_position_target_local_ned_send(
                0, self.master.target_system, self.master.target_component,
                mavutil.mavlink.MAV_FRAME_LOCAL_NED,
                0b110111111000,  # position control
                x, y, -z,  # z negatif
                0, 0, 0, 0, 0, 0, 0, 0
            )
            
            time.sleep(0.1)

    def land(self):
        """İniş yaptır"""
        print("\nİniş başlatılıyor...")
        self.set_mode("LAND")
        
        while True:
            pos = self.get_position()
            self.print_status(pos)
            
            if pos['alt'] < 0.5:
                print("İniş tamamlandı")
                break
                
            time.sleep(1)

    def disarm(self):
        """Disarm"""
        print("\nMotorlar durduruluyor...")
        start_time = time.time()
        while time.time() - start_time < 5:  # 5s timeout
            self.master.mav.command_long_send(
                self.master.target_system,
                self.master.target_component,
                mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
                0, 0, 0, 0, 0, 0, 0, 0
            )
            if not self.master.motors_armed_wait(0.5):
                print("Motorlar başarıyla durduruldu")
                return
            print("Motor durdurma bekleniyor...")
        print("Motor durdurma zaman aşımı!")

    def run_mission(self):
        """Ana görev döngüsü"""
        try:
            # Başlangıç işlemleri
            self.connect()
            self.set_mode('GUIDED')
            self.arm()
            self.takeoff(self.target_altitude)
            
            # Kalkışı bekle
            while True:
                pos = self.get_position()
                self.print_status(pos)
                if pos['alt'] >= self.target_altitude - 1.0:
                    break
                time.sleep(0.5)
            
            print("\nHedef irtifaya ulaşıldı, yatay uçuşa geçiliyor")
            
            # Yatay uçuş (50m ileri)
            target_x = 50  # +50m doğu yönünde
            target_y = 0   # y ekseninde hareket yok
            success = self.goto_position(target_x, target_y, self.target_altitude)
            
            if success:
                print("\nGörev başarıyla tamamlandı!")
            else:
                print("\nGörev acil inişle sonlandırıldı!")
            
            # İniş ve disarm
            self.land()
            self.disarm()
            
        except KeyboardInterrupt:
            print("\nKullanıcı tarafından durduruldu!")
            self.land()
            self.disarm()
        except Exception as e:
            print(f"\nHata oluştu: {str(e)}")
            self.land()
            self.disarm()

if __name__ == "__main__":
    controller = DroneController()
    controller.run_mission()

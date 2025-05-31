import time
from pymavlink import mavutil

# MAVLink bağlantısı
master = mavutil.mavlink_connection("udp:127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Uçuş modu GUIDED olarak ayarlanıyor
mode = 'GUIDED'
if mode not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode))
    print('Try:', list(master.mode_mapping().keys()))
    exit(1)

mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

# Drone'u arm etme fonksiyonu
def arm_drone():
    print("Drone arm ediliyor...")
    master.mav.command_long_send(
        master.target_system,
        master.target_component,
        mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
        0,
        1, 0, 0, 0, 0, 0, 0
    )
    
    print("Waiting for the vehicle to arm")
    master.motors_armed_wait()
    print("Armed!")
    return True

# GPS kontrol fonksiyonları
def disable_gps():
    master.mav.param_set_send(
        master.target_system,
        master.target_component,
        b"SIM_GPS_DISABLE",
        float(1),
        mavutil.mavlink.MAV_PARAM_TYPE_INT32
    )
    print("\n!!! GPS KAPALI - KONUM BİLGİSİ YOK !!!")

def enable_gps():
    master.mav.param_set_send(
        master.target_system,
        master.target_component,
        b"SIM_GPS_DISABLE",
        float(0),
        mavutil.mavlink.MAV_PARAM_TYPE_INT32
    )
    print("\n>>> GPS AÇIK - KONUM BİLGİSİ ALINABİLİR <<<")

# Hedef koordinatlar (-35, 150, 0)
target_x, target_y, target_z = -35, 150, 0

# 1. Drone'u arm et
if not arm_drone():
    print("Arm işlemi başarısız oldu, program sonlandırılıyor")
    exit(1)

# 2. Kalkış (30 metreye çıkış)
print("\n--- Kalkış Başladı (30 metreye) ---")
target_altitude = 30

# Kalkış komutu
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
    0,
    0, 0, 0, 0, 0, 0, target_altitude)

print("\n--- Takeoff Monitoring (Sadece Yükseklik) ---")
altitude = 0
while altitude <= (target_altitude - 1.0):
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        print(f"Yükseklik: {altitude:.2f} m")
    time.sleep(1)

print("\n--- 30 Metreye Ulaşıldı. Hedefe Uçuş Başlıyor ---")

# 3. Hedefe yönelme ve GPS kontrolü
distance_threshold = 1.0  # Hedefe ulaşma mesafe eşiği (metre)
target_reached = False
gps_disabled = False

while not target_reached:
    # Mevcut pozisyonu al
    pos_msg = master.recv_match(type='LOCAL_POSITION_NED', blocking=True)
    if pos_msg:
        current_x = pos_msg.x
        current_y = pos_msg.y
        current_z = pos_msg.z
        altitude = -current_z  # z negatiftir, irtifa pozitiftir
        
        # GPS kontrolü (15-25m arasında GPS'i devre dışı bırak)
        if 15 <= altitude <= 25 and not gps_disabled:
            disable_gps()
            gps_disabled = True
        elif (altitude < 15 or altitude > 25) and gps_disabled:
            enable_gps()
            gps_disabled = False
        
        # Bilgileri göster
        if not gps_disabled:
            # GPS açıkken tüm bilgileri göster
            distance = ((target_x - current_x)**2 + (target_y - current_y)**2 + (target_z - current_z)**2)**0.5
            print(f"\nHedefe uzaklık: {distance:.2f} m")
            print(f"Konum -> X: {current_x:.2f}, Y: {current_y:.2f}")
            print(f"Yükseklik: {altitude:.2f} m")
            
            # Hedef kontrolü sadece GPS açıkken yap
            if distance < distance_threshold:
                target_reached = True
                print("\n--- Hedefe Ulaşıldı ---")
                break
        else:
            # GPS kapalıyken sadece yükseklik, hız ve ivme
            print(f"\nYükseklik: {altitude:.2f} m")
            print("!!! GPS KAPALI - KONUM VE HEDEF MESAFESİ OKUNAMADI !!!")

    # Hız ve ivme bilgileri (her zaman göster)
    vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
    if vfr_msg:
        print(f"Hız -> Yer: {vfr_msg.groundspeed:.2f} m/s, Hava: {vfr_msg.airspeed:.2f} m/s")

    imu_msg = master.recv_match(type="SCALED_IMU", blocking=False)
    if imu_msg:
        print(f"İvme -> X: {imu_msg.xacc/100:.2f}, Y: {imu_msg.yacc/100:.2f}, Z: {imu_msg.zacc/100:.2f} m/s²")

    # Hedefe yönel (pozisyon kontrolü)
    master.mav.set_position_target_local_ned_send(
        0, master.target_system, master.target_component,
        mavutil.mavlink.MAV_FRAME_LOCAL_NED,
        int(0b110111111000),  # position only
        target_x, target_y, -target_z,
        0, 0, 0,
        0, 0, 0,
        0, 0
    )

    time.sleep(0.5)

# LAND moduna geç
print("\n--- İniş Başlatılıyor ---")
mode = 'LAND'
if mode not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode))
    exit(1)

mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

# İniş sırasında telemetri
while altitude >= 0.5:
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        
        # GPS kontrolü
        if 15 <= altitude <= 25 and not gps_disabled:
            disable_gps()
            gps_disabled = True
        elif (altitude < 15 or altitude > 25) and gps_disabled:
            enable_gps()
            gps_disabled = False
        
        # Bilgileri göster
        if gps_disabled:
            print(f"\nYükseklik: {altitude:.2f} m")
            print("!!! GPS KAPALI - KONUM BİLGİSİ YOK !!!")
        else:
            print(f"\nYükseklik: {altitude:.2f} m")
        
        vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
        if vfr_msg:
            print(f"Hız -> Yer: {vfr_msg.groundspeed:.2f} m/s, Hava: {vfr_msg.airspeed:.2f} m/s")

        imu_msg = master.recv_match(type="SCALED_IMU", blocking=False)
        if imu_msg:
            print(f"İvme -> X: {imu_msg.xacc/100:.2f}, Y: {imu_msg.yacc/100:.2f}, Z: {imu_msg.zacc/100:.2f} m/s²")
    time.sleep(1)

# Disarm
print("Landing completed. Disarming...")
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    0, 0, 0, 0, 0, 0, 0)
print("Disarm completed.")

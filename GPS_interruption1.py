import time
from pymavlink import mavutil
import sys

# GPS kesintisi simülasyonu
def send_fake_gps(master):
    master.mav.gps_raw_int_send(
        time_usec=int(time.time() * 1e6),
        fix_type=0,  # No fix
        lat=0,
        lon=0,
        alt=0,
        eph=9999,
        epv=9999,
        vel=0,
        cog=0,
        satellites_visible=0
    )
    print("!!! FAKE (KESİLMİŞ) GPS VERİSİ GÖNDERİLDİ !!!")

# MAVLink bağlantısı
master = mavutil.mavlink_connection("udp:127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Uçuş modu: GUIDED
mode = 'GUIDED'
if mode not in master.mode_mapping():
    print(f'Unknown mode: {mode}')
    sys.exit(1)
mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(master.target_system, mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED, mode_id)

# ARM
master.mav.command_long_send(
    master.target_system, master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0, 1, 0, 0, 0, 0, 0, 0)
print("Waiting for vehicle to arm...")
master.motors_armed_wait()
print("Armed")

# Kalkış (30 metre)
target_altitude = 30
master.mav.command_long_send(
    master.target_system, master.target_component,
    mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
    0, 0, 0, 0, 0, 0, 0, target_altitude)

print("\n--- Takeoff Monitoring ---")
altitude = 0
while altitude <= (target_altitude - 1.0):
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        print(f"Altitude: {altitude:.2f} m")
    time.sleep(1)

print("\n--- Target Altitude Reached. Beginning Flight to Target ---")

# Hedefe yönelme
target_x, target_y, target_z = -36, 150, 0

# GPS sabitlik kontrolü için
last_lat = None
last_lon = None

while True:
    # Pozisyon gönderimi (Local NED)
    master.mav.set_position_target_local_ned_send(
        0, master.target_system, master.target_component,
        mavutil.mavlink.MAV_FRAME_LOCAL_NED,
        int(0b110111111000),
        target_x, target_y, -target_z,
        0, 0, 0,
        0, 0, 0,
        0, 0
    )

    # Mesaj alımı
    msg = master.recv_match(blocking=True)

    if not msg:
        continue

    # Pozisyon verisi
    if msg.get_type() == "LOCAL_POSITION_NED":
        current_x = msg.x
        current_y = msg.y
        current_z = msg.z
        altitude = -current_z

        print(f"\nPosition -> X: {current_x:.2f}, Y: {current_y:.2f}, Altitude: {altitude:.2f} m")

        # GPS kesintisi simülasyonu
        if 15 <= altitude <= 25:
            send_fake_gps(master)
        else:
            gps_msg = master.recv_match(type="GPS_RAW_INT", blocking=False)
            if gps_msg:
                lat = gps_msg.lat
                lon = gps_msg.lon
                print(f"GPS -> Lat: {lat / 1e7:.7f}, Lon: {lon / 1e7:.7f}, Sat: {gps_msg.satellites_visible}, Fix: {gps_msg.fix_type}")

                if last_lat == lat and last_lon == lon:
                    print("!!! GPS VERİSİ SABİT: Konum güncellenmiyor, olası GPS sorunu !!!")

                last_lat = lat
                last_lon = lon

        # Hedefe varış
        if abs(current_x - target_x) < 1.0 and abs(current_y - target_y) < 1.0 and abs(current_z - target_z) < 1.0:
            print("\n--- Target Reached ---")
            break

    # Hız verisi
    elif msg.get_type() == "VFR_HUD":
        print(f"Speed -> Ground: {msg.groundspeed:.2f} m/s, Air: {msg.airspeed:.2f} m/s")

    # İvme verisi
    elif msg.get_type() == "SCALED_IMU":
        print(f"Accel -> X: {msg.xacc / 100.0:.2f}, Y: {msg.yacc / 100.0:.2f}, Z: {msg.zacc / 100.0:.2f} m/s²")

    time.sleep(0.1)

# LAND
print("\n--- Initiating Landing ---")
mode = 'LAND'
mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(master.target_system, mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED, mode_id)

# İniş izleme
while altitude >= 0.5:
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        print(f"Altitude: {altitude:.2f} m")
    time.sleep(1)

# Disarm
print("Landing completed. Disarming...")
master.mav.command_long_send(
    master.target_system, master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0, 0, 0, 0, 0, 0, 0, 0)
print("Disarmed.")

import time
from pymavlink import mavutil
import sys

# MAVLink bağlantısı
master = mavutil.mavlink_connection("udp:127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Uçuş modu: GUIDED
mode = 'GUIDED'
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
while altitude < target_altitude:
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        print(f"Altitude: {altitude:.2f} m")
    time.sleep(1)

print("\n--- Target Altitude Reached. Beginning Flight to Target ---")

# Hedefe yönelme
target_x, target_y, target_z = -36, 150, 0
gps_disabled = False

while True:
    # Hedefe yönelim komutu gönder
    master.mav.set_position_target_local_ned_send(
        0, master.target_system, master.target_component,
        mavutil.mavlink.MAV_FRAME_LOCAL_NED,
        int(0b110111111000),
        target_x, target_y, -target_z,
        0, 0, 0,
        0, 0, 0,
        0, 0
    )

    # Mesaj oku
    msg = master.recv_match(blocking=True)

    if not msg:
        continue

    if msg.get_type() == "LOCAL_POSITION_NED":
        current_x = msg.x
        current_y = msg.y
        current_z = msg.z
        altitude = -current_z

        print(f"\nPosition -> X: {current_x:.2f}, Y: {current_y:.2f}, Altitude: {altitude:.2f} m")

        # GPS kesintisi koşulu
        if 15 <= altitude <= 25 and not gps_disabled:
            master.mav.param_set_send(
                master.target_system,
                master.target_component,
                b"GPS_TYPE",
                float(0),
                mavutil.mavlink.MAV_PARAM_TYPE_INT32
            )
            gps_disabled = True
            print(">>> GPS SİNYALİ KESİLDİ <<<")

        elif altitude < 15 and gps_disabled:
            master.mav.param_set_send(
                master.target_system,
                master.target_component,
                b"GPS_TYPE",
                float(1),
                mavutil.mavlink.MAV_PARAM_TYPE_INT32
            )
            gps_disabled = False
            print(">>> GPS SİNYALİ GERİ GELDİ <<<")

        if abs(current_x - target_x) < 1.0 and abs(current_y - target_y) < 1.0 and abs(current_z - target_z) < 1.0:
            print("\n--- Target Reached ---")
            break

    elif msg.get_type() == "VFR_HUD":
        print(f"Speed -> Ground: {msg.groundspeed:.2f} m/s, Air: {msg.airspeed:.2f} m/s")

    elif msg.get_type() == "SCALED_IMU":
        print(f"Accel -> X: {msg.xacc / 100.0:.2f}, Y: {msg.yacc / 100.0:.2f}, Z: {msg.zacc / 100.0:.2f} m/s²")

    time.sleep(0.1)
# LAND moduna geç
print("\n--- Initiating Landing ---")
mode = 'LAND'
if mode not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode))
    sys.exit(1)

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
        print(f"\nAltitude: {altitude:.2f} m")

        vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
        if vfr_msg:
            print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")

        imu_msg = master.recv_match(type="SCALED_IMU", blocking=False)
        if imu_msg:
            print(f"Acceleration -> X: {imu_msg.xacc / 100.0:.2f}, Y: {imu_msg.yacc / 100.0:.2f}, Z: {imu_msg.zacc / 100.0:.2f} m/s²")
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

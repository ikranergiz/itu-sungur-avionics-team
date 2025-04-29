from pymavlink import mavutil
import sys
import time

# Bağlantı kuruluyor
master = mavutil.mavlink_connection("127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Uçuş modu GUIDED olarak ayarlanıyor
mode = 'GUIDED'
if mode not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode))
    print('Try:', list(master.mode_mapping().keys()))
    sys.exit(1)

mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

# Drone ARM ediliyor
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    1, 0, 0, 0, 0, 0, 0)
print("Waiting for the vehicle to arm")
master.motors_armed_wait()
print("Armed")

# Kalkış komutu gönderiliyor (100 metre hedef)
target_altitude = 100
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
    0,
    0, 0, 0, 0, 0, 0, target_altitude)

# Rüzgar hızlarını değiştirme
wind_speeds = [0, 5, 10, 15, 20]  # X yönünde

print("\n--- Simulated Wind Changes ---")
for speed in wind_speeds:
    print(f"Simulating wind speed change to: {speed} m/s (X axis)")
    time.sleep(5)

# Yükselme ve veri toplama süreci
altitude = 0
print("\n--- Takeoff Monitoring ---")
while altitude <= (target_altitude - 1.0):
    msg = master.recv_match()
    if not msg:
        continue
    if msg.get_type() == 'HEARTBEAT':
        msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
        altitude = msg.relative_alt / 1000.0
        print(f"\nAltitude: {altitude:.2f} m")

        # Hız verileri
        vfr_msg = master.recv_match(type="VFR_HUD", blocking=True)
        if vfr_msg:
            ground_speed = vfr_msg.groundspeed
            air_speed = vfr_msg.airspeed
            print(f"Ground Speed: {ground_speed:.2f} m/s, Airspeed: {air_speed:.2f} m/s")

        # İvme verileri
        imu_msg = master.recv_match(type="SCALED_IMU", blocking=True)
        if imu_msg:
            x_acc = imu_msg.xacc / 100.0
            y_acc = imu_msg.yacc / 100.0
            z_acc = imu_msg.zacc / 100.0
            print(f"Acceleration -> X: {x_acc:.2f}, Y: {y_acc:.2f}, Z: {z_acc:.2f} m/s²")
    time.sleep(1)

print("\nThe rise is over, switching to LAND mode.")

# LAND moduna geçiş
mode = 'LAND'
if mode not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode))
    sys.exit(1)

mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

print("Switched to LAND mode, landing in progress...")

# İniş süreci takibi
while altitude >= 0.5:
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    altitude = msg.relative_alt / 1000.0
    print(f"Altitude: {altitude:.2f} m")
    time.sleep(1)

print("Landing completed. Disarming...")

# Drone'u disarm et
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    0, 0, 0, 0, 0, 0, 0)
print("Disarm completed.")

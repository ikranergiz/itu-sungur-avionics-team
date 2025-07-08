import time
from pymavlink import mavutil
import sys
import random
import numpy as np

# MAVLink bağlantısı kuruluyor
master = mavutil.mavlink_connection("127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

def set_wind_speed(x_speed, y_speed):
    """Gazebo'da rüzgar hızını ayarlamak için topic publish eder"""
    # Bu kısım Gazebo'nun ROS arayüzü üzerinden yapılabilir
    # Ancak basitçe terminal komutu ile de yapılabilir:
    import subprocess
    cmd = f"gz topic -t /world/iris_runway/wind -m gz.msgs.Vector3d -p 'x: {x_speed}, y: {y_speed}, z: 0'"
    subprocess.run(cmd, shell=True)
    print(f"\nWind speed set to: X={x_speed:.2f}, Y={y_speed:.2f} m/s")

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

# ARM
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    1, 0, 0, 0, 0, 0, 0)
print("Waiting for the vehicle to arm")
master.motors_armed_wait()
print("Armed")

# Kalkış (30 metre)
target_altitude = 30
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
    0,
    0, 0, 0, 0, 0, 0, target_altitude)

print("\n--- Takeoff Monitoring ---")
altitude = 0
wind_active = False
last_wind_change = time.time()

while altitude <= (target_altitude - 1.0):
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        if altitude >= 0.5:
            print(f"\nAltitude: {altitude:.2f} m")

            vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
            if vfr_msg:
                print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")

            imu_msg = master.recv_match(type="SCALED_IMU", blocking=False)
            if imu_msg:
                print(f"Acceleration -> X: {imu_msg.xacc / 100.0:.2f}, Y: {imu_msg.yacc / 100.0:.2f}, Z: {imu_msg.zacc / 100.0:.2f} m/s²")
            
            # 30 metreye ulaştığında rüzgarı aktif et
            if altitude >= 29.0 and not wind_active:
                wind_active = True
                print("\n--- Reached 30m, activating wind effects ---")
    time.sleep(1)

# Hedefe yönelme
target_x = -36
target_y = 150
target_z = 0  # yer seviyesi

print(f"\n--- Heading to target location: ({target_x}, {target_y}, {target_z}) ---")

while True:
    # Sürekli hedef gönderimi
    master.mav.set_position_target_local_ned_send(
        0,
        master.target_system,
        master.target_component,
        mavutil.mavlink.MAV_FRAME_LOCAL_NED,
        int(0b110111111000),  # position only
        target_x, target_y, -target_z,
        0, 0, 0,
        0, 0, 0,
        0, 0
    )

    # Rüzgar aktifse ve 2 saniye geçtiyse yeni rüzgar değerleri ayarla
    current_time = time.time()
    if wind_active and (current_time - last_wind_change) >= 2.0:
        # X ve Y için 10-20 m/s arası rastgele değer
        x_wind = random.uniform(10, 20) * (1 if random.random() > 0.5 else -1)
        y_wind = random.uniform(10, 20) * (1 if random.random() > 0.5 else -1)
        
        set_wind_speed(x_wind, y_wind)
        last_wind_change = current_time
    
    msg = master.recv_match(type="LOCAL_POSITION_NED", blocking=True)
    if msg:
        current_x = msg.x
        current_y = msg.y
        current_z = msg.z
        altitude = -current_z  # z negatiftir, irtifa pozitiftir

        print(f"\nPosition -> X: {current_x:.2f}, Y: {current_y:.2f}, Altitude: {altitude:.2f} m")

        vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
        if vfr_msg:
            print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")

        imu_msg = master.recv_match(type="SCALED_IMU", blocking=False)
        if imu_msg:
            print(f"Acceleration -> X: {imu_msg.xacc / 100.0:.2f}, Y: {imu_msg.yacc / 100.0:.2f}, Z: {imu_msg.zacc / 100.0:.2f} m/s²")

        # Hedefe varış kontrolü (1 metre tolerans)
        if abs(current_x - target_x) < 1.0 and abs(current_y - target_y) < 1.0 and abs(current_z - target_z) < 1.0:
            print("\n--- Target reached ---")
            break
    time.sleep(1)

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

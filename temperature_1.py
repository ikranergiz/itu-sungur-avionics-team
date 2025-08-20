#!/usr/bin/env python3
import time
from pymavlink import mavutil
import sys
import random
import subprocess

# MAVLink bağlantısı kuruluyor
master = mavutil.mavlink_connection("127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Hava durumu fonksiyonları
def get_weather(altitude):
    """Yüksekliğe göre hava durumu hesaplar"""
    temp = 28.0 - (0.0065 * altitude)
    humidity = 45 - (0.01 * altitude) if altitude < 500 else 40 - (0.005 * (altitude-500))
    return {
        'temperature': max(temp, -20),
        'humidity': max(min(humidity, 100), 5),
        'pressure': 1013.25 * ((1 - (0.0065 * altitude)/288.15)**5.255)
    }

def update_gazebo_weather(altitude):
    weather = get_weather(altitude)
    cmd = f"gz topic -t /world/iris_runway/atmosphere -m gz.msgs.Atmosphere " \
          f"-p 'x: {weather['temperature']}, y: {weather['humidity']}, z: {weather['pressure']}'"
    subprocess.run(cmd, shell=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return weather

def get_sensor_data():
    try:
        cmd = "gz topic -e -t /world/environmental_data -n 1"
        result = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        
      
        data = {}
        for part in result.stdout.strip().split():
            if 'temperature:' in part:
                data['temperature'] = float(part.split(':')[1])
            elif 'humidity:' in part:
                data['humidity'] = float(part.split(':')[1])
            elif 'pressure:' in part:
                data['pressure'] = float(part.split(':')[1])
        return data
    except:
        return None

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
current_wind = {'x': 0, 'y': 0}

while altitude <= (target_altitude - 1.0):
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        if altitude >= 0.5:
            weather = update_gazebo_weather(altitude)
            sensor_data = get_sensor_data() or weather
            
            print(f"\nAltitude: {altitude:.2f} m")
            print(f"Temperature: {sensor_data['temperature']:.1f}°C")
            print(f"Humidity: {sensor_data['humidity']:.1f}%")

            vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
            if vfr_msg:
                print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")

            if altitude >= 29.0 and not wind_active:
                wind_active = True
                print("\n--- Reached 30m, activating wind effects ---")
    time.sleep(1)

# Hedefe yönelme (Local NED)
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

    # Rüzgar güncelleme
    current_time = time.time()
    if wind_active and (current_time - last_wind_change) >= 2.0:
        current_wind = {
            'x': random.uniform(10, 20) * random.choice([-1, 1]),
            'y': random.uniform(10, 20) * random.choice([-1, 1])
        }
        cmd = f"gz topic -t /world/iris_runway/wind -m gz.msgs.Vector3d " \
              f"-p 'x: {current_wind['x']}, y: {current_wind['y']}, z: 0'"
        subprocess.run(cmd, shell=True)
        last_wind_change = current_time
        print(f"\nWind updated: X:{current_wind['x']:.1f} Y:{current_wind['y']:.1f} m/s")

    msg = master.recv_match(type="LOCAL_POSITION_NED", blocking=True)
    if msg:
        current_x = msg.x
        current_y = msg.y
        current_z = msg.z
        altitude = -current_z

        weather = update_gazebo_weather(altitude)
        sensor_data = get_sensor_data() or weather
        
        print(f"\nPosition -> X: {current_x:.2f}, Y: {current_y:.2f}, Altitude: {altitude:.2f} m")
        print(f"Temperature: {sensor_data['temperature']:.1f}°C, Humidity: {sensor_data['humidity']:.1f}%")

        vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
        if vfr_msg:
            print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")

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
        weather = update_gazebo_weather(altitude)
        
        print(f"\nAltitude: {altitude:.2f} m")
        print(f"Temperature: {weather['temperature']:.1f}°C, Humidity: {weather['humidity']:.1f}%")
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

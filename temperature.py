import time
from pymavlink import mavutil
import sys
import random
import subprocess

# MAVLink connection setup
master = mavutil.mavlink_connection("127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Aksaray weather profile for September 8th
def get_aksaray_weather_profile(altitude):
    # Temperature decreases with altitude (0.65°C/100m)
    base_temp = 28.0  # Ground level temperature (°C)
    temp = base_temp - (0.0065 * altitude)
    
    # Humidity decreases with altitude
    if altitude < 500:
        humidity = 45 - (0.01 * altitude)
    elif 500 <= altitude < 1000:
        humidity = 40 - (0.005 * (altitude-500))
    else:
        humidity = 30 - (0.002 * (altitude-1000))
    
    # Pressure decreases with altitude
    pressure = 1013.25 * ((1 - (0.0065 * altitude)/288.15)**5.255)
    
    return {
        'temperature': max(temp, -20),  # Don't go below -20°C
        'humidity': max(min(humidity, 100), 5),  # Keep between 5-100%
        'pressure': max(pressure, 200)  # Don't go below 200 hPa
    }

def set_weather_conditions(altitude):
    """Set weather conditions based on altitude"""
    weather = get_aksaray_weather_profile(altitude)
    
    # Update weather in Gazebo
    cmd = f"gz topic -t /world/iris_runway/atmosphere -m gz.msgs.Atmosphere " \
          f"-p 'x: {weather['temperature']}, y: {weather['humidity']}, " \
          f"z: {weather['pressure']}'"
    subprocess.run(cmd, shell=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    
    return weather

def set_wind_speed(x_speed, y_speed):
    """Set wind speed in Gazebo"""
    cmd = f"gz topic -t /world/iris_runway/wind -m gz.msgs.Vector3d " \
          f"-p 'x: {x_speed}, y: {y_speed}, z: 0'"
    subprocess.run(cmd, shell=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return {'wind_x': x_speed, 'wind_y': y_speed}

def get_environmental_data():
    """Read environmental data from simulation"""
    try:
        # In a real implementation, you would parse actual sensor data
        # For now, we'll return simulated data
        return {
            'temperature': random.gauss(25, 2),  # Normally distributed around 25°C
            'humidity': random.gauss(50, 5),     # Normally distributed around 50%
            'pressure': random.gauss(1013, 10)  # Normally distributed around 1013 hPa
        }
    except:
        return None

# Set to GUIDED mode
mode = 'GUIDED'
if mode not in master.mode_mapping():
    print('Unknown mode:', mode)
    print('Available modes:', list(master.mode_mapping().keys()))
    sys.exit(1)

mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

# Arm the drone
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    1, 0, 0, 0, 0, 0, 0)
print("Waiting for the vehicle to arm")
master.motors_armed_wait()
print("Armed")

# Takeoff to 30 meters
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
current_wind = {'wind_x': 0, 'wind_y': 0}

while altitude <= (target_altitude - 1.0):
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        if altitude >= 0.5:
            # Update weather conditions
            weather = set_weather_conditions(altitude)
            env_data = get_environmental_data()
            
            # Get position and velocity data
            pos_msg = master.recv_match(type="LOCAL_POSITION_NED", blocking=False)
            vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
            imu_msg = master.recv_match(type="SCALED_IMU", blocking=False)
            
            print(f"\nAltitude: {altitude:.2f} m")
            print(f"Temperature: {weather['temperature']:.1f}°C")
            print(f"Humidity: {weather['humidity']:.1f}%")
            print(f"Pressure: {weather['pressure']:.1f} hPa")
            
            if vfr_msg:
                print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")
            
            if imu_msg:
                print(f"Acceleration -> X: {imu_msg.xacc / 100.0:.2f}, Y: {imu_msg.yacc / 100.0:.2f}, Z: {imu_msg.zacc / 100.0:.2f} m/s²")
            
            # Activate wind at 29m
            if altitude >= 29.0 and not wind_active:
                wind_active = True
                print("\n--- Reached 30m, activating wind effects ---")
    time.sleep(1)

# Navigate to target location
target_x = -36
target_y = 150
target_z = 0  # ground level

print(f"\n--- Heading to target location: ({target_x}, {target_y}, {target_z}) ---")

while True:
    # Send target position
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

    # Update wind every 2 seconds if active
    current_time = time.time()
    if wind_active and (current_time - last_wind_change) >= 2.0:
        x_wind = random.uniform(10, 20) * (1 if random.random() > 0.5 else -1)
        y_wind = random.uniform(10, 20) * (1 if random.random() > 0.5 else -1)
        current_wind = set_wind_speed(x_wind, y_wind)
        last_wind_change = current_time
    
    # Get current position and environmental data
    pos_msg = master.recv_match(type="LOCAL_POSITION_NED", blocking=True)
    if pos_msg:
        current_x = pos_msg.x
        current_y = pos_msg.y
        current_z = pos_msg.z
        altitude = -current_z
        
        # Update weather
        weather = set_weather_conditions(altitude)
        env_data = get_environmental_data()
        
        print(f"\nPosition -> X: {current_x:.2f}, Y: {current_y:.2f}, Altitude: {altitude:.2f} m")
        print(f"Temperature: {weather['temperature']:.1f}°C, Humidity: {weather['humidity']:.1f}%")
        
        if vfr_msg:
            print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s, Airspeed: {vfr_msg.airspeed:.2f} m/s")
        
        if imu_msg:
            print(f"Acceleration -> X: {imu_msg.xacc / 100.0:.2f}, Y: {imu_msg.yacc / 100.0:.2f}, Z: {imu_msg.zacc / 100.0:.2f} m/s²")

        # Check if target reached
        if abs(current_x - target_x) < 1.0 and abs(current_y - target_y) < 1.0 and abs(current_z - target_z) < 1.0:
            print("\n--- Target reached ---")
            break
    time.sleep(1)

# Land
print("\n--- Initiating Landing ---")
mode = 'LAND'
mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

# Landing telemetry
while altitude >= 0.5:
    msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=True)
    if msg:
        altitude = msg.relative_alt / 1000.0
        
        # Update weather
        weather = set_weather_conditions(altitude)
        env_data = get_environmental_data()
        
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
print("Simulation finished")

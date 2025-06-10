import time
from pymavlink import mavutil
import sys
import json
from datetime import datetime

class FlightDataLogger:
    def __init__(self):
        self.log_data = []
        self.start_time = time.time()
    
    def add_data(self, data):
        elapsed_time = time.time() - self.start_time
        timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")
        data['timestamp'] = timestamp
        data['elapsed_time'] = round(elapsed_time, 2)
        self.log_data.append(data)
    
    def save_to_json(self, filename):
        with open(filename, 'w') as f:
            json.dump(self.log_data, f, indent=4)
        print(f"Flight data saved to {filename}")

# Logger oluştur
logger = FlightDataLogger()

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
        
        # Veri kaydı
        logger.add_data({
            'phase': 'takeoff',
            'altitude': round(altitude, 2),
            'x': 0,
            'y': 0,
            'z': round(altitude, 2)
        })
    time.sleep(1)

print("\n--- Target Altitude Reached. Beginning Flight to Waypoints ---")

# Waypoint'ler tanımlanıyor
waypoints = [
    {'x': 0, 'y': 20, 'z': 30, 'phase': 'phase1'},    # +Y yönünde 20m
    {'x': 50, 'y': 20, 'z': 30, 'phase': 'phase2'},   # +X yönünde 50m
    {'x': 50, 'y': -10, 'z': 30, 'phase': 'phase3'},  # -Y yönünde 30m
    {'x': 50, 'y': -10, 'z': 0, 'phase': 'landing'}   # İniş
]

current_waypoint = 0

while current_waypoint < len(waypoints):
    target = waypoints[current_waypoint]
    
    # Pozisyon gönderimi (Local NED)
    master.mav.set_position_target_local_ned_send(
        0, master.target_system, master.target_component,
        mavutil.mavlink.MAV_FRAME_LOCAL_NED,
        int(0b110111111000),
        target['x'], target['y'], -target['z'],
        0, 0, 0,
        0, 0, 0,
        0, 0
    )

    # Mesajları oku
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
        print(f"Target -> X: {target['x']}, Y: {target['y']}, Z: {target['z']}")

        # Hız verilerini al
        vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
        if vfr_msg:
            print(f"Ground Speed: {vfr_msg.groundspeed:.2f} m/s")
            print(f"Air Speed: {vfr_msg.airspeed:.2f} m/s")
            print(f"Vertical Speed: {vfr_msg.climb:.2f} m/s")
            print(f"Heading: {vfr_msg.heading}°")

        # Veri kaydı
        log_entry = {
            'phase': target['phase'],
            'altitude': round(altitude, 2),
            'x': round(current_x, 2),
            'y': round(current_y, 2),
            'z': round(altitude, 2),
            'timestamp': datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f"),
            'elapsed_time': round(time.time() - logger.start_time, 2)
        }

        if vfr_msg:
            log_entry.update({
                'ground_speed': round(vfr_msg.groundspeed, 2),
                'air_speed': round(vfr_msg.airspeed, 2),
                'vertical_speed': round(vfr_msg.climb, 2),
                'heading': vfr_msg.heading
            })

        logger.add_data(log_entry)

        # Hedefe vardık mı?
        if (abs(current_x - target['x']) < 1.0 and 
            abs(current_y - target['y']) < 1.0 and 
            abs(altitude - target['z']) < 1.0):
            
            print(f"\n--- Waypoint {current_waypoint+1} Reached ---")
            current_waypoint += 1
            
            # Son waypoint'e ulaştıysak iniş yap
            if current_waypoint == len(waypoints) - 1:
                print("\n--- Initiating Landing ---")
                mode = 'LAND'
                mode_id = master.mode_mapping()[mode]
                master.mav.set_mode_send(
                    master.target_system, 
                    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED, 
                    mode_id
                )

    # İniş izleme
    if current_waypoint == len(waypoints) - 1:
        msg = master.recv_match(type="GLOBAL_POSITION_INT", blocking=False)
        if msg:
            altitude = msg.relative_alt / 1000.0
            if altitude <= 0.5:
                break

    time.sleep(0.1)

# Disarm
print("Landing completed. Disarming...")
master.mav.command_long_send(
    master.target_system, master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0, 0, 0, 0, 0, 0, 0, 0)
print("Disarmed.")

# Verileri kaydet
logger.save_to_json("flight_data.json")

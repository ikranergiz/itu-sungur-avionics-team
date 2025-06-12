import time
from pymavlink import mavutil
import sys
import json
from datetime import datetime
import math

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
            
            # Son waypoint'e ulaştıysak eğik iniş yap
            if current_waypoint == len(waypoints):
                print("\n--- Initiating Sloped Landing ---")
                
                # Son pozisyon ve hız bilgilerini al
                vfr_msg = master.recv_match(type="VFR_HUD", blocking=True)
                current_speed = vfr_msg.groundspeed
                
                # Eğik iniş parametreleri
                descent_angle = 30  # derece cinsinden iniş açısı
                descent_rate = -1.0  # m/s cinsinden dikey iniş hızı
                
                # Hesaplanan iniş mesafesi (basit bir model)
                # İniş mesafesi = (yükseklik / tan(açı)) + (hız * düzeltme faktörü)
                landing_distance = (altitude / math.tan(math.radians(descent_angle))) + (current_speed * 2.0)
                
                # İniş hedef noktası (-Y yönünde)
                landing_target_y = current_y - landing_distance
                landing_target_x = current_x  # X pozisyonu aynı kalacak
                
                print(f"\nCalculated landing distance: {landing_distance:.2f} m")
                print(f"Landing target: X: {landing_target_x:.2f}, Y: {landing_target_y:.2f}")
                
                # Eğik iniş için waypointler oluştur
                num_steps = int(altitude / 1.0)  # Her 1 metrede bir adım
                for step in range(1, num_steps + 1):
                    step_altitude = altitude - step
                    if step_altitude < 0:
                        step_altitude = 0
                    
                    # Y pozisyonunu lineer olarak güncelle
                    step_y = current_y - (landing_distance * (step / num_steps))
                    
                    # Pozisyon gönderimi
                    master.mav.set_position_target_local_ned_send(
                        0, master.target_system, master.target_component,
                        mavutil.mavlink.MAV_FRAME_LOCAL_NED,
                        int(0b110111111000),
                        landing_target_x, step_y, -step_altitude,
                        0, 0, descent_rate,  # Dikey iniş hızı
                        0, 0, 0,
                        0, 0
                    )
                    
                    # Verileri oku ve kaydet
                    while True:
                        msg = master.recv_match(type=["LOCAL_POSITION_NED", "VFR_HUD"], blocking=True)
                        
                        if msg.get_type() == "LOCAL_POSITION_NED":
                            current_x = msg.x
                            current_y = msg.y
                            current_z = msg.z
                            current_altitude = -current_z
                            
                            vfr_msg = master.recv_match(type="VFR_HUD", blocking=False)
                            
                            # Veri kaydı
                            log_entry = {
                                'phase': 'sloped_landing',
                                'altitude': round(current_altitude, 2),
                                'x': round(current_x, 2),
                                'y': round(current_y, 2),
                                'z': round(current_altitude, 2),
                                'target_y': round(step_y, 2),
                                'target_altitude': round(step_altitude, 2),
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
                            
                            # Hedef yüksekliğe ulaşıldı mı?
                            if abs(current_altitude - step_altitude) < 0.5 and abs(current_y - step_y) < 1.0:
                                break
                            
                        time.sleep(0.1)
                    
                    # Son adımda döngüden çık
                    if step_altitude <= 0.5:
                        break
                
                # İniş tamamlandı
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

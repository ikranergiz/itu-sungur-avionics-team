import time
import math
import json
from datetime import datetime
from pymavlink import mavutil

# Uçuş verilerini saklamak için
flight_data = []

# MAVLink bağlantısı kuruluyor
master = mavutil.mavlink_connection("127.0.0.1:14550")
master.wait_heartbeat()
print("Connected to vehicle")

# Uçuş modu GUIDED olarak ayarlanıyor
mode = 'GUIDED'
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

print("Ascending to 30 meters...")
speed_data = []  # 29-30m arası hız verileri
peak_speed = None  # Zirve noktasındaki hız

def record_data(altitude, speed):
    current_time = datetime.now()
    data = {
        'timestamp': current_time.isoformat(),
        'altitude': altitude,
        'speed': speed
    }
    flight_data.append(data)
    return data

while True:
    msg = master.recv_match(type='GLOBAL_POSITION_INT', blocking=True)
    if not msg:
        continue
        
    altitude = msg.alt / 1000.0  # mm -> metre
    vx = msg.vx / 100.0  # cm/s -> m/s
    vy = msg.vy / 100.0  # cm/s -> m/s
    ground_speed = math.sqrt(vx**2 + vy**2)
    
    # Tüm kalkış boyunca veri kaydı
    record_data(altitude, ground_speed)
    print(f"Current altitude: {altitude:.2f}m | Speed: {ground_speed:.2f}m/s")
    
    # 29-30 metre aralığında detaylı veri toplama
    if 29 <= altitude <= 30:
        print(f"CRITICAL RANGE: Altitude: {altitude:.2f}m | Speed: {ground_speed:.2f}m/s")
        speed_data.append({
            'timestamp': datetime.now().isoformat(),
            'altitude': altitude,
            'speed': ground_speed
        })
    
    # 30 metrede zirve hızını kaydet
    if altitude >= 30 and peak_speed is None:
        peak_speed = ground_speed
        print(f"PEAK ALTITUDE REACHED! Peak speed: {peak_speed:.2f}m/s")
        break

# Verileri dosyaya kaydet
def save_flight_data():
    with open('flight_data.json', 'w') as f:
        json.dump({
            'full_flight_data': flight_data,
            'critical_speed_data': speed_data,
            'peak_speed': peak_speed
        }, f, indent=4)
    print("Flight data saved to flight_data.json")

# Sonuçları yazdır
print("\nCritical speed measurements between 29-30 meters:")
for data in speed_data:
    print(f"{data['altitude']:.2f}m: {data['speed']:.2f}m/s ({data['timestamp']})")

if speed_data:
    avg_speed = sum([s['speed'] for s in speed_data]) / len(speed_data)
    print(f"\nAverage speed in 29-30m range: {avg_speed:.2f}m/s")

print(f"\nPeak speed at 30m: {peak_speed:.2f}m/s")

# Verileri kaydet
save_flight_data()

# İniş için LAND moduna geç
print("\nInitiating landing...")
mode = 'LAND'
mode_id = master.mode_mapping()[mode]
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)

# Disarm
time.sleep(10)  # İniş için kısa bekleme
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    0, 0, 0, 0, 0, 0, 0)
print("Disarmed")

print("Mission completed")

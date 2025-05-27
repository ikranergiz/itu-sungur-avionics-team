from pymavlink import mavutil
import time

master = mavutil.mavlink_connection('udp:127.0.0.1:14550')

def block_gps(duration):
    print("GPS sinyali kesiliyor...")
    start = time.time()
    while time.time() - start < duration:
        time.sleep(0.1)

def send_normal_gps():
    # Normal GPS mesajı gönder (örnek)
    master.mav.gps_raw_int_send(
        time_usec=int(time.time() * 1e6),
        fix_type=3,  # 3 = 3D fix
        lat=int(40.0 * 1e7),  # Latitude (derece * 10^7)
        lon=int(29.0 * 1e7),  # Longitude
        alt=500000,  # Altitude mm cinsinden (500m)
        eph=100,
        epv=100,
        vel=0,
        cog=0,
        satellites_visible=10
    )
    print("Normal GPS mesajı gönderildi.")

send_normal_gps()

time.sleep(10)

block_gps(10)

send_normal_gps()

print("İşlem tamamlandı.")


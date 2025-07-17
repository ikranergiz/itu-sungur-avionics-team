import serial
import time
from maestro import Maestro 

maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)

try:
    # Hedef pozisyon (mikrosaniye * 4) => 1500 µs -> 6000
    target = 6000  
    maestro._set_target(0, target)
    time.sleep(1)
    maestro._set_target(2, target)
    time.sleep(1)
    maestro._set_target(4, target)
    time.sleep(1)
    maestro._set_target(5, target)
    time.sleep(1)

    print("Komut gönderildi.")

except Exception as e:
    print("Hata:", e)

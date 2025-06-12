import serial
import time

#baudrate can be changed from Pololu control center settings
#'/dev/serial0' veya /dev/ttyS0
ser = serial.Serial('/dev/serial0' , baudrate= 9600 , timeout = 1)

def set_target(channel, target):
    """
    channel: 0-5 arası kanal numarası
    target:  Servonun pozisyonu: 1000us = 4000, 2000us = 8000 (0.25us çözünürlük)
    pololu ESC de 4000 unit 0 derece ~ 8000 unit 180 derece , açı ayarını aradaki farka göre ayarla
    """
    # Binary komut formatı: 0x84, channel, target low bits, target high bits
    lsb = target & 0x7F
    msb = (target >> 7) & 0x7F
    command = bytes([0x84, channel, lsb, msb])
    ser.write(command)

# motorları yavaş yavaş döndür
try:
    while True:
        for pulse in range(4000, 8001, 1000):  # 1 ms - 2 ms
            for channel in range(4):
                set_target(channel, pulse)
            print(f"Tüm motorlara {pulse} gönderildi")
            time.sleep(1)
except KeyboardInterrupt:
    print("Durduruldu")
    for ch in range(4):
        set_target(ch, 0)  # Motorları durdur
    ser.close()

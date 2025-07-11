import serial
import time

class Maestro:
    
    def __init__(self,
                serial_dev="/dev/ttyAMA0",
                baud=9600,
                min_us=800, max_us=2200,
                channels=(0, 1, 2, 3)):
        self.ser = serial.Serial(serial_dev, baud, timeout=1)
        self.min_us = min_us
        self.max_us = max_us
        self.channels = channels

    @classmethod
    def get_one(cls):
        return cls()

    @property
    def channel_count(self):
        return 6  # Örnek: 6 kanallı Maestro
    
    def set_target(self, channel, target):
        # 0x84 (Komut kodu ("Set Target")), <channel>, <target LSB>, <target MSB>
        # target: 0-16383 arası, 1500us için 6000 (1500*4)
        lsb = target & 0x7F
        msb = (target >> 7) & 0x7F
        cmd = bytes([0x84, channel, lsb, msb])
        self.ser.write(cmd)

    def set_acceleration(self, channel, accel):
        # accel: 0-255, 0 = aniden hareket
        cmd = bytes([0x89, channel, accel])
        self.ser.write(cmd)

    def close(self):
        self.ser.close()

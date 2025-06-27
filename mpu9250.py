import smbus
import math
import time

class MPU9250:
    def read_byte(address,adr):
        return bus.read_byte_data(address, adr)
    
    
    def read_word(address, adr):
        high = bus.read_byte_data(address, adr)
        low = bus.read_byte_data(address, adr + 1)
        val = (high << 8) + low
        return val
    
    
    def read_word_2c(adr):
        val = read_word(adr)
        if (val >= 0x8000):
            return -((65535 - val) + 1)
        else:
            return val
    
    def dist(a, b):
        return math.sqrt((a * a) + (b * b))
    
    def get_pitch(x, y, z):
        radians = math.atan2(-x, dist(y, z))
        return math.degrees(radians)
    
    def get_roll(x, y, z):
        radians1 = math.atan2(y, z)
        return math.degrees(radians1)
    
    
    def get_yaw(mag_x, mag_y):
        yaw_radians = math.atan2(mag_y, mag_x)
        yaw_degrees = math.degrees(yaw_radians)
    
        # Açıyı 0-360 aralığına getir
        if yaw_degrees < 0:
            yaw_degrees += 360
        return yaw_degrees
    
    def accel_gvalue(sayı):
      # ±2g için 16384.0
      # ±4g için 8192.0
      # ±8g için 4096.0
      # ±16g için 2048.0
      if sayı == 2:
        return 16384.0
        
      elif sayı == 4:
        return 8192.0
    
      elif sayı == 8:
        return 4096.0
     
      elif sayı == 16:
        return 2048.0
    
    def gyro_speedvalue(sayı):
        # ±250°/s için 131.0
        # ±500°/s için 65.5
        # ±1000°/s için 32.8
        # ±2000°/s için 16.4
        if sayı == 250:
            return 131.0
        
        elif sayı == 500:
            return 65.5
    
        elif sayı == 1000:
            return 32.8
     
        elif sayı == 2000:
            return 16.4


power_mgmt_1 = 0x6b
power_mgmt_2 = 0x6c
bus = smbus.SMBus(1)
MPU_address = 0x68     # MPU9250'nin I2C adresi
AK8963_address = 0x0C  # Manyetometre (AK8963) I2C adresi
bus.write_byte_data(MPU_address, power_mgmt_1, 0) #mpu aktifleştirme
# Manyetometreyi aktif et
bus.write_byte_data(MPU_address, 0x37, 0x02)  # Bypass mode
# Bypass Mode'u etkinleştirerek MPU9250 içindeki manyetometreye (AK8963) doğrudan erişimi açar.
# Bu sayede Raspberry Pi, manyetometreyle MPU9250'nin dahili I2C kontrolcüsünü kullanmadan doğrudan iletişim kurabilir.

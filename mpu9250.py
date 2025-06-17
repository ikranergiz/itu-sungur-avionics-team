import smbus
import math
import time
from gpiozero import Buzzer

power_mgmt_1 = 0x6b
power_mgmt_2 = 0x6c
buzzer = Buzzer(15)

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



bus = smbus.SMBus(1)
MPU_address = 0x68     # MPU9250'nin I2C adresi
AK8963_address = 0x0C  # Manyetometre (AK8963) I2C adresi
bus.write_byte_data(MPU_address, power_mgmt_1, 0) #mpu aktiflrştirme
# Manyetometreyi aktif et
bus.write_byte_data(MPU_address, 0x37, 0x02)  # Bypass mode
# Bypass Mode'u etkinleştirerek MPU9250 içindeki manyetometreye (AK8963) doğrudan erişimi açar.
# Bu sayede Raspberry Pi, manyetometreyle MPU9250'nin dahili I2C kontrolcüsünü kullanmadan doğrudan iletişim kurabilir.

bus.write_byte_data(AK8963_address, 0x0A, 0x16)
# Manyetometreyi 16-bit çözünürlükte ve 100 Hz sürekli ölçüm modunda çalışacak şekilde ayarlama.
# 14-bit için address 0x06


while True:
    #ivme verisi
    accel_xout = read_word_2c(0x3b)
    accel_yout = read_word_2c(0x3d)
    accel_zout = read_word_2c(0x3f)
    # ±2g için 16384.0
    # ±4g için 8192.0
    # ±8g için 4096.0
    # ±16g için 2048.0
    accel_xout_scaled = accel_xout / 16384.0
    accel_yout_scaled = accel_yout / 16384.0
    accel_zout_scaled = accel_zout / 16384.0

    print("accelerometer x: %.2f g" % accel_xout_scaled)
    print("accelerometer y: %.2f g" % accel_yout_scaled)
    print("accelerometer z: %.2f g" % accel_zout_scaled)

    #jiroskop verisi
    gyro_xout = read_word_2c(MPU_address, 0x43)
    gyro_yout = read_word_2c(MPU_address, 0x45)
    gyro_zout = read_word_2c(MPU_address, 0x47)
    # ±250°/s için 131.0
    # ±500°/s için 65.5
    # ±1000°/s için 32.8
    # ±2000°/s için 16.4
    gyro_xout_scaled = gyro_xout / 131.0
    gyro_yout_scaled = gyro_yout / 131.0
    gyro_zout_scaled = gyro_zout / 131.0

    print("gyrometer x: %.2f g" % gyro_xout_scaled)
    print("gyrometer y: %.2f g" % gyro_yout_scaled)
    print("gyrometer z: %.2f g" % gyro_zout_scaled)

    # Manyetometre verisi
    mag_xout = read_word_2c(AK8963_address, 0x03)
    mag_yout = read_word_2c(AK8963_address, 0x05)
    mag_zout = read_word_2c(AK8963_address, 0x07)

    yaw = get_yaw(mag_xout, mag_yout)
    print("yaw: %.2f deg" % yaw)

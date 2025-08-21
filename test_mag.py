
import time

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

# Wake up AK8963 if needed
import smbus
import time

bus = smbus.SMBus(1)
DEVICE_ADDRESS = 0x68
MAG_ADDRESS = 0x0C


# Check power (MPU9250's PWR_MGMT_1 register)
pwr_mgmt = bus.read_byte_data(0x68, 0x6B)
print(f"PWR_MGMT_1: {bin(pwr_mgmt)}")  # Should be 0b00000000 (not sleep mode)


# Bypass modunu etkinleştir (AK8963'ye doğrudan erişim için)
bus.write_byte_data(DEVICE_ADDRESS, 0x6A, 0x00)  # USER_CTRL - Disable master mode
bus.write_byte_data(DEVICE_ADDRESS, 0x37, 0x02)  # INT_PIN_CFG - Enable bypass mode
time.sleep(0.1)

imu = MPU9250(
        address_ak=AK8963_ADDRESS, 
        address_mpu_master=MPU9050_ADDRESS_68, # In 0x68 Address
        address_mpu_slave=None, 
        bus=1,
    gfs=GFS_250, 
    afs=AFS_2G, 
    mfs=AK8963_BIT_14, 
    mode=AK8963_MODE_C100HZ)

imu.configure() # Apply the settings to the registers.

# Read WHO_AM_I
try:
    who_am_i = bus.read_byte_data(0x0C, 0x00)
    print(f"AK8963 WHO_AM_I: {hex(who_am_i)}")  # Should be 0x48
except Exception as e:
    print("AK8963 not responding:", e)
from rpy_calculator import get_accel_angles, get_gyro_rates

import math
import time
from imu_calibration import imu_calibration, enhanced_calibration, mag_calibration

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

import numpy as np

mpu = MPU9250(
    address_ak=AK8963_ADDRESS, 
    address_mpu_master=MPU9050_ADDRESS_68, # In 0x68 Address
    address_mpu_slave=None, 
    bus=1,
    gfs=GFS_1000, 
    afs=AFS_8G, 
    mfs=AK8963_BIT_16, 
    mode=AK8963_MODE_C100HZ)

mpu.configure() # Apply the settings to the registers.
print("MPU9250 initialized.")
while True:        


    ax, ay, az = mpu.readAccelerometerMaster()
    gx, gy, gz = np.array(mpu.readGyroscopeMaster()) 
    m_raw = mpu.readMagnetometerMaster()

    print(m_raw)
    
    time.sleep(0.2)
    
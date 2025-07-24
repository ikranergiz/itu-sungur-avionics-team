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

ax_offset, ay_offset, az_offset, gx_offset, gy_offset, gz_offset = imu_calibration(mpu, num_samples=1000)
    
A, b = mag_calibration(mpu, 4500)
np.savetxt('a.txt', A, fmt='%f')
np.savetxt('b.txt', b, fmt='%f')

"""while True:        
    accelerometer_data = imu.get_accel_data()
    gyro_data = imu.get_gyro_data()

    ax, ay, az = accelerometer_data["x"], accelerometer_data["y"], accelerometer_data["z"]
    gx, gy, gz = gyro_data["x"], gyro_data["y"], gyro_data["z"]
    
    #ax, ay, az = accelerometer_data["x"] - ax_offset, accelerometer_data["y"] - ay_offset, accelerometer_data["z"] - az_offset
    #gx, gy, gz  = gyro_data["x"] - gx_offset, gyro_data["y"] - gy_offset, gyro_data["z"] - gz_offset
    
    a_local = (ax, ay, az)
    g_local = (gx, gy, gz)

    # Calculate local attitude phi_local, theta_local, psi_local
    phi_local, theta_local = get_accel_angles(a_local)
    phi_deg, theta_deg = math.degrees(phi_local), math.degrees(theta_local)

    print(f"theta_local: {theta_deg:.2f}")
    time.sleep(0.2)"""
    
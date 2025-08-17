from rpy_calculator import get_accel_angles, get_gyro_rates
from imu import IMU
import math
import time

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

import numpy as np

from filterpy.kalman import KalmanFilter
from filterpy.common import Q_discrete_white_noise

def main():

    imu = IMU()
    imu.calculate_offset(num_samples=1000)

    while True:        
        ax, ay, az = imu.readAccelerometerMaster()
        gx, gy, gz = np.array(imu.readGyroscopeMaster()) 
        mx, my, mz = imu.readMagnetometerMaster()

        a_local, g_local, m_local = imu.get_imu_data()
      

        # Calculate local attitude phi_local, theta_local, psi_local
        phi_local, theta_local = get_accel_angles(a_local)
        phi_deg, theta_deg = math.degrees(phi_local), math.degrees(theta_local)

        #print(f"theta_deg: {theta_deg:.2f}")

       

if __name__ == "__main__":
    main()
from rpy_calculator import get_accel_angles, get_gyro_rates
from imu import IMU
import math
import time

imu = IMU()

while True:        
    
    ax, ay, az = imu.acceleration
    gx, gy, gz = imu.gyro
    
    a_local = (ax, ay, az)

    # Calculate local attitude phi_local, theta_local, psi_local
    phi_local, theta_local = get_accel_angles(a_local)
    phi_deg, theta_deg = math.degrees(phi_local), math.degrees(theta_local)

    print(f"theta_local: {theta_deg:.2f}")
    time.sleep(0.2)
    
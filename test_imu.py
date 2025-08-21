from utils import *
from imu import IMU
import math
import time

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

import numpy as np

from filterpy.kalman import KalmanFilter
from filterpy.common import Q_discrete_white_noise

def check_magnetic_interference(imu):
    """Manyetik girişimi kontrol et"""
    mag_readings = []
    for i in range(100):
        a_local, g_local, m_local = imu.get_imu_data()
        mag_readings.append(m_local)
        time.sleep(0.01)
    
    mag_array = np.array(mag_readings)
    magnitudes = np.linalg.norm(mag_array, axis=1)
    
    print(f"Manyetik alan büyüklüğü: {np.mean(magnitudes):.1f} ± {np.std(magnitudes):.1f} μT")
    
    # İdeal: 45-60 μT (Türkiye)
    if np.mean(magnitudes) < 40 or np.mean(magnitudes) > 70:
        print("❌ MANYETİK GİRİŞİM VAR! Sensörü elektronik cihazlardan uzaklaştırın.")
    else:
        print("✅ Manyetik alan normal")

def main():
    imu = IMU()
    imu.calculate_offset()   
    #check_magnetic_interference(imu)
    #imu.mag_calibration(7000)
    
    """# Yaw için Kalman filtresi oluştur - AYARLARI GÜNCELLE
    yaw_filter = KalmanFilter(dim_x=2, dim_z=1)
    yaw_filter.x = np.array([[0.], [0.]])
    dt = 0.01

    # ✅ DAHA İYİ AYARLAR:
    yaw_filter.F = np.array([[1., dt],
                            [0., 1.]])
    yaw_filter.H = np.array([[1., 0.]])
    yaw_filter.P *= 100.                       # ✅ Daha küçük başlangıç covariance
    yaw_filter.R = 5.0                         # ✅ Magnetometer gürültüsü (daha yüksek)
    yaw_filter.Q = Q_discrete_white_noise(dim=2, dt=dt, var=0.1)  # ✅ Daha fazla process noise

    prev_time = time.time()
    yaw_gyro = 0.0  # """
    while True:     

        a_local, g_local, m_local = imu.get_imu_data()

        phi_local, theta_local = get_accel_angles(a_local)
        phi_deg, theta_deg = math.degrees(phi_local), math.degrees(theta_local)
        psi_local, psi_deg = get_mag_angles(m_local, phi_local, theta_local)

        print(f"phi_deg: {phi_deg:.2f}°, theta_deg: {theta_deg:.2f}°")
        print(f"psi_deg: {psi_deg:.2f}°")
        time.sleep(0.5)

if __name__ == "__main__":
    main()
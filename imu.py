import time
import numpy as np
import matplotlib.pyplot as plt

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

class IMU():
    def __init__(self):
        self.imu = MPU9250(
            address_ak=AK8963_ADDRESS, 
            address_mpu_master=MPU9050_ADDRESS_68, # In 0x68 Address
            address_mpu_slave=None, 
            bus=1,
        gfs=GFS_250, 
        afs=AFS_2G, 
        mfs=AK8963_BIT_14, 
        mode=AK8963_MODE_C100HZ)

        self.imu.configure() # Apply the settings to the registers.

        self.a_offset = None
        self.g_offset = None
        self.m_offset = None
        self.A = None
        self.b = None

        time.sleep(3)
        print("MPU9250 initialized.")

    def calculate_offset(self, num_samples=1000):

        print("Calibration is starting...")
        ax_offset, ay_offset, az_offset = 0, 0, 0
        gx_offset, gy_offset, gz_offset = 0, 0, 0
        mx_offset, my_offset, mz_offset = 0, 0, 0

        for i in range(num_samples):
            ax, ay, az = self.imu.readAccelerometerMaster()
            gx, gy, gz = self.imu.readGyroscopeMaster()
            mx, my, mz = self.imu.readMagnetometerMaster()

            ax_offset += ax
            ay_offset += ay
            az_offset += az - 1.0

            gx_offset += gx
            gy_offset += gy
            gz_offset += gz

            mx_offset += mx
            my_offset += my
            mz_offset += mz

        mx_offset /= num_samples
        my_offset /= num_samples
        mz_offset /= num_samples

        ax_offset /= num_samples
        ay_offset /= num_samples
        az_offset /= num_samples

        gx_offset /= num_samples
        gy_offset /= num_samples
        gz_offset /= num_samples

        a_offset = np.array([ax_offset, ay_offset, az_offset])
        g_offset = np.array([gx_offset, gy_offset, gz_offset])
        m_offset = np.array([mx_offset, my_offset, mz_offset])

        print(f"a_offset: {a_offset[0]:.2f}, {a_offset[1]:.2f}, {a_offset[2]:.2f}")
        print(f"g_offset: {g_offset[0]:.2f}, {g_offset[1]:.2f}, {g_offset[2]:.2f}")
        print(f"m_offset: {m_offset[0]:.2f}, {m_offset[1]:.2f}, {m_offset[2]:.2f}")

        self.a_offset = a_offset
        self.g_offset = g_offset
        self.m_offset = m_offset

        return a_offset, g_offset, m_offset

    def enhanced_calibration(raw_data, n_sigma=3):
        # 1. Hard iron
        b = np.mean(raw_data, axis=0)
        centered = raw_data - b
        
        # 2. Soft iron with outlier rejection
        cov = np.cov(centered.T)
        eigvals, eigvecs = np.linalg.eig(cov)
        A = eigvecs @ np.diag(1/np.sqrt(eigvals)) @ eigvecs.T
        
        # 3. Initial calibration
        calibrated = (A @ centered.T).T
        
        # 4. Remove outliers
        norms = np.linalg.norm(calibrated, axis=1)
        mask = np.abs(norms - 1.0) < n_sigma*np.std(norms)
        
        # 5. Recompute with clean data
        b_clean = np.mean(raw_data[mask], axis=0)
        A_clean = np.cov((raw_data[mask] - b_clean).T)
        eigvals, eigvecs = np.linalg.eig(A_clean)
        A_final = eigvecs @ np.diag(1/np.sqrt(eigvals)) @ eigvecs.T
        
        return b_clean, A_final

    def mag_calibration(self, num_samples):

        print("Mag calibration is starting...")
        raw_data = []
        for i in range(num_samples):
            raw_data.append(self.imu.readMagnetometerMaster())
            time.sleep(0.01)
        
        # Assuming raw_magnetic is your Nx3 array of raw measurements
        raw_data = np.array(raw_data)

        # Calculate hard iron offsets (better to use mean than (max+min)/2)
        b = np.mean(raw_data, axis=0)

        # Center the data
        m_centered = raw_data - b

        # Calculate soft iron correction
        # Note: Some implementations use the covariance matrix instead
        U, s, V = np.linalg.svd(m_centered)
        A = V.T @ np.diag(1/np.sqrt(s)) @ V

        print("A and b")
        print(A)
        print(b)

        self.A = A
        self.b = b

        np.savetxt('a.txt', A, fmt='%.6f')
        np.savetxt('b.txt', b, fmt='%.6f')

        """b_clean, A_final = enhanced_calibration(raw_data)

        print("Enhanced A and b")
        print(A_final)
        print(b_clean)

        # Apply calibration
        calibrated_data = (A @ (raw_data - b).T).T
        calibrated_data_enhanced = (A_final @ (raw_data - b_clean).T).T"""

        calibrated_data = (A @ (raw_data - b).T).T

        fig = plt.figure(figsize=(12, 6))

        # 1. Ham Veri (Kalibrasyon Öncesi)
        ax1 = fig.add_subplot(121, projection='3d')
        ax1.scatter(raw_data[:, 0], raw_data[:, 1], raw_data[:, 2], c='r', label='Ham Veri', alpha=0.6)
        ax1.set_title('Kalibrasyon Öncesi (Ham Veri)')
        ax1.set_xlabel('X Ekseni (µT)')
        ax1.set_ylabel('Y Ekseni (µT)')
        ax1.set_zlabel('Z Ekseni (µT)')
        ax1.legend()

        # 2. Kalibre Edilmiş Veri (Sonrası)
        ax2 = fig.add_subplot(122, projection='3d')
        ax2.scatter(calibrated_data[:, 0], calibrated_data[:, 1], calibrated_data[:, 2], c='g', label='Kalibre Edilmiş', alpha=0.6)
        ax2.set_title('Kalibrasyon Sonrası')
        ax2.set_xlabel('X Ekseni (µT)')
        ax2.set_ylabel('Y Ekseni (µT)')
        ax2.set_zlabel('Z Ekseni (µT)')
        ax2.legend()

        # 2. Kalibre Edilmiş Veri (Sonrası)
        """ax3 = fig.add_subplot(133, projection='3d')
        ax3.scatter(calibrated_data_enhanced[:, 0], calibrated_data_enhanced[:, 1], calibrated_data_enhanced[:, 2], c='g', label='Kalibre Edilmiş', alpha=0.6)
        ax3.set_title('Kalibrasyon Zenginleştirme Sonrası')
        ax3.set_xlabel('X Ekseni (µT)')
        ax3.set_ylabel('Y Ekseni (µT)')
        ax3.set_zlabel('Z Ekseni (µT)')
        ax3.legend()"""

        plt.tight_layout()
        plt.savefig("mag_calibration.png")

        print("Raw data mean:", np.mean(raw_data, axis=0))
        print("Calibrated data mean:", np.mean(calibrated_data, axis=0))
        print("Calibrated magnitude mean:", np.mean(np.linalg.norm(calibrated_data, axis=1)))
        print("Calibrated magnitude std:", np.std(np.linalg.norm(calibrated_data, axis=1)))

        return A, b

    def get_imu_data(self):
        a_raw = np.array(self.imu.readAccelerometerMaster())
        g_raw = np.array(self.imu.readGyroscopeMaster())
        m_raw = np.array(self.imu.readMagnetometerMaster())

        a = (a_raw - self.a_offset) * 9.81
        g = (g_raw - self.g_offset) 
        m = (m_raw - self.m_offset)

        m_calibrated = self.A @ (np.array(m) - self.b)

        return a, g, m_calibrated
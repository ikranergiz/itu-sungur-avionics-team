import time
import numpy as np
from scipy import linalg
import matplotlib.pyplot as plt

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

class IMU():
    def __init__(self):
        self.imu = MPU9250(
            address_ak=0x0c, 
            address_mpu_master=0x68, # In 0x68 Address
            address_mpu_slave=None, 
            bus=1,
        gfs=GFS_250, 
        afs=AFS_2G, 
        mfs=AK8963_BIT_14, 
        mode=AK8963_MODE_C100HZ)

        self.imu.configure() # Apply the settings to the registers.

        self.a_offset = None
        self.g_offset = None

        self.A = np.loadtxt('a.txt')
        self.b = np.loadtxt('b.txt')

        self.hard_iron = 0
        self.soft_iron = 0

        self.is_calibrated = False

        time.sleep(3)
        print("MPU9250 initialized.")

    def calculate_offset(self, num_samples=1000):

        print("Calibration is starting...")
        ax_offset, ay_offset, az_offset = 0, 0, 0
        gx_offset, gy_offset, gz_offset = 0, 0, 0

        for i in range(num_samples):
            ax, ay, az = self.imu.readAccelerometerMaster()
            gx, gy, gz = self.imu.readGyroscopeMaster()

            ax_offset += ax
            ay_offset += ay
            az_offset += az - 1.0

            gx_offset += gx
            gy_offset += gy
            gz_offset += gz

        ax_offset /= num_samples
        ay_offset /= num_samples
        az_offset /= num_samples

        gx_offset /= num_samples
        gy_offset /= num_samples
        gz_offset /= num_samples

        a_offset = np.array([ax_offset, ay_offset, az_offset])
        g_offset = np.array([gx_offset, gy_offset, gz_offset])

        print(f"a_offset: {a_offset[0]:.2f}, {a_offset[1]:.2f}, {a_offset[2]:.2f}")
        print(f"g_offset: {g_offset[0]:.2f}, {g_offset[1]:.2f}, {g_offset[2]:.2f}")

        self.a_offset = a_offset
        self.g_offset = g_offset

        return a_offset, g_offset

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

    def _calculate_soft_iron_matrix(self, mag_data_calibrated):
        """
        Hard iron düzeltmesi yapılmış veriden soft iron matrisini hesaplar
        
        Args:
            mag_data_calibrated: (n, 3) boyutunda, hard iron düzeltmesi yapılmış veri
        
        Returns:
            soft_iron_matrix: (3, 3) soft iron düzeltme matrisi
        """
        # Verinin kovaryans matrisini hesapla
        covariance_matrix = np.cov(mag_data_calibrated, rowvar=False)
        
        # Kovaryans matrisinin ters karekökünü al (whitening matrisi)
        # Bu matris soft iron etkisini düzeltir
        eigenvalues, eigenvectors = linalg.eigh(covariance_matrix)
        
        # Özdeğerlerin ters karekökünü al
        inv_sqrt_eigenvalues = 1.0 / np.sqrt(eigenvalues)
        
        # Soft iron matrisini oluştur
        self.soft_iron_matrix = eigenvectors @ np.diag(inv_sqrt_eigenvalues) @ eigenvectors.T
        
        return self.soft_iron_matrix

    def mag_calibration(self, num_samples):

        print("Mag calibration is starting...")
        raw_data = []
        for i in range(num_samples):
            try:
                raw_data.append(self.imu.readMagnetometerMaster())
                
                if i % 100 == 0:
                    print(f"Örnek {i}/{num_samples}")
                    
            except Exception as e:
                print(f"Okuma hatası: {e}")
            
            time.sleep(0.01)

        raw_data = np.array(raw_data)

        self.b = np.mean(raw_data, axis=0)

        m_centered = raw_data - self.b
        self.A = self._calculate_soft_iron_matrix(m_centered)

        np.savetxt('a.txt', self.A, fmt='%.6f')
        np.savetxt('b.txt', self.b, fmt='%.6f')

        """fig = plt.figure(figsize=(12, 6))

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
        ax2.legend()"""

        # 2. Kalibre Edilmiş Veri (Sonrası)
        """ax3 = fig.add_subplot(133, projection='3d')
        ax3.scatter(calibrated_data_enhanced[:, 0], calibrated_data_enhanced[:, 1], calibrated_data_enhanced[:, 2], c='g', label='Kalibre Edilmiş', alpha=0.6)
        ax3.set_title('Kalibrasyon Zenginleştirme Sonrası')
        ax3.set_xlabel('X Ekseni (µT)')
        ax3.set_ylabel('Y Ekseni (µT)')
        ax3.set_zlabel('Z Ekseni (µT)')
        ax3.legend()

        plt.tight_layout()
        plt.savefig("mag_calibration.png")

        print("Raw data mean:", np.mean(raw_data, axis=0))
        print("Calibrated data mean:", np.mean(calibrated_data, axis=0))
        print("Calibrated magnitude mean:", np.mean(np.linalg.norm(calibrated_data, axis=1)))
        print("Calibrated magnitude std:", np.std(np.linalg.norm(calibrated_data, axis=1)))  """

    def get_imu_data(self):

        a_raw = np.array(self.imu.readAccelerometerMaster())
        g_raw = np.array(self.imu.readGyroscopeMaster())
        m_raw = np.array(self.imu.readMagnetometerMaster())

        a = (a_raw - self.a_offset) * 9.81
        g = (g_raw - self.g_offset) 

        m_calibrated = self.A @ (np.array(m_raw) - self.b)

        return a, g, m_calibrated

    def _check_calibration_quality(self, calibrated_data):
        # Yarıçapları hesapla (soft iron uygulanmış veri ile)
        radii = np.linalg.norm(calibrated_data, axis=1)
        
        # İstatistikler
        mean_radius = np.mean(radii)
        std_radius = np.std(radii)
        relative_error = std_radius / mean_radius
        
        print(f"Kalibrasyon SONRASI istatistikler:")
        print(f"Ortalama yarıçap: {mean_radius:.2f} μT")
        print(f"Standart sapma: {std_radius:.2f} μT") 
        print(f"Bağıl hata: {relative_error*100:.1f}%")
        
        # Görsel kontrol için min/max
        min_radius, max_radius = np.min(radii), np.max(radii)
        print(f"Min/Max yarıçap: {min_radius:.2f} / {max_radius:.2f} μT")
        
        if relative_error < 0.1:
            print("🎉 Mükemmel kalibrasyon! (Küresellik > %90)")
        elif relative_error < 0.2:
            print("✅ İyi kalibrasyon (Küresellik > %80)")
        elif relative_error < 0.3:
            print("⚠️  Orta kalibrasyon (Küresellik > %70)")
        else:
            print("❌ Kötü kalibrasyon - TEKRAR GEREKLİ")

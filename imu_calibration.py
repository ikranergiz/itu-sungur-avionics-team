import time
import numpy as np
import matplotlib.pyplot as plt

def imu_calibration(mpu, num_samples=1000):

    print("Calibration is starting...")
    ax_offset, ay_offset, az_offset = 0, 0, 0
    gx_offset, gy_offset, gz_offset = 0, 0, 0

    for i in range(num_samples):
        ax, ay, az = mpu.readAccelerometerMaster()
        gx, gy, gz = mpu.readGyroscopeMaster()
        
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

    print(ax_offset, ay_offset, az_offset, gx_offset, gy_offset, gz_offset)
    return ax_offset, ay_offset, az_offset, gx_offset, gy_offset, gz_offset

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

def mag_calibration(mpu, num_samples):

    print("Mag calibration is starting...")
    raw_data = []
    for i in range(num_samples):
        raw_data.append(mpu.readMagnetometerMaster())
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

    # TODO: save in txt
    print("A and b")
    print(A)
    print(b)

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
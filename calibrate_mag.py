import matplotlib.pyplot as plt
import numpy as np
from imu import IMU
import board
import time

def evaluate_calibration(imu):
    """Evaluate the calibration quality."""
    print("\n=== CALIBRATION EVALUATION ===")
    print(f"Hard Iron Offset: {imu._hard_iron_offset}")
    print(f"Soft Iron Scale: {imu._soft_iron_scale}")

    # Hard iron offset magnitude
    hard_iron_magnitude = np.sqrt(np.sum(np.square(imu._hard_iron_offset)))
    print(f"Hard Iron magnitude: {hard_iron_magnitude:.2f} μT")

    # Soft iron deviation (how far from 1)
    soft_iron_deviation = np.abs(np.array(imu._soft_iron_scale) - 1.0)
    print(f"Soft Iron Deviation: {soft_iron_deviation}")
    print(f"Maximum Soft Iron Deviation: {np.max(soft_iron_deviation):.3f}")

    # Compare with expected Earth magnetic field
    # For Turkey, we expect around 45-50 μT
    expected_field = 47.0  # μT (example value for Turkey)
    raw_magnetic = np.array(imu._sensor.magnetic)
    corrected_magnetic = raw_magnetic - np.array(imu._hard_iron_offset) * imu._soft_iron_scale
    magnitude = np.sqrt(np.sum(np.square(corrected_magnetic)))
    print(f"\nExpected Field (Turkey): {expected_field:.1f} μT")
    print(f"Measured Field: {magnitude:.1f} μT")
    print(f"Difference: {abs(magnitude - expected_field):.1f} μT")

    if abs(magnitude - expected_field) < 10:
        print("✓ Calibration SUCCESSFUL - Within expected range")
    else:
        print("⚠ Calibration should be checked - Outside expected range")

    # Calibration recommendations
    print(f"\n=== RECOMMENDATIONS ===")
    if hard_iron_magnitude > 5:
        print("• Hard iron offset high - Check nearby magnetic objects")
    if np.max(soft_iron_deviation) > 0.2:
        print("• Soft iron deviation high - Check sensor installation")
    if abs(magnitude - expected_field) < 5:
        print("• Calibration very good!")
    elif abs(magnitude - expected_field) < 10:
        print("• Calibration acceptable")

    # Calculate heading angle (in the horizontal plane)
    print("\n=== HEADING CALCULATION ===")
    corrected_magnetic = (raw_magnetic - imu._hard_iron_offset) * imu._soft_iron_scale
    print(f"Raw Magnetic Data: {raw_magnetic}")
    print(f"Corrected Magnetic Data: {corrected_magnetic}")
    heading_rad = np.arctan2(corrected_magnetic[1], corrected_magnetic[0])
    heading_deg = np.degrees(heading_rad)
    if heading_deg < 0:
        heading_deg += 360

    print(f"\nHeading Angle: {heading_deg:.1f}°")

    # Calculate inclination angle
    inclination_rad = np.arctan2(corrected_magnetic[2],
                                    np.sqrt(corrected_magnetic[0]**2 + corrected_magnetic[1]**2))
    inclination_deg = np.degrees(inclination_rad)
    print(f"Inclination Angle: {inclination_deg:.1f}°")


def test_magnetometer(imu, num_samples=1000):
    print("Starting magnetometer calibration...")
    
    magnetic = []
    for i in range (num_samples):
        time.sleep(0.01)
        magnetic.append(imu.magnetic)

    magnetic = np.array(magnetic)

    # hard iron distortion
    imu._hard_iron_offset = imu._hard_iron_distortion(magnetic)

    # soft iron distortion
    imu._soft_iron_scale = imu._soft_iron_distortion(magnetic)

    print(f"Magnetometer offset: {imu._hard_iron_offset}, Scale: {imu._soft_iron_scale}")

    with open("magnetometer_offsets.txt", "w") as file:
        file.write(f"Magnetometer offset: {imu._hard_iron_offset}, Scale: {imu._soft_iron_scale}")

    # raw magnetic data
    x_vals = magnetic[:, 0]
    y_vals = magnetic[:, 1]
    z_vals = magnetic[:, 2]

    step = max(1, len(magnetic) // 350)

    hx, hy, hz = x_vals - imu._hard_iron_offset[0], y_vals - imu._hard_iron_offset[1], z_vals - imu._hard_iron_offset[2]
    sx, sy, sz = x_vals * imu._soft_iron_scale[0], y_vals * imu._soft_iron_scale[1], z_vals * imu._soft_iron_scale[2]

    fig, axs = plt.subplots(1, 3, figsize=(15, 5))

    # 1. XY axis
    axs[0].scatter(x_vals[::step], y_vals[::step], color='blue', alpha=0.6, s=10, label='Raw')
    axs[0].scatter(hx[::step], hy[::step], color='orange', alpha=0.6, s=10, label='Hard Iron Corrected')
    axs[0].scatter(sx[::step], sy[::step], color='green', alpha=0.6, s=10, label='Soft Iron Corrected')
    axs[0].set_xlabel('X (μT)')
    axs[0].set_ylabel('Y (μT)')
    axs[0].set_title('XY Plane')
    axs[0].legend()
    axs[0].grid(True)

    # 2. XZ axis
    axs[1].scatter(x_vals[::step], z_vals[::step], color='blue', alpha=0.6, s=10, label='Raw')
    axs[1].scatter(hx[::step], hz[::step], color='orange', alpha=0.6, s=10, label='Hard Iron Corrected')
    axs[1].scatter(sx[::step], sz[::step], color='green', alpha=0.6, s=10, label='Soft Iron Corrected')
    axs[1].set_xlabel('X (μT)')
    axs[1].set_ylabel('Z (μT)')
    axs[1].set_title('XZ Plane')
    axs[1].legend()
    axs[1].grid(True)

    # 3. YZ axis
    axs[2].scatter(y_vals[::step], z_vals[::step], color='blue', alpha=0.6, s=10, label='Raw')
    axs[2].scatter(hy[::step], hz[::step], color='orange', alpha=0.6, s=10, label='Hard Iron Corrected')
    axs[2].scatter(sy[::step], sz[::step], color='green', alpha=0.6, s=10, label='Soft Iron Corrected')
    axs[2].set_xlabel('Y (μT)')
    axs[2].set_ylabel('Z (μT)')
    axs[2].set_title('YZ Plane')
    axs[2].legend()
    axs[2].grid(True)

    plt.tight_layout()
    plt.savefig("magnetometer_planes.png")

    print("Magnetometer calibration complete.")

def main():
    i2c = board.I2C()  # Initialize I2C for the sensor
    print("I2C initialized.")

    imu = IMU(i2c=i2c, address=0x69)
    test_magnetometer(imu, num_samples=1000)
    time.sleep(5)
    evaluate_calibration(imu)


if __name__ == "__main__":
    main()
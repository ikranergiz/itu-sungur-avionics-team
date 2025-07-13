import board
from adafruit_icm20x import ICM20948
from adafruit_icm20x import  AccelDLPFFreq, GyroDLPFFreq, AccelRange, GyroRange 
import matplotlib.pyplot as plt
import numpy as np

HARD_IRON_OFFSET = (-5.174999999999997, -12.150000000000002, 9.149999999999999)
SOFT_IRON_SCALE = (1.1962218159658744, 0.8794802867383512, 0.9737103174603174)

is_plotting_enabled = True  # Set to False to disable plotting

class CustomICM20948:
    """Wrapper class for the Adafruit ICM20948 sensor."""

    def __init__(self, i2c=None, address=0x69):
        # If no I2C object is provided, use the default board I2C
        self.i2c = i2c or board.I2C()
        self._sensor = ICM20948(self.i2c, address)

        self._sensor.accelerometer_range = AccelRange.RANGE_16G
        self._sensor.gyro_range = GyroRange.RANGE_1000_DPS

        # devam edilecek
        """print(f"Accelerometer Range: {self._sensor.accelerometer_range}")
        print(f"Gyroscope Range: {self._sensor.gyro_range}")"""

        self._acceleration_offset = np.zeros(3)
        self._acceleration_scale = np.ones(3)

        self._gyro_offset = np.zeros(3)
        self._gyro_scale = np.ones(3)

        self._mag_offset = np.zeros(3)
        self._mag_scale = np.ones(3)
          
        self._hard_iron_offset = HARD_IRON_OFFSET
        self._soft_iron_scale = SOFT_IRON_SCALE
   
    @property
    def acceleration(self):
        """Return acceleration in m/s^2 as (x, y, z)."""
        #raw = np.array(self._sensor.acceleration)
        #return tuple(raw - np.array(self._acceleration_offset)) * self._acceleration_scale
        return self._sensor.acceleration

    @property
    def gyro(self):
        """Return gyroscope data in dps as (x, y, z)."""
        #raw = np.array(self._sensor.gyro)
        #return tuple((raw - np.array(self._gyro_offset)) * self._gyro_scale)
        return self._sensor.gyro

    @property
    def magnetic(self):
        """Return magnetic field in microteslas as (x, y, z)."""
        mx, my, mz = self._sensor.magnetic
        print("mx, my, mz:", mx, my, mz)
        print(self._sensor.magnetic)
        mx -= self._hard_iron_offset[0]
        my -= self._hard_iron_offset[1]
        mz -= self._hard_iron_offset[2]
        mx *= self._soft_iron_scale[0]
        my *= self._soft_iron_scale[1]
        mz *= self._soft_iron_scale[2]
        return mx, my, mz

    def _hard_iron_distortion(self, raw_magnetic):
        """Set hard iron distortion values."""
        x = raw_magnetic[:, 0]
        y = raw_magnetic[:, 1]
        z = raw_magnetic[:, 2]

        offset_x = (max(x) + min(x)) / 2
        offset_y = (max(y) + min(y)) / 2
        offset_z = (max(z) + min(z)) / 2

        self._hard_iron_offset = [float(x) for x in (offset_x, offset_y, offset_z)]

        return self._hard_iron_offset
    
    def _soft_iron_distortion(self, raw_magnetic):
        """Set soft iron distortion values."""
        x = raw_magnetic[:, 0]
        y = raw_magnetic[:, 1]
        z = raw_magnetic[:, 2]

        avg_delta_x = (max(x) - min(x)) / 2
        avg_delta_y = (max(y) - min(y)) / 2
        avg_delta_z = (max(z) - min(z)) / 2

        avg_delta = (avg_delta_x + avg_delta_y + avg_delta_z) / 3

        scale_x = avg_delta / avg_delta_x
        scale_y = avg_delta / avg_delta_y
        scale_z = avg_delta / avg_delta_z

        self._soft_iron_scale = [float(x) for x in (scale_x, scale_y, scale_z)]

        return self._soft_iron_scale
    
    def calibrate_acc(self, num_samples=1000):
        """Calibrate the accelerometer."""
        print("Starting accelerometer calibration...")
        acceleration = []
        for i in range(num_samples):
            acceleration.append(self._sensor.acceleration)

        acceleration = np.array(acceleration)
        offset = np.mean(acceleration, axis=0)
        scale = np.std(acceleration, axis=0)

        self._acceleration_offset = offset
        self._acceleration_scale = scale

        print(f"Calibration complete. Offset: {offset}, Scale: {scale}")

    def calibrate_gyro(self, num_samples=1000):
        """Calibrate the gyroscope."""
        print("Starting gyroscope calibration...")
        gyro = []
        for i in range(num_samples):
            gyro.append(self._sensor.gyro)

        gyro = np.array(gyro)
        offset = np.mean(gyro, axis=0)
        scale = np.std(gyro, axis=0)

        self._gyro_offset = offset
        self._gyro_scale = scale

        print(f"Calibration complete. Offset: {offset}, Scale: {scale}")
    
    def calibrate_mag(self, num_samples=7000):
        """Calibrate the sensor."""
        print("Starting magnetometer calibration...")
        magnetic = []
        for i in range (num_samples):
            magnetic.append(self._sensor.magnetic)

        magnetic = np.array(magnetic)

        # hard iron distortion
        self._mag_offset = self._hard_iron_distortion(magnetic)

        # soft iron distortion
        self._mag_scale = self._soft_iron_distortion(magnetic)

        print(f"Calibration complete. Offset: {self._mag_offset}, Scale: {self._mag_scale}")

        if is_plotting_enabled:

            # raw magnetic data
            x_vals = magnetic[:, 0]
            y_vals = magnetic[:, 1]
            z_vals = magnetic[:, 2]

            step = max(1, len(magnetic) // 350)

            hx, hy, hz = x_vals - self._hard_iron_offset[0], y_vals - self._hard_iron_offset[1], z_vals - self._hard_iron_offset[2]
            sx, sy, sz = x_vals * self._soft_iron_scale[0], y_vals * self._soft_iron_scale[1], z_vals * self._soft_iron_scale[2]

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

        print("Calibration complete.")

    def evaluate_calibration(self,):
        """Evaluate the calibration quality."""
        print("\n=== CALIBRATION EVALUATION ===")
        print(f"Hard Iron Offset: {self._hard_iron_offset}")
        print(f"Soft Iron Scale: {self._soft_iron_scale}")

        # Hard iron offset magnitude
        hard_iron_magnitude = np.sqrt(np.sum(np.square(self._hard_iron_offset)))
        print(f"Hard Iron magnitude: {hard_iron_magnitude:.2f} μT")

        # Soft iron deviation (how far from 1)
        soft_iron_deviation = np.abs(np.array(self._soft_iron_scale) - 1.0)
        print(f"Soft Iron Deviation: {soft_iron_deviation}")
        print(f"Maximum Soft Iron Deviation: {np.max(soft_iron_deviation):.3f}")

        # Compare with expected Earth magnetic field
        # For Turkey, we expect around 45-50 μT
        expected_field = 47.0  # μT (example value for Turkey)
        raw_magnetic = np.array(self._sensor.magnetic)
        corrected_magnetic = raw_magnetic - np.array(self._mag_offset) * self._mag_scale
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
        corrected_magnetic = (raw_magnetic - self._hard_iron_offset) * self._soft_iron_scale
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

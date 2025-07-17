import board
from adafruit_icm20x import ICM20948
from adafruit_icm20x import  AccelDLPFFreq, GyroDLPFFreq, AccelRange, GyroRange 
import numpy as np

HARD_IRON_OFFSET = (-5.549999999999997, 21.9, 14.850000000000001)
SOFT_IRON_SCALE = (1.0473333333333332, 1.1559970566593085, 0.8473570658036678)

class IMU:
    """Wrapper class for the Adafruit ICM20948 sensor."""

    def __init__(self, i2c=None, address=0x69):
        # If no I2C object is provided, use the default board I2C
        self.i2c = i2c or board.I2C()
        self._sensor = ICM20948(self.i2c, address)

        self._sensor.accelerometer_range = AccelRange.RANGE_16G
        self._sensor.gyro_range = GyroRange.RANGE_1000_DPS

        # low-pass filter
        self._sensor.accel_dlpf_cutoff = AccelDLPFFreq.FREQ_246_0HZ_3DB
        # FREQ_196_6HZ_3DB
        self._sensor.gyro_dlpf_cutoff = GyroDLPFFreq.FREQ_119_5HZ_3DB

        # List all possible dlpff 
        """import inspect
        print([name for name, _ in inspect.getmembers(AccelDLPFFreq) if not name.startswith("_")])
        print([name for name, _ in inspect.getmembers(GyroDLPFFreq) if not name.startswith("_")])"""
    
        self._acceleration_offset = np.zeros(3)
        self._gyro_offset = np.zeros(3)

        self._mag_offset = np.zeros(3)
        self._mag_scale = np.ones(3)
          
        self._hard_iron_offset = HARD_IRON_OFFSET
        self._soft_iron_scale = SOFT_IRON_SCALE

        self.gravity = self._sensor.gravity
   
    @property
    def acceleration(self):
        """Return acceleration in m/s^2 as (x, y, z)."""
        local_acceleration = np.array(self._sensor.acceleration)
        return local_acceleration - self._acceleration_offset

    @property
    def gyro(self):
        """Return gyroscope data in dps as (x, y, z)."""
        local_gyro = np.array(self._sensor.gyro)
        return local_gyro - self._gyro_offset
       
    @property
    def magnetic(self):
        """Return magnetic field in microteslas as (x, y, z)."""
        m = np.array(self._sensor.magnetic)
       
        """mx -= self._hard_iron_offset[0]
        my -= self._hard_iron_offset[1]
        mz -= self._hard_iron_offset[2]
        mx *= self._soft_iron_scale[0]
        my *= self._soft_iron_scale[1]
        mz *= self._soft_iron_scale[2]"""
        return m - self._mag_offset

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
        ax_list, ay_list, az_list = [], [], []

        for i in range(num_samples):

            ax_list.append(self._sensor.acceleration[0])
            ay_list.append(self._sensor.acceleration[1])
            az_list.append(self._sensor.acceleration[2] - self.gravity)

        offset_ax = float(np.mean(np.array(ax_list)))
        offset_ay = float(np.mean(np.array(ay_list)))
        offset_az = float(np.mean(np.array(az_list)))

        self._acceleration_offset = (offset_ax, offset_ay, offset_az)

        print(f"Acceleration calibration complete. Offset: {self._acceleration_offset}")

    def calibrate_gyro(self, num_samples=1000):
        """Calibrate the gyroscope."""
        print("Starting gyroscope calibration...")
        gx_list, gy_list, gz_list = [], [], []
        for i in range(num_samples):
        
            gx_list.append(self._sensor.gyro[0])
            gy_list.append(self._sensor.gyro[1])
            gz_list.append(self._sensor.gyro[2])

        offset_gx = float(np.mean(np.array(gx_list)))
        offset_gy = float(np.mean(np.array(gy_list)))
        offset_gz = float(np.mean(np.array(gz_list)))

        self._gyro_offset = (offset_gx, offset_gy, offset_gz)

        print(f"Gyro calibration complete. Offset: {self._gyro_offset}")
    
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

        print(f"Magnetometer calibration complete. Offset: {self._mag_offset}, Scale: {self._mag_scale}")

    

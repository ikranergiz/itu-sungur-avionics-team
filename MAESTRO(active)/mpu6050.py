import smbus
import time
import math


class mpu6050:
    # ---------- Constants ----------
    GRAVITY_MS2 = 9.80665

    ACCEL_SCALE_MODIFIER_2G = 16384.0
    ACCEL_SCALE_MODIFIER_4G = 8192.0
    ACCEL_SCALE_MODIFIER_8G = 4096.0
    ACCEL_SCALE_MODIFIER_16G = 2048.0

    GYRO_SCALE_MODIFIER_250DEG = 131.0
    GYRO_SCALE_MODIFIER_500DEG = 65.5
    GYRO_SCALE_MODIFIER_1000DEG = 32.8
    GYRO_SCALE_MODIFIER_2000DEG = 16.4

    ACCEL_RANGE_2G = 0x00
    ACCEL_RANGE_4G = 0x08
    ACCEL_RANGE_8G = 0x10
    ACCEL_RANGE_16G = 0x18

    GYRO_RANGE_250DEG = 0x00
    GYRO_RANGE_500DEG = 0x08
    GYRO_RANGE_1000DEG = 0x10
    GYRO_RANGE_2000DEG = 0x18

    # Registers
    PWR_MGMT_1 = 0x6B
    PWR_MGMT_2 = 0x6C
    ACCEL_XOUT0 = 0x3B
    ACCEL_YOUT0 = 0x3D
    ACCEL_ZOUT0 = 0x3F
    TEMP_OUT0 = 0x41
    GYRO_XOUT0 = 0x43
    GYRO_YOUT0 = 0x45
    GYRO_ZOUT0 = 0x47
    ACCEL_CONFIG = 0x1C
    GYRO_CONFIG = 0x1B

    # ---------- Init ----------
    def __init__(self, address, bus=1):
        self.address = address
        self.bus = smbus.SMBus(bus)

        # Wake up device
        self.bus.write_byte_data(self.address, self.PWR_MGMT_1, 0x00)

        # Bias containers (filled by calibrate())
        self._accel_bias = {'x': 0, 'y': 0, 'z': 0}
        self._gyro_bias = {'x': 0, 'y': 0, 'z': 0}

        # Complementary-filter internals
        self._pitch = 0.0
        self._roll = 0.0
        self._yaw = 0.0
        self._last_time = time.time()
        self.alpha = 0.98
        
    # ---------- Bias calibration ----------
    def calibrate(self, samples=300, delay=0.01):
        """
        Collect `samples` readings while the sensor is perfectly still
        and compute average offsets. Subtract 1 g from Z-accel bias.
        """
        sum_acc = {'x': 0, 'y': 0, 'z': 0}
        sum_gyr = {'x': 0, 'y': 0, 'z': 0}

        for _ in range(samples):
            acc = self.get_accel_data(g=True, _raw_bias=False)
            gyr = self.get_gyro_data(_raw_bias=False)

            for k in 'xyz':
                sum_acc[k] += acc[k]
                sum_gyr[k] += gyr[k]

            time.sleep(delay)

        for k in 'xyz':
            self._accel_bias[k] = sum_acc[k] / samples
            self._gyro_bias[k] = sum_gyr[k] / samples

        # Gravity compensation
        self._accel_bias['z'] -= 1.0

    # ---------- I2C helper ----------
    def read_i2c_word(self, register):
        high = self.bus.read_byte_data(self.address, register)
        low = self.bus.read_byte_data(self.address, register + 1)
        value = (high << 8) + low
        return -((65535 - value) + 1) if value >= 0x8000 else value

    # ---------- Range readers ----------
    def read_accel_range(self, raw=True):
        """Return raw accel range bits or corresponding g value."""
        val = self.bus.read_byte_data(self.address, self.ACCEL_CONFIG)
        bits = val & 0x18
        if raw:
            return bits
        if bits == self.ACCEL_RANGE_2G:
            return 2
        elif bits == self.ACCEL_RANGE_4G:
            return 4
        elif bits == self.ACCEL_RANGE_8G:
            return 8
        elif bits == self.ACCEL_RANGE_16G:
            return 16
        return -1

    def read_gyro_range(self, raw=True):
        """Return raw gyro range bits or corresponding dps value."""
        val = self.bus.read_byte_data(self.address, self.GYRO_CONFIG)
        bits = val & 0x18
        if raw:
            return bits
        if bits == self.GYRO_RANGE_250DEG:
            return 250
        elif bits == self.GYRO_RANGE_500DEG:
            return 500
        elif bits == self.GYRO_RANGE_1000DEG:
            return 1000
        elif bits == self.GYRO_RANGE_2000DEG:
            return 2000
        return -1
    # ---------- Accelerometer ----------
    def get_accel_data(self, g=False, _raw_bias=True):
        x = self.read_i2c_word(self.ACCEL_XOUT0)
        y = self.read_i2c_word(self.ACCEL_YOUT0)
        z = self.read_i2c_word(self.ACCEL_ZOUT0)

        accel_range = self.read_accel_range(True)
        if accel_range == self.ACCEL_RANGE_2G:
            scale = self.ACCEL_SCALE_MODIFIER_2G
        elif accel_range == self.ACCEL_RANGE_4G:
            scale = self.ACCEL_SCALE_MODIFIER_4G
        elif accel_range == self.ACCEL_RANGE_8G:
            scale = self.ACCEL_SCALE_MODIFIER_8G
        else:
            scale = self.ACCEL_SCALE_MODIFIER_16G

        x /= scale
        y /= scale
        z /= scale

        if _raw_bias:
            x -= self._accel_bias['x']
            y -= self._accel_bias['y']
            z -= self._accel_bias['z']

        if g:
            return {'x': x, 'y': y, 'z': z}
        return {
            'x': x * self.GRAVITY_MS2,
            'y': y * self.GRAVITY_MS2,
            'z': z * self.GRAVITY_MS2,
        }

    # ---------- Gyroscope ----------
    def get_gyro_data(self, _raw_bias=True):
        x = self.read_i2c_word(self.GYRO_XOUT0)
        y = self.read_i2c_word(self.GYRO_YOUT0)
        z = self.read_i2c_word(self.GYRO_ZOUT0)

        gyro_range = self.read_gyro_range(True)
        if gyro_range == self.GYRO_RANGE_250DEG:
            scale = self.GYRO_SCALE_MODIFIER_250DEG
        elif gyro_range == self.GYRO_RANGE_500DEG:
            scale = self.GYRO_SCALE_MODIFIER_500DEG
        elif gyro_range == self.GYRO_RANGE_1000DEG:
            scale = self.GYRO_SCALE_MODIFIER_1000DEG
        else:
            scale = self.GYRO_SCALE_MODIFIER_2000DEG

        x /= scale
        y /= scale
        z /= scale

        if _raw_bias:
            x -= self._gyro_bias['x']
            y -= self._gyro_bias['y']
            z -= self._gyro_bias['z']

        return {'x': x, 'y': y, 'z': z}

    # ---------- Pitch ----------
    def get_pitch(self):
        acc = self.get_accel_data(g=True)
        gyr = self.get_gyro_data()

        # Accelerometer reference (rad)
        pitch_acc = math.atan2(
            -acc['x'],
            math.sqrt(acc['y'] ** 2 + acc['z'] ** 2),
        )

        # Gyro integration
        now = time.time()
        dt = now - self._last_time if now != self._last_time else 1e-3
        self._last_time = now
        pitch_gyro = self._pitch + math.radians(gyr['y']) * dt

        # Complementary fusion
        self._pitch = self.alpha * pitch_gyro + (1 - self.alpha) * pitch_acc
        return math.degrees(self._pitch)
        

    def get_roll(self):
        acc = self.get_accel_data(g=True)
        gyr = self.get_gyro_data()
        roll_acc = math.atan2(acc['y'], acc['z'] if acc['z'] != 0 else 1e-6)
        now = time.time()
        dt = now - self._last_time if now != self._last_time else 1e-3
        self._last_time = now
        roll_gyro = self._roll + math.radians(gyr['x']) * dt
        self._roll = self.alpha * roll_gyro + (1 - self.alpha) * roll_acc
        return math.degrees(self._roll)

    def get_yaw(self):
        gyr = self.get_gyro_data()
        now = time.time()
        dt = now - self._last_time if now != self._last_time else 1e-3
        self._last_time = now
        self._yaw += math.radians(gyr['z']) * dt
        if self._yaw > math.pi:
            self._yaw -= 2 * math.pi
        elif self._yaw < -math.pi:
            self._yaw += 2 * math.pi
        return math.degrees(self._yaw)
    def get_roll(self):
        acc = self.get_accel_data(g=True)
        gyr = self.get_gyro_data()
        roll_acc = math.atan2(acc['y'], acc['z'] if acc['z'] != 0 else 1e-6)
        now = time.time()
        dt = now - self._last_time if now != self._last_time else 1e-3
        self._last_time = now
        roll_gyro = self._roll + math.radians(gyr['x']) * dt
        self._roll = self.alpha * roll_gyro + (1 - self.alpha) * roll_acc
        return math.degrees(self._roll)

    def get_yaw(self):
        gyr = self.get_gyro_data()
        now = time.time()
        dt = now - self._last_time if now != self._last_time else 1e-3
        self._last_time = now
        self._yaw += math.radians(gyr['z']) * dt
        if self._yaw > math.pi:
            self._yaw -= 2 * math.pi
        elif self._yaw < -math.pi:
            self._yaw += 2 * math.pi
        return math.degrees(self._yaw)


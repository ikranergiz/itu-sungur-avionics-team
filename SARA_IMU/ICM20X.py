import smbus
import time
import math

class IMU9250:
    def __init__(self, i2c_bus=1):
        self.bus = smbus.SMBus(i2c_bus)

        # I2C adresses
        self.IMU_ADDR = 0x68
        self.MAG_ADDR = 0x0C

        # Register adresses
        self.PWR_MGMT_1 = 0x6B
        self.ACCEL_XOUT_H = 0x3B
        self.GYRO_XOUT_H = 0x43
        self.MAG_XOUT_L = 0x03
        self.CNTL = 0x0A
        self.ST1 = 0x02

        # Sensör ölçekleri
        self.ACCEL_SCALE = 16384.0
        self.GYRO_SCALE = 131.0

        # Hız vektörü
        self.vx = self.vy = self.vz = 0.0

        # Yönelim
        self.pitch = self.roll = self.yaw = 0.0

        # Zaman
        self.prev_time = time.time()

        # Uyandır ve manyetometreyi başlat
        self.bus.write_byte_data(self.IMU_ADDR, self.PWR_MGMT_1, 0)
        self.bus.write_byte_data(self.MAG_ADDR, self.CNTL, 0x16)


        #Bias sampling rate
        self.bias = 500

        #Bias values
        self.ax_bias = self.ay_bias = self.az_bias = 0
        self.gx_bias = self.gy_bias = self.gz_bias = 0

        self.measure_bias()
    def read_raw_data(self, addr):
        high = self.bus.read_byte_data(self.IMU_ADDR, addr)
        low = self.bus.read_byte_data(self.IMU_ADDR, addr + 1)
        value = (high << 8) | low
        if value > 32768:
            value -= 65536
        return value

    def read_mag_16bit(self, low_addr):
        low = self.bus.read_byte_data(self.MAG_ADDR, low_addr)
        high = self.bus.read_byte_data(self.MAG_ADDR, low_addr + 1)
        value = (high << 8) | low
        if value > 32768:
            value -= 65536
        return value * 0.15

    def read_magnetometer(self):
        if self.bus.read_byte_data(self.MAG_ADDR, self.ST1) & 0x01:
            x = self.read_mag_16bit(self.MAG_XOUT_L)
            y = self.read_mag_16bit(self.MAG_XOUT_L + 2)
            z = self.read_mag_16bit(self.MAG_XOUT_L + 4)
            return x, y, z
        return None, None, None

    def update(self):
        curr_time = time.time()
        dt = curr_time - self.prev_time
        self.prev_time = curr_time

        # Coreccted data (bias substract)
        ax = (self.read_raw_data(self.ACCEL_XOUT_H) -  self.ax_bias)/ self.ACCEL_SCALE * 9.81
        ay = (self.read_raw_data(self.ACCEL_XOUT_H + 2) - self.ay_bias)/ self.ACCEL_SCALE * 9.81
        az = (self.read_raw_data(self.ACCEL_XOUT_H + 4) - self.az_bias)/ self.ACCEL_SCALE * 9.81

        # Gyro data
        gx = (self.read_raw_data(self.GYRO_XOUT_H) - self.gx_bias) / self.GYRO_SCALE
        gy = (self.read_raw_data(self.GYRO_XOUT_H + 2) - self.gy_bias)/ self.GYRO_SCALE
        gz = (self.read_raw_data(self.GYRO_XOUT_H + 4) - self.gz_bias)/ self.GYRO_SCALE

        # Manyetometre (yaw)
        mx, my, mz = self.read_magnetometer()
        if mx is not None:
            self.yaw = math.degrees(math.atan2(my, mx))

        # Pitch, roll (gyro ile entegre)
        self.pitch += gx * dt
        self.roll += gy * dt

        # world coordinates
        pitch_rad = math.radians(self.pitch)
        roll_rad = math.radians(self.roll)

        ax_world = ax * math.cos(pitch_rad) + az * math.sin(pitch_rad)
        ay_world = ay * math.cos(roll_rad) + az * math.sin(roll_rad)
        az_world = az * math.cos(pitch_rad) * math.cos(roll_rad) - 9.81

        # Hız entegrasyonu
        self.vx += ax_world * dt
        self.vy += ay_world * dt
        self.vz += az_world * dt

        return self.vx, self.vy, self.vz
    

    def get_bias(self):
        print("\nBias measument started , let IMU free")
        ax_sum = ay_sum = az_sum = 0
        gx_sum = gy_sum = gz_sum = 0

        sample_count = self.bias
        for i in range(self.bias):

            ax_sum += self.read_raw_data(self.ACCEL_XOUT_H)
            ay_sum += self.read_raw_data(self.ACCEL_XOUT_H + 2)
            az_sum += self.read_raw_data(self.ACCEL_XOUT_H + 4)

            gx_sum += self.read_raw_data(self.GYRO_XOUT_H)
            gy_sum += self.read_raw_data(self.GYRO_XOUT_H + 2)
            gz_sum += self.read_raw_data(self.GYRO_XOUT_H + 4)

            time.sleep(0.01)


        
        self.ax_bias = ax_sum / sample_count
        self.ay_bias = ay_sum / sample_count
        self.az_bias = (az_sum / sample_count) - self.ACCEL_SCALE  # gravity correction

        self.gx_bias = gx_sum / sample_count
        self.gy_bias = gy_sum / sample_count
        self.gz_bias = gz_sum / sample_count




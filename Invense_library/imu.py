import board
import busio
import adafruit_icm20x
import time
import math
from kalman import KalmanFilter1D

class IMU:
    def __init__(self):
        self.i2c = busio.I2C(board.SCL, board.SDA)
        self.sensor = adafruit_icm20x.ICM20948(self.i2c)

        self.vx = self.vy = self.vz = 0.0
        self.ax_bias = self.ay_bias = self.az_bias = 0.0
        self.gx_bias = self.gy_bias = self.gz_bias = 0.0

        self.prev_time = time.time()

        # Kalman filters for pitch and roll
        self.kalman_pitch = KalmanFilter1D()
        self.kalman_roll  = KalmanFilter1D()

        self.measure_bias()

    def measure_bias(self, samples=100):
        print("Measuring bias... Hold IMU steady.")
        ax_sum = ay_sum = az_sum = 0.0
        gx_sum = gy_sum = gz_sum = 0.0

        for _ in range(samples):
            ax, ay, az = self.sensor.acceleration
            gx, gy, gz = self.sensor.gyro
            ax_sum += ax
            ay_sum += ay
            az_sum += az
            gx_sum += gx
            gy_sum += gy
            gz_sum += gz
            time.sleep(0.01)

        self.ax_bias = ax_sum / samples
        self.ay_bias = ay_sum / samples
        self.az_bias = (az_sum / samples) - 9.81
        self.gx_bias = gx_sum / samples
        self.gy_bias = gy_sum / samples
        self.gz_bias = gz_sum / samples

        print("Bias complete.\n")

    def update(self):
        curr_time = time.time()
        dt = curr_time - self.prev_time
        self.prev_time = curr_time

        ax, ay, az = self.sensor.acceleration
        ax -= self.ax_bias
        ay -= self.ay_bias
        az -= self.az_bias

        gx, gy, gz = self.sensor.gyro
        gx -= self.gx_bias
        gy -= self.gy_bias
        gz -= self.gz_bias

        mx, my, mz = self.sensor.magnetic

        # Accel-based angles (for Kalman input)
        accel_pitch = math.degrees(math.atan2(ax, math.sqrt(ay*ay + az*az)))
        accel_roll  = math.degrees(math.atan2(ay, math.sqrt(ax*ax + az*az)))

        # Kalman filters fuse accel + gyro
        pitch = self.kalman_pitch.update(accel_pitch, gx, dt)
        roll  = self.kalman_roll.update(accel_roll,  gy, dt)
        yaw   = math.degrees(math.atan2(my, mx))

        # Orientation in radians for world-frame accel transformation
        pitch_rad = math.radians(pitch)
        roll_rad  = math.radians(roll)

        ax_world = ax * math.cos(pitch_rad) + az * math.sin(pitch_rad)
        ay_world = ay * math.cos(roll_rad)  + az * math.sin(roll_rad)
        az_world = az * math.cos(pitch_rad) * math.cos(roll_rad) - 9.81

        self.vx += ax_world * dt
        self.vy += ay_world * dt
        self.vz += az_world * dt

        return {
            "velocity": (self.vx, self.vy, self.vz),
            "accel_world": (ax_world, ay_world, az_world),
            "orientation": (pitch, roll, yaw),
            "gyro": (gx, gy, gz),
            "mag": (mx, my, mz),
            "dt": dt
        }

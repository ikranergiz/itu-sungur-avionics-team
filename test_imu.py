import time
import board
import adafruit_bno055
from adafruit_extended_bus import ExtendedI2C as I2C

def main():

    i2c = I2C(2)
    imu = adafruit_bno055.BNO055_I2C(i2c)
    while True:
        yaw, _ , pitch = imu.euler

        print(yaw, _, pitch)
        time.sleep(0.1)


if __name__ == "__main__":
    main()  
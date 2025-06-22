from ICM20X import IMU9250
from time import sleep


if __name__ == "__main__":
    imu = IMU9250()
    print("IMU opened")

    try:
        while True:
            vx, vy, vz = imu.update()
            print(f"Velocity (m/s) -> X: {vx:.2f}, Y: {vy:.2f}, Z: {vz:.2f}")
            sleep(0.05)

    except KeyboardInterrupt:
        print("Keyboard Interrupt")
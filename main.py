import time
import board
from maestro import Maestro
from adafruit_icm20948 import CustomICM20948
import numpy as np
from rpy_calculator import get_accel_angles, get_gyro_rates, get_yaw, rad_to_deg, deg_to_rad

def main():
    # Hardware UART configuration
    # Assuming the Maestro is connected to /dev/ttyAMA0
    # and the baud rate is set to 9600.
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600, min_target=0, max_target=160, channels=(0, 1, 2, 3))
    print("Maestro initialized.")
    i2c = board.I2C()  # Initialize I2C for the sensor
    print("I2C initialized.")
    icm = CustomICM20948(i2c=i2c, address=0x69)
    print("ICM20948 sensor initialized.")

    """icm.calibrate_mag(num_samples=7000)  
    icm.evaluate_calibration()"""
    
    print(icm.acceleration)  # Print initial acceleration data      
    print(icm.gyro)  # Print initial gyroscope data
    print(icm.magnetic)  # Print initial magnetic data

    icm.calibrate_acc(100)
    icm.calibrate_gyro(100)
    #icm.calibrate_mag(100)

    gyro_phi, gyro_theta = 0.0, 0.0  # Initial roll and pitch angles
    dt = 0.1  # Time step for gyro integration
    try:

        while True:
            """ ax, ay ,az = icm.acceleration
            gx, gy, gz = icm.gyro"""
            mx, my, mz = icm.magnetic

            time.sleep(0.1)  # Adjust the sleep time as needed

            """print(f"{ax:.2f},    {ay:.2f},    {az:.2f} m/s^2")
            print(f"{gx:.2f},    {gy:.2f},    {gz:.2f} dps")"""
            print(icm.magnetic)
            print(f"{mx:.2f},    {my:.2f},    {mz:.2f} μT")
            
            """acc_phi, acc_theta = get_accel_angles(ax, ay, az)
            acc_phi_deg = rad_to_deg(acc_phi)
            acc_theta_deg = rad_to_deg(acc_theta)

            phi_dot, theta_dot = get_gyro_rates(gx, gy, gz, gyro_phi, gyro_theta)
            gyro_phi += phi_dot * dt
            gyro_theta += theta_dot * dt

            gyro_phi_deg = rad_to_deg(gyro_phi)
            gyro_theta_deg = rad_to_deg(gyro_theta)"""

            yaw_deg = get_yaw(mx, my)
            print(f"Yaw: {yaw_deg:.2f}°")

            """print("-" * 20)
            print(f"Acc: {acc_phi_deg:.2f}°, {acc_theta_deg:.2f}°")
            print(f"Gyro: {gyro_phi_deg:.2f}°, {gyro_theta_deg:.2f}°")
            print(f"Yaw: {yaw_deg:.2f}°")
            print("-" * 20)"""
            

            """
            maestro.set_angle(0, 90)  # ~1000 µs
            maestro.set_angle(1, 90)  # ~1000 µs
            time.sleep(1)
            maestro.set_angle(0, 120)  # ~1500 µs (orta)
            maestro.set_angle(1, 120)  # ~1500 µs (orta)
            time.sleep(1)
            maestro.set_angle(0, 160)  # ~2000 µs
            maestro.set_angle(1, 160)  # ~2000 µs
            time.sleep(1)"""

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:
        maestro.close()

if __name__ == "__main__":
    main()
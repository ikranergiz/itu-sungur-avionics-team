from imu import IMU
import time

imu = IMU()

print("\n{:^60}".format("IMU Sensor Fusion Output"))
print("-" * 60)
print("{:<10} {:>15} {:>15} {:>15}".format("Type", "X", "Y", "Z"))
print("-" * 60)

try:
    while True:
        data = imu.update()

        # Velocity (m/s)
        vx, vy, vz = data["velocity"]

        # Gyroscope (°/s)
        gx, gy, gz = data["gyro"]

        # Print formatted
        print("{:<10} {:>15.2f} {:>15.2f} {:>15.2f}".format("Velocity", vx, vy, vz))
        print("{:<10} {:>15.2f} {:>15.2f} {:>15.2f}".format("Gyro", gx, gy, gz))
        print("-" * 60)
        time.sleep(0.1)

except KeyboardInterrupt:
    print("\nMeasurement stopped.")
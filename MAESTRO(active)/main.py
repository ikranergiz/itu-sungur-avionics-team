import time
from mpu6050 import mpu6050
from pid import PID
from maestro import Maestro

# Hardware setup
imu = mpu6050(0x68)
servos = Maestro(channels=(0, 1, 2, 3))
angles = [0, 0, 0, 0]
servos.detach_all()

# Calibrate sensor offsets
print("Keep device still for calibration...")
imu.calibrate()
print("Calibration done.")

# Create PID instance
Kp, Ki, Kd = 3.0, 0.02, 0.35
pitch_pid = PID(Kp, Ki, Kd,
                setpoint=0.0,
                sample_time=0.02,  # 50 Hz
                output_limits=(-45, 45))  # c correction range in degrees

Kp, Ki, Kd = 3.0, 0.02, 0.35
yaw_pid = PID(Kp, Ki, Kd,
              setpoint=0.0,
              sample_time=0.02,  # 50 Hz
              output_limits=(-45, 45))  # c correction range in degrees

try:
    while True:
        pitch = imu.get_pitch()  # measured angle
        yaw = imu.get_yaw()
        pangle = pitch_pid(pitch)
        yangle = yaw_pid(yaw)

        if pangle is not None:
            pangle = 90 - pangle
            yangle = 90 - yangle
            angles = [pangle, yangle, pangle, yangle]

            servos.write_angles(angles)
            print(f"Pitch={pitch:6.2f},Yaw={yaw:6.2f} Servo={pangle:6.1f}  {yangle:6.1f}")

        # tiny sleep avoids 100 % CPU when waiting
        time.sleep(0.005)

except KeyboardInterrupt:
    # servo.angle = 90                       # neutral position
    print("\nStopped.")

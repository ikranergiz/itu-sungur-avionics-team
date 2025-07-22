import os
import csv
import math
import time
import board
import json
from datetime import datetime
import numpy as np
import time, signal
from maestro import Maestro

from scipy.integrate import cumulative_trapezoid

from imu import IMU

from mpu6050 import mpu6050
from kalman import KalmanFilter1D
from thruster import Thruster

from pid import PID

from rpy_calculator import get_accel_angles, get_gyro_rates, get_mag_angles
from maestro_controller import set_pitch, set_roll, set_yaw

from mpu9250_jmdev.registers import *
from mpu9250_jmdev.mpu_9250 import MPU9250

np.set_printoptions(precision=4, suppress=True)

ax_local_list = []
ay_local_list = []
az_local_list = []

position_local = np.zeros(3)

def get_log_file():
    now = datetime.now()
    date_str = now.strftime("%Y-%m-%d")
    time_str = now.strftime("%H-%M-%S")

    log_dir = os.path.join("logs", date_str)
    os.makedirs(log_dir, exist_ok=True)

    log_path = os.path.join(log_dir, f"log_{time_str}.csv")
    return log_path

def get_local_velocities_and_positions(a_local, gravity, dt):

    ax_local_list.append(float(a_local[0]))
    ay_local_list.append(float(a_local[1]))
    az_local_list.append(float(a_local[2] - gravity))

    # Calculate local velocities using local acceleration lists
    vx_local_list = cumulative_trapezoid(ax_local_list, dx=dt, initial=0)
    vy_local_list = cumulative_trapezoid(ay_local_list, dx=dt, initial=0)
    vz_local_list = cumulative_trapezoid(az_local_list, dx=dt, initial=0)

    # Get local velocities
    v_local = np.array((vx_local_list[-1], vy_local_list[-1], vz_local_list[-1]))

    # Find the current position of the AUV using local velocity lists
    x_local_list = cumulative_trapezoid(y=vx_local_list, dx=dt, initial=0)
    y_local_list = cumulative_trapezoid(y=vy_local_list, dx=dt, initial=0)
    z_local_list = cumulative_trapezoid(y=vz_local_list, dx=dt, initial=0)

    # Get the local position of the AUV   
    position_local[0] += x_local_list[-1]
    position_local[1] += y_local_list[-1]
    position_local[2] += z_local_list[-1]

    return v_local 

def get_rotation_matrix(phi_local, theta_local, psi_local):

    Rx = np.array([
        [1, 0, 0],
        [0, np.cos(phi_local), -np.sin(phi_local)],
        [0, np.sin(phi_local), np.cos(phi_local)]
    ])

    Ry = np.array([
        [np.cos(theta_local), 0, np.sin(theta_local)],
        [0, 1, 0],
        [-np.sin(theta_local), 0, np.cos(theta_local)]
    ])

    Rz = np.array([
        [np.cos(psi_local), -np.sin(psi_local), 0],
        [np.sin(psi_local), np.cos(psi_local), 0],
        [0, 0, 1]
    ])

    R = Rz @ Ry @ Rx
    return R

def imu_calibration(mpu, num_samples=1000):
    print("Calibration is starting...")
    ax_offset, ay_offset, az_offset = 0, 0, 0
    gx_offset, gy_offset, gz_offset = 0, 0, 0

    for i in range(num_samples):
        ax, ay, az = np.array(mpu.readAccelerometerMaster())
        gx, gy, gz = np.array(mpu.readGyroscopeMaster()) 

        ax_offset += ax
        ay_offset += ay
        az_offset += az

        gx_offset += gx
        gy_offset += gy
        gz_offset += gz

    ax_offset /= num_samples
    ay_offset /= num_samples
    az_offset /= num_samples

    gx_offset /= num_samples
    gy_offset /= num_samples
    gz_offset /= num_samples

    print(ax_offset, ay_offset, az_offset, gx_offset, gy_offset, gz_offset)
    return ax_offset, ay_offset, az_offset, gx_offset, gy_offset, gz_offset

def main():
    i2c = board.I2C()
    print("I2C initialized.")

    mpu = MPU9250(
    address_ak=AK8963_ADDRESS, 
    address_mpu_master=MPU9050_ADDRESS_68, # In 0x68 Address
    address_mpu_slave=None, 
    bus=1,
    gfs=GFS_1000, 
    afs=AFS_8G, 
    mfs=AK8963_BIT_16, 
    mode=AK8963_MODE_C100HZ)

    mpu.configure() # Apply the settings to the registers.
    print("MPU9250 initialized.")

    ax_offset, ay_offset, az_offset, gx_offset, gy_offset, gz_offset = imu_calibration(mpu, num_samples=1000)

    # Hardware UART configuration, assuming the Maestro is connected to /dev/ttyAMA0 and the baud rate is set to 9600.
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    print("Maestro initialized.")

    # Set servo motors acceleration rate
    maestro.set_acceleration(0, 130)
    maestro.set_acceleration(2, 130)
    maestro.set_acceleration(4, 130)
    maestro.set_acceleration(5, 130)

    servo_90 = int(135 /2)
    maestro.set_angle(0, servo_90)
    maestro.set_angle(2, servo_90)
    maestro.set_angle(4, servo_90)
    maestro.set_angle(5, servo_90)

    maestro.set_angle(2, 90)
    maestro.set_angle(5, 44)

    maestro.set_angle(2, 45)
    maestro.set_angle(5, 44)

    """# (MS5837-30BA, default I2C bus is 1)
    pressure_sensor = ms5837.MS5837_30BA()

    # Initialize the sensor
    if not pressure_sensor.init():
        print("Sensor could not be initialized")
        sys.exit(1)

    # Set fluid density (in kg/m^3) , 997 for fresh water, 1029 for seawater
    pressure_sensor.setFluidDensity(997)
    print("D300 initialized")"""

    thruster = Thruster(pin_channel=2, pwm_hz=50) # GPIO 18
    #thruster.test_motor()
    print("Thruster initialized.")

    log_path = get_log_file()

    target_depth = 1 # meter
    target_pitch = -30 # -30 pitch
    target_velocity = 1 # m/sec

    kalman_pitch = KalmanFilter1D()

    pid_pitch = PID(Kp=0.01, Ki=0.01, Kd=0.01, output_limits=(servo_90-45, servo_90+45))

    pid_velocity = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 2))

    pid_depth = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 1))

    minute = 0
    total_seconds = int(60 * minute)  # 0.5 minute

    for remaining in range(total_seconds, 0, -1):
        print(f"Remaning time: {remaining} sec.", end="\r")
        time.sleep(1)

    prev_time = time.time()

    try:

        while True:
            """thruster.set_us(thruster.min_us)
            time.sleep(thruster.ramp_dly)"""

            """if pressure_sensor.read():
                depth = sensor.depth() # Depth in meters"""

            ax, ay, az = np.array(mpu.readAccelerometerMaster()) * 9.80665
            gx, gy, gz = np.array(mpu.readGyroscopeMaster()) 
            mx, my, mz = np.array(mpu.readMagnetometerMaster())

            ax -= ax_offset
            ay -= ay_offset
            az -= az_offset

            gx -= gx_offset
            gy -= gy_offset
            gz -= gz_offset

            a_local = (ax, ay, az)
            g_local = (gx, gy, gz)

            # Calculate local attitude phi_local, theta_local, psi_local
            phi_local, theta_local = get_accel_angles(a_local)
            psi_local = get_mag_angles(g_local, phi_local, theta_local)

            phi_deg, theta_deg, psi_deg = math.degrees(phi_local), math.degrees(theta_local), math.degrees(psi_local)
    
            #print(f"phi_local: {phi_deg:.2f}, theta_local: {theta_deg:.2f}")
            
            R = get_rotation_matrix(phi_local, theta_local, psi_local)

            # Add local accelerations to the a__local_list
            v_local = get_local_velocities_and_positions(a_local, 9.81, dt=0.01).transpose()
            v_global = R @ v_local
          
            dt = time.time() - prev_time
            prev_time = time.time()

            pitch = kalman_pitch.update(theta_deg, g_local[1], dt)
            
            # PID for theta angle
            error_pitch = target_pitch - pitch
            pitch_out = pid_pitch.update(error_pitch, dt=0.001)

            # PID for theta angle
            error_velocity = target_velocity - v_global[0]
            velocity_out = pid_velocity.update(error_velocity, dt=0.001)

            pwm = thruster.speed_to_pwm_us(velocity_out)
            thruster.set_us(pwm)
            time.sleep(thruster.ramp_dly)

            """# PID for depth 
            error_depth = target_depth - depth
            depth_out = pid_pitch_outer.update(error_pitch, dt=0.001)"""

            # PID for global velocity
            print("*" * 20)
            print(pwm)
            print(v_local[0])
            print("theta", theta_deg)
            print("error_pitch", error_pitch)
            print("control", pitch_out)
            
            set_pitch(maestro, pitch_out)

            """error_velocity = target_velocity - v_global[0]
            velocity_stab_out = pid_velocity_outer.update(error_velocity, dt=dt)

            error = velocity_stab_out - a_local[0]
            velocity_control_output = pid_velocity_inner.update(error, dt=dt)"""

            #normalized_speed = max(-1.0, min(1.0, velocity_control_output / 100.0))

            log_data = [{
                "phi": phi_deg, "theta": theta_deg, "psi": psi_deg,
                "ax": a_local[0], "ay": a_local[1], "az": a_local[2],
                "gx": g_local[0], "gy": g_local[1], "gz": g_local[2],
                "vx_l": v_local[0], "vy_l": v_local[1], "vz_l": v_local[2],
                "vx_g": v_global[0], "vy_g": v_global[1], "vz_g": v_global[2],
                "pitch": pitch, "velocity": v_global[0],
                "pitch_out": pitch_out
            }]

            # Geçerli veri kontrolü
            valid = all(val is not None for val in log_data[0].values())
            print(valid)

            if valid:
                write_header = not os.path.exists(log_path)  # Eğer dosya yoksa başlık yaz
                with open(log_path, 'a', newline='') as csvfile:
                    fieldnames = log_data[0].keys()
                    writer = csv.DictWriter(csvfile, fieldnames=fieldnames)
                    
                    if write_header:
                        writer.writeheader()

                    writer.writerow(log_data[0]) 

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:
        maestro.close()
        thruster.close()

if __name__ == "__main__":
    main()
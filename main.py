import os
import math
import time
import board
import json
from datetime import datetime
import numpy as np
import time, signal
from maestro import Maestro

from scipy.integrate import cumulative_trapezoid

from mpu6050 import mpu6050
from kalman import KalmanFilter1D
from thruster import Thruster

from pid import PID

from rpy_calculator import get_accel_angles, get_gyro_rates, get_mag_angles
from maestro_controller import set_pitch, set_roll, set_yaw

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

def main():
    i2c = board.I2C()
    print("I2C initialized.")

    imu = mpu6050(0x68)
    
    # Hardware UART configuration, assuming the Maestro is connected to /dev/ttyAMA0 and the baud rate is set to 9600.
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    print("Maestro initialized.")

    # Set servo motors acceleration rate
    maestro.set_acceleration(0, 130)
    maestro.set_acceleration(2, 130)
    maestro.set_acceleration(4, 130)
    maestro.set_acceleration(5, 130)

    thruster = Thruster(pin_channel=2, pwm_hz=50) # GPIO 18
    #thruster.test_motor()
    print("Thruster initialized.")

    log_path = get_log_file()

    target_pitch = 30
    target_velocity = 1 # m/sec

    kalman_pitch = KalmanFilter1D()

    pid_pitch_outer = PID(Kp=0.5, Ki=1, Kd=1, output_limits=(0, 45))
    pid_pitch_inner = PID(Kp=0.5, Ki=1, Kd=1, output_limits=(0, 45))

    pid_velocity_outer = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 2))
    pid_velocity_inner = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 2)) # m/sec^2

    minute = 0
    total_seconds = int(60 * minute)  # 0.5 minute

    for remaining in range(total_seconds, 0, -1):
        print(f"Remaning time: {remaining} sec.", end="\r")
        time.sleep(1)

    prev_time = time.time()

    try:

        while True:
            thruster.set_us(thruster.min_us)
            time.sleep(thruster.ramp_dly)

            accelerometer_data = imu.get_accel_data()
            gyro_data = imu.get_gyro_data()

            ax, ay, az = accelerometer_data["x"], accelerometer_data["y"], accelerometer_data["z"]
            gx, gy, gz  = gyro_data["x"], gyro_data["y"], gyro_data["z"]

            a_local = (ax, ay, az)
            g_local = (gx, gy, gz)
            
            # Calculate local attitude phi_local, theta_local, psi_local
            phi_local, theta_local = get_accel_angles(a_local)
            psi_local = get_mag_angles(m_local, phi_local, theta_local)

            phi_deg, theta_deg, psi_deg = math.degrees(phi_local), math.degrees(theta_local), math.degrees(psi_local)

            #print(f"phi_local: {math.degrees(phi_local):.2f}, theta_local: {math.degrees(theta_local):.2f}")
            
            R = get_rotation_matrix(phi_local, theta_local, psi_local)

            # Add local accelerations to the a__local_list
            v_local = get_local_velocities_and_positions(a_local, imu.gravity, dt=0.01).transpose()
            v_global = R @ v_local

            dt = time.time() - prev_time
            prev_time = time.time()

            pitch = kalman_pitch.update(theta_deg, g_local[1], dt)

            # PID for theta angle
            error_pitch = target_pitch - pitch
            pitch_stab_out = pid_pitch_outer.update(error_pitch, dt=dt)

            error = pitch_stab_out - g_local[1]
            pitch_control_output = pid_pitch_inner.update(error, dt=dt)

            # PID for global velocity
            set_pitch(maestro, pitch_control_output)

            error_velocity = target_velocity - v_global[0]
            velocity_stab_out = pid_velocity_outer.update(error_velocity, dt=dt)

            error = velocity_stab_out - a[0]
            velocity_control_output = pid_velocity_inner.update(error, dt=dt)

            #normalized_speed = max(-1.0, min(1.0, velocity_control_output / 100.0))

            log_data = [
                {   
                    "phi": phi_deg, "theta": theta_deg, "psi": psi_deg,
                    "ax": a_local[0], "ay": a_local[1], "az": a_local[2],
                    "gx": g_local[0], "gy": g_local[1], "gz": g_local[2],
                    "vx_l": v_local[0], "vy_l": v_local[1], "vz_l": v_local[2],
                    "vx_g": v_global[0], "vy_g": v_global[1], "vz_g": v_global[2],
                    "pitch:": pitch, "velocity:": v_global[0],
                    "pitch_stab_out": pitch_stab_out, "pitch_control_output": pitch_control_output,
                    "velocity_stab_out": velocity_stab_out, "velocity_control_output": velocity_control_output
                }
            ]

            with open(log_path, 'a', newline='') as csvfile:
                fieldnames = log_data[0].keys()
                writer = csv.DictWriter(csvfile, fieldnames=fieldnames)
                writer.writeheader()
                writer.writerows(data)

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:
        maestro.close()
        thruster.close()

if __name__ == "__main__":
    main()
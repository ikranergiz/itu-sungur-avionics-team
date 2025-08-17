import os
import sys
import csv
import signal
import math
import time
import json
from datetime import datetime
import numpy as np
import time, signal
from maestro import Maestro
import smbus

from scipy.integrate import cumulative_trapezoid

from imu import IMU
from pressure_sensor import PressureSensor
from thruster import Thruster

from pid import PID

from rpy_calculator import get_accel_angles, get_gyro_rates, get_mag_angles
from maestro_controller import set_pitch, set_roll, set_yaw

from filterpy.kalman import KalmanFilter
from filterpy.common import Q_discrete_white_noise

DEPTH_TOLERANCE = 0.1
SERVO_MIN, SERVO_MAX = 22, 122
THRUSTER_MIN, THRUSTER_MAX = 1200, 1320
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

    v_global = R @ v_local
    p_global = R @ position_local

    return v_global, p_global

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

    imu = IMU()
    imu.calculate_offset(num_samples=1000)
    

    #pressure_sensor = PressureSensor()

    """maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    print("Maestro initialized.")

    thruster = Thruster(pin_channel=2, pwm_hz=50) # GPIO 18
    #thruster.test_motor()
    print("Thruster initialized.")

    log_path = get_log_file()"""

    target_depth = 2 # meter
    target_pitch = -30 # -30 pitch 
    target_yaw = 0 # -30 pitch
    target_velocity = 1 # m/sec

    pid_pitch = PID(Kp=0.01, Ki=0.1, Kd=0.001, output_limits=(-30, 30))
    pid_yaw = PID(Kp=0.1, Ki=0.1, Kd=0.1, output_limits=(-90, 90)) # check again

    pid_velocity = PID(Kp=1, Ki=1, Kd=1, output_limits=(1, 2))
    pid_depth = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 2))

    """
    minute = 0.1
    total_seconds = int(60 * minute)  # 0.5 minute

    for remaining in range(total_seconds, 0, -1):
        print(f"Remaning time: {remaining} sec.", end="\r")
        time.sleep(1)
    """

    prev_time = time.time()
    #prev_velocity_out = thruster.min_us

    """my_filter = KalmanFilter(dim_x=2, dim_z=1)

    my_filter.x = np.array([[2.],
                    [0.]])       # initial state (location and velocity)

    my_filter.F = np.array([[1.,1.],
                    [0.,1.]])    # state transition matrix

    my_filter.H = np.array([[1.,0.]])    # Measurement function
    my_filter.P *= 1000.                 # covariance matrix
    my_filter.R = 5                      # state uncertainty
    my_filter.Q = Q_discrete_white_noise(dim=2, dt=0.1, var=0.1) # process uncertainty"""

    try:

        while True:

            # Get measurements
            #depth = pressure_sensor.get_depth()
            a_local, g_local, m_local = imu.get_imu_data()

            # Calculate rpy
            phi_local, theta_local = get_accel_angles(a_local) # rad/s
            #psi_local, psi_deg = get_mag_angles(m_calibrated, phi_local, theta_local)
            roll, pitch = math.degrees(phi_local), math.degrees(theta_local)

            # Calculate global velocity
            R = get_rotation_matrix(phi_local, theta_local, psi_local)
            v_global, p_global = get_local_velocities_and_positions(a_local, 9.81, R, dt=0.01).transpose()
            print(v_global, p_global)
            dt = time.time() - prev_time
            prev_time = time.time()

            # PID for speed (x)
            error_velocity = target_velocity - v_global[0]
            velocity_out = pid_velocity.update(error_velocity, dt=0.001)
            velocity_out = THRUSTER_MIN + velocity_out * (THRUSTER_MAX - THRUSTER_MIN) / 2

            if velocity_out > prev_velocity_out:
                # Speed up
                for us in range(int(prev_velocity_out), int(velocity_out), thruster.ramp_step):
                    thruster.set_us(us)
                    time.sleep(thruster.ramp_dly)
            else:
                # Slow down
                for us in range(int(prev_velocity_out), int(velocity_out), -thruster.ramp_step):
                    thruster.set_us(us)
                    time.sleep(thruster.ramp_dly)

            prev_velocity_out = velocity_out
            
            # PID for depth
            """error_depth = target_depth - depth
            if abs(error_depth) < DEPTH_TOLERANCE:
                depth_out = pid_depth.update(error_depth, dt=dt)
                servo_angle = np.clip(68 + depth_out * (SERVO_MAX - SERVO_MIN) / 60, SERVO_MIN, SERVO_MAX)
                set_depth(maestro, servo_angle)"""
            
            time.sleep(0.01) 
               
            """# PID for pitch
            error_pitch = target_pitch - pitch
           
            pitch_out = pid_pitch.update(error_pitch, dt=0.001)
            servo_angle = 68 + (pitch_out) * (122 - 22) / 60 # -30 - 30 -> 22 - 122
            set_pitch(maestro, servo_angle)"""

            # PID for yaw  
            error_yaw = (psi_local + 180) % 360 - 180  # [-180, 180]
            yaw_out = pid_yaw.update(error_yaw, dt=0.001)
            servo_angle = 68 + (yaw_out) * (SERVO_MAX - SERVO_MIN) / 60
            set_yaw(maestro, servo_angle)

            #normalized_speed = max(-1.0, min(1.0, velocity_control_output / 100.0))

            """log_data = {
                "phi": phi_deg, "theta": theta_deg, "psi": psi_deg,
                "ax": a_local[0], "ay": a_local[1], "az": a_local[2],
                "gx": g_local[0], "gy": g_local[1], "gz": g_local[2],
                "vx_l": v_local[0], "vy_l": v_local[1], "vz_l": v_local[2],
                "vx_g": v_global[0], "vy_g": v_global[1], "vz_g": v_global[2],
                "velocity": v_global[0], "velocity_out": velocity_out,
                "pitch_out": pitch_out, "pitch": pitch
            }

            with open(log_path, mode='a', newline='') as file:
                writer = csv.DictWriter(file, fieldnames=log_data.keys())
                writer.writerow(log_data)"""

            #time.sleep(1)

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:
        """maestro.close()
        thruster.close()"""

if __name__ == "__main__":
    main()
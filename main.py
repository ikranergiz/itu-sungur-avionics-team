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

from imu import IMU
from ms5837_python import ms5837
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

    log_path = os.path.join(log_dir, f"log_{time_str}.txt")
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

def main():
    i2c = board.I2C()
    print("I2C initialized.")

    """# (MS5837-30BA, default I2C bus is 1)
    pressure_sensor = ms5837.MS5837_30BA()

    # Initialize the sensor
    if not pressure_sensor.init():
        print("Sensor could not be initialized")
        sys.exit(1)

    # Set fluid density (in kg/m^3) , 997 for fresh water, 1029 for seawater
    pressure_sensor.setFluidDensity(997)
    print("D300 initialized")"""
    
    # Hardware UART configuration, assuming the Maestro is connected to /dev/ttyAMA0 and the baud rate is set to 9600.
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)

    maestro.set_acceleration(0, 130)
    maestro.set_acceleration(2, 130)
    maestro.set_acceleration(4, 130)
    maestro.set_acceleration(5, 130)

    """set_pitch(maestro, 10)
    time.sleep(3)
    set_pitch(maestro, 45)
    time.sleep(3)
    set_pitch(maestro, 135)
    time.sleep(3)

    set_roll(maestro, 10)
    time.sleep(3)
    set_roll(maestro, 45)
    time.sleep(3)
    set_roll(maestro, 135)
    time.sleep(3)

    set_yaw(maestro, 10)
    time.sleep(3)
    set_yaw(maestro, 45)
    time.sleep(3)
    set_yaw(maestro, 135)
    time.sleep(3)"""

    #print("Maestro initialized.")

    imu = IMU(i2c=i2c, address=0x69)
    print("IMU initialized.")

    #imu.calibrate_acc(1000)
    #imu.calibrate_gyro(1000)

    target_pitch = 0
    target_roll = 0
    target_velocity = 1 # m/sec

    kalman_pitch = KalmanFilter1D()
    kalman_roll = KalmanFilter1D()

    a = imu.acceleration

    phi_local, theta_local = get_accel_angles(a)
    theta_deg = math.degrees(theta_local)
    phi_deg = math.degrees(phi_local)

    kalman_pitch.angle = theta_deg
    kalman_roll.angle = phi_deg

    pid_pitch_outer = PID(Kp=0.5, Ki=1, Kd=1, output_limits=(0, 90))
    pid_pitch_inner = PID(Kp=0.5, Ki=1, Kd=1, output_limits=(0, 90))

    pid_roll_outer = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 90))
    pid_roll_inner = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 90))

    pid_velocity_outer = PID(Kp=1, Ki=1, Kd=1, output_limits=(-1, 1))
    pid_velocity_inner = PID(Kp=1, Ki=1, Kd=1, output_limits=(-1, 1))

    thruster = Thruster(pin_channel=2, pwm_hz=50) # GPIO 18
    signal.signal(signal.SIGINT, lambda s, f: thruster.clean_handler(s, f))
    #thruster.test_motor()
    print("Thruster initialized.")

    log_file = get_log_file()
   
    """gyro_phi, gyro_theta = np.radians(0.0), np.radians(0.0) # Initial roll and pitch angles
    dt = 0.1  # Time step for gyro integration

    ax_world_list = []
    ay_world_list = []
    az_world_list = []

    curr_x, curr_y, curr_z = 0.0, 0.0, 0.0
    dt = 0.1  """

    total_seconds = 1 * 2  # 2 dakika

    for remaining in range(total_seconds, 0, -1):
        print(f"Remaning time: {remaining} sec.", end="\r")
        time.sleep(1)

    prev_time = time.time()

    try:

        while True:

            # Get local measurements from imu
            a_local = imu.acceleration
            g_local = imu.gyro
            m_local = imu.magnetic

            """print(f"{a_local[0]:.2f},    {a_local[1]:.2f},    {a_local[2]:.2f} m/s^2")
            print(f"{g_local[0]:.2f},    {g_local[1]:.2f},    {g_local[2]:.2f} dps")
            print(f"{m_local[0]:.2f},    {m_local[1]:.2f},    {m_local[2]:.2f} μT")"""

            # Attempt to read sensor data
            """if pressure_sensor.read():
                depth = sensor.depth()# Depth in meters"""
            
            # Calculate local attitude phi_local, theta_local, psi_local
            phi_local, theta_local = get_accel_angles(a_local)
            psi_local = get_mag_angles(m_local, phi_local, theta_local)

            phi_deg = math.degrees(phi_local)
            theta_deg = math.degrees(theta_local)
            psi_deg = math.degrees(psi_local)

            #print(f"phi_local: {math.degrees(phi_local):.2f}, theta_local: {math.degrees(theta_local):.2f}")
            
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

            # Add local accelerations to the a__local_list
            v_local = get_local_velocities_and_positions(a_local, imu.gravity, dt=0.01).transpose()
            v_global = R @ v_local

            dt = time.time() - prev_time
            prev_time = time.time()

            pitch = kalman_pitch.update(theta_deg, g_local[1], dt)

            error_pitch = target_pitch - pitch
            pitch_stab_out = pid_pitch_outer.update(error_pitch, dt=dt)

            error = pitch_stab_out - g_local[1]
            pitch_control_output = pid_pitch_inner.update(error, dt=dt)

            set_pitch(maestro, pitch_control_output)

            roll = kalman_roll.update(phi_deg, g_local[0], dt)

            error_roll = target_roll - roll 
            roll_stab_out = pid_roll_outer.update(error_roll, dt=dt)

            error = roll_stab_out - g_local[0]
            roll_control_output = pid_roll_inner.update(error, dt=dt)

            set_roll(maestro, roll_control_output)

            error_velocity = target_velocity - v_global[0]
            velocity_stab_out = pid_velocity_outer.update(error_velocity, dt=dt)

            error = velocity_stab_out - a[0]
            velocity_control_output = pid_velocity_inner.update(error, dt=dt)

            normalized_speed = max(-1.0, min(1.0, velocity_control_output / 100.0))
            #thruster.apply_speed(normalized_speed)

            print("*********")
            print("pitch", pitch)
            print("theta", theta_deg)
            print("pitch control", pitch_control_output)
            #print("roll control", roll_control_output)
            print("velocity control", velocity_control_output)
            time.sleep(0.3)

            with open(log_file, "a") as f:
                f.write(
                    f"[{datetime.now()}] "
                    f"phi_local: {phi_deg:.2f}, theta_local: {theta_deg:.2f}, "
                    f"v_global_x: {v_global[0]:.2f}, v_global_y: {v_global[1]:.2f}, v_global_z: {v_global[2]:.2f}, "
                    f"roll: {roll:.2f}, pitch: {pitch:.2f}, "
                    f"pitch_ctrl: {pitch_control_output:.2f}, roll_ctrl: {roll_control_output:.2f}, "
                    f"velocity_ctrl: {velocity_control_output:.2f}\n"
                )

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:
        maestro.close()
        #thruster.close()

if __name__ == "__main__":
    main()
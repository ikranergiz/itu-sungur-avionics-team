import sys
import math
import time
import board
import numpy as np
import time, signal, sys
from maestro import Maestro

from scipy.integrate import cumulative_trapezoid

from imu import IMU
from ms5837_python import ms5837
from kalman import KalmanFilter1D
from thruster import Thruster

from rpy_calculator import get_accel_angles, get_gyro_rates, get_mag_angles
from maestro_controller import set_pitch, set_roll, set_yaw

np.set_printoptions(precision=4, suppress=True)

ax_local_list = []
ay_local_list = []
az_local_list = []

position_local = np.zeros(3)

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
    
    set_pitch(maestro, 10)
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
    time.sleep(3)



    print("Maestro initialized.")

    """imu = IMU(i2c=i2c, address=0x69)
    print("IMU initialized.")"""

    """thruster = Thruster(pin_channel=2, pwm_hz=50) # GPIO 18
    signal.signal(signal.SIGINT, lambda s, f: thruster.clean_handler(s, f))
    #thruster.test_motor()
    print("Thruster initialized.")
   
    kalman_pitch = KalmanFilter1D()

    ax, ay ,az = imu.acceleration
    _, acc_theta = get_accel_angles(ax, ay, az)
    acc_theta_deg = math.degrees(acc_theta)
    kalman_pitch.angle = acc_theta_deg"""

    """icm.calibrate_mag(num_samples=2000)  
    icm.calibrate_acc(1000)
    icm.calibrate_gyro(1000)"""

    """gyro_phi, gyro_theta = np.radians(0.0), np.radians(0.0) # Initial roll and pitch angles
    dt = 0.1  # Time step for gyro integration

    ax_world_list = []
    ay_world_list = []
    az_world_list = []

    curr_x, curr_y, curr_z = 0.0, 0.0, 0.0
    dt = 0.1  

    total_seconds = 1 * 2  # 2 dakika

    for remaining in range(total_seconds, 0, -1):
        print(f"Remaning time: {remaining} sec.", end="\r")
        time.sleep(1)

    target_point = 10 # meters
    prev_time = time.time() 

    motor_velocity = 0.0
    m = 0"""

    """kalman_pitch = KalmanFilter1D()
    kalman_roll = KalmanFilter1D()

    gravity = imu.gravity"""
   
    try:

        while True:
            start_time = time.time()

            # Get local measurements from imu
            """a_local = imu.acceleration
            g_local = imu.gyro
            m_local = imu.magnetic

            dt = time.time() - start_time"""

           
            """print(f"{a_local[0]:.2f},    {a_local[1]:.2f},    {a_local[2]:.2f} m/s^2")
            print(f"{g_local[0]:.2f},    {g_local[1]:.2f},    {g_local[2]:.2f} dps")
            print(f"{m_local[0]:.2f},    {m_local[1]:.2f},    {m_local[2]:.2f} μT")"""

            # Attempt to read sensor data
            """if pressure_sensor.read():
                depth = sensor.depth()# Depth in meters"""
            
            # Calculate local attitude phi_local, theta_local, psi_local
            """phi_local, theta_local = get_accel_angles(a_local)
            psi_local = get_mag_angles(m_local, phi_local, theta_local)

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
            v_local = get_local_velocities_and_positions(a_local, gravity, dt).transpose()
            v_global = R @ v_local

            print("*" * 20)
            print(f"{v_global[0]:.2f},    {v_global[1]:.2f},     {v_global[2]:.2f}")
            print(f"{v_local[0]:.2f},     {v_local[1]:.2f},      {v_local[2]:.2f}")

            time.sleep(0.5)"""
            """print(f"Location: {position_local[0]:.6f}, y: {position_local[1]:.6f}, z: {position_local[1]:.6f}")"""
           
            """phi_dot, theta_dot = get_gyro_rates(gx, gy, gz, gyro_phi, gyro_theta)
            gyro_phi += phi_dot * dt
            gyro_theta += theta_dot * dt
            """
            """Rx = np.array([
                [1, 0, 0],
                [0, np.cos(phi), -np.sin(phi)],
                [0, np.sin(phi), np.cos(phi)]
            ])

            Ry = np.array([
                [np.cos(phi), 0, np.sin(phi)],
                [0, 1, 0],
                [-np.sin(phi), 0, np.cos(phi)]
            ])

            Rz = np.array([
                [np.cos()],
                [],
                []
            ])"""

            """R = Ry @ Rx

            a_body = np.array([ax, ay, az])
            a_world = R @ a_body

            #a_world[2] -= 9.81

            dt = time.time() - prev_time
            prev_time = time.time()

            pitch = kalman_pitch.update(acc_theta_deg, gy, dt)

            ax_world_list.append(float(a_world[0]))
            ay_world_list.append(float(a_world[1]))
            az_world_list.append(float(a_world[2] - 9.81))

            vx = cumulative_trapezoid(ax_world_list, dx=dt, initial=0)
            vy = cumulative_trapezoid(ay_world_list, dx=dt, initial=0)
            vz = cumulative_trapezoid(az_world_list, dx=dt, initial=0)
            
            curr_vx = vx[-1]
            curr_vy = vy[-1]
            curr_vz = vz[-1]

            x = cumulative_trapezoid(y=vx, dx=dt, initial=0)
            y = cumulative_trapezoid(y=vx, dx=dt, initial=0)
            z = cumulative_trapezoid(y=vx, dx=dt, initial=0)

            curr_x += x[-1]
            curr_y += y[-1]
            curr_z += z[-1]

            print("*" * 20)

            print(f"Velocity x: {curr_vx:.6f}, y: {curr_vy:.6f}, z: {curr_vz:.6f}")
            #print(f"Location x: {curr_x:.6f}, y: {curr_y:.6f}, z: {curr_z:.6f}")
            
            #control_output = pid.update(setpoint=target_point, measurement=curr_x, dt=dt)

            #motor_velocity = control_output"""
            """m += motor_velocity * dt
            print("location: ", m)
            print(motor_velocity)"""

            #yaw_deg = get_yaw(mx, my, mz, acc_theta, acc_phi)
           
            #print(f"acc_roll: {acc_phi_deg:.2f},   acc_pitch: {acc_theta_deg:.2f}")
            #print(f"gyro_roll: {gyro_phi_deg:.2f}°, gyro_pitch{gyro_theta_deg:.2f}°")
            #print(f"Yaw: {yaw_deg:.2f}°")

        

            #print(time.time() - start_time)

    except KeyboardInterrupt:
        print("Exiting program...")

    #finally:
        #maestro.close()
        #thruster.close()

if __name__ == "__main__":
    main()
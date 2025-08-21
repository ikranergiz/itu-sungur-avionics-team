import os
import csv
import math
import time
import json
import smbus
import threading
import numpy as np
from maestro import Maestro

from imu import IMU
#from pressure_sensor import PressureSensor
from thruster import Thruster
from pid import PID

from utils import *
from maestro_controller import *

from filterpy.kalman import KalmanFilter
from filterpy.common import Q_discrete_white_noise

from gpiozero import Buzzer

bus = smbus.SMBus(1)
DEVICE_ADDRESS = 0x68
MAG_ADDRESS = 0x0C

# MPU9250 Uyandırma ve Konfigürasyon
"""bus.write_byte_data(DEVICE_ADDRESS, 0x6B, 0x00)  # Wake up
bus.write_byte_data(DEVICE_ADDRESS, 0x1B, 0x18)  # Gyro ±2000 dps
bus.write_byte_data(DEVICE_ADDRESS, 0x1C, 0x18)  # Accel ±16g

# Bypass modunu etkinleştir (AK8963'ye doğrudan erişim için)
bus.write_byte_data(DEVICE_ADDRESS, 0x6A, 0x00)  # USER_CTRL - Disable master mode
bus.write_byte_data(DEVICE_ADDRESS, 0x37, 0x02)  # INT_PIN_CFG - Enable bypass mode"""

def run_motor(thruster):

    for us in range(1150, 1500, thruster.ramp_step):
        thruster.set_us(us)
        time.sleep(thruster.ramp_dly)

    try:
        while True:
            thruster.set_us(1500)
            time.sleep(thruster.ramp_dly)

    except Exception as e:
        print(e)

def main():
    global zi_x, zi_y, zi_z

    imu = IMU()
    imu.calculate_offset(num_samples=1000)
    #imu.mag_calibration(num_samples=1000)
    
    #pressure_sensor = PressureSensor()
    #pressure_sensor.calculate_offset(num_samples=100)

    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    print("Maestro initialized.")
    time.sleep(2)
    
    log_path = get_log_file()

    target_depth = 2 # meter
    target_pitch = 30 # -30 dalma ***** 30 sathaya çıkma ******
    target_yaw = 0 # todo
    target_velocity = 1500 # pwm

    pid_pitch = PID(Kp=1, Ki=25, Kd=0.0001, output_limits=(-30, 30))
    pid_yaw = PID(Kp=0.1, Ki=0.1, Kd=0.1, output_limits=(-90, 90)) # todo

    pid_velocity = PID(Kp=1, Ki=1, Kd=1, output_limits=(1, 2))
    pid_depth = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 2)) 

    thruster = Thruster(pin_channel=2, pwm_hz=50) # GPIO 18
    #thruster.test_motor()
    print("Thruster initialized.")
    
    """bz = Buzzer(16, active_high=True)
    bz.on()   # Buzzer'ı aç
    time.sleep(0.5) # 0.5 saniye bekle
    bz.off()  # Buzzer'ı kapat
    time.sleep(0.5) # 0.5 saniye bekle
    time.sleep(5)"""

    prev_time = time.time()
    #prev_velocity_out = thruster.min_us

    my_filter = KalmanFilter(dim_x=2, dim_z=2)

    my_filter.x = np.array([[0.],
                    [0.]])       # initial state (location and velocity)

    dt = 0.01
    my_filter.F = np.array([[1., dt],
                    [0.,1.]])    # state transition matrix

    my_filter.H = np.array([[1., 0.],      # measure angle from accel
                 [0., 1.]])     # measure gyro angular rate
    my_filter.P *= 1000.                 # covariance matrix
    my_filter.R = np.diag([0.5, 0.1])      # measurement noise: tune this!
    my_filter.Q = Q_discrete_white_noise(dim=2, dt=dt, var=0.1) # process uncertainty

    # kalman for acceleration
    # Kalman filtresi tanımla (state: 2D, measurement: 1D)
    kf = KalmanFilter(dim_x=2, dim_z=1)

    # Başlangıç state'i (konum=0, hız=0)
    kf.x = np.array([[0.], 
                    [0.]])

    # State transition matrix (F)
    dt = 0.01  # örnekleme periyodu (saniye)
    kf.F = np.array([[1., dt],
                    [0., 1.]])

    # Measurement function (H) - ölçüm ivme olduğu için hızı etkiler
    kf.H = np.array([[0., 1.]])  # z = a = dv/dt

    # Covariance matrix (P) - başlangıç belirsizliği
    kf.P = np.diag([0.1, 0.1])

    # Measurement noise (R) - ivme ölçüm gürültüsü
    kf.R = np.array([[0.1]])  # ivme sensör gürültü varyansı

    # Process noise (Q) - sistem dinamiği gürültüsü
    kf.Q = Q_discrete_white_noise(dim=2, dt=dt, var=0.01)

    # 10 m sonunda ulaşmak istediğim hız. (burada batalım bence, ya da başlayalım)
    minute = 0.05
    total_seconds = int(60 * minute)  # 3 sn

    """for us in range(1150, 1500, 200):
        thruster.set_us(1500)
        time.sleep(thruster.ramp_dly)

    for remaining in range(total_seconds, 0, -1):
        print(f"Remaning time: {remaining} sec.", end="\r")
        time.sleep(1)"""

    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster,))
    t1.daemon = True 
    t1.start()
    print("Motor thread started.")
    try:

        while True:

            #depth = pressure_sensor.get_depth()
            a_raw, g_raw, m_raw  = imu.get_imu_data()
            a_local, g_local, m_local = get_filtered_data(a_raw, g_raw, m_raw)

            my_filter.F = np.array([[1., dt],
                               [0., 1.]])

            my_filter.predict()

            phi_local, theta_local = get_accel_angles(a_local) # rad/s
            psi_local, psi_deg = get_mag_angles(m_local, phi_local, theta_local)
            phi_deg, theta_deg = math.degrees(phi_local), math.degrees(theta_local)

            # update (accel_angle, gyro_rate)
            z = np.array([[theta_deg],
              [g_local[1]]])

            my_filter.update(z)

            pitch = my_filter.x[0,0]

            # Calculate global velocity
            R = get_rotation_matrix(phi_local, theta_local, psi_local)
            #v_local, v_global, p_global = get_local_velocities_and_positions(a_local, 9.81, R, dt=0.01)

            kf.F = np.array([[1., dt],
                     [0., 1.]])
    
            kf.predict()
            
            a_global = R @ a_local
            a_global = [1, 0, 0]
            kf.update(a_global[0])

            # Filtrelenmiş hızı al
            filtered_velocity = kf.x[1, 0]
            filtered_position = kf.x[0, 0]

            dt = time.time() - prev_time
            prev_time = time.time()

            #print(f"depth: {depth:.2f}")
            # PID for speed (x)
            #print(f"v_global: {v_global[0]:.2f}, p_global: {p_global[0]:.2f}")
            #print(f"a_local: {a_local}, a_global: {a_global}, position {filtered_position:.5f}, velocity {filtered_velocity:.5f}")
            #error_velocity = target_velocity - 
            """velocity_out = pid_velocity.update(error_velocity, dt=0.001)
            velocity_out = THRUSTER_MIN + velocity_out * (THRUSTER_MAX - THRUSTER_MIN) / 2
            print(f"v_global: {v_global[0]:.2f}, error_velocity: {error_velocity:.2f}, velocity_out: {velocity_out:.2f}")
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

            prev_velocity_out = velocity_out"""
            
            # PID for depth
            """error_depth = target_depth - depth
            if abs(error_depth) < DEPTH_TOLERANCE:
                depth_out = pid_depth.update(error_depth, dt=dt)
                servo_angle = np.clip(68 + depth_out * (SERVO_MAX - SERVO_MIN) / 60, SERVO_MIN, SERVO_MAX)
                set_depth(maestro, servo_angle)"""
            
            # PID for pitch
            error_pitch = target_pitch - pitch  # [-90, 90]
            pitch_out = pid_pitch.update(error_pitch, dt=dt)
            servo_angle = int(68 + (pitch_out) * (83 - 53) / 60) # -30 - 30 -> 22 - 122
            print(f"angle: {servo_angle:.2f}, out: {pitch_out:.2f}, error: {error_pitch:.2f} pitch {my_filter.x[0,0]:.2f}, theta_deg {theta_deg:.2f}")
            set_pitch(maestro, servo_angle)

            # PID for yaw  
            """error_yaw = (psi_local + 180) % 360 - 180  # [-180, 180]
            yaw_out = pid_yaw.update(error_yaw, dt=0.001)
            servo_angle = 68 + (yaw_out) * (SERVO_MAX - SERVO_MIN) / 60
            set_yaw(maestro, servo_angle)"""

            #normalized_speed = max(-1.0, min(1.0, velocity_control_output / 100.0))

            log_data = {
                "phi": phi_deg, "theta": theta_deg, #"psi": psi_deg,
                "ax": a_local[0], "ay": a_local[1], "az": a_local[2], "pitch": pitch,
                "gx": g_local[0], "gy": g_local[1], "gz": g_local[2],
                #"mx": m_local[0], "my": m_local[1], "mz": m_local[2],
                "ax_r": a_raw[0], "ay_r": a_raw[1], "az_r": a_raw[2],
                "gx_r": g_raw[0], "gy_r": g_raw[1], "gz_r": g_raw[2],
                "pitch_out": pitch_out, "servo_angle": servo_angle
                #"vx_l": v_local[0], "vy_l": v_local[1], "vz_l": v_local[2],
                #"vx_g": v_global[0], "vy_g": v_global[1], "vz_g": v_global[2],
                #"target_pitch": target_pitch, "pitch_out": pitch_out, 
                #"filtered_velocity": filtered_velocity, "filtered_position": filtered_position
            }
        
            file_exists = os.path.isfile(log_path)

            with open(log_path, mode='a', newline='') as file:
                writer = csv.DictWriter(file, fieldnames=log_data.keys())
                
                if not file_exists:
                    writer.writeheader()
                
                writer.writerow(log_data)

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:
        maestro.close()
        t1.join()
        

if __name__ == "__main__":
    main()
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

from gpiozero import Buzzer

bus = smbus.SMBus(1)
DEVICE_ADDRESS = 0x68
MAG_ADDRESS = 0x0C

# MPU9250 Uyandırma ve Konfigürasyon
bus.write_byte_data(DEVICE_ADDRESS, 0x6B, 0x00)  # Wake up
bus.write_byte_data(DEVICE_ADDRESS, 0x1B, 0x18)  # Gyro ±2000 dps
bus.write_byte_data(DEVICE_ADDRESS, 0x1C, 0x18)  # Accel ±16g

# Bypass modunu etkinleştir (AK8963'ye doğrudan erişim için)
bus.write_byte_data(DEVICE_ADDRESS, 0x6A, 0x00)  # USER_CTRL - Disable master mode
bus.write_byte_data(DEVICE_ADDRESS, 0x37, 0x02)  # INT_PIN_CFG - Enable bypass mode"""

def run_motor(thruster):
    
    for us in range(1350, 1500, thruster.ramp_step):
        print(us)
        thruster.set_us(us)
        time.sleep(thruster.ramp_dly)

    try:
        while True:
            thruster.set_us(1500)
            time.sleep(thruster.ramp_dly)

    except Exception as e:
        print(e)

def main():

    imu = IMU()
    imu.calculate_offset(num_samples=1000)
    #imu.mag_calibration(num_samples=1000)
    
    #pressure_sensor = PressureSensor()
    #pressure_sensor.calculate_offset(num_samples=100)

    #maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    #print("Maestro initialized.")
    #time.sleep(2)
    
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
    print("Thruster initialized.")
    
    bz = Buzzer(16, active_high=True)
    bz.on()  
    time.sleep(0.5) 
    bz.off() 
    time.sleep(0.5) 
    time.sleep(5)

    prev_time = time.time()
    #prev_velocity_out = thruster.min_us

    dt = 0.01
    kf_pitch = get_kalman_pitch()
    kf_accel = get_kalman_accel()

    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster,))
    t1.daemon = True 
    t1.start()
    print("Motor thread started.")

    try:

        while True:

            # Get measurements
            depth = pressure_sensor.get_depth()
            a_raw, g_raw, m_raw  = imu.get_imu_data()
            a_local, g_local, m_local = get_filtered_data(a_raw, g_raw, m_raw)

            # Kalman predict - pitch
            kf_pitch.F = np.array([[1., dt],
                               [0., 1.]])

            kf_pitch.predict()

            # Calculate rpy
            phi_local, theta_local = get_accel_angles(a_local) # rad/s
            psi_local = get_mag_angles(m_local, phi_local, theta_local)

            # Get rotation matrix
            R = get_rotation_matrix(phi_local, theta_local, psi_local)
            phi_deg, theta_deg, psi_deg = math.degrees(phi_local), math.degrees(theta_local), np.degrees(psi_local) % 360

            # Kalman update - pitch
            z = np.array([[theta_deg],
              [g_local[1]]])

            kf_pitch.update(z)

            pitch = kf_pitch.x[0,0]

            # Kalman predict - accel
            kf_accel.F = np.array([[1., dt],
                     [0., 1.]])

            kf_accel.predict()

            # Kalman update - accel
            a_global = R @ a_local
            kf_accel.update(a_global[0])

            velocity = kf_accel.x[1, 0]
            position = kf_accel.x[0, 0]

            dt = time.time() - prev_time
            prev_time = time.time()

            # PID for speed (x)
            error_velocity = target_velocity - velocity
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
            
            # PID for depth and pitch 
            error_depth = target_depth - depth
            depth_out = pid_depth.update(error_depth, dt=dt)
            
            error_pitch = target_pitch - pitch  # [-90, 90]
            pitch_out = pid_pitch.update(error_pitch, dt=dt)
            servo_angle = int(68 + (pitch_out) * (SERVO_MAX - SERVO_MIN) / 60)
            set_pitch(maestro, servo_angle)

            # PID for yaw  
            error_yaw = (psi_local + 180) % 360 - 180  # [-180, 180]
            yaw_out = pid_yaw.update(error_yaw, dt=0.001)
            servo_angle = 68 + (yaw_out) * (SERVO_MAX - SERVO_MIN) / 60
            set_yaw(maestro, servo_angle)

            if (position > 2):
                bz.on()   
                time.sleep(0.5) 
                bz.off()
                break

            log_data = {
                "phi": phi_deg, "theta": theta_deg, "psi": psi_deg,
                "ax": a_local[0], "ay": a_local[1], "az": a_local[2], "pitch": pitch,
                "gx": g_local[0], "gy": g_local[1], "gz": g_local[2],
                "mx": m_local[0], "my": m_local[1], "mz": m_local[2],
                "ax_r": a_raw[0], "ay_r": a_raw[1], "az_r": a_raw[2],
                "gx_r": g_raw[0], "gy_r": g_raw[1], "gz_r": g_raw[2],
                #"pitch_out": pitch_out, "servo_angle": servo_angle,
                "velocity": velocity, "position": position,
                "target_pitch": target_pitch,
            }
        
            file_exists = os.path.isfile(log_path)

            with open(log_path, mode='a', newline='') as file:
                writer = csv.DictWriter(file, fieldnames=log_data.keys())
                
                if not file_exists:
                    writer.writeheader()
                
                writer.writerow(log_data)

    except KeyboardInterrupt:
        print("Exiting program...")

    #finally:
        #maestro.close()
        #t1.join()

if __name__ == "__main__":
    main()
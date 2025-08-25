from gpiozero import Buzzer, LED

led = LED(26)  # GPIO18

led.on()
import csv
import sys
import signal
import time
import threading
import numpy as np
from maestro import Maestro

import adafruit_bno055
import board

from pressure_sensor import PressureSensor
from thruster import Thruster
from pid import PID

from utils import *
from maestro_controller import *

from filterpy.kalman import KalmanFilter
from filterpy.common import Q_discrete_white_noise

MAX_THRUST = 1700
SEC1 = 7
SEC2 = 9
SEC3 = 7

def run_motor(thruster, stop_event):

    
    for us in range(1350, MAX_THRUST, thruster.ramp_step):
        thruster.set_us(us)
        time.sleep(thruster.ramp_dly)

    try:
         while not stop_event.is_set():
            thruster.set_us(MAX_THRUST)
            time.sleep(thruster.ramp_dly)
            
    except Exception as e:
        print(e)

def calculate_offset(imu, num_samples=1000):

    print("Calibration is starting...")
    ax_offset, ay_offset, az_offset = 0, 0, 0
    gx_offset, gy_offset, gz_offset = 0, 0, 0

    for i in range(num_samples):

        ax, ay, az = imu.acceleration
        gx, gy, gz = imu.gyro

        ax_offset += ax
        ay_offset += ay
        az_offset += az - 9.81

        gx_offset += gx
        gy_offset += gy
        gz_offset += gz

    ax_offset /= num_samples
    ay_offset /= num_samples
    az_offset /= num_samples

    gx_offset /= num_samples
    gy_offset /= num_samples
    gz_offset /= num_samples

    a_offset = [ax_offset, ay_offset, az_offset]
    g_offset = [gx_offset, gy_offset, gz_offset]

    print(f"a_offset: {a_offset[0]:.2f}, {a_offset[1]:.2f}, {a_offset[2]:.2f}")
    print(f"g_offset: {g_offset[0]:.2f}, {g_offset[1]:.2f}, {g_offset[2]:.2f}")

    return a_offset, g_offset

def clean_handler(thruster):
    thruster.set_us(0)
    thruster.motor.stop()
    print("\nPWM stopped.")
    sys.exit(0)

signal.signal(signal.SIGINT, clean_handler)
signal.signal(signal.SIGTERM, clean_handler)

def main(stop_event, maestro):
    global zi_x, zi_y, zi_z

    i2c = board.I2C()
    imu = adafruit_bno055.BNO055_I2C(i2c)
    a_offset, g_offset = calculate_offset(imu, num_samples=1000)

    #pressure_sensor = PressureSensor()
    #pressure_sensor.calculate_offset(num_samples=100)

    log_path = get_log_file()

    target_depth = 2 # meter
    target_pitch = 30 # 30 dalma ***** 30 sathaya çıkma ******
    target_yaw = 270 
    target_velocity = 1 # pwm

    #pid_pitch = PID(Kp=1, Ki=25, Kd=0.0001, output_limits=(-30, 30))
    pid_yaw = PID(Kp=0.1, Ki=0.01, Kd=0.0001, output_limits=(-20, 20)) # todo

    #pid_velocity = PID(Kp=1, Ki=1, Kd=1, output_limits=(1, 2))
    #pid_depth = PID(Kp=1, Ki=1, Kd=1, output_limits=(0, 2)) 
    
    #bz = Buzzer(16, active_high=True)

    prev_time = time.time()
    #prev_velocity_out = 10
    dt = 0.01  # Örnekleme periyodu
    """kf = KalmanFilter(dim_x=2, dim_z=1)

    # Başlangıç state'i (konum=0, hız=0)
    kf.x = np.array([[0.], 
                    [0.]])

    # State transition matrix (F)
    dt = 0.0001  # örnekleme periyodu (saniye)
    kf.F = np.array([[1., dt],
                    [0., 1.]])

    # Measurement function (H) - ölçüm ivme olduğu için hızı etkiler
    kf.H = np.array([[0., 1.]])  # z = a = dv/dt

    # Covariance matrix (P) - başlangıç belirsizliği
    kf.P = np.diag([0.1, 0.1])

    # Measurement noise (R) - ivme ölçüm gürültüsü
    kf.R = np.array([[0.1]])  # ivme sensör gürültü varyansı

    # Process noise (Q) - sistem dinamiği gürültüsü
    kf.Q = Q_discrete_white_noise(dim=2, dt=dt, var=0.01)"""
    start_time = time.time()
    prev_time = time.time()

    total_position_x = 0

    try:

        while True:

            depth = 0 #re_sensor.get_depth()
            a_raw, g_raw, m_raw = imu.acceleration, imu.gyro, imu.magnetic
            a_raw = (a_raw[0], a_raw[1], a_raw[2] - 9.81)
            a_raw = (a_raw[0] - a_offset[0], a_raw[1] - a_offset[1], a_raw[2] - a_offset[2])
            
            #a_local, _, _ = get_filtered_data(a_raw, g_raw, m_raw)

            yaw, roll, pitch = imu.euler
            yaw = (yaw + 270) % 360

            # Calculate global velocity
            R = get_rotation_matrix(roll, pitch, yaw)

            # Kalman predict - accel
            """kf.F = np.array([[1., dt],
                     [0., 1.]])

            kf.predict()

            # Kalman update - accel
            a_global = R @ a_raw
            #a_global = [1, 0, 0]
            kf.update(a_global[0])

            velocity = kf.x[1, 0]
            position = kf.x[0, 0]"""

            # input shaping
            if (abs(target_depth) != 1):
                target_depth += 0.1

            if (abs(target_yaw) != 1):
                target_yaw += 0.1

            # PID for speed (x)
            """error_velocity = target_velocity - velocity
            thr_velocity = abs(error_velocity/target_velocity)
            velocity_out = pid_velocity.update(error_velocity, dt=dt, threshold=thr_velocity)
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

            prev_velocity_out = velocity_out"""
            
            # PID for depth and pitch 
            """error_depth = target_depth - depth
            thr_depth = abs(error_depth/target_depth)
            depth_out = pid_depth.update(error_depth, dt=dt, threshold=thr_depth)
            error_pitch = depth_out - pitch
            thr_pitch = abs(error_pitch/depth_out) if depth_out != 0 else 0
            pitch_out = pid_pitch.update(error_pitch, dt=dt, threshold=thr_pitch)
            servo_pitch = int(68 + (pitch_out) * (SERVO_MAX - SERVO_MIN) / 60)
            set_pitch(maestro, servo_pitch)"""

            # PID for yaw  
            error_yaw = target_yaw - yaw
            thr_yaw = abs(error_yaw/target_yaw)
            yaw_out = pid_yaw.update(error_yaw, dt=dt, threshold=thr_yaw)
            servo_yaw = 68 + (yaw_out) 
            set_yaw(maestro, servo_yaw)

            """if (depth > 1): 
                #bz.on()   
                time.sleep(0.5) 
                #bz.off()
                #target_pitch = 0 
                break"""

            #total_position_x += position

            current_time = time.time()
            elapsed_time = current_time - start_time

            dt = time.time() - prev_time
            prev_time = time.time()

            if elapsed_time >= SEC1:
                #print("5 sn")
                set_yaw(maestro, -88)
                #set_pitch(maestro, 120)
                time.sleep(7)
                set_yaw(maestro, 68)
                set_pitch(maestro, 68)
                time.sleep(7)
                break

            """if elapsed_time >= SEC1:
                #print("5 sn")
                set_yaw(maestro, -88)
                #set_pitch(maestro, 120)
                time.sleep(7)
                set_yaw(maestro, 68)
                set_pitch(maestro, 68)
                time.sleep(7)
                break"""
                
            #print(f"pitch: {pitch}, roll: {roll}, yaw: {yaw}")
            log_data = {
                "roll": roll, "pitch": pitch, "yaw": yaw,
                "ax": a_raw[0],
                #"a": a_offset[0], "ay": a_offset[1], "az": a_offset[2],
                #"gx_r": g_offset[0], "gy_r": g_offset[1], "gz_r": g_offset[2], 
                #"servo_pitch": servo_pitch, 
                "servo_yaw": servo_yaw, #"velocity": velocity, "total_position_x": total_position_x, #"depth": depth,
                #"target_depth": target_depth, 
                "target_yaw": target_yaw, 
                #"target_velocity": target_velocity,
                #"pitch_out": pitch_out, 
                "yaw_out": yaw_out, 
                #"velocity_out": velocity_out, #"depth_out": depth_out,
                #"error_velocity": error_velocity, #"error_pitch": error_pitch, 
                "error_yaw": error_yaw, #"error_depth": error_depth
            }
            
            file_exists = os.path.isfile(log_path)

            with open(log_path, mode='a', newline='') as file:
                writer = csv.DictWriter(file, fieldnames=log_data.keys())
                
                if not file_exists:
                    writer.writeheader()
                
                writer.writerow(log_data)

            dt = time.time() - prev_time
            prev_time = time.time()
            
    except Exception as e:
        print(f"Exiting program... {e}")
    except KeyboardInterrupt:
        print(f"KeyboardInterrupt program... {e}")
        
    finally:
        print("Main loop exited.")

if __name__ == "__main__":
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    print("Maestro initialized.")
    time.sleep(2)

    thruster = Thruster(pin_channel=2, pwm_hz=50)
    stop_event = threading.Event()

    print("Thruster initialized.")
    time.sleep(2)

    # Motor thread başlat
    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster, stop_event))
    t1.daemon = True
    t1.start()
    print("Motor thread started.")

    try:
        main(stop_event, maestro)   # main biterse, aşağıya geçecek
    except KeyboardInterrupt:
        print("KeyboardInterrupt: stopping...")

    finally:
        # main bitse de, ctrl+c ile kesilse de burası çalışır
        stop_event.set()
        t1.join()
        print("Program exited cleanly")

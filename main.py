import csv
import time
import board
import threading
from queue import Queue

import adafruit_bno055

from pressure_sensor import PressureSensor
from maestro import Maestro
from thruster import Thruster

from pid import PID

from utils import *
from maestro_controller import *

flag1 = 1
flag2 = 1

MAX_THRUST = 1600
SEC1 = 4
SEC2 = 6
TOTAL_SEC = 9

# --- Logger thread ---
def logger_thread(log_path, log_queue):
    with open(log_path, 'a', newline='') as file:
        """fieldnames = [
            "pitch", 
            "servo_pitch", 
            "depth",
            "target_depth", 
            "pitch_out", 
            "depth_out",
            "error_pitch", 
            "error_depth"
        ]"""

        # --- Yaw alanları ---
        fieldnames = [
            "yaw",
            "servo_yaw",  
            "target_yaw", 
            "yaw_out", 
            "error_yaw"
        ]

        writer = csv.DictWriter(file, fieldnames=fieldnames)
        if file.tell() == 0:  # dosya boşsa header yaz
            writer.writeheader()

        while True:
            row = log_queue.get()
            if row is None:  # çıkış sinyali
                break
            writer.writerow(row)
            file.flush()

# --- Motor fonksiyonu ---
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

# --- Ana döngü ---
def main(maestro , pres_sensor, log_queue):
    global flag1, flag2

    i2c = board.I2C()
    imu = adafruit_bno055.BNO055_I2C(i2c)

    log_path = get_log_file()

    target_depth = 1  # metre
    target_yaw = 270
    target_pitch = 0

    pid_yaw = PID(Kp=0.1, Ki=0.01, Kd=0.0001, output_limits=(-10, 10))
    """pid_depth = PID(Kp=0.1, Ki=0.01, Kd=0.0001, output_limits=(0, 1))
    pid_pitch = PID(Kp=0.1, Ki=0.01, Kd=0.0001, output_limits=(-20, 20))"""

    # todo: dt ölç
    dt = 0.01
    start_time = time.time()
    prev_time = time.time()

    try:
        while True:
            depth = pres_sensor.get_depth() 
            yaw, _ , pitch = imu.euler
            yaw = (yaw + 270) % 360

            error_yaw = target_yaw - yaw
            thr_yaw = abs(error_yaw / target_yaw)
            yaw_out = pid_yaw.update(error_yaw, dt=dt, threshold=thr_yaw)
            servo_yaw = 68 + yaw_out
            set_yaw(maestro, servo_yaw)

            # PID for depth and pitch 
            """error_depth = target_depth - depth
            thr_depth = abs(error_depth/target_depth)
            depth_out = pid_depth.update(error_depth, dt=dt, threshold=thr_depth)
            error_pitch = depth_out - pitch
            thr_pitch = abs(error_pitch/depth_out) if depth_out != 0 else 0
            pitch_out = pid_pitch.update(error_pitch, dt=dt, threshold=thr_pitch)
            servo_pitch = int(68 + (pitch_out) * (SERVO_MAX - SERVO_MIN) / 60)
            set_pitch(maestro, servo_pitch)"""

            current_time = time.time()
            elapsed_time = current_time - start_time

            # 1. görev
            if elapsed_time >= SEC1 and flag1:
                target_yaw = 180
                flag1 = False

            if elapsed_time >= SEC2 and flag2:
                target_yaw = 90
                flag2 = False

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, 68)
                set_yaw(maestro, 68)
                break

            # 2. görev
            """if elapsed_time >= SEC1 and depth >=1.5:
                target_pitch = 30
                flag1 = False

            if elapsed_time >= SEC2 and depth < 0.5:
                target_yaw = -30
                flag2 = False

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, 68)
                set_yaw(maestro, 68)
                break"""

            log_data = {
                "yaw": yaw,
                "servo_yaw": servo_yaw,  
                "target_yaw": target_yaw, 
                "yaw_out": yaw_out, 
                "error_yaw": error_yaw, 
            }

            """log_data = {
                "pitch": pitch, 
                "servo_pitch": servo_pitch, 
                "depth": depth,
                "target_depth": target_depth, 
                "pitch_out": pitch_out, 
                "depth_out": depth_out,
                "error_pitch": error_pitch, 
                "error_depth": error_depth
            }"""

            log_queue.put(log_data)

            dt = time.time() - prev_time
            prev_time = time.time()

    except Exception as e:
        print(f"Exiting program... {e}")
    finally:
        print("Main exited.")

# --- Program giriş noktası ---
if __name__ == "__main__":
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    time.sleep(1)

    thruster = Thruster(pin_channel=2, pwm_hz=50)
    stop_event = threading.Event()
    time.sleep(1)

    pres_sensor = PressureSensor()
    time.sleep(1)

    # --- logger thread başlat ---
    log_queue = Queue()
    tlog = threading.Thread(target=logger_thread, args=(get_log_file(), log_queue))
    tlog.start()

    # --- motor thread başlat ---
    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster, stop_event))
    t1.daemon = True
    t1.start()

    try:
        main(maestro , pres_sensor, log_queue)
    except Exception as e:
        print(f"Exiting program... {e}")
    finally:
        stop_event.set()
        t1.join()

        log_queue.put(None)
        tlog.join()
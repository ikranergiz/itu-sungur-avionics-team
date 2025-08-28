import csv
import time
import board
import threading
from queue import Queue

from pressure_sensor import PressureSensor
from maestro import Maestro
from thruster import Thruster

from gpiozero import Buzzer, LED
from adafruit_extended_bus import ExtendedI2C as I2C
import adafruit_bno055

from pid import PID

from utils import *
from maestro_controller import *

flag1 = 1
flag2 = 1

MAX_THRUST = 1600
SEC1 = 3
SEC2 = 3

TOTAL_SEC = 6

# --- Motor fonksiyonu ---
def run_motor(thruster, stop_event):

    for us in range(1400, MAX_THRUST, thruster.ramp_step):
        thruster.set_us(us)
        time.sleep(thruster.ramp_dly)

    try:
        while not stop_event.is_set():
            thruster.set_us(MAX_THRUST)
            time.sleep(thruster.ramp_dly)
            
    except Exception as e:
        print(e)

# --- Ana döngü ---
def main(maestro): #pres_sensor):
    global flag1, flag2

    maestro.set_acceleration(0, 250)
    maestro.set_acceleration(2, 250)
    maestro.set_acceleration(4, 250)
    maestro.set_acceleration(5, 250)

    yaw_ang = 72
    set_yaw(maestro, yaw_ang)

    pitch_ang = 83
    set_pitch(maestro, pitch_ang)

    i2c = I2C(2) 
    imu = adafruit_bno055.BNO055_I2C(i2c)    

    log_path = get_log_file()

    target_depth = 0.3  # metre
    target_yaw = 270
    target_pitch = -10

    pid_yaw = PID(Kp=1, Ki=2, Kd=0.0001, output_limits=(-20, 20))
    pid_depth = PID(Kp=1, Ki=0.01, Kd=0.0001, output_limits=(0, 1))

    pid_pitch = PID(Kp=1, Ki=0.01, Kd=0.0001, output_limits=(-20, 20))

    dt = 0.088
    start_time = time.time()
    prev_time = time.time()
    
    depth = 0

    try:
        while True:
            if pres_sensor.pressure_sensor.read():
                depth = pres_sensor.get_depth()

            yaw, _ , pitch = imu.euler
            yaw = (yaw + 270) % 360

            error_yaw = target_yaw - yaw
            thr_yaw = abs(error_yaw / target_yaw)
            yaw_out = pid_yaw.update(error_yaw, dt=dt, threshold=thr_yaw)
            servo_yaw = 75 + yaw_out
            set_yaw(maestro, servo_yaw)

            # PID for depth and pitch 
            error_depth = target_depth - depth
            thr_depth = abs(error_depth/target_depth) if target_depth != 0 else 0
            depth_out = pid_depth.update(error_depth, dt=dt, threshold=thr_depth)
            error_pitch = depth_out - pitch
            thr_pitch = abs(error_pitch/depth_out) if depth_out != 0 else 0
            pitch_out = pid_pitch.update(error_pitch, dt=dt, threshold=thr_pitch)
            servo_pitch = 80 + pitch_out
            print(f"{depth:.4f}, {servo_pitch:.3f}, {pitch}")
            set_pitch(maestro, servo_pitch)

            current_time = time.time()
            elapsed_time = current_time - start_time

            # 1. görev
            """if 1 >= depth and flag1:
                target_pitch = 0
                flag1 = False

            if elapsed_time >= SEC1 and flag1:
                target_yaw = 180
                flag1 = False

            if elapsed_time >= SEC2 and flag2:
                target_yaw = 90
                flag2 = False

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, 68)
                set_yaw(maestro, 68)

            if elapsed_time >= SEC2 and flag2:
                target_yaw = 90
                flag2 = False"""

            if elapsed_time >= SEC1 and flag1:
                target_pitch = 0
                flag1 = False

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, pitch_ang)
                set_yaw(maestro, yaw_ang)
                #led.on() 
                break

            # 2. görev
            """if elapsed_time >= SEC1 and flag1:
                target_pitch = -30
                flag1 = False

            if (elapsed_time >= SEC2) and flag2:
                target_pitch = 30
                flag2 = False

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, 68)
                set_yaw(maestro, 68)
                break"""

            dt = time.time() - prev_time
            prev_time = time.time()

    except Exception as e:
        print(f"Exiting program... {e}")
    finally:
        del imu
        del i2c
        print("Main exited.")

# --- Program giriş noktası ---
if __name__ == "__main__":

    röle = LED(6)
    röle.off()
    
    buzzer = Buzzer(12)
    buzzer.on()
    time.sleep(1)
    buzzer.off()

    """fünye1 = LED(16)
    fünye1.on()   # pini HIGH yapar (3.3V verir)
    time.sleep(1)"""

    
    röle.on()   # pini HIGH yapar (3.3V verir)
    time.sleep(1)

    """fünye = LED(6)
    fünye.on()   # pini HIGH yapar (3.3V verir)
    time.sleep(1)

    röle = LED(12)
    röle.on()"""

    pres_sensor = PressureSensor()
    #pres_sensor.calculate_offset(num_samples=100)
    time.sleep(1)

    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)
    time.sleep(1)

    thruster = Thruster(pin_channel=2, pwm_hz=50)
    stop_event = threading.Event()
    time.sleep(1)

    # --- motor thread başlat ---
    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster, stop_event))
    t1.daemon = True
    t1.start()

    try:
        main(maestro) #pres_sensor)
    except Exception as e:
        print(f"Exiting program... {e}")
    finally:
        stop_event.set()
        t1.join()

    """pres_sensor = PressureSensor()
    pres_sensor.calculate_offset(num_samples=100)
    time.sleep(1)

    buzzer = Buzzer(16)

    while True:

        if pres_sensor.pressure_sensor.read():
            depth = pres_sensor.get_depth() 
            print(depth)

            if depth:
                buzzer.on()
                time.sleep(0.2)
                buzzer.off()
                
                delay = 10
                start_time = time.time()
                while time.time() - start_time < delay:
                    time.sleep(0.1)
            else:
                print("m")"""
              
import time
import board
import threading

from pressure_sensor import PressureSensor
from maestro import Maestro
from thruster import Thruster

from gpiozero import Buzzer, LED
from adafruit_extended_bus import ExtendedI2C as I2C
import adafruit_bno055

from pid import PID

from maestro_controller import *

running = True

flag1 = 1
flag2 = 1

MAX_THRUST = 1200

SEC1 = 2 #30
SEC2 = 2 #37

TOTAL_SEC = 23 + 14 + 20

# --- Motor fonksiyonu ---
def run_motor(thruster, stop_event):

    for us in range(1100, MAX_THRUST, thruster.ramp_step):
        thruster.set_us(us)
        time.sleep(thruster.ramp_dly)

    try:
        while not stop_event.is_set():
            #print(MAX_THRUST)
            thruster.set_us(MAX_THRUST)
            time.sleep(thruster.ramp_dly)
            
    except Exception as e:
        print(e)

# --- Ana döngü ---
def main(thruster, buzzer, maestro, pres_sensor): #pres_sensor):
    global flag1, flag2, running

    try:
        yaw_ang = 72
        set_yaw(maestro, yaw_ang)

        pitch_ang = 83
        set_pitch(maestro, pitch_ang)

        i2c = I2C(2) 
        imu = adafruit_bno055.BNO055_I2C(i2c)    

        target_depth = 0  # metre
        target_yaw = 270

        pid_yaw = PID(Kp=10, Ki=2, Kd=0.1, output_limits=(-20, 20))

        Kp=16
        Ki=0.5 
        Kd=0.0001
        pid_depth = PID(Kp=Kp, Ki=Ki, Kd=Kd, output_limits=(0, 2))

        Kp=40
        Ki=4
        Kd=0.0001
        pid_pitch = PID(Kp=Kp, Ki=Ki, Kd=Kd, output_limits=(-20, 20))

        dt = 0.088
        start_time = time.time()
        prev_time = time.time()
        
        depth = 0

        while running:
            buzzer.on()

            if pres_sensor.pressure_sensor.read():
                depth = pres_sensor.get_depth()

            yaw_raw, _ , pitch = imu.euler
            yaw = (yaw_raw + 270) % 360
          
            error_yaw = target_yaw - yaw
            thr_yaw = abs(error_yaw / target_yaw)
            yaw_out = pid_yaw.update(error_yaw, dt=dt, threshold=thr_yaw)
            servo_yaw = yaw_ang + yaw_out
            #print(error_yaw, yaw_out, servo_yaw, target_yaw, yaw)
            set_yaw(maestro, servo_yaw)

            # PID for depth and pitch 
            error_depth = target_depth - depth
            thr_depth = abs(error_depth/target_depth) if target_depth != 0 else 0
            depth_out = pid_depth.update(error_depth, dt=dt, threshold=thr_depth)
            error_pitch = depth_out - pitch
            thr_pitch = abs(error_pitch/depth_out) if depth_out != 0 else 0
            pitch_out = pid_pitch.update(error_pitch, dt=dt, threshold=thr_pitch)
            servo_pitch = pitch_ang + pitch_out if pitch_out > 0 else 68 + pitch_out
            set_pitch(maestro, servo_pitch)

            current_time = time.time()
            elapsed_time = current_time - start_time

            # ------------------ 1. görev --------------------
            
            """if elapsed_time >= SEC1 and flag1:
                target_yaw = 180
                flag1 = False

            if elapsed_time >= SEC2 and flag2:
                target_yaw = 90
                flag2 = False"""

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, pitch_ang)
                set_yaw(maestro, yaw_ang)
                time.sleep(1)
                running = False
                raise Exception("Total time exceeded")

            # ------------------- 2. görev ---------------------
            """if elapsed_time >= SEC1 and flag1:
                target_pitch = -30
                flag1 = False

            if (elapsed_time >= SEC2) and flag2:
                target_pitch = 30
                flag2 = False

            if elapsed_time >= TOTAL_SEC:
                set_pitch(maestro, pitch_ang)
                set_yaw(maestro, yaw_ang)
                break"""

            dt = time.time() - prev_time
            prev_time = time.time()

    except Exception as e:
        print(f"Exiting program main... {e}")
        running = False

    finally:
        print("Main exited.")

def run():

    buzzer = Buzzer(12)
    buzzer.on()
    time.sleep(3)
    buzzer.off()
    time.sleep(1)

    pres_sensor = PressureSensor()
    pres_sensor.calculate_offset(num_samples=100)
    time.sleep(1)

    start_time = time.time()

    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)

    maestro.set_acceleration(0, 250)
    maestro.set_acceleration(2, 250)
    maestro.set_acceleration(4, 250)
    maestro.set_acceleration(5, 250)
    time.sleep(1)

    thruster = Thruster(pin_channel=3, pwm_hz=50)
    stop_event = threading.Event()
    time.sleep(1)

    # --- motor thread başlat ---
    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster, stop_event), daemon=True)
    t1.start()

    try:
        main(thruster, buzzer, maestro, pres_sensor)
    except Exception as e:
        print(f"Exiting program... {e}")
    finally:
        stop_event.set()
        t1.join()
        print("finally")
            
# --- Program giriş noktası ---
if __name__ == "__main__":
    run()
    
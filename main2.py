import time
import sys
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

MAX_THRUST = 1600

SEC1 = 2 #30
SEC2 = 2 #37

TOTAL_SEC = 5 #23 + 14 + 20

# --- Ana döngü ---
def main(): #pres_sensor):

    try:
        i2c = I2C(2) 
        imu = adafruit_bno055.BNO055_I2C(i2c)    
        print("try")

    except KeyboardInterrupt:
        print("Program kullanıcı tarafından durduruldu.")

    except Exception as e:
        print(f"Exiting program... {e}")

    finally:
        print("finally")

def run():

    running = True
    while running:
        print("running")

        try:
            main()
            running = False
        except Exception as e:
            print(f"Exiting program... {e}")

        except KeyboardInterrupt:
            print("Program kullanıcı tarafından durduruldu.")

# --- Program giriş noktası ---
if __name__ == "__main__":
    run()
    
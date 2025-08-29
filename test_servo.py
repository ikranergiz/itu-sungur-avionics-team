import serial
import time
from maestro import Maestro 
from maestro_controller import set_pitch, set_roll, set_yaw

def test_servo(maestro, target):

    try:
        # Hedef pozisyon (mikrosaniye * 4) => 1500 µs -> 6000

        angle = 83
        set_pitch(maestro, angle)

        #set_roll(maestro, 0)
        angle = 68
        set_yaw(maestro, angle)

        print("Test completed.")

    except Exception as e:
        print("Error:", e)

def main():
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600)

    maestro.set_acceleration(0, 250)
    maestro.set_acceleration(2, 250)
    maestro.set_acceleration(4, 250)
    maestro.set_acceleration(5, 250)

    test_servo(maestro, target=3200)
 
if __name__ == "__main__":
    main()

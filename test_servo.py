import serial
import time
from maestro import Maestro 
from maestro_controller import set_pitch, set_roll, set_yaw

def test_servo(maestro, target):

    try:
        # Hedef pozisyon (mikrosaniye * 4) => 1500 µs -> 6000

        set_pitch(maestro, 20)

        #set_roll(maestro, 0)

        set_yaw(maestro, 20)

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

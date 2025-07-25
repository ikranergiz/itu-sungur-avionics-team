import serial
import time
from maestro import Maestro 
from maestro_controller import set_pitch, set_roll, set_yaw

def test_servo(maestro, target):

    try:
        # Hedef pozisyon (mikrosaniye * 4) => 1500 µs -> 6000
        """maestro._set_target(0, target)
        time.sleep(1)
        maestro._set_target(2, target)
        time.sleep(1)
        maestro._set_target(4, target)
        time.sleep(1)
        maestro._set_target(5, target)
        time.sleep(1)"""



        set_pitch(maestro, 10)
        time.sleep(3)
        set_pitch(maestro, 45)
        time.sleep(3)
        set_pitch(maestro, 134)
        time.sleep(3)

        set_roll(maestro, 10)
        time.sleep(3)
        set_roll(maestro, 45)
        time.sleep(3)
        set_roll(maestro, 134)
        time.sleep(3)

        set_yaw(maestro, 10)
        time.sleep(3)
        set_yaw(maestro, 45)
        time.sleep(3)
        set_yaw(maestro, 134)
        time.sleep(3)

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

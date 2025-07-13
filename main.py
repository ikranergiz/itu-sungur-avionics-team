import time
import board
from maestro import Maestro
from adafruit_icm20948 import ICM20948
import numpy as np

def main():
    # Hardware UART configuration
    # Assuming the Maestro is connected to /dev/ttyAMA0
    # and the baud rate is set to 9600.
    maestro = Maestro(serial_dev="/dev/ttyAMA0", baud=9600, min_target=0, max_target=160, channels=(0, 1, 2, 3))
    i2c = board.I2C()  # Initialize I2C for the sensor
    icm = ICM20948(i2c=i2c, address=0x69)

    icm.calibrate_mag(num_samples=7000)  
    icm.evaluate_calibration()
    
    """print(icm.acceleration)  # Print initial acceleration data      
    print(icm.gyro)  # Print initial gyroscope data
    print(icm.magnetic)  # Print initial magnetic data
    

    icm.calibrate_acc(1000)
    icm.calibrate_gyro(1000)
    icm.calibrate_mag(1000)"""

   

    """try:
        print("Servo is moving...")

        while True:
            maestro.set_angle(0, 90)  # ~1000 µs
            maestro.set_angle(1, 90)  # ~1000 µs
            time.sleep(1)
            maestro.set_angle(0, 120)  # ~1500 µs (orta)
            maestro.set_angle(1, 120)  # ~1500 µs (orta)
            time.sleep(1)
            maestro.set_angle(0, 160)  # ~2000 µs
            maestro.set_angle(1, 160)  # ~2000 µs
            time.sleep(1)

    except KeyboardInterrupt:
        print("Exiting program...")

    finally:"
        maestro.close()"""

main()
if __name__ == "__main__":
    main()
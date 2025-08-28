import sys
import busio
import time
import board
import ms5837  # ms5837 kütüphanesini kullanıyoruz

class PressureSensor:
    def __init__(self):
        # Eğer Bar30 farklı bir I2C bus'ta ise, bus numarasını doğru ver
        # ms5837 kütüphanesi smbus kullanır, bus numarası verilebilir
        self.pressure_sensor = ms5837.MS5837_30BA()  # /dev/i2c-13

        self.offset = 0

        if not self.pressure_sensor.init():
            print("Sensor could not be initialized")
            sys.exit(1)

        # Set fluid density (in kg/m^3) , 997 for fresh water, 1029 for seawater
        self.pressure_sensor.setFluidDensity(997)
        print("Bar30 initialized")

    def get_depth(self):
        try:
            
            if self.pressure_sensor.read():
                depth = self.pressure_sensor.depth()
                return depth - self.offset
            else:
                print("Sensor read error!")
                return None
        except Exception as e:
            print(f"An error occurred during reading: {e}")
            return None

    def calculate_offset(self, num_samples=10):
        total = 0
        valid_samples = 0
        for i in range(num_samples):
            if self.pressure_sensor.read():
                depth = self.pressure_sensor.depth()
                total += depth
                valid_samples += 1
        if valid_samples > 0:
            self.offset = total / valid_samples
            print("offset:", self.offset)
        else:
            print("Calibration failed, no valid samples")

import ms5837
class PressureSensor():
    def __init__(self):
        self.pressure_sensor = ms5837.MS5837_30BA()
        self.offset = 0

        if not self.pressure_sensor.init():
            print("Sensor could not be initialized")
            sys.exit(1)

        # Set fluid density (in kg/m^3) , 997 for fresh water, 1029 for seawater
        self.pressure_sensor.setFluidDensity(997)
        print("D300 initialized")

    def get_depth(self):
        try:
            # Attempt to read sensor data
            if self.pressure_sensor.read():
                depth = self.pressure_sensor.depth() 
            else:
                print("Sensor read error!")
        except Exception as e:
            print(f"An error occurred during reading: {e}")

        return depth - self.offset

    def calculate_offset(self, num_samples):

        for i in range(num_samples):
            if self.pressure_sensor.read():
                depth = self.pressure_sensor.depth()  
                self.offset += depth

        self.offset /= num_samples
        print("Calibration complete")
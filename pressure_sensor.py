

class PressureSensor():
    def __init__(self):
        self.pressure_sensor = ms5837.MS5837_30BA()

        if not self.pressure_sensor.init():
            print("Sensor could not be initialized")
            sys.exit(1)

        # Set fluid density (in kg/m^3) , 997 for fresh water, 1029 for seawater
        self.pressure_sensor.setFluidDensity(997)
        print("D300 initialized")

    def get_depth(self):
        if self.pressure_sensor.read():
            depth = self.pressure_sensor.depth() # Depth in meterss
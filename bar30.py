import ms5837
import time
import sys

# Create sensor object (MS5837-30BA, default I2C bus is 1)
sensor = ms5837.MS5837_30BA()

# Initialize the sensor
if not sensor.init():
    print("Sensor could not be initialized")
    sys.exit(1)

# Set fluid density (in kg/m^3)
# 997 for fresh water, 1029 for seawater
sensor.setFluidDensity(997)

try:
    while True:
        try:
            # Attempt to read sensor data
            if sensor.read():
                pressure = sensor.pressure()       # Pressure in mbar
                temperature = sensor.temperature() # Temperature in °C
                depth = sensor.depth()             # Depth in meters

                # Print sensor readings
                print("Pressure: {:.1f} mbar\tTemperature: {:.2f} °C\tDepth: {:.3f} m".format(
                    pressure, temperature, depth
                ))
            else:
                print("Sensor read error!")
        except Exception as e:
            print(f"An error occurred during reading: {e}")

        # Wait before next reading
        time.sleep(0.2)

except Exception as e:
    print(f"A critical error occurred: {e}")
    sys.exit(1)

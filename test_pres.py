import time
from pressure_sensor import PressureSensor

def main():
    pres_sensor = PressureSensor()
    log_path = "depth.txt"

    try:
        with open(log_path, "a") as f:  # append mode
            while True:
                depth = pres_sensor.get_depth()
                print(f"{depth}")
                f.write(f"{depth}\n")  # timestamp, depth
                f.flush()  # hemen yaz

    except KeyboardInterrupt:
        print("Program interrupted by user.")
    except Exception as e:
        print("Error:", e)
    finally:
        print("Exiting program.")
        # pres_sensor.close()  # eğer sensor kapatma gerekirse

if __name__ == "__main__":
    main()

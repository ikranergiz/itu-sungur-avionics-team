from pressure_sensor import PressureSensor

def main():

    pres_sensor = PressureSensor()

    try:
        while True:
            depth = pres_sensor.get_depth()
            print(f"Depth: {depth} m")

    except Exception as e:
        print(e)
        #pres_sensor.close()
    finally:
        print("Exiting program.")

if __name__ == "__main__":
    main()
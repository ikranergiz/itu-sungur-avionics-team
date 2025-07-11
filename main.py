import time
from maestro import Maestro
def main():
    maestro = Maestro("/dev/ttyAMA0", baud=9600)

    try:
        print("Servo hareket ediyor...")

        while True:
            maestro.set_target(0, 4000)  # ~1000 µs
            maestro.set_target(1, 4000)  # ~1000 µs
            time.sleep(1)
            maestro.set_target(0, 6000)  # ~1500 µs (orta)
            maestro.set_target(1, 6000)  # ~1500 µs (orta)
            time.sleep(1)
            maestro.set_target(0, 8000)  # ~2000 µs
            maestro.set_target(1, 8000)  # ~2000 µs
            time.sleep(1)


    except KeyboardInterrupt:
        print("Durduruldu.")
    finally:
        maestro.close()

main()

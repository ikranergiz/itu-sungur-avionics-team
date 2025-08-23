import time
import threading
from thruster import Thruster

def run_motor(thruster):
    try:
        for us in range(1350, 1500, thruster.ramp_step):
            print(us)
            thruster.set_us(us)
            time.sleep(thruster.ramp_dly)

        while thruster.running:
            thruster.set_us(1500)
            time.sleep(thruster.ramp_dly)

    except Exception as e:
        print("Motor thread error:", e)

def main():
    print("main started")
    try:
        while True:
            print("main loop running")
            depth = 0  # pressure_sensor.get_depth()
            time.sleep(1)
            
    except KeyboardInterrupt:
        print("KeyboardInterrupt: stopping...")
    except Exception as e:
        print(f"Exiting program... {e}")
    finally:
        print("Main loop exited.")

if __name__ == "__main__":
    thruster = Thruster(pin_channel=2, pwm_hz=50)
    print("Thruster initialized.")
    time.sleep(2)

    t1 = threading.Thread(target=run_motor, name='t1', args=(thruster,))
    t1.daemon = True
    t1.start()
    print("Motor thread started.")

    try:
        main()
    except KeyboardInterrupt:
        print("KeyboardInterrupt: stopping...")
        thruster.stop()

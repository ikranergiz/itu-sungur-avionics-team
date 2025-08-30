import time
import atexit
import sys
import signal
from rpi_hardware_pwm import HardwarePWM

class Thruster:
    def __init__(self, pin_channel=3, pwm_hz=50):
        self.motor = HardwarePWM(pwm_channel=pin_channel, hz=pwm_hz)
        self.motor.start(0)

            
        signal.signal(signal.SIGINT, self.clean_handler)
        signal.signal(signal.SIGTERM, self.clean_handler)
        atexit.register(self.close)

        self.min_us = 1000
        self.arm_us = 1506
        self.max_us = 2000
        self.ramp_step = 15
        self.ramp_dly = 0.2

        self.set_us(self.min_us)
        time.sleep(self.ramp_dly)

    def speed_to_pwm_us(self, speed):
        mid_us = self.arm_us
        pwm_range = (self.max_us - self.min_us) / 2
        pwm = mid_us + speed * pwm_range
        return max(self.min_us, min(self.max_us, pwm))

    def set_us(self, pwm_us):
        duty = pwm_us / 20000 * 100  # 20 ms = 50 Hz
        self.motor.change_duty_cycle(duty)

    def apply_speed(self, speed):
        pwm_us = self.speed_to_pwm_us(speed)
        self.set_us(pwm_us)

    def clean_handler(self, signum, frame):
        self.set_us(0)
        self.motor.stop()
        print("\nPWM stopped.")
        #sys.exit(0)

    def close(self):
        """Normal çıkış durumunda temizlik"""
        self.set_us(0)
        self.motor.stop()
        print("PWM stopped normally.")

    def test_motor(self):
        print("The signal is sending to the ESC.")
        self.set_us(self.min_us)
        time.sleep(3)

        print("Ramp is starting...")
        for us in range(1500, self.max_us + 1, self.ramp_step):
            self.set_us(us)
            time.sleep(self.ramp_dly)

        """time.sleep(10)

        print("Ramp is starting...")
        for us in range(self.max_us, 1500 - 1, -self.ramp_step):
            self.set_us(us)
            time.sleep(self.ramp_dly)"""


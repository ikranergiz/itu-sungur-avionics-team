from gpiozero import PWMOutputDevice, DigitalOutputDevice
import time

class DCMotor():

    def __init__(self, in1_pin, in2_pin, ena_pin):
        # Pin definitions
        self.in1 = DigitalOutputDevice(in1_pin)    # IN1
        self.in2 = DigitalOutputDevice(in2_pin)    # IN2
        self.ena = PWMOutputDevice(ena_pin)        # ENA (PWM output)

        self.ena.off()
        self.in1.off()
        self.in2.off()

    def forward(self, speed=0.5):
        """Rotate the motor forward."""
        self.in1.on()
        self.in2.off()
        self.ena.value = speed
        print("Motor is rotating forward...")

    def backward(self, speed=0.5):
        """Rotate the motor backward."""
        self.in1.off()
        self.in2.on()
        self.ena.value = speed
        print("Motor is rotating backward...")

    def stop(self):
        """Stop the motor."""
        self.ena.off()
        self.in1.off()
        self.in2.off()
        print("Motor stopped")

def main():
    # Define motor pins
    motor1 = DCMotor(in1_pin=5, in2_pin=6, ena_pin=12)
    motor2 = DCMotor(in1_pin=16, in2_pin=18, ena_pin=13)
    motor3 = DCMotor(in1_pin=20, in2_pin=21, ena_pin=17)
    motor4 = DCMotor(in1_pin=8, in2_pin=7, ena_pin=25)

    # Rotate motors forward
    motor1.forward(speed=0.5)
    motor2.forward(speed=0.5)
    motor3.forward(speed=0.5)
    motor4.forward(speed=0.5)

    time.sleep(3)  # Wait for 3 seconds

    # Stop the motors
    motor1.stop()
    motor2.stop()
    motor3.stop()
    motor4.stop()

if __name__ == "__main__":
    main()

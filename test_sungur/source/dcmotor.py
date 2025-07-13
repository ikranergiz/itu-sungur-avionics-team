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
    #Thanks to regulators and PWM multiplier 1 motor definition will rule 6 motors in the same way
    
    motors = DCMotor(in1_pin= 5 , in2_pin = 6 , ena_pin = 12)

    motors.forward(speed= 0.7)
    time.sleep(10)  # Wait for 10 seconds
    
    # Stop the motors
    motors.stop()

if __name__ == "__main__":
    main()
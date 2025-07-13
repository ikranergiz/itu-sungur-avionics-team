from gpiozero import PWMOutputDevice, DigitalOutputDevice

class GA12N20Controller():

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

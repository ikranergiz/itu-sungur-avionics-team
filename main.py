import L298_controller

try:
    if __name__ == "__main__":
        motor_ileri(in1, in2, motor1_pwm, 60, 2)
        motor_geri(in3, in4, motor2_pwm, 60, 2)
        motor_dur
        GPIO.cleanup()

except KeyboardInterrupt:
    print("motor durduruldu.")

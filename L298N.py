import RPi.GPIO as GPIO
import time

GPIO.setmode(GPIO.BCM)
GPIO.setwarnings(False)

ENA = 11
IN1 = 16
IN2 = 18

ENB = 12
IN3 = 19
IN4 = 13

GPIO.setup(IN1, GPIO.OUT)
GPIO.setup(IN2, GPIO.OUT)
GPIO.setup(ENA, GPIO.OUT)
GPIO.setup(IN3, GPIO.OUT)
GPIO.setup(IN4, GPIO.OUT)
GPIO.setup(ENB, GPIO.OUT)

GPIO.output(IN3, GPIO.LOW)
GPIO.output(IN4, GPIO.LOW)
GPIO.output(IN1, GPIO.LOW)
GPIO.output(IN2, GPIO.LOW)

p = GPIO.PWM(ENA, 1000)  # 1000 signals are sent every second
q = GPIO.PWM(ENB, 1000)
p.start(0)
q.start(0)

class L298N:
    def __init__(self):
        pass

    def forward(self,speed):
        GPIO.output(IN1, GPIO.HIGH)
        GPIO.output(IN2, GPIO.LOW)
        GPIO.output(IN3, GPIO.HIGH)
        GPIO.output(IN4, GPIO.LOW)
        p.ChangeDutyCycle(speed)
        q.ChangeDutyCycle(speed)

    def back(self, speed):
        GPIO.output(IN1, GPIO.LOW)
        GPIO.output(IN2, GPIO.HIGH)
        GPIO.output(IN3, GPIO.LOW)
        GPIO.output(IN4, GPIO.HIGH)
        p.ChangeDutyCycle(speed)
        q.ChangeDutyCycle(speed)

    def stop(self):
        GPIO.output(IN1, GPIO.LOW)
        GPIO.output(IN2, GPIO.LOW)
        GPIO.output(IN3, GPIO.LOW)
        GPIO.output(IN4, GPIO.LOW)
        p.ChangeDutyCycle(0)
        q.ChangeDutyCycle(0)

    def shutdown(self):
        GPIO.cleanup()
        print("GPIO temizlendi.")

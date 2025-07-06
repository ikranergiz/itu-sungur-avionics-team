import RPi.GPIO as GPIO
import time

GPIO.setmode(GPIO.BCM)
GPIO.setwarnings(False)

ENA = 17
IN1 = 23
IN2 = 12

ENB = 5
IN3 = 6
IN4 = 13

ENC = 16
IN5 = 20
IN6 = 21

END = 12
IN7 = 19
IN8 = 13

ENE = 25
IN9 = 19
IN10 = 26

ENF =
IN11 =
IN12 = 21

GPIO.setup(IN1, GPIO.OUT)
GPIO.setup(IN2, GPIO.OUT)
GPIO.setup(ENA, GPIO.OUT)
GPIO.setup(IN3, GPIO.OUT)
GPIO.setup(IN4, GPIO.OUT)
GPIO.setup(ENB, GPIO.OUT)
GPIO.setup(IN5, GPIO.OUT)

GPIO.setup(IN6, GPIO.OUT)
GPIO.setup(ENC, GPIO.OUT)
GPIO.setup(IN7, GPIO.OUT)
GPIO.setup(IN8, GPIO.OUT)
GPIO.setup(END, GPIO.OUT)

GPIO.setup(IN9, GPIO.OUT)
GPIO.setup(IN10, GPIO.OUT)
GPIO.setup(ENE, GPIO.OUT)
GPIO.setup(IN11, GPIO.OUT)
GPIO.setup(IN12, GPIO.OUT)
GPIO.setup(ENF, GPIO.OUT)

GPIO.output(IN1, GPIO.LOW)
GPIO.output(IN2, GPIO.LOW)
GPIO.output(IN3, GPIO.LOW)
GPIO.output(IN4, GPIO.LOW)
GPIO.output(IN5, GPIO.LOW)
GPIO.output(IN6, GPIO.LOW)
GPIO.output(IN7, GPIO.LOW)
GPIO.output(IN8, GPIO.LOW)
GPIO.output(IN9, GPIO.LOW)
GPIO.output(IN10, GPIO.LOW)
GPIO.output(IN11, GPIO.LOW)
GPIO.output(IN12, GPIO.LOW)

pwm1 = GPIO.PWM(ENA, 1000)
pwm2 = GPIO.PWM(ENB, 1000)
pwm3 = GPIO.PWM(ENC, 1000)
pwm4 = GPIO.PWM(END, 1000)
pwm5 = GPIO.PWM(ENE, 1000)
pwm6 = GPIO.PWM(ENF, 1000)

pwm1.start(0)
pwm2.start(0)
pwm3.start(0)
pwm4.start(0)
pwm5.start(0)
pwm6.start(0)

class L298N:
    def __init__(self):
        pass

    def forward(self,speed):
        GPIO.output(IN1, GPIO.HIGH)
        GPIO.output(IN2, GPIO.LOW)
        GPIO.output(IN3, GPIO.HIGH)
        GPIO.output(IN4, GPIO.LOW)
        GPIO.output(IN5, GPIO.HIGH)
        GPIO.output(IN6, GPIO.LOW)
        GPIO.output(IN7, GPIO.HIGH)
        GPIO.output(IN8, GPIO.LOW)
        GPIO.output(IN9, GPIO.HIGH)
        GPIO.output(IN10, GPIO.LOW)
        GPIO.output(IN11, GPIO.HIGH)
        GPIO.output(IN12, GPIO.LOW)
        pwm1.ChangeDutyCycle(speed)
        pwm2.ChangeDutyCycle(speed)
        pwm3.ChangeDutyCycle(speed)
        pwm4.ChangeDutyCycle(speed)
        pwm5.ChangeDutyCycle(speed)
        pwm6.ChangeDutyCycle(speed)

    def back(self, speed):
        GPIO.output(IN1, GPIO.LOW)
        GPIO.output(IN2, GPIO.HIGH)
        GPIO.output(IN3, GPIO.LOW)
        GPIO.output(IN4, GPIO.HIGH)
        GPIO.output(IN5, GPIO.LOW)
        GPIO.output(IN6, GPIO.HIGH)
        GPIO.output(IN7, GPIO.LOW)
        GPIO.output(IN8, GPIO.HIGH)
        GPIO.output(IN9, GPIO.LOW)
        GPIO.output(IN10, GPIO.HIGH)
        GPIO.output(IN11, GPIO.LOW)
        GPIO.output(IN12, GPIO.HIGH)

        pwm1.ChangeDutyCycle(speed)
        pwm2.ChangeDutyCycle(speed)
        pwm3.ChangeDutyCycle(speed)
        pwm4.ChangeDutyCycle(speed)
        pwm5.ChangeDutyCycle(speed)
        pwm6.ChangeDutyCycle(speed)

    def stop(self):
        GPIO.output(IN1, GPIO.LOW)
        GPIO.output(IN2, GPIO.LOW)
        GPIO.output(IN3, GPIO.LOW)
        GPIO.output(IN4, GPIO.LOW)
        GPIO.output(IN5, GPIO.LOW)
        GPIO.output(IN6, GPIO.LOW)
        GPIO.output(IN7, GPIO.LOW)
        GPIO.output(IN8, GPIO.LOW)
        GPIO.output(IN9, GPIO.LOW)
        GPIO.output(IN10, GPIO.LOW)
        GPIO.output(IN11, GPIO.LOW)
        GPIO.output(IN12, GPIO.LOW)
        pwm1.ChangeDutyCycle(0)
        pwm2.ChangeDutyCycle(0)
        pwm3.ChangeDutyCycle(0)
        pwm4.ChangeDutyCycle(0)
        pwm5.ChangeDutyCycle(0)
        pwm6.ChangeDutyCycle(0)

    def shutdown(self):
        GPIO.cleanup()
        print("GPIO temizlendi.")


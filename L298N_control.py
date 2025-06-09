import RPi.GPIO as GPIO
from time import sleep

GPIO.setwarnings(False)

# Sag Motor
in1 = 17
in2 = 27
en_a = 4 # PWM pini

# Sol Motor
in3 = 5
in4 = 6
en_b = 13 # PWM pini


GPIO.setmode(GPIO.BCM)
GPIO.setup(in1,GPIO.OUT)
GPIO.setup(in2,GPIO.OUT)
GPIO.setup(en_a,GPIO.OUT)

GPIO.setup(in3,GPIO.OUT)
GPIO.setup(in4,GPIO.OUT)
GPIO.setup(en_b,GPIO.OUT)

p=GPIO.PWM(en_b,100)
q=GPIO.PWM(en_a,100)
p.start(75)
q.start(75)


GPIO.output(in1,GPIO.LOW)
GPIO.output(in2,GPIO.LOW)
GPIO.output(in4,GPIO.LOW)
GPIO.output(in3,GPIO.LOW)

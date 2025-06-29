import RPi.GPIO as GPIO
from time import sleep

GPIO.setwarnings(False)
GPIO.setmode(GPIO.BCM)

# Sağ Motor (Şırınga 1)
in1 = 17
in2 = 27
en_a = 4  # PWM pini

# Sol Motor (Şırınga 2)
in3 = 5
in4 = 6
en_b = 13  # PWM pini

# Pinleri çıkış olarak ayarla
for pin in [in1, in2, en_a, in3, in4, en_b]:
    GPIO.setup(pin, GPIO.OUT)


# PWM başlat
motor1_pwm = GPIO.PWM(en_a, 100)
motor2_pwm = GPIO.PWM(en_b, 100)
motor1_pwm.start(75)
motor2_pwm.start(75)

def motor_ileri(in_1, in_2, pwm_obj, hiz):
    GPIO.output(in_1, GPIO.HIGH)
    GPIO.output(in_2, GPIO.LOW)
    pwm_obj.ChangeDutyCycle(hiz)

def motor_geri(in_1, in_2, pwm_obj, hiz):
    GPIO.output(in_1, GPIO.LOW)
    GPIO.output(in_2, GPIO.HIGH)
    pwm_obj.ChangeDutyCycle(hiz)

def motor_dur(in_1, in_2, pwm_obj):
    GPIO.output(in_1, GPIO.HIGH)
    GPIO.output(in_2, GPIO.LOW)
    for i in range(100, -1, -1):
        #pwmin ani 0'lanması sisteme zarar verebilir kademeli azaltmak daha güvenli
        pwm_obj.ChangeDutyCycle(i)
        sleep(0.01)
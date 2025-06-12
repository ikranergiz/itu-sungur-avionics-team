# 12V DC power , GNS -> raspberry GND
#ENA to GPIO 25 Raspberry Pi(PWM)
#IN1 to GPIO 23(direction)
#IN2 to GPIO 24(direction)

#OUT 1 and OUT 2 for motors


import Rpi.GPIO as GPIO
from time import sleep

in1 = 24
in2 = 23
en = 25
temp1=1

GPIO.setmode(GPIO.BCM) #Choosing pin numbers

#Configuring PIN setup

GPIO.setup(in1 , GPIO.OUT)
GPIO.setup(in2 , GPIO.OUT)
GPIO.setup(en , GPIO.OUT)

#At first , system will be off mode
GPIO.output(in1 , GPIO.LOW)
GPIO.output(in2 , GPIO.LOW)

#1000 Hz freqency for control
p = GPIO.PWM(en , 1000) #send en pin 1000Hz freqency signal
p.start(25) #start PWM signal 25 = Duty cycle ~ DC will work for %25 of period time
#Duty cyle signal increases -> DC speed increases

#current RPM = MAX_RPM * Duty Cycle/100
#1000 Hz == 1000 times opening on the pins per second ~> Duty cycle rate high signal


print("\n")
print("The default speed & direction of motor is LOW & Forward.....")

while(1):
    x = raw_input("Define direction-"forward" , "backward": ")   #user will define direction
    y = raw_input("Define speed-""low"",""medium"" , ""high"", ""stop"": ")
    
    if x == "forward":
        GPIO.output(in1 , GPIO.HIGH)
        GPIO.output(in2 , GPIO.LOW)
    elif x == "backward":
        GPIO.output(in1 , GPIO.LOW)
        GPIO.outpu(in2 , GPIO.HIGH)
    else:
        print("Not defined")

    if y=="stop":
        GPIO.cleanup()
        break
    elif y=="low":
        p.ChangeDutyCycle(15)
    elif y=="med":
        p.ChangeDutyCycle(50)
    elif y=="high":
        p.ChangeDutyCycle(80)
    else:
        print("Not defined")
    


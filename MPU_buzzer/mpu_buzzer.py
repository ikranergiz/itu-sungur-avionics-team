from gpiozero import Buzzer
from mpu6050 import mpu6050
import math
import time


mpu = mpu6050(0x68)
buzzer = Buzzer(15)

#constants

alpha = 0.98

pitch = 0.0


while True:

    Ax , Ay , Az = mpu.get_accel_data()
    print("Acc X : "+str(Ax))
    print("Acc Y : "+str(Ay))
    print("Acc Z : "+str(Az))
    print()
    
    Gx , Gy , Gz = mpu.get_gyro_data()
    print("Gyro X : "+str(Gx))
    print("Gyro Y : "+str(Gy))
    print("Gyro Z : "+str(Gz))
    print()
    print("-------------------------------")

 # 2) İvmeölçerden anlık pitch (radyan) hesapla
    #    burada X ekseni öne-arkaya eğimi, Y-Z bileşiğine göre
    pitch_acc = math.atan2(Ax, math.sqrt(Ay*Ay + Az*Az))

    # 3) Jiroskoptan entegrasyonla elde edeceğin pitch (radyan)
    pitch_gyro = math.radians(pitch) + math.radians(Gy)*0.01

    # 4) Complementary filter ile ikisini birleştir
    pitch = math.degrees(alpha * pitch_gyro + (1 - alpha) * pitch_acc)
    
    #pitch i dereceye  dönüştür
    pitch_deg = math.degrees(pitch)    
    
    print("\n" * 3)
    print(f"Pitch = {pitch_deg}")
    print("\n"*3)

    if pitch_deg >= 30:
        buzzer.on()
    else:
        buzzer.off()


    time.sleep(0.01)



#MPU6050 nin pinleri -> VCC ?? 3.3V 1 numara
#GND-GND
#SCL-SCL (GPIO 3) , SDA-SDA (GPIO 2)
#GND - 39 , 30 , 34 , 20 , 14 , 6
#Buzzere GPIO15 , GND-GND
#raspi-config arayüzünden I2C açılacak
#i2cdetect -y 1 bash ~ 68 de görünmesi lazım




#sudo apt install python3-smbus
#pip install mpu6050-raspberrypi
#nano mpu6050.py


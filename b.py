import pigpio
pi = pigpio.pi()

# PWM başlat
pi.hardware_PWM(18, 50, 500000)  # 50Hz, %50 duty


# PWM durdurmak için
pi.hardware_PWM(18, 0, 0)  # duty 0
pi.stop()  # pigpio daemon durdur
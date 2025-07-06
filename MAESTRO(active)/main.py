import maestro
from math import sin


maestro = Maestro(channels = (0 , 1 , 2 , 3))
angles = [0 , 0 , 0 , 0]
maestro.detach_all()

maestro.ramp([0, 45, 90, 135], duration=2.0,
             easing=lambda t: sin(t * 1.5708)) 



try:
    while True:
        channel = int(input("Enter channel"))
        angle = float(input("Enter angle"))
except KeyboardInterrupt:
    pass
finally:
    maestro.detach_all()

setpoint = int(135/2)
def set_roll(maestro, angle):
    # 0 - 2 - 4 - 5 
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, abs(maestro.max_angle - angle))
        maestro.set_angle(5, abs(maestro.max_angle - angle))
    else:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, angle)

def set_pitch(maestro, angle):
    # 2 - 5
    dist = abs(setpoint - angle)

    if angle > 0:
        maestro.set_angle(2, abs(135 - angle))
        maestro.set_angle(5, angle)

    else:
        angle = abs(angle)
        maestro.set_angle(2, angle)
        maestro.set_angle(5, abs(135 - angle))

def set_yaw(maestro, angle):
    # 0 - 4
    setpoint = int(135/2)
    dist = abs(setpoint - angle)

    if angle < 0:
        angle = abs(angle)

        maestro.set_angle(0, abs(135 - angle))
        maestro.set_angle(4, angle)

    else:
        angle = abs(angle)

        maestro.set_angle(0, angle)
        maestro.set_angle(4, abs(135 - angle))

        



def set_roll(maestro, angle):
    # 0 - 2- 4-5 
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, angle)
    else:
        maestro.set_angle(2, abs(160 - angle))
        maestro.set_angle(5, abs(160 - angle))


def set_pitch(maestro, angle):
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, abs(160 - angle))
    else:
        maestro.set_angle(2, abs(160 - angle))
        maestro.set_angle(5, angle)

def set_yaw(maestro, angle):
    # 0 - 4
    if angle > 0:
        maestro.set_angle(0, angle)
        maestro.set_angle(4, abs(160 - angle))
    else:
        maestro.set_angle(0, abs(160 - angle))
        maestro.set_angle(4, angle)




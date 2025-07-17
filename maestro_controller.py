def set_pitch(maestro, angle):
    # 0 - 2- 4-5 
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, angle)
    else:
        curr_angle = maestro.get_position(2) + angle

        maestro.set_angle(2, angle)
        maestro.set_angle(5, angle)

def set_roll(maestro, angle):
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, -angle)
    else:
        curr_angle = maestro.get_position(2) + angle
        maestro.set_angle(2, angle)
        maestro.set_angle(5, -angle)

def set_yaw(maestro, angle):
    # 0 - 4
    if angle > 0:
        maestro.set_angle(0, angle)
        maestro.set_angle(4, angle)
    else:
        curr_angle = maestro.get_position(4) + angle
        maestro.set_angle(0, -angle)
        maestro.set_angle(4, -angle)



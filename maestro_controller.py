# 0 - 2 - 4 - 5 channels are set.
def set_roll(maestro, angle):
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, abs(maestro.max_angle - angle))
        maestro.set_angle(5, abs(maestro.max_angle - angle))
    else:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, angle)

def set_pitch(maestro, angle):
    # 2 - 5
    if angle > 0:
        maestro.set_angle(2, angle)
        maestro.set_angle(5, abs(maestro.max_angle  - angle))
    else:
        maestro.set_angle(2, abs(maestro.max_angle  - angle))
        maestro.set_angle(5, angle)

def set_yaw(maestro, angle):
    # 0 - 4
    if angle > 0:
        maestro.set_angle(0, angle)
        maestro.set_angle(4, abs(maestro.max_angle  - angle))
    else:
        maestro.set_angle(0, abs(maestro.max_angle  - angle))
        maestro.set_angle(4, angle)



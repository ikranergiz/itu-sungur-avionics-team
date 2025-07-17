def set_roll(maestro, angle):
    # 0 - 2- 4-5 
    # 2 - 5
    maestro.set_angle(2, angle)
    maestro.set_angle(5, angle)

def set_pitch(maestro, angle):
    # 2 - 5
    maestro.set_angle(2, angle)
    maestro.set_angle(5, abs(180 - angle))

def set_yaw(maestro, angle):
    # 0 - 4
    maestro.set_angle(0, angle)
    maestro.set_angle(4, abs(180 - angle))



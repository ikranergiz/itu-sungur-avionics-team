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
    setpoint = int(135/2)
    dist = abs(setpoint - angle)

    if angle > 0:
        """if angle < setpoint:  
            angle2 = (setpoint + dist)
        else:
            angle2 = (setpoint - dist)"""

        maestro.set_angle(2, abs(135 - angle))
        maestro.set_angle(5, angle)
        #print(angle, abs(135 - angle), dist)

    else:
        """angle = abs(angle)
        dist = abs(setpoint - angle)

        if angle < setpoint:  
            angle2 = (setpoint + dist)
        else:
            angle2 = (setpoint - dist)"""
        angle = abs(angle)
        maestro.set_angle(2, angle)
        maestro.set_angle(5, abs(135 - angle))

        #print("angles:", abs(135 - angle), angle, dist)

def set_yaw(maestro, angle):
    # 0 - 4
    setpoint = int(135/2)
    dist = abs(setpoint - angle)

    if angle > 0:
        """if angle < setpoint:  
            angle2 = (setpoint + dist)
        else:
            angle2 = (setpoint - dist)"""

        maestro.set_angle(0, angle)
        maestro.set_angle(4, abs(135 - angle))
        #print("angles:", angle, angle2, dist)

    else:
        angle = abs(angle)
        """dist = abs(setpoint - angle)

        if angle < setpoint:  
            angle2 = (setpoint + dist)
        else:
            angle2 = (setpoint - dist)"""

        maestro.set_angle(0, abs(135 - angle))
        maestro.set_angle(4, angle)

        #print(angle2, angle, dist)




def set_roll(maestro, angle):
    # 0 - 2- 4-5 
    # 2 - 5
    if angle > 0:
        clamped_angle = min(max(maestro.min_angle, abs(maestro.max_angle - angle)), maestro.max_angle)

        maestro.set_angle(2, clamped_angle)
        maestro.set_angle(5, clamped_angle)
    else:
        clamped_angle = min(max(maestro.min_angle, angle), maestro.max_angle)

        maestro.set_angle(2, clamped_angle)
        maestro.set_angle(5, clamped_angle)

def set_pitch(maestro, angle):
    # 2 - 5
    if angle > 0:
        clamped_angle = min(max(maestro.min_angle, angle), maestro.max_angle)
        maestro.set_angle(2, clamped_angle)

        clamped_angle = min(max(maestro.min_angle, abs(maestro.max_angle  - angle)), maestro.max_angle)
        maestro.set_angle(5, clamped_angle)
    else:
        clamped_angle = min(max(maestro.min_angle, abs(maestro.max_angle  - angle)), maestro.max_angle)
        maestro.set_angle(2, clamped_angle)

        clamped_angle = min(max(maestro.min_angle, angle), maestro.max_angle)
        maestro.set_angle(5, clamped_angle)

def set_yaw(maestro, angle):
    # 0 - 4
    if angle > 0:
        maestro.set_angle(0, angle)
        maestro.set_angle(4, abs(maestro.max_angle  - angle))
    else:
        maestro.set_angle(0, abs(maestro.max_angle  - angle))
        maestro.set_angle(4, angle)




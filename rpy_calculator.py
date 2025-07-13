import math

RAD_TO_DEG = 180 / math.pi

def get_accel_angles(ax, ay, az):
    """
    Calculate roll (phi) and pitch (theta) from accelerometer data.
    Inputs: ax, ay, az = acceleration components
    Returns: (phi, theta) in radians
    """
    phi = math.atan2(ay, az)  # roll
    theta = math.atan2(-ax, math.sqrt(ay*ay + az*az))  # pitch
    return phi, theta

def get_gyro_rates(gx, gy, gz, phi, theta):
    """
    Calculate roll rate (phi_dot) and pitch rate (theta_dot) from gyro data.
    Inputs:
      gx, gy, gz = gyro angular velocities (rad/s)
      phi, theta = roll and pitch angles (radians)
    Returns:
      phi_dot, theta_dot (rad/s)
    """
    phi_dot = gx + math.tan(theta) * (gy * math.sin(phi) + gz * math.cos(phi))
    theta_dot = gy * math.cos(phi) - gz * math.sin(phi)
    return phi_dot, theta_dot

def get_yaw(mag_x, mag_y):
    """
    Calculate yaw angle (azimuth) in degrees from magnetometer data.
    Inputs: mag_x, mag_y - magnetic field components
    Returns: yaw angle in degrees (0-360)
    """
    yaw_rad = math.atan2(-mag_y, mag_x)
    yaw_deg = math.degrees(yaw_rad)
    if yaw_deg < 0:
        yaw_deg += 360  # açı 0-360 aralığında olsun
    return yaw_deg

def rad_to_deg(rad):
    return rad * RAD_TO_DEG

def deg_to_rad(deg):
    return deg / RAD_TO_DEG

import math
import numpy as np

RAD_TO_DEG = 180 / math.pi

def get_accel_angles(a):
    """
    Calculate roll (phi) and pitch (theta) from accelerometer data.
    Inputs: ax, ay, az = acceleration components
    Returns: (phi, theta) in radians
    """
    ax, ay, az = a
    phi = math.atan2(ay, az)  # roll
    theta = math.atan2(-ax, math.sqrt(ay*ay + az*az))  # pitch
    return phi, theta

def get_gyro_rates(g, phi, theta):
    """
    Calculate roll rate (phi_dot) and pitch rate (theta_dot) from gyro data.
    Inputs:
      gx, gy, gz = gyro angular velocities (rad/s)
      phi, theta = roll and pitch angles (radians)
    Returns:
      phi_dot, theta_dot (rad/s)
    """
    gx, gy, gz = g
    phi_dot = np.radians(gx + math.tan(theta) * (gy * math.sin(phi) + gz * math.cos(phi)))
    theta_dot = np.radians(gy * math.cos(phi) - gz * math.sin(phi))
   
    return phi_dot, theta_dot

def get_mag_angles(m, theta, phi):
    """
    Calculate yaw angle (azimuth) in degrees from magnetometer data.
    Inputs: mag_x, mag_y - magnetic field components
    Returns: yaw angle in degrees (0-360)
    """
    mx, my, mz = m
    mag_x = mx * math.cos(theta) + mz * math.sin(theta)
    mag_y = mx * math.sin(phi) * math.sin(theta) + my * math.cos(phi) - mz * math.sin(phi) * math.cos(theta)
    compHeading = math.degrees(math.atan2(mag_y, mag_x))
    
    return compHeading


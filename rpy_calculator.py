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

def get_mag_angles(m, pitch, roll):
    """
    Calculate yaw angle (azimuth) in degrees from magnetometer data.
    Inputs: mag_x, mag_y - magnetic field components
    Returns: yaw angle in degrees (0-360)
    """
    mx, my, mz = m

     # Step 1: Apply pitch rotation
    cos_pitch = np.cos(pitch)
    sin_pitch = np.sin(pitch)

    mx_pitched = mx * cos_pitch + mz * sin_pitch
    mz_pitched = -mx * sin_pitch + mz * cos_pitch
    
    # Step 2: Apply roll rotation
    cos_roll = np.cos(roll)
    sin_roll = np.sin(roll)
    mx_rolled = mx_pitched * cos_roll - my * sin_roll
    my_rolled = mx_pitched * sin_roll + my * cos_roll
    
    # Step 3: Compute yaw (arctan2 returns angle in radians)
    yaw_rad = np.arctan2(my_rolled, mx_rolled)
    yaw_deg = np.degrees(yaw_rad) % 360  # Convert to degrees and wrap to 0–360
    
    return yaw_rad, yaw_deg
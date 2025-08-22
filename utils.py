import os
import math
import numpy as np
from datetime import datetime
from scipy.integrate import cumulative_trapezoid

import numpy as np
from scipy.signal import butter, sosfilt, sosfilt_zi

from filterpy.kalman import KalmanFilter
from filterpy.common import Q_discrete_white_noise

RAD_TO_DEG = 180 / math.pi

DEPTH_TOLERANCE = 0.1
SERVO_MIN, SERVO_MAX = 83, 53
THRUSTER_MIN, THRUSTER_MAX = 1350, 1400
np.set_printoptions(precision=4, suppress=True)

ax_local_list = []
ay_local_list = []
az_local_list = []

position_local = np.zeros(3)

fs = 30.0
cutoff = 5.0   # 1–5 Hz arası çoğu yürüyüş/hareket için iyi
order = 4

# Stabilite için sos (second-order sections)
sos = butter(order, cutoff/(0.5*fs), btype='low', output='sos')

# X, Y, Z için ayrı state tut (tek eksen kullanıyorsan tek zi yeter)
zi_x = sosfilt_zi(sos)
zi_y = sosfilt_zi(sos)
zi_z = sosfilt_zi(sos)

def lp_step(x, zi, sos):
  # tek bir örneği filtrele
  y, zi = sosfilt(sos, [x], zi=zi)
  return float(y[0]), zi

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
  
  return yaw_rad

def get_log_file():
  now = datetime.now()
  date_str = now.strftime("%Y-%m-%d")
  time_str = now.strftime("%H-%M-%S")

  log_dir = os.path.join("logs", date_str)
  os.makedirs(log_dir, exist_ok=True)

  log_path = os.path.join(log_dir, f"log_{time_str}.csv")
  return log_path

def get_local_velocities_and_positions(a_local, gravity, R, dt):

  #print(f"a_local: {a_local[0]:.5f}, {a_local[1]:.5f}, {a_local[2]:.5f}")

  ax_local_list.append(float(a_local[0]))
  ay_local_list.append(float(a_local[1]))
  az_local_list.append(float(a_local[2] - gravity))

  # Calculate local velocities using local acceleration lists
  vx_local_list = cumulative_trapezoid(ax_local_list, dx=dt, initial=0)
  vy_local_list = cumulative_trapezoid(ay_local_list, dx=dt, initial=0)
  vz_local_list = cumulative_trapezoid(az_local_list, dx=dt, initial=0)

  # Get local velocities
  v_local = np.array((vx_local_list[-1], vy_local_list[-1], vz_local_list[-1]))
  #print(f"v_local: {v_local[0]:.5f}, {v_local[1]:.5f}, {v_local[2]:.5f}")
  # Find the current position of the AUV using local velocity lists
  x_local_list = cumulative_trapezoid(y=vx_local_list, dx=dt, initial=0)
  y_local_list = cumulative_trapezoid(y=vy_local_list, dx=dt, initial=0)
  z_local_list = cumulative_trapezoid(y=vz_local_list, dx=dt, initial=0)

  # Get the local position of the AUV   
  position_local[0] += x_local_list[-1]
  position_local[1] += y_local_list[-1]
  position_local[2] += z_local_list[-1]

  #print(f"position_local: {position_local[0]:.5f}, {position_local[1]:.5f}, {position_local[2]:.5f}")
  
  v_global = R @ v_local
  p_global = R @ position_local

  #print(f"p_global: {p_global[0]:.5f}, {p_global[1]:.5f}, {p_global[2]:.5f}")
  #print(f"v_global: {v_global[0]:.5f}, {v_global[1]:.5f}, {v_global[2]:.5f}")
  #print("-" * 30)

  return v_local, v_global, p_global

def get_rotation_matrix(phi_local, theta_local, psi_local):

  Rx = np.array([
      [1, 0, 0],
      [0, np.cos(phi_local), -np.sin(phi_local)],
      [0, np.sin(phi_local), np.cos(phi_local)]
  ])

  Ry = np.array([
      [np.cos(theta_local), 0, np.sin(theta_local)],
      [0, 1, 0],
      [-np.sin(theta_local), 0, np.cos(theta_local)]
  ])

  Rz = np.array([
      [np.cos(psi_local), -np.sin(psi_local), 0],
      [np.sin(psi_local), np.cos(psi_local), 0],
      [0, 0, 1]
  ])

  R = Rz @ Ry @ Rx
  return R

def get_filtered_data(a_raw, g_raw, m_raw):
  global zi_x, zi_y, zi_z

  ax, zi_x = lp_step(a_raw[0], zi_x, sos)
  ay, zi_y = lp_step(a_raw[1], zi_y, sos)
  az, zi_z = lp_step(a_raw[2] - 9.81, zi_z, sos)

  gx, zi_x = lp_step(g_raw[0], zi_x, sos)
  gy, zi_y = lp_step(g_raw[1], zi_y, sos)
  gz, zi_z = lp_step(g_raw[2] - 9.81, zi_z, sos)

  mx, zi_x = lp_step(g_raw[0], zi_x, sos)
  my, zi_y = lp_step(g_raw[1], zi_y, sos)
  mz, zi_z = lp_step(g_raw[2] - 9.81, zi_z, sos)

  a_local = (ax, ay, az)
  g_local = (gx, gy, gz)
  m_local = (mx, my, mz)

  return a_local, g_local, m_local

def get_kalman_accel():
  kf = KalmanFilter(dim_x=2, dim_z=1)

  # Başlangıç state'i (konum=0, hız=0)
  kf.x = np.array([[0.], 
                  [0.]])

  # State transition matrix (F)
  dt = 0.01  # örnekleme periyodu (saniye)
  kf.F = np.array([[1., dt],
                  [0., 1.]])

  # Measurement function (H) - ölçüm ivme olduğu için hızı etkiler
  kf.H = np.array([[0., 1.]])  # z = a = dv/dt

  # Covariance matrix (P) - başlangıç belirsizliği
  kf.P = np.diag([0.1, 0.1])

  # Measurement noise (R) - ivme ölçüm gürültüsü
  kf.R = np.array([[0.1]])  # ivme sensör gürültü varyansı

  # Process noise (Q) - sistem dinamiği gürültüsü
  kf.Q = Q_discrete_white_noise(dim=2, dt=dt, var=0.01)

  return kf

def get_kalman_pitch():
  kf = KalmanFilter(dim_x=2, dim_z=2)

  kf.x = np.array([[0.],
                  [0.]])       # initial state (location and velocity)

  dt = 0.01
  kf.F = np.array([[1., dt],
                  [0.,1.]])    # state transition matrix

  kf.H = np.array([[1., 0.],      # measure angle from accel
                [0., 1.]])     # measure gyro angular rate
  kf.P *= 1000.                 # covariance matrix
  kf.R = np.diag([0.5, 0.1])      # measurement noise: tune this!
  kf.Q = Q_discrete_white_noise(dim=2, dt=dt, var=0.1) # process uncertainty

  return kf

import os
from datetime import datetime

class LowPassFilter:
  def __init__(self, cutoff, fs):
    # alpha katsayısını hesapla (0 < alpha < 1)
    rc = 1.0 / (2 * 3.1416 * cutoff)
    dt = 1.0 / fs
    self.alpha = dt / (rc + dt)
    self.y = 0.0  # başlangıç çıkış değeri

  def step(self, x):
    # y[n] = y[n-1] + alpha * (x[n] - y[n-1])
    self.y = self.y + self.alpha * (x - self.y)
    return self.y

SERVO_MIN, SERVO_MAX = 0, 130
THRUSTER_MIN, THRUSTER_MAX = 1200, 1320

def get_log_file():
  now = datetime.now()
  date_str = now.strftime("%Y-%m-%d")
  time_str = now.strftime("%H-%M-%S")

  log_dir = os.path.join("logs", date_str)
  os.makedirs(log_dir, exist_ok=True)

  log_path = os.path.join(log_dir, f"log_{time_str}.csv")
  return log_path

  
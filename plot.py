import os
import pandas
import matplotlib.pyplot as plt

log = "log_17-43-23.csv"
log_file = os.path.join("/home/sungur/new/logs/2025-07-22", log)

data = pandas.read_csv(log_file)


plt.figure(figsize=(15,8))

plt.plot(data['theta'], label='theta')
plt.plot(data['pitch_out'], label='pitch_out')
#plt.plot(data['pitch_out'], label='pitch_out')
plt.xlabel("Index")
plt.ylabel("Value")
plt.title("Theta ve Pitch Output")
plt.legend()
plt.grid(True)
plt.ylim(-90, 90)

# Grafik görselini kaydet
plt.savefig(f"{log}.png")  # Örneğin: log_17-02-45.png
plt.close()

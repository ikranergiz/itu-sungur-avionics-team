import os
import glob
from datetime import datetime
import pandas as pd 
import matplotlib.pyplot as plt

log_folder = "/home/sungur/sara/logs"
def main():
    now = datetime.now()
    date_str = now.strftime("%Y-%m-%d")

    log_path = os.path.join(log_folder, date_str)
    files = glob.glob(os.path.join(log_path, "*.csv"))
    files.sort()

    df = pd.read_csv(files[-1])
    df = df[20:]
    #plt.plot(df.index, df['pitch_out'], color="r", label="Pitch Output")
    plt.plot(df.index, df['theta'], color="b", label="Theta")
    plt.plot(df.index, df['pitch'], color="g", label="KFTheta")

    plt.legend()
    plt.savefig("pitch.png")

    plt.clf()

    plt.plot(df.index, df['ax'], color="r", label="ax")
    plt.plot(df.index, df['ax_r'], color="b", label="ax")

    plt.legend()
    plt.savefig("ax.png")

    plt.clf()

    plt.plot(df.index, df['ay'], color="r", label="ay")
    plt.plot(df.index, df['ay_r'], color="b", label="ay_raw")

    plt.legend()
    plt.savefig("ay.png")

    plt.clf()


    plt.plot(df.index, df['az'] - 9.81, color="r", label="az")
    plt.plot(df.index, df['az_r'], color="b", label="az_raw")

    plt.legend()
    plt.savefig("az.png")

    plt.clf()

    plt.plot(df.index, df['pitch_out'], color="r", label="pitch_out")
    plt.plot(df.index, df['pitch'], color="b", label="pitch")

    plt.legend()
    plt.savefig("pitch_out.png")

    plt.clf()

    plt.plot(df.index, df['servo_angle'], color="r", label="pitch_out")
    plt.plot(df.index, df['pitch'], color="b", label="theta")

    plt.legend()
    plt.savefig("servo.png")

    print("Completed.")

if __name__ == "__main__":
    main()
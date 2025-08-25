import os
import glob
from datetime import datetime
import pandas as pd 
import matplotlib.pyplot as plt

log_folder = "/home/sungur/sara/logs"

def plot_and_save(df, cols, filename, labels=None, colors=None):
    
    if labels is None:
        labels = cols
    if colors is None:
        colors = [None] * len(cols)
    
    for col, label, color in zip(cols, labels, colors):
        plt.plot(df.index, df[col], color=color, label=label)
    
    plt.legend()
    plt.savefig(filename)
    plt.clf()

def main():
    now = datetime.now()
    date_str = now.strftime("%Y-%m-%d")

    log_path = os.path.join(log_folder, date_str)
    files = glob.glob(os.path.join(log_path, "*.csv"))
    files.sort()

    df = pd.read_csv(files[-1])
    print(files[-1])
    

    # Velocity grafiği
    plot_and_save(
        df, 
        cols=["velocity"], 
        filename="velocity.png", 
        labels=["theta"], 
        colors=["b"]
    )

    # Velocity grafiği
    plot_and_save(
        df, 
        cols=["ax"], 
        filename="ax.png", 
        labels=["ax"], 
        colors=["b"]
    )

    # Velocity grafiği
    plot_and_save(
        df, 
        cols=["pitch"], 
        filename="pitch.png", 
        labels=["pitch"], 
        colors=["b"]
    )

    # position grafiği
    plot_and_save(
        df, 
        cols=["total_position_x"], 
        filename="total_position_x.png", 
        labels=["total_position_x"], 
        colors=["b"]
    )

    # position grafiği
    plot_and_save(
        df, 
        cols=["servo_yaw"], 
        filename="servo_yaw.png", 
        labels=["servo_yaw"], 
        colors=["b"]
    )

    # depth grafiği
    """plot_and_save(
        df, 
        cols=["depth"], 
        filename="depth.png", 
        labels=["depth"], 
        colors=["b"]
    )"""

    # target_depth grafiği
    """plot_and_save(
        df, 
        cols=["target_depth"], 
        filename="target_depth.png", 
        labels=["target_depth"], 
        colors=["b"]
    )"""

    # target_velocity grafiği
    """plot_and_save(
        df, 
        cols=["target_velocity"], 
        filename="target_velocity.png", 
        labels=["target_velocity"], 
        colors=["b"]
    )"""

    # target_yaw grafiği
    plot_and_save(
        df, 
        cols=["target_yaw"], 
        filename="target_yaw.png", 
        labels=["target_yaw"], 
        colors=["b"]
    )

    # pitch_out grafiği
    """plot_and_save(
        df, 
        cols=["pitch_out"], 
        filename="pitch_out.png", 
        labels=["pitch_out"], 
        colors=["b"]
    )"""

    # yaw_out grafiği
    plot_and_save(
        df, 
        cols=["yaw_out"], 
        filename="yaw_out.png", 
        labels=["yaw_out"], 
        colors=["b"]
    )

    # depth_out grafiği
    """plot_and_save(
        df, 
        cols=["depth_out"], 
        filename="depth_out.png", 
        labels=["depth_out"], 
        colors=["b"]
    )"""

    # velocity_out grafiği
    """plot_and_save(
        df, 
        cols=["velocity_out"], 
        filename="velocity_out.png", 
        labels=["velocity_out"], 
        colors=["b"]
    )"""

    print("Completed.")

if __name__ == "__main__":
    main()
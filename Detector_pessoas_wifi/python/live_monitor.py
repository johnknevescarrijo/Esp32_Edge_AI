import argparse
from collections import deque

import matplotlib.pyplot as plt
import serial

from logger import parse_line


def main():
    p = argparse.ArgumentParser(description="Dashboard em tempo real")
    p.add_argument("--port", required=True)
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--window", type=int, default=300)
    args = p.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=1)

    ts     = deque(maxlen=args.window)
    energy = deque(maxlen=args.window)
    mean   = deque(maxlen=args.window)
    motion = deque(maxlen=args.window)

    plt.ion()
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 6))
    (line_e,) = ax1.plot([], [], label="energy")
    (line_m,) = ax1.plot([], [], label="mean")
    (line_r,) = ax2.plot([], [], label="rssi", color="green")
    (line_m2,) = ax2.plot([], [], label="motion", color="red")
    ax1.set_ylabel("energia"); ax1.legend()
    ax2.set_ylabel("rssis / motion"); ax2.legend()
    ax1.set_title("Wifi Motion Detector - Live Monitor")

    n = 0
    try:
        while True:
            line = ser.readline().decode(errors="ignore")
            if not line:
                continue
            row = parse_line(line)
            if row is None:
                continue
            n += 1
            ts.append(n)
            energy.append(row["energy"])
            mean.append(row["energy_mean"])
            motion.append(row["motion"] * 100)
            motion_val = row["motion"] * 100

            line_e.set_data(ts, energy)
            line_m.set_data(ts, mean)
            line_r.set_data([ts[-1]], [row["rssi"]])
            line_m2.set_data(ts, motion)

            ax1.relim(); ax1.autoscale_view()
            ax2.relim(); ax2.autoscale_view()
            ax1.set_xlim(max(0, n - args.window), n)
            ax2.set_xlim(max(0, n - args.window), n)
            ax2.set_ylim(-90, 110)
            fig.canvas.draw()
            fig.canvas.flush_events()
    except KeyboardInterrupt:
        plt.close()


if __name__ == "__main__":
    main()

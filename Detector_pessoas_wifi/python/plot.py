import argparse
from collections import deque

import matplotlib.pyplot as plt
import serial

from logger import parse_line


def main():
    p = argparse.ArgumentParser(description="Plot ao vivo da energia CSI")
    p.add_argument("--port", required=True)
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--window", type=int, default=200, help="Numero de amostras no grafico")
    args = p.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=1)

    energy = deque(maxlen=args.window)
    mean   = deque(maxlen=args.window)
    motion = deque(maxlen=args.window)

    plt.ion()
    fig, ax = plt.subplots()
    line_e,   = ax.plot([], [], label="energy")
    line_m,   = ax.plot([], [], label="energy_mean")
    line_mot, = ax.plot([], [], label="motion", linestyle=":")
    ax.set_xlabel("amostras")
    ax.set_ylabel("energia")
    ax.legend()
    ax.set_title("WiFi CSI - Energia / Movimento")

    try:
        while True:
            line = ser.readline().decode(errors="ignore")
            if not line:
                continue
            row = parse_line(line)
            if row is None:
                continue
            energy.append(row["energy"])
            mean.append(row["energy_mean"])
            motion.append(row["motion"] * (max(energy) if energy else 1))

            line_e.set_data(range(len(energy)), energy)
            line_m.set_data(range(len(mean)),   mean)
            line_mot.set_data(range(len(motion)), motion)

            ax.relim()
            ax.autoscale_view()
            ax.set_xlim(0, max(len(energy), 1))
            fig.canvas.draw()
            fig.canvas.flush_events()
    except KeyboardInterrupt:
        plt.close()


if __name__ == "__main__":
    main()

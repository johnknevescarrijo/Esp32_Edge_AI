import argparse
import csv
import os
import sys
import time
from datetime import datetime

import serial


def parse_line(line: str):
    parts = line.strip().split(",")
    if len(parts) < 5:
        return None
    try:
        return {
            "timestamp":   int(parts[0]),
            "rssi":        int(parts[1]),
            "energy":      float(parts[2]),
            "energy_mean": float(parts[3]),
            "motion":      int(parts[4]),
        }
    except ValueError:
        return None


def main():
    p = argparse.ArgumentParser(description="Logger serial -> CSV")
    p.add_argument("--port", required=True, help="Porta serial (ex: /dev/ttyUSB0)")
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--out", default=None,
                   help="Arquivo CSV. Default: datasets/log_<timestamp>.csv")
    args = p.parse_args()

    if args.out is None:
        os.makedirs("datasets", exist_ok=True)
        ts = datetime.now().strftime("%Y%m%d_%H%M%S")
        args.out = os.path.join("datasets", f"log_{ts}.csv")

    ser = serial.Serial(args.port, args.baud, timeout=1)
    with open(args.out, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["timestamp", "rssi", "energy", "energy_mean", "motion"])
        f.flush()
        print(f"[logger] gravando em {args.out}  (Ctrl+C para parar)")
        try:
            while True:
                line = ser.readline().decode(errors="ignore")
                if not line:
                    continue
                row = parse_line(line)
                if row is None:
                    continue
                writer.writerow([row["timestamp"], row["rssi"],
                                 row["energy"], row["energy_mean"], row["motion"]])
                f.flush()
        except KeyboardInterrupt:
            print("\n[logger] encerrado")


if __name__ == "__main__":
    main()

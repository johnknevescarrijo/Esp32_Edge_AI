import argparse
import csv
import glob
import os

import numpy as np
import pandas as pd


def load_csv(path: str) -> pd.DataFrame:
    return pd.read_csv(path)


def load_dir(directory: str) -> pd.DataFrame:
    files = sorted(glob.glob(os.path.join(directory, "*.csv")))
    if not files:
        raise SystemExit(f"nenhum CSV em {directory}")
    return pd.concat((load_csv(f) for f in files), ignore_index=True)


def build_windows(df: pd.DataFrame, window: int, stride: int, label_col: str = "motion"):
    n = len(df)
    if n < window:
        return None, None

    X, y = [], []
    for start in range(0, n - window + 1, stride):
        chunk = df.iloc[start:start + window]
        feats = engineer(chunk)
        X.append(feats)
        y.append(int(chunk[label_col].mode().iloc[0]))
    return np.array(X), np.array(y)


def engineer(chunk: pd.DataFrame) -> np.ndarray:
    e = chunk["energy"].to_numpy()
    m = chunk["energy_mean"].to_numpy()
    feats = [
        e.mean(), e.std(), e.min(), e.max(), np.median(e),
        m.mean(), m.std(),
        chunk["rssi"].mean(),
        chunk["motion"].sum() / len(chunk),
    ]
    return np.array(feats, dtype=np.float32)


def main():
    p = argparse.ArgumentParser(description="Gera dataset janelado para IA")
    p.add_argument("--input",  required=True, help="CSV ou diretorio com CSVs")
    p.add_argument("--out",    default="datasets/dataset.npz")
    p.add_argument("--window", type=int, default=16)
    p.add_argument("--stride", type=int, default=8)
    args = p.parse_args()

    if os.path.isdir(args.input):
        df = load_dir(args.input)
    else:
        df = load_csv(args.input)

    X, y = build_windows(df, args.window, args.stride)
    if X is None:
        raise SystemExit("dados insuficientes para janelar")

    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    np.savez(args.out, X=X, y=y)
    print(f"[dataset] {X.shape[0]} amostras -> {args.out}")


if __name__ == "__main__":
    main()

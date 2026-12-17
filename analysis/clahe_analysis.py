#!/usr/bin/env python3
"""Batch comparison of raw images and CLAHE-enhanced images.

The default CLAHE settings are starting values only. Match the original
Google Colab notebook before claiming exact reproduction of report values.
"""
from pathlib import Path
import argparse
import cv2
import numpy as np
import pandas as pd

VALID_EXT = {'.png', '.jpg', '.jpeg', '.bmp', '.tif', '.tiff'}

def read_gray(path: Path):
    image = cv2.imread(str(path), cv2.IMREAD_UNCHANGED)
    if image is None:
        raise ValueError(f"Cannot read image: {path}")
    if image.ndim == 2:
        return image
    if image.shape[2] == 4:
        image = cv2.cvtColor(image, cv2.COLOR_BGRA2BGR)
    return cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--input', default='data/raw', help='Folder containing 5cm/10cm/15cm subfolders')
    parser.add_argument('--output', default='data/processed')
    parser.add_argument('--clip-limit', type=float, default=2.0)
    parser.add_argument('--tile-grid-size', type=int, default=8)
    args = parser.parse_args()
    input_dir, output_dir = Path(args.input), Path(args.output)
    if not input_dir.exists():
        raise SystemExit(f'Input folder does not exist: {input_dir}')
    output_dir.mkdir(parents=True, exist_ok=True)
    clahe = cv2.createCLAHE(clipLimit=args.clip_limit,
                            tileGridSize=(args.tile_grid_size, args.tile_grid_size))
    records = []
    for distance_dir in sorted(p for p in input_dir.iterdir() if p.is_dir()):
        for image_path in sorted(p for p in distance_dir.iterdir() if p.suffix.lower() in VALID_EXT):
            raw = read_gray(image_path)
            enhanced = clahe.apply(raw)
            raw_mean, raw_std = float(np.mean(raw)), float(np.std(raw, ddof=0))
            cl_mean, cl_std = float(np.mean(enhanced)), float(np.std(enhanced, ddof=0))
            save_dir = output_dir / distance_dir.name
            save_dir.mkdir(parents=True, exist_ok=True)
            out_path = save_dir / f'{image_path.stem}_clahe.png'
            if not cv2.imwrite(str(out_path), enhanced):
                raise IOError(f'Failed to write processed image: {out_path}')
            records.append({'distance': distance_dir.name, 'file': image_path.name,
                            'raw_mean_intensity': raw_mean, 'clahe_mean_intensity': cl_mean,
                            'raw_global_sd': raw_std, 'clahe_global_sd': cl_std,
                            'delta_global_sd': cl_std - raw_std})
    if not records:
        raise SystemExit('No supported images found. Add images to data/raw/<distance>/.')
    frame = pd.DataFrame(records)
    frame.to_csv(output_dir/'image_metrics.csv', index=False)
    summary = frame.groupby('distance').agg(
        n=('file','count'),
        raw_mean_intensity=('raw_mean_intensity','mean'),
        clahe_mean_intensity=('clahe_mean_intensity','mean'),
        raw_global_sd_mean=('raw_global_sd','mean'),
        raw_global_sd_sd=('raw_global_sd','std'),
        clahe_global_sd_mean=('clahe_global_sd','mean'),
        clahe_global_sd_sd=('clahe_global_sd','std'),
        delta_mean=('delta_global_sd','mean'),
        delta_sd=('delta_global_sd','std')).reset_index()
    summary.to_csv(output_dir/'summary_by_distance.csv', index=False)
    print(summary.to_string(index=False))

if __name__ == '__main__':
    main()

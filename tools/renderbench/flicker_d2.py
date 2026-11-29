#!/usr/bin/env python3
"""Temporal flicker of a frame sequence (moving content allowed), second-difference metric.

  python3 tools/renderbench/flicker_d2.py <dir with frames *.ppm|*.png> [--region x0 y0 x1 y1]

For every three consecutive frames a, b, c and every pixel (max over RGB8 channels):
  d2 = |a - 2b + c|           (acceleration: smooth motion and fades keep it small)
  flicker pixel: d2 > 12 and d2 > 1.5 * |c - a|   (b jumps away from both neighbours: strobing,
                                                    sampling noise, popping; not steady motion)
Reports per triple and on average: flicker pixel fraction and mean d2 over all pixels. Moving lights
change the image legitimately, so compare against a static camera of the same renderer.
"""
import argparse
import json
from pathlib import Path

import numpy as np
from PIL import Image


def frames(folder):
    files = sorted(p for p in Path(folder).iterdir() if p.suffix.lower() in (".ppm", ".png"))
    key = lambda p: [int(t) if t.isdigit() else t for t in __import__("re").split(r"(\d+)", p.name)]
    return [np.asarray(Image.open(p).convert("RGB"), dtype=np.int16) for p in sorted(files, key=key)], files


def measure(stack, region=None):
    if region:
        x0, y0, x1, y1 = region
        stack = [f[y0:y1, x0:x1] for f in stack]
    rows = []
    for a, b, c in zip(stack, stack[1:], stack[2:]):
        d2 = np.abs(a - 2 * b + c).max(axis=2)
        d1 = np.abs(c - a).max(axis=2)
        flick = (d2 > 12) & (d2 > 1.5 * d1)
        rows.append({"flickerFraction": float(flick.mean()), "flickerPixels": int(flick.sum()), "meanD2": float(d2.mean())})
    return {
        "triples": len(rows),
        "meanFlickerFraction": float(np.mean([r["flickerFraction"] for r in rows])) if rows else 0.0,
        "maxFlickerFraction": float(np.max([r["flickerFraction"] for r in rows])) if rows else 0.0,
        "meanD2": float(np.mean([r["meanD2"] for r in rows])) if rows else 0.0,
        "perTriple": rows,
    }


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("folder")
    p.add_argument("--region", type=int, nargs=4)
    a = p.parse_args()
    stack, files = frames(a.folder)
    if len(stack) < 3:
        raise SystemExit("need at least 3 frames")
    r = measure(stack, a.region)
    r["frames"] = len(stack)
    r["size"] = list(stack[0].shape[1::-1])
    print(json.dumps(r, indent=1))

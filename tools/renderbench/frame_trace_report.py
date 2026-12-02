#!/usr/bin/env python3
"""Summarise a renderbench frame trace (AIVERSE_FRAME_TRACE=<file>, optional AIVERSE_GPU_PASSES=1).

    frame_trace_report.py <trace.jsonl> [--scene scene.json] [--top 12]

Per region (the streaming cell whose bounds hold the camera, else "atrium") and per 45-degree view direction:
frames, CPU interval p50/p95, frame body, and with GPU lines the GPU span and the top GPU labels (share ms,
overlapping encoders split each interval; see apps/renderbench/GpuPassStats.h).
"""
import argparse
import json
import math
from collections import defaultdict


def pct(v, f):
    if not v:
        return float("nan")
    v = sorted(v)
    return v[min(len(v) - 1, int(f * len(v)))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("trace")
    ap.add_argument("--scene")
    ap.add_argument("--top", type=int, default=12)
    args = ap.parse_args()
    cells = []
    if args.scene:
        for c in json.load(open(args.scene)).get("streaming", {}).get("cells", []):
            cells.append((c["id"], c["bounds"]["min"], c["bounds"]["max"]))
    frames, gpu = [], {}
    for line in open(args.trace):
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if "gpu" in r:
            gpu[r["gpu"]] = r
        elif "f" in r and not r.get("startup"):
            frames.append(r)

    def region(eye):
        for cid, lo, hi in cells:
            if all(lo[i] - 0.5 <= eye[i] <= hi[i] + 0.5 for i in range(3)):
                return cid
        return "atrium"

    groups = defaultdict(list)
    for fr in frames:
        ctx = fr.get("ctx") or {}
        eye = ctx.get("eye", [0, 0, 0])
        yaw = math.degrees(ctx.get("yaw", 0.0)) % 360
        groups[(region(eye), int(yaw // 45) * 45)].append(fr)
        groups[(region(eye), "all")].append(fr)
    print(f"{len(frames)} frames, {len(gpu)} GPU frames")
    for key in sorted(groups, key=lambda k: (k[0], str(k[1]))):
        fs = groups[key]
        ms = [f["ms"] for f in fs]
        body = [f["body"] for f in fs]
        g = [gpu[f["serial"]] for f in fs if f.get("serial") in gpu]
        line = f"{key[0]:16s} {str(key[1]):>4s}: {len(fs):5d} frames, interval p50 {pct(ms,.5):6.1f} p95 {pct(ms,.95):6.1f}, body p50 {pct(body,.5):5.1f}"
        if g:
            labels = defaultdict(float)
            for x in g:
                for k, v in x["p"].items():
                    labels[k] += v
            top = sorted(labels.items(), key=lambda kv: -kv[1])[: args.top if key[1] == "all" else 4]
            line += f", GPU span p50 {pct([x['ms'] for x in g], .5):6.1f}: " + ", ".join(f"{k} {v / len(g):.1f}" for k, v in top)
        print(line)


if __name__ == "__main__":
    main()

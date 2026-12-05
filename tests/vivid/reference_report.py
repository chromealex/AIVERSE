"""Summarize native preview intervals and optionally encode captured actor frames."""
import argparse
import json
import re
import statistics
import subprocess
from pathlib import Path


def summarize(log):
    active = None
    samples = {}
    for line in log.splitlines():
        marker = re.fullmatch(r"(ada|iris|ama|luca)-timing-(start|end)", line)
        if marker:
            name, event = marker.groups()
            if event == "start":
                if active or name in samples:
                    raise ValueError("Overlapping or repeated runs")
                active = name
                samples[name] = []
            else:
                if active != name:
                    raise ValueError("Unpaired timing interval")
                active = None
        if active and line.startswith("[vivid-frame]"):
            row = [float(x) for x in re.findall(r"_ms=([0-9.]+)", line)]
            if len(row) == 3:
                samples[active].append(row)
    if active or not {"iris","ama","luca"} <= samples.keys():
        raise ValueError("Missing timing interval")
    for name, rows in samples.items():
        # Exclude the boundary frame that started before the marker.
        rows = rows[1:]
        if len(rows)<3:
            raise ValueError("Insufficient frames for "+name)
        intervals, submit, gpu = zip(*rows)
        p95 = statistics.quantiles(intervals,n=20,method="inclusive")[-1]
        print(name, len(rows), "frames, median interval, p95, median submit and last completed GPU (ms)",
              *[round(x,2) for x in (statistics.median(intervals),p95,statistics.median(submit),
                                    statistics.median(gpu) if min(gpu)>0 else float("nan"))])


def encode(report):
    data = json.loads(report.read_text())
    if not re.fullmatch(r"v[a-z0-9]+",report.stem):
        raise ValueError("Invalid capture run")
    for name in ("iris","ama","luca"):
        sequences = [("talk",18),("idle",24)]
        if any("-transition-" in r["id"] for r in data["records"]):
            sequences.append(("transition",21))
        for mode,count in sequences:
            prefix = f"{report.stem}-{name}-{mode}"
            clips = [r for r in data["records"] if r["id"].startswith(prefix+"-")]
            if [r["id"] for r in clips] != [f"{prefix}-{i}" for i in range(count)]:
                raise ValueError("Incomplete sequence "+prefix)
            frames = []
            for a,b in zip(clips,clips[1:]):
                seconds = (b["ms"]-a["ms"])/1000
                if not 0 < seconds < 15:
                    raise ValueError("Invalid capture time")
                frames += [f"file '{a['id']}.png'",f"duration {seconds:.6f}"]
            frames.append(f"file '{clips[-1]['id']}.png'")
            playlist = report.with_name(prefix+".ffconcat")
            playlist.write_text("ffconcat version 1.0\n"+"\n".join(frames)+"\n")
            subprocess.run(["ffmpeg","-loglevel","error","-n","-f","concat","-safe","1","-i",str(playlist),
                            "-fps_mode","vfr","-pix_fmt","yuv420p","-c:v","libx264","-crf","16",
                            str(playlist.with_suffix(".mp4"))],check=True)


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log",type=Path)
    parser.add_argument("--encode",type=Path,help="Run JSON alongside the original PNG captures")
    args=parser.parse_args()
    summarize(args.log.read_text())
    if args.encode:
        encode(args.encode)

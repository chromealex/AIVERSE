"""Validate native Studio motion samples and preserve frame presentation times."""
import argparse
from pathlib import Path
import statistics
import subprocess


def read_frames(path):
    rows = [tuple(map(int, line.split())) for line in path.read_text().splitlines()]
    if len(rows) != 120 or any(len(row) != 4 for row in rows):
        raise ValueError("expected 120 tagged frames")
    first, start, width, height = rows[0]
    if min(width, height) <= 0 or width * height > 524288:
        raise ValueError("invalid viewport")
    times = []
    for i, (serial, stamp, w, h) in enumerate(rows):
        if serial != first + i or (w, h) != (width, height):
            raise ValueError("skipped frame or changed viewport")
        if times and stamp - start <= times[-1]:
            raise ValueError("non-monotonic clock")
        times.append(stamp - start)
    return width, height, times


def run(path, encode):
    if path.suffix != ".frames":
        raise ValueError("expected native .frames table")
    width, height, times = read_frames(path)
    movie = path.with_suffix(".mp4")
    if encode:
        raw = path.with_suffix(".rgba")
        if raw.stat().st_size != width * height * 4 * len(times):
            raise ValueError("incomplete RGBA stream")
        # Balance the expression to stay within the FFmpeg parser depth limit.
        def lookup(lo, hi):
            if hi == lo + 1:
                return str(times[lo])
            mid = (lo + hi) // 2
            return f"if(lt(N,{mid}),{lookup(lo, mid)},{lookup(mid, hi)})"
        pts = lookup(0, len(times))
        subprocess.run(["ffmpeg", "-v", "error", "-n", "-f", "rawvideo", "-pix_fmt", "rgba",
                        "-s", f"{width}x{height}", "-framerate", "60", "-i", str(raw),
                        "-vf", f"settb=1/1000000,setpts='{pts}'", "-fps_mode", "passthrough",
                        "-enc_time_base", "1:1000000", "-video_track_timescale", "1000000",
                        "-c:v", "libx264", "-pix_fmt", "yuv444p", "-crf", "12", "-preset", "fast",
                        "-bf", "0", str(movie)], check=True)
    actual = subprocess.check_output(["ffprobe", "-v", "error", "-select_streams", "v:0",
                                      "-show_entries", "frame=pts_time", "-of", "csv=p=0",
                                      str(movie)], text=True)
    stamps = [round(float(line.split(",")[0])*1e6) for line in actual.splitlines() if line.strip()]
    if stamps != times:
        raise ValueError("encoded frame times differ from Studio")
    intervals = [(b-a)/1000 for a, b in zip(times, times[1:])]
    print(path.stem, width, height, len(times), "frames, median/max ms",
          statistics.median(intervals), max(intervals), "duration to last frame", times[-1]/1e6)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("table", type=Path, nargs="+")
    parser.add_argument("--encode", action="store_true")
    args = parser.parse_args()
    for table in args.table:
        run(table, args.encode)

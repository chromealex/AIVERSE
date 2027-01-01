"""Compare playtest and group observation on two native Skirmish hosts."""
import argparse
import json
import os
from pathlib import Path
import re
from statistics import median
import subprocess
import sys
import tempfile
import time

from fledge_headless_files import replay_payload


def group(lines, quiet, histogram, profile):
    # The simulation counters, distances, memory and final checksum must all
    # survive normalization. Only the two timing fields in the last line vary.
    lines = list(lines)
    summary = lines.pop()
    timing = (r"(?<=60 ticks )\d+ ms = \d+ ticks/s \| path total \d+ ms, "
              r"\d+\.\d{3} ms/tick, worst tick \d+\.\d ms")
    summary, matches = re.subn(timing, "<time>", summary)
    assert matches == 1 and re.fullmatch(
        r"Group 100 x .+ on \d+x\d+(?: planet)?: 60 ticks <time> \| arrived \d+/100 "
        r"\(90% at -?\d+ s\) \| fields peak \d+, \d+\.\d{2} MB \| [a-f0-9]{16}", summary), summary
    if profile:
        # The 0.5% cutoff and ordering both depend on the clock. Check every
        # row independently; the set of rows can change between invocations.
        start, = [i for i, line in enumerate(lines) if line.startswith("Profile (")]
        assert re.fullmatch(r"Profile \(60 ticks, systems \d+ ms, \d+\.\d{3} ms/tick\):", lines[start])
        rows = lines[start + 1:]
        assert rows
        previous = 100.0
        for line in rows:
            row = re.fullmatch(r"  (\S.*?) +\d+ ms +\d+\.\d{3} ms/tick +(\d+\.\d)%", line)
            assert row and 0.5 <= float(row[2]) <= previous, line
            previous = float(row[2])
        lines = lines[:start]
    if histogram:
        bins = lines[-12:]
        assert len(bins) == 12
        for i, line in enumerate(bins):
            assert re.fullmatch(rf"  dist {i * 10:3}-{i * 10 + 10:3}: stopped \d+ moving \d+", line), line
        lines = lines[:-12]
    else:
        bins = []
    if quiet:
        assert not lines, lines
    else:
        assert len(lines) == 1 and re.fullmatch(r"  t=  0s mean distance to goal \d+\.\d", lines[0]), lines
    return lines, bins, summary


def observed(folder, run, label, name, flags):
    out, _ = run(label, "--playtest", name, *flags)
    assert [s for s in out if s.startswith("Playtest-tick:")] == [
        "Playtest-tick: 20", "Playtest-tick: 40", "Playtest-tick: 60"]
    work = folder / name
    report, = (work / "runs").glob("*.json")
    doc = json.loads(report.read_bytes())
    assert doc["schema"] == "aiverse.playtest.run/1" and doc["ticks"] == 60 and doc["seed"] == 7
    assert "Checksum: " + doc["checksum"] in out
    if "--no-twin" in flags:
        assert "deterministic" not in doc
    else:
        assert doc["deterministic"] is True
    images = {p.relative_to(work).as_posix(): p.read_bytes() for p in (work / "frames").glob("*.png")}
    assert set(images) == {frame["path"] for frame in doc["frames"]}
    assert all(image.startswith(b"\x89PNG\r\n\x1a\n") for image in images.values())
    if "--no-frames" in flags:
        assert not images
    else:
        assert any(frame["label"] == "final" for frame in doc["frames"])
    replay = work / doc["replay"]
    assert not list((work / "replays").glob("*.partial.rpl"))
    playback, _ = run(label, "--replay", replay.relative_to(folder))
    assert re.fullmatch(r"Replay OK: 60 ticks, \d+ commands, 3 checkpoints", playback[-1]), playback
    return out, report.read_bytes(), images, replay_payload(replay), playback


def pixels(images):
    # This decoder preserves alpha and expands RGB to opaque RGBA.
    from tools.importers.unity_vfx.images import read_png
    frames = {}
    for path, data in images.items():
        assert data[24] == 8, "expected 8-bit playtest frame"
        image = read_png(data)
        frames[path] = image.w, image.h, image.rgba
    return frames


def compare(original, new, project, repeats, compare_pixels=False):
    if compare_pixels:
        sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
    programs = {"original": original, "new": new}
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        for label in programs:
            (root / label).mkdir()
            (root / label / "game").symlink_to(project, target_is_directory=True)

        def run(label, *flags, hist=False):
            env = os.environ.copy()
            env.pop("NEMI_BENCH_HIST", None)
            if hist:
                env["NEMI_BENCH_HIST"] = "1"
            args = [programs[label], "--project", "game", "--seed", "7", "--workers", "0",
                    "--max-seconds", "3", *flags]
            start = time.monotonic_ns()
            p = subprocess.run(args, cwd=root / label, text=True, capture_output=True, timeout=120, env=env)
            ms = (time.monotonic_ns() - start) / 1e6
            assert p.returncode == 0 and not p.stderr, (label, flags, p.returncode, p.stderr[-250:])
            return p.stdout.splitlines(), ms

        for name, flags in (("normal", []), ("easy", ["--difficulty", "0", "--no-twin"]),
                            ("hard", ["--difficulty", "2", "--no-frames"]),
                            ("minimal", ["--difficulty", "1", "--no-frames", "--no-twin", "--quiet"])):
            a, b = [observed(root / label, run, label, name, flags) for label in programs]
            for key, before, after in zip(("stdout", "run", "frames", "recording", "playback"), a, b):
                if key == "frames" and compare_pixels:
                    before, after = pixels(before), pixels(after)
                assert before == after, (name, key)
        print("playtest output, runs, frames, progress, recordings and playback passed", flush=True)

        bench = ["--bench-group", "100"]
        for quiet, hist, profile in ((False, False, False), (False, True, True),
                                     (True, True, False), (True, False, True)):
            flags = bench + (["--quiet"] if quiet else []) + (["--profile"] if profile else [])
            a, b = [group(run(label, *flags, hist=hist)[0], quiet, hist, profile) for label in programs]
            assert a == b, (flags, a, b)
        print("group t=0 sample, histogram, profile and quiet passed", flush=True)
        if not repeats:
            return

        for case, flags in (("playtest", ["--playtest", "timed", "--no-frames", "--no-twin", "--quiet"]),
                            ("group", [*bench, "--quiet"])):
            times = {key: [] for key in programs}
            oracle = None
            for i in range(repeats + 1):
                order = ("new", "original") if i % 2 == 0 else ("original", "new")
                for label in order:
                    out, ms = run(label, *flags)
                    result = group(out, True, False, False) if case == "group" else out
                    if oracle is None:
                        oracle = result
                    assert result == oracle, (case, label, i)
                    if i:
                        times[label].append(ms)
            paired = [b - a for a, b in zip(times["original"], times["new"])]
            print(case, repeats, "pairs, median wall ms",
                  {k: round(median(v), 3) for k, v in times.items()},
                  "median paired delta ms", round(median(paired), 3), flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("new", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("--repeats", type=int, default=11)
    parser.add_argument("--compare-pixels", action="store_true",
                        help="compare PNG dimensions and RGBA pixels instead of compressed frame bytes")
    args = parser.parse_args()
    if args.repeats < 0:
        parser.error("--repeats must be nonnegative")
    compare(args.original.resolve(), args.new.resolve(), args.project.resolve(), args.repeats, args.compare_pixels)

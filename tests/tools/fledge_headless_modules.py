#!/usr/bin/env python3
"""Check the nine RTS genre projects on a deterministic Fledge headless runner.

Pass a second, native runner linked with all eight GameRules.cpp modules to
also test saves in both directions. Turn-based uses the built-in rules.
Each project runs in a private directory.
"""
import argparse
import hashlib
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path


PROJECTS = Path(__file__).resolve().parents[2] / "examples/genres/rts"
# Native nemi_headless with the eight project modules, seed 1, 120 seconds.
# Tick 200, last tick and checksum, SHA-256 of the entire per-second log (LF).
GOLDEN = {
    "action-rpg": ("26509d4d7f75b3a0", "921 e20e0e3242b7fdf5",
                   "f470f36259d9d8b11690d2681896720adcb391042cb7c8e87085d8829c907131"),
    "city-builder": ("e838cc253419fea3", "1801 7c0e08893f949900",
                     "1d01a6ed49b7a8e73cd59a27e71c30b4bc2275a7a81165c0f9b3aba10a04778c"),
    "colony": ("56a15b735b7b6c88", "1801 218f8f6fac18edcd",
               "09af8e2a85ca92c89ea3787e02d49391f3089b9229071a1ad26090851b3f05c2"),
    "idle": ("52318f774914b249", "621 1b5169da6aef9648",
             "25a22cea7875552ae5f446eb66731a22e0d66194c3cbd190683966efd8d083f1"),
    "moba": ("d12b1393bb09dad5", "571 f4e41f0c2cc40ad6",
             "1072f6a885e5f4991602bd1a1598780668b575901c50292179ff7526afe28d03"),
    "survival": ("aebd2c893b731919", "541 cf88f28297d79c8d",
                 "fcd2ee9da06ae2c548e1e95fe6bf02e94934b40a3d8988db2d2ac8c9abe164f9"),
    "survivors": ("8464546dbcd6d255", "921 c6aafa89c6977196",
                  "02ae6d9a6545d2bc8d744e778984870d3552625fbb0679c05b30ffba8f1a68df"),
    "tower-defense": ("2c98f3c841316e5f", "1801 0bdf1b4f44afe155",
                      "e36e5575fb707093b07079c3ef44de449f31d784a3ac26f2a44f5586952f33c2"),
    "turn-based": ("95c2b31647c844c5", "301 de455289fdc70fe3",
                   "90aafb6e660b37ddd367e02a6f9ad0236e505f70b6aef2dd19e3590d0edd19a9"),
}


def check(name, fledge, native, root):
    root.mkdir()
    early, last, digest = GOLDEN[name]

    def run(program, seconds, *options):
        proc = subprocess.run([program, "--project", PROJECTS / name, "--seed", "1",
                               "--max-seconds", str(seconds), *options],
                              cwd=root, text=True, capture_output=True, timeout=300)
        if proc.returncode:
            raise AssertionError((name, options, proc.returncode, proc.stderr[-512:], proc.stdout[-512:]))
        return proc.stdout.splitlines()

    for program, key in [(fledge, "fledge"), (native, "native")]:
        if program is None:
            continue
        save = key + ".sav"
        options = ["--save", save, "--save-at", "5"] if native else []
        report = run(program, 120, "--quiet", "--checksum-log", key + ".log", *options)
        text = (root / (key + ".log")).read_text(encoding="ascii")
        rows = text.splitlines()
        assert rows[:1] == ["# tickRate 20"], (name, key, rows[:1])
        assert rows[10:11] == ["200 " + early], (name, key, rows[10:11], early)
        assert rows[-1] == last, (name, key, rows[-1], last)
        assert hashlib.sha256(text.encode("ascii")).hexdigest() == digest, (name, key, "checkpoint log")
        assert "Checksum: " + last.split()[1] in report, (name, key, report[-2:])
        winner = "Opposition" if name == "moba" else "Player"
        assert any(line.startswith(f"Result: winner={winner} ") for line in report), (name, key, report[:2])
        if name == "turn-based":
            assert [line for line in report if line.startswith("Player:")] == [
                "Player: slot=1 name=Player team=1 alive=1 commands=7",
                "Player: slot=2 name=Opposition team=2 alive=0 commands=7",
            ], (name, key, report)
        if native:
            assert any(line.startswith(f"Saved {save}: t=5s,") for line in report), (name, key, report[:2])
            for suffix in ("", ".ai"):
                assert (root / (save + suffix)).stat().st_size > 0, (name, save + suffix)

    if native:
        if name == "turn-based":
            for suffix in (".sav", ".sav.ai"):
                assert (root / ("native" + suffix)).read_bytes() == (root / ("fledge" + suffix)).read_bytes(), suffix
        for reader, source in [(native, "fledge.sav"), (fledge, "native.sav")]:
            report = run(reader, 10, "--load", source)
            assert f"Loaded {source}: t=5s" in report, (name, source, report[:2])
            assert "Checksum: " + early in report, (name, source, report[-2:], early)
    print(name, last, "OK", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("--jobs", type=int, default=1)
    args = parser.parse_args()
    fledge = args.fledge.resolve(strict=True)
    native = args.native.resolve(strict=True) if args.native else None
    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor(args.jobs) as pool:
        jobs = [pool.submit(check, name, fledge, native, Path(tmp) / name) for name in GOLDEN]
        for job in jobs:
            job.result()


if __name__ == "__main__":
    main()

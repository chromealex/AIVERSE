#!/usr/bin/env python3
"""Fetch the captured walk cycles for the museum's VIVID walkers (hall 6). Never writes into the repository.

  python3 museum_mocap.py <out> [--incoming DIR] [--offline]

The walkers use real motion capture from the CMU Graphics Lab Motion Capture Database
(http://mocap.cs.cmu.edu/, funded by NSF EIA-0196217), in the MotionBuilder-friendly BVH conversion by
B. Hahne (cgspeed.com), mirrored on GitHub at https://github.com/una-dinosauria/cmu-mocap.
Licence (CMU): "This data is free for use in research projects. You may include this data in
commercially-sold products, but you may not resell this data directly, even in converted form."
It is not public domain, so the files are not committed: they are downloaded (or copied from
<incoming>, default demos/museum/assets-incoming/mocap) into <out>, checked against the pinned SHA-256,
and listed in <out>/index.json {"clips": [{"name", "file", "source", "licence", "subject"}]}, which
museum_showcase.py (museum_rooms/range__vivid.py) reads through AIVERSE_MUSEUM_MOCAP=<out>.
A clip that cannot be fetched or verified is skipped; the walker then uses MotionWeave's generated walk.
"""
import argparse
import hashlib
import json
import shutil
import sys
import urllib.request
from pathlib import Path

MIRROR = "https://raw.githubusercontent.com/una-dinosauria/cmu-mocap/master/data/"
LICENCE = ("CMU Graphics Lab Motion Capture Database (mocap.cs.cmu.edu): free to use, may be included in "
           "commercially-sold products, may not be resold directly, even in converted form")
CLIPS = [
    # name, subject/trial, description, sha256 of the BVH conversion
    # Walkers take them in this order. Chosen 2026-11-30 by measured gait (docs/handoffs/museum-mh-full-2026-11-30.md,
    # stage B): relaxed everyday walks at 1.2-1.3 m/s on a MetaHuman body, arm swing ~0.3 leg lengths, forearm
    # rise <= 40 deg. The earlier first clip 07_01 (subject 7) is a brisk 1.57 m/s walk with pumping
    # forearms (swing 0.65, rise 65 deg) which, slowed to the hall's pace, read as marching / robotic.
    ("walk-35_05", "035/35_05", "subject 35, trial 5: walk", "e16c38ecad1f71c77e32ceb3f641268a681ed0858e0ccc10a6751f162e994795"),
    ("walk-16_15", "016/16_15", "subject 16, trial 15: walk", "7459cd4be169477b4e2c629075a9cde9436e37a87cdf4e774574400f4ec942d8"),
    ("walk-35_03", "035/35_03", "subject 35, trial 3: walk", "c65ee001f64143add6ebee738f078dc7deb51d71fe615c2b3e3399e20652f93a"),
    ("walk-35_01", "035/35_01", "subject 35, trial 1: walk", "91d947f840845d00054dd331cb7e5c6a0195ee56406dc43273dbdc26467bc066"),
]
HERE = Path(__file__).resolve().parent


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--incoming", default=str(HERE.parents[1] / "demos" / "museum" / "assets-incoming" / "mocap"))
    ap.add_argument("--offline", action="store_true", help="do not download, only use <incoming> / <out>")
    a = ap.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    clips = []
    for name, trial, what, digest in CLIPS:
        target = out / f"{Path(trial).name}.bvh"
        if not (target.is_file() and sha256(target) == digest):
            local = Path(a.incoming) / f"{Path(trial).name}.bvh"
            try:
                if local.is_file():
                    shutil.copyfile(local, target)
                elif not a.offline:
                    with urllib.request.urlopen(MIRROR + trial + ".bvh", timeout=60) as r:
                        target.write_bytes(r.read())
            except Exception as ex:   # network or file errors: skip this clip, say so
                print(f"mocap: {name}: not fetched ({ex})")
        if not target.is_file():
            print(f"mocap: {name}: missing")
            continue
        if sha256(target) != digest:
            print(f"mocap: {name}: SHA-256 mismatch, not used")
            continue
        clips.append({"name": name, "file": str(target.resolve()), "source": MIRROR + trial + ".bvh",
                      "licence": LICENCE, "subject": what})
        print(f"mocap: {name}: ready")
    text = json.dumps({"clips": clips}, indent=1)
    index = out / "index.json"
    if not index.is_file() or index.read_text() != text:   # unchanged: keep its time (run.command compares it)
        index.write_text(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Compare the C++ presentation adapters with their pre-Fledge numerical kernels.

Pass a macOS arm64 CMake build with nemi_engine, nemi_apple and nemi_fledge.
--require-original also requires bit identity with the earlier kernels.
See docs/agent-handoffs/fledge-core-presentation-sums-mac.md.
"""
import argparse
import os
from pathlib import Path
import platform
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
BAKE = ("Baker.cpp", "BakeScene.cpp", "LightmapData.cpp")
RIG = ("engine/render/Animation.cpp",)
EXPECTED = {"bake": 9817177140396811421, "capture": 14915220186235164867}


def historical(folder, revision, names):
    for name in names:
        path = folder / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(subprocess.check_output(["git", "show", f"{revision}^:{name}"], cwd=ROOT))


def run(build, folder, name, original):
    out = folder / (name + ("-original" if original else "-adapter"))
    src = folder if original else ROOT
    if name == "bake":
        files = BAKE + (("BakerProbes.cpp", "Denoise.cpp") if original else ())
        args = [src / "engine/bake" / f for f in files]
    else:
        args = ["-DNEMI_CAPTURE_RIG_ONLY", *(ROOT / f for f in RIG)]
    subprocess.run([
        "clang++", "-std=c++20", "-O1", "-fno-fast-math", "-ffp-contract=off",
        "-Wl,-dead_strip", "-I", src, "-I", ROOT, HERE / (name + ".cpp"), *args,
        "-L", build, "-lnemi_fledge", "-lnemi_engine", "-lnemi_apple",
        "-framework", "Foundation", "-o", out,
    ], check=True, env={**os.environ, "TMPDIR": str(folder)})
    lines = subprocess.check_output([out], text=True).splitlines()
    if len(lines) != (12 if name == "bake" else 1):
        raise SystemExit(f"unexpected {name} checkpoint count")
    return [int(line.split()[-1]) for line in lines]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--require-original", action="store_true")
    args = parser.parse_args()
    if (platform.system(), platform.machine()) != ("Darwin", "arm64"):
        raise SystemExit("references are for macOS arm64")
    build = args.build.resolve(strict=True)
    with tempfile.TemporaryDirectory(dir=build) as temp:
        folder = Path(temp)
        historical(folder, "818bca24e8", ["engine/bake/" + f for f in (
            *BAKE, "BakerProbes.cpp", "Denoise.cpp", "BakerInternal.h", "Bvh.h",
            "BakeScene.h", "LightmapData.h", "Half.h", "SceneBuilder.h", "LightmapUnwrap.h",
        )])
        historical(folder, "818bca24e8", ["engine/spatial/" + f for f in (
            "TriangleBvh.h", "FloatVector.h", "SpatialPredicates.h",
        )])
        historical(folder, "0fe8bac7bb", [
            "engine/animation/director/ClipBake.h",
            "engine/animation/capture/CaptureSkeleton.h",
            "engine/animation/capture/PoseSolver.h",
            "engine/animation/capture/FingerSolver.h",
        ])
        for name in ("data", "render"):
            (folder / "engine" / name).symlink_to(ROOT / "engine" / name)
        equal = True
        for name, reference in EXPECTED.items():
            adapter = run(build, folder, name, False)
            original = run(build, folder, name, True)
            print(f"{name} adapter {adapter[-1]}, original {original[-1]}", flush=True)
            if adapter[-1] != reference:
                raise SystemExit(f"{name} adapter changed")
            if adapter != original:
                first = next(i for i, pair in enumerate(zip(adapter, original)) if pair[0] != pair[1])
                print(f"{name} DIFFERENT at checkpoint {first + 1}", flush=True)
                equal = False
        if args.require_original and not equal:
            raise SystemExit("earlier numerical kernels still differ")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Prepare a generated museum scene so its first walk starts warm (run.command step "prepare", macOS / Windows).

ONE renderbench process loads the scene behind the loading screen, then walks the autopilot route through
every hall with full turns (--load-only: exits after the warm-up instead). No second window. What it leaves behind:
  - <scene>/.cache/lightgrid-<key>.avgic  the baked static point shadows / light grid (Bench::autoLightCache);
  - <scene>/engine/metal/<sha256>.metallib  Metal IR of every render shader source the warm-up created
                                          (captured by the same process, compiled with xcrun metal afterwards:
                                          later launches skip the source compile even with a cold OS cache);
  - Vulkan: the driver pipeline cache (GfxVulkan.cpp, saved at shutdown).

    museum_prepare.py --bench <aiverse_renderbench> --scene <scene folder> [--timeout 300]
"""
import argparse
import concurrent.futures
import hashlib
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bench", required=True, type=Path)
    ap.add_argument("--scene", required=True, type=Path)
    ap.add_argument("--recipe", type=Path, help="Prepared scene JSON for the selected walk preset")
    ap.add_argument("--timeout", type=int, default=600)
    ap.add_argument("--load-only", action="store_true", help="exit after the loading screen (no walk through the halls)")
    ap.add_argument("--log", type=Path)
    ap.add_argument("--jobs", type=int, default=4, help="parallel xcrun compiler processes (no windows)")
    args = ap.parse_args()
    scene = args.scene.resolve()
    log = args.log or scene / ".cache" / "prepare.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    sources = scene / ".cache" / "metal-sources"
    shutil.rmtree(sources, ignore_errors=True)
    sources.mkdir(parents=True)
    # By default the same process then walks the autopilot route with full turns (AIVERSE_WALK_AUTOPILOT_SWEEP), so
    # the shader variants of every hall - not only those around the spawn - are captured for the package.
    env = dict(os.environ, AIVERSE_METAL_SOURCE_CAPTURE=str(sources), AIVERSE_WALK_AUTOPILOT="1",
               AIVERSE_PRISMA_TEMPORAL="1", AIVERSE_PRISMA_AUTO_EXPOSURE="1")
    if args.load_only:
        env["AIVERSE_BENCH_EXIT_AFTER_LOAD"] = "1"
    else:
        env["AIVERSE_WALK_AUTOPILOT_SWEEP"] = "3"
    command = [str(args.bench.resolve()), "--scene", str(args.recipe.resolve() if args.recipe else scene / "scene.json"), "--profile", "full", "--walk",
               "--warmup", "2", "--samples", "30", "--output", str(log.with_suffix(".json"))]
    start = time.time()
    try:
        with log.open("w") as out:
            code = subprocess.run(command, stdout=out, stderr=subprocess.STDOUT, timeout=args.timeout, cwd=scene, env=env).returncode
    except subprocess.TimeoutExpired:
        print(f"museum_prepare: no exit within {args.timeout} s (see {log}); compiling the shaders captured so far", file=sys.stderr)
        code = 3
    lines = [l for l in log.read_text(errors="replace").splitlines()
             if l.startswith(("[init]", "[startup]", "light cache", "[metal-assets] libraries", "[metal-assets] runtime pipeline cache"))]
    print("\n".join(lines[-14:]))
    print(f"museum_prepare: exit {code} in {time.time() - start:.1f} s, log {log}")
    if code in (0, 3):
        compile_libraries(sources, scene / "engine" / "metal", args.jobs)
    shutil.rmtree(sources, ignore_errors=True)
    return code


def compile_libraries(sources, out, jobs):
    """Captured Metal sources -> <out>/<sha256>.metallib (same flags as tools/metal/precompile.py)."""
    files = sorted(sources.glob("*.metal"))
    if not files or shutil.which("xcrun") is None or subprocess.run(["xcrun", "-sdk", "macosx", "-f", "metal"], capture_output=True).returncode:
        if files:
            print("museum_prepare: no Metal toolchain (xcrun metal): shader sources compile at run time")
        return
    out.mkdir(parents=True, exist_ok=True)
    start = time.time()

    def one(source):
        if hashlib.sha256(source.read_bytes()).hexdigest() != source.stem:
            return "identity mismatch"
        target = out / (source.stem + ".metallib")
        if target.is_file():
            return None
        air = source.with_suffix(".air")
        for cmd in (["xcrun", "-sdk", "macosx", "metal", "-std=metal3.0", "-mmacosx-version-min=13.0", "-ffast-math", "-c", str(source), "-o", str(air)],
                    ["xcrun", "-sdk", "macosx", "metallib", str(air), "-o", str(target) + ".tmp"]):
            r = subprocess.run(cmd, capture_output=True, text=True, timeout=180)
            if r.returncode:
                return (r.stderr.strip().splitlines() or ["failed"])[-1]
        os.replace(str(target) + ".tmp", target)
        return None
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        errors = [e for e in pool.map(one, files) if e]
    print(f"museum_prepare: {len(files) - len(errors)} / {len(files)} Metal libraries in {out} ({time.time() - start:.0f} s)"
          + (f"; first error: {errors[0]}" if errors else ""))


if __name__ == "__main__":
    sys.exit(main())

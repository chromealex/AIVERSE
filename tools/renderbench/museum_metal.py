#!/usr/bin/env python3
"""Package-time Metal shaders for the museum walk (macOS): the first launch of a prepared scene compiles no
shader source. Same artifacts and runtime contract as tools/metal/precompile.py (engine MetalShaderAssets:
engine/metal/<sha256 of the source>.metallib, optional engine/metal/pipelines.metallib binary archive), for
renderbench instead of the game client: the libraries go to <scene>/engine/metal, which renderbench reads
through AIVERSE_METAL_LIBRARIES (apps/renderbench/main.cpp).

    museum_metal.py --bench <aiverse_renderbench> --scene <scene folder> [--jobs 8] [--archive]

1. capture: a walk autopilot with AIVERSE_METAL_SOURCE_CAPTURE writes every render shader source it creates
   (all halls, the loading screen's warm-up compiles every pass variant of the resident models);
2. compile: xcrun metal -c / metallib per unique source (Metal IR, portable across Apple GPUs);
3. --archive (optional): a second walk with AIVERSE_METAL_ARCHIVE_CAPTURE serializes the host GPU's pipeline
   binaries (GPU / OS specific; other machines fall back to compiling from the packaged IR).
Re-running replaces the folder atomically. Needs Xcode's Metal toolchain (xcrun metal).
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path


def walk(bench, scene, env, log, timeout):
    command = [str(bench), "--scene", str(scene / "scene.json"), "--profile", "full", "--walk",
               "--warmup", "30", "--samples", "30", "--preview-seconds", "900",
               "--output", str(log.with_suffix(".json"))]
    full = dict(os.environ, AIVERSE_WALK_AUTOPILOT="1", AIVERSE_PRISMA_TEMPORAL="1", AIVERSE_PRISMA_AUTO_EXPOSURE="1", **env)
    with log.open("w") as out:
        subprocess.run(command, stdout=out, stderr=subprocess.STDOUT, check=True, timeout=timeout, cwd=scene)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bench", required=True, type=Path)
    ap.add_argument("--scene", required=True, type=Path)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--archive", action="store_true")
    ap.add_argument("--timeout", type=int, default=600)
    args = ap.parse_args()
    bench, scene = args.bench.resolve(), args.scene.resolve()
    if shutil.which("xcrun") is None or subprocess.run(["xcrun", "-sdk", "macosx", "-f", "metal"], capture_output=True).returncode:
        print("museum_metal: xcrun metal not found (Xcode Metal toolchain): shaders compile at run time", file=sys.stderr)
        return 2
    work = scene / ".cache" / ("metal-" + str(time.time_ns()))
    sources, libraries = work / "sources", work / "metal"
    sources.mkdir(parents=True); libraries.mkdir()
    start = time.time()
    print("museum_metal: capturing shader sources (walk autopilot)...", flush=True)
    walk(bench, scene, {"AIVERSE_METAL_SOURCE_CAPTURE": str(sources), "AIVERSE_METAL_PRECOMPILED": "off",
                        "AIVERSE_METAL_SHADER_CACHE": "off"}, work / "capture.log", args.timeout)
    files = sorted(sources.glob("*.metal"))
    if not files:
        raise RuntimeError("no Metal source captured; see " + str(work / "capture.log"))

    def compile_one(source):
        if hashlib.sha256(source.read_bytes()).hexdigest() != source.stem:
            raise RuntimeError("source identity mismatch: " + source.name)
        air = work / (source.stem + ".air")
        # Match the runtime graphics path: fast math, Metal 3.0 (tools/metal/precompile.py).
        subprocess.run(["xcrun", "-sdk", "macosx", "metal", "-std=metal3.0", "-mmacosx-version-min=13.0", "-ffast-math",
                        "-c", str(source), "-o", str(air)], check=True, capture_output=True, timeout=180)
        subprocess.run(["xcrun", "-sdk", "macosx", "metallib", str(air), "-o", str(libraries / (source.stem + ".metallib"))],
                       check=True, capture_output=True, timeout=60)
        air.unlink()

    print(f"museum_metal: compiling {len(files)} unique libraries ({args.jobs} jobs)...", flush=True)
    failed = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        for source, error in zip(files, pool.map(lambda f: _try(compile_one, f), files)):
            if error:
                failed.append((source.name, error))
    for name, error in failed[:5]:
        print(f"museum_metal: {name}: {error}", file=sys.stderr)
    if args.archive:
        print("museum_metal: capturing the host GPU pipeline archive...", flush=True)
        try:
            walk(bench, scene, {"AIVERSE_METAL_LIBRARIES": str(libraries), "AIVERSE_METAL_ARCHIVE_CAPTURE": str(libraries / "pipelines.metallib"),
                                "AIVERSE_METAL_SHADER_CACHE": "off"}, work / "archive.log", args.timeout)
        except subprocess.SubprocessError as e:
            print("museum_metal: archive capture failed (libraries kept):", e, file=sys.stderr)
        if not (libraries / "pipelines.metallib").is_file():
            print("museum_metal: no pipeline archive written (see archive.log); libraries only", file=sys.stderr)
    manifest = {"version": 1, "libraries": len(files) - len(failed), "failed": len(failed),
                "archive": (libraries / "pipelines.metallib").is_file(),
                "compiler": subprocess.check_output(["xcrun", "metal", "--version"], text=True).strip(),
                "benchSha256": hashlib.sha256(bench.read_bytes()).hexdigest()}
    (libraries / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    out = scene / "engine" / "metal"
    out.parent.mkdir(exist_ok=True)
    if out.exists():
        out.rename(work / "previous-metal")
    libraries.rename(out)
    shutil.rmtree(work / "previous-metal", ignore_errors=True)
    shutil.rmtree(sources, ignore_errors=True)
    print(f"museum_metal: {manifest['libraries']} libraries{' + pipeline archive' if manifest['archive'] else ''} in {out} "
          f"({time.time() - start:.0f} s)", flush=True)
    return 0


def _try(fn, arg):
    try:
        fn(arg)
        return None
    except subprocess.CalledProcessError as e:
        return (e.stderr or b"").decode(errors="replace").strip().splitlines()[-1:] or str(e)
    except Exception as e:   # noqa: BLE001 - reported per source
        return str(e)


if __name__ == "__main__":
    sys.exit(main())

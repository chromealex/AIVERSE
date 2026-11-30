#!/usr/bin/env python3
"""Assemble the walkable museum (demos/museum) as a Windows x64 folder: renderbench, the generated scene,
launchers and a README. Used by .github/workflows/museum-windows.yml; a test build, not a release.

    museum_package.py --exe <aiverse_renderbench.exe> --scene <generated scene folder> --out <AIVERSE-Museum-win64>
                      [--dll <file>]... [--source <repo root>]

The scene folder is produced by museum_showcase.py + TerraWeave export + museum_terra.py + STRATA cook.
Third-party assets (MetaHumans, Sketchfab weapons, CMU mocap) are never copied: the scene uses the museum's
procedural fallbacks. vulkan-1.dll comes with the GPU driver and is not shipped.
"""
import argparse
import json
import os
import shutil
from pathlib import Path

ENV = ["set AIVERSE_PRISMA_TEMPORAL=1", "set AIVERSE_PRISMA_AUTO_EXPOSURE=1", "set AIVERSE_BENCH_QUICK=1"]


def bat(lines):
    return "\r\n".join(["@echo off", "setlocal", 'cd /d "%~dp0"', *lines]) + "\r\n"


def launcher(title, args, log):
    return bat([
        f"title AIVERSE museum - {title}",
        *ENV,
        "rem Vulkan is the default on Windows; set AIVERSE_GFX=gl to force OpenGL.",
        'if not exist logs mkdir logs',
        f"echo Starting the museum ({title}). Log: logs\\{log}.txt",
        f"aiverse_renderbench.exe --scene scene\\scene.json --profile full {args} --output logs\\{log}.json > logs\\{log}.txt 2>&1",
        "set CODE=%ERRORLEVEL%",
        "if not \"%CODE%\"==\"0\" (",
        f"  echo The museum exited with code %CODE%. Last lines of logs\\{log}.txt:",
        f"  powershell -NoProfile -Command \"Get-Content -Tail 40 'logs\\{log}.txt'\"",
        "  pause",
        ")",
        "exit /b %CODE%",
    ])


README = """AIVERSE museum - Windows x64 test build
=======================================

A walkable engine demo: a round concrete atrium with a TerraWeave oak, a spiral ramp and themed
halls (PBR materials, point lights, dynamic GI, glass and a planar mirror, STRATA virtual
geometry with a LOD gallery, VIVID digital humans and a shooting range, a light corridor with
1000 moving LUMA lights, a dark room with eye adaptation, terrace and roof).

This is a TEST build produced by CI (commit {commit}). It was compiled and packaged on a
GitHub Windows runner without a GPU: it has not been run on real hardware yet.

Requirements
------------
- Windows 10/11 x64, a desktop GPU with a current Vulkan driver (NVIDIA, AMD or Intel).
  vulkan-1.dll is installed by the GPU driver; it is not part of this folder.
- Without Vulkan the museum falls back to OpenGL 3.3 (the log says so); the GPU light corridor
  and compute effects are reduced there.

Start
-----
- Run Museum.bat  - walk through the museum (first start takes a while: textures, light grid
                    and shadow bakes are built at load).
- Video Tour.bat  - the scripted camera tour through all halls, in a window.
Logs and the run report go to the logs folder (logs\\walk.txt, logs\\walk.json).
Graphics backend: the log line "[renderbench] graphics backend: Vulkan <GPU>" confirms Vulkan;
set AIVERSE_GFX=gl before starting to force OpenGL for a comparison.

Controls (walk)
---------------
Click the window   capture the mouse (mouse look)
W A S D            walk, Shift run, Space jump
F                  fly (E / Q up and down, F again to land)
E                  interact: light switch beside each hall door, pick up / put back a weapon
T                  tree growth (play the oak's life); [ and ] jump between stages
1 2 3 4            morning / day / evening / night
L                  LOD levels overlay (LOD gallery)
G                  content streaming overlay
Esc                release the mouse; Esc again quits

Not included (third-party content that is not in the AIVERSE repository)
------------------------------------------------------------------------
- MetaHuman characters: hall 6 shows VIVID's procedural digital humans instead.
- CMU motion capture: the walkers use MotionWeave's generated walk.
- Sketchfab weapon models: the shooting range has no weapons to pick up (targets, scoreboard
  and signs are there; the log lists the missing models).

Licences: THIRD-PARTY-NOTICES.txt.
"""


def notices(src: Path) -> str:
    data = json.loads((src / "third_party" / "notices.json").read_text(encoding="utf-8"))
    out = ["Third-party notices for the AIVERSE museum build", ""]
    for e in data.get("entries", []):
        p = src / e["path"]
        if p.is_file():
            data = p.read_bytes()
            if "offset" in e:   # embedded notice inside a source file: only that byte range
                data = data[int(e["offset"]):int(e["offset"]) + int(e["length"])]
            out += ["=" * 72, e["name"], "=" * 72, data.decode("utf-8", errors="replace").strip(), ""]
    ui = src / "engine" / "assets" / "fonts" / "LICENSE-ui.txt"
    if ui.is_file():
        out += ["=" * 72, "engine/assets/fonts/ui.ttf", "=" * 72, ui.read_text(encoding="utf-8", errors="replace").strip(), ""]
    return "\r\n".join("\r\n".join(out).splitlines()) + "\r\n"


def prune_terra(scene: Path):
    """The TerraWeave export has ten tree prototypes; the scene uses one tree and the grass patches.
    Keep the glTFs scene.json refers to (models, walk.tree) and the files they reference."""
    terra = scene / "terra"
    if not terra.is_dir():
        return
    s = json.loads((scene / "scene.json").read_text(encoding="utf-8"))
    used = {m["path"] for m in s.get("models", []) if str(m.get("path", "")).startswith("terra/")}
    tree = s.get("walk", {}).get("tree", {}).get("asset", "")
    if tree:
        used.add(tree)
    keep = {"catalog.json"}
    for rel in used:
        name = rel[len("terra/"):]
        keep |= {name, name + ".batching.json"}
        doc = json.loads((terra / name).read_text(encoding="utf-8"))
        keep |= {e["uri"] for key in ("buffers", "images") for e in doc.get(key, []) if "uri" in e}
    removed = 0
    for f in sorted(terra.rglob("*")):
        if f.is_file() and f.relative_to(terra).as_posix() not in keep:
            removed += f.stat().st_size
            f.unlink()
    print(f"terra: kept {len(used)} glTFs, removed {removed / 1048576:.1f} MB of unused prototypes and textures")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True)
    ap.add_argument("--scene", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--dll", action="append", default=[])
    ap.add_argument("--source", default=str(Path(__file__).resolve().parents[2]))
    ap.add_argument("--commit", default="unknown")
    args = ap.parse_args()
    src, out = Path(args.source), Path(args.out)
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    shutil.copy2(args.exe, out / "aiverse_renderbench.exe")
    for dll in args.dll:
        if Path(dll).name.lower() == "vulkan-1.dll":
            continue   # the driver's loader, never shipped
        shutil.copy2(dll, out / Path(dll).name)
    scene = out / "scene"
    shutil.copytree(args.scene, scene, ignore=shutil.ignore_patterns("cooked.tmp", "diag-*.json", "*.ppm"))
    # Never ship third-party content even if a local run left it next to the scene.
    for bad in ("assets-incoming", "metahumans", "mocap"):
        if (scene / bad).exists():
            raise SystemExit(f"third-party folder {bad} in the scene: refusing to package")
    prune_terra(scene)
    (out / "Run Museum.bat").write_bytes(launcher("walk", "--walk --warmup 60 --samples 30", "walk").encode("ascii"))
    (out / "Video Tour.bat").write_bytes(launcher("camera tour", "--tour scene\\tour.json --warmup 120 --samples 30", "tour").encode("ascii"))
    (out / "README.txt").write_bytes("\r\n".join(README.format(commit=args.commit).splitlines()).encode("utf-8") + b"\r\n")
    (out / "THIRD-PARTY-NOTICES.txt").write_bytes(notices(src).encode("utf-8"))
    total = sum(f.stat().st_size for f in out.rglob("*") if f.is_file())
    print(f"package {out}: {sum(1 for f in out.rglob('*') if f.is_file())} files, {total / 1048576:.1f} MB")


if __name__ == "__main__":
    main()

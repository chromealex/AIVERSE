#!/usr/bin/env python3
"""Frame parity of two builds of the renderer: the same frames from each build, compared.

A renderer refactoring must not change the picture. Metal repeats these frames byte for byte. Another
GPU or driver may not, so capture the base build twice first: the difference between those two runs is the noise.

  python3 tools/renderbench/renderer_parity.py capture --bin BASE_BIN_DIR --out frames/base1
  python3 tools/renderbench/renderer_parity.py capture --bin BASE_BIN_DIR --out frames/base2
  python3 tools/renderbench/renderer_parity.py capture --bin NEW_BIN_DIR  --out frames/new
  python3 tools/renderbench/renderer_parity.py compare frames/base1 frames/base2
  python3 tools/renderbench/renderer_parity.py compare frames/base1 frames/new

BIN_DIR holds aiverse_renderbench and aiverse_client (or AiverseGame). Build both with -DAIVERSE_BUILD_RENDERBENCH=ON
and the same options. The scene (museum/) and the demo projects come from --content, this checkout by default: keep it the
same for all captures. The scene is copied next to the --out folder, without the two generated plants the checkout lacks.
The client demos run in real time and can shift between runs (model-triplanar always has several variants): repeat a
differing demo a few times for both builds and compare the sets of images.
--gfx gl|vulkan picks the backend on Windows and Linux; run each one on its own. --filter takes a part of a frame name.
"""
import argparse
import concurrent.futures
import copy
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

DEMOS = ("liqua-pools", "client-command-controls", "construction-preview", "model-triplanar", "selection-targeting")
MIRRORS = [{"center": [-17, 7.6, -3], "normal": [0, 0, 1], "size": [5, 2.6]},
           {"center": [0, 3, -8], "normal": [0, 0.2, 1], "size": [4, 4], "tint": [.9, .95, 1]},
           {"center": [17, 1.4, -4.9], "normal": [0, 0, 1], "size": [6, 2.4], "resolutionScale": .5}]
PROBES = [{"boxMin": [-22, 6, -5.5], "boxMax": [-11, 10, 5.5]}, {"boxMin": [11, 0, -5.5], "boxMax": [22, 4, 5.5]},
          {"boxMin": [-10, 0, -10], "boxMax": [10, 16, 10]}]
WATER = {"surfaces": [{"id": 1, "kind": "river", "shape": "river", "surfaceY": .4, "bottomY": -1.5,
                       "points": [[-4, -6, 3], [0, 0, 3], [5, 6, 3]], "flow": [0, 0, -1], "lod": "near", "foamWidth": .4,
                       "style": {"rapidFoamStrength": .5, "rapidFlowThreshold": .2, "rapidNoiseScale": .7,
                                 "rapidDetail": "high"}}]}
WET = {"nereidWater": WATER, "look": {"waterReflections": True}}
# The virtual sun shadow refuses scenes with these features: the vsm variants go without them, on the hdr profile.
VSM_REFUSES = ("walk", "streaming", "geometryScene", "dynamicGI", "volumetricLight", "postfx", "museum")
# Scene variants: top-level keys replace, None removes, "look" merges. Values: (changes, cameras).
VARIANTS = {
    "mirrors": ({"planarMirrors": MIRRORS}, (3, 5, 0)),
    "probes": ({"reflectionProbes": PROBES}, (3, 0, 5)),
    "water": (WET, (5, 7)),
    "waterfx": ({**WET, "planarMirrors": MIRRORS, "reflectionProbes": PROBES}, (5,)),
    "cascade": ({"look": {"sunShadowCascade": 200, "sunShadowCascadeRefresh": 2, "shadowMapSize": 2048}}, (6, 9)),
    "vsm-off": (dict.fromkeys(VSM_REFUSES), (16, 6, 5)),
    "vsm-auto": ({**dict.fromkeys(VSM_REFUSES), "look": {"sunVsmMode": "auto"}}, (16, 6, 5)),
    "vsm-combined": ({**dict.fromkeys(VSM_REFUSES), "look": {"sunVsmMode": "combined"}}, (16, 6, 5)),
    "vsm-split": ({**dict.fromkeys(VSM_REFUSES), "look": {"sunVsmMode": "split"}}, (16, 6, 5)),
    "rt": ({"rayTracing": {"scene": True}}, (3, 5)),
    "rtview": ({"rayTracing": {"scene": True, "debugView": "instance"}}, (3,)),
}
SWITCHES = {
    "gpuscene": {"AIVERSE_PERSISTENT_GPU_SCENE": "1"},
    "cpucache": {"AIVERSE_PERSISTENT_CPU_MODEL_CACHE": "1"},
    "packets": {"AIVERSE_PERSISTENT_CPU_PACKETS": "1"},
    "mdi": {"AIVERSE_METAL_CPU_MDI": "1", "AIVERSE_STATIC_CROSS_MODEL_BATCHES": "1", "AIVERSE_MDI_GEOMETRY_SORT": "1",
            "AIVERSE_CPU_MDI_ADAPTIVE": "1"},
    "icb": {"AIVERSE_GPU_ICB_RIGID": "1"},
    "macro": {"AIVERSE_MACRO_AUTO_DETAIL": "1", "AIVERSE_MACRO_LOCAL_TILES": "1", "AIVERSE_MACRO_TILE_DEMANDS": "1"},
    "layoutoff": {"AIVERSE_MDI_LAYOUT_CACHE": "off"},
}


def prepare_scene(source, scene_dir):
    if not scene_dir.is_dir():
        shutil.copytree(source, scene_dir, ignore=shutil.ignore_patterns(".cache"))
    base = json.loads((source / "scene.json").read_text(encoding="utf-8"))
    base["models"] = [m for m in base["models"] if "PLACEHOLDER" not in m["path"]]
    base["pointShadowResolution"] = 64   # faster to load
    (scene_dir / "parity-base.json").write_text(json.dumps(base), encoding="utf-8")
    for name, (changes, _) in VARIANTS.items():
        scene = copy.deepcopy(base)
        for key, value in changes.items():
            if value is None:
                scene.pop(key, None)
            elif key == "look":
                scene.setdefault("look", {}).update(value)
            else:
                scene[key] = value
        (scene_dir / f"parity-{name}.json").write_text(json.dumps(scene), encoding="utf-8")


def shots():
    """(name, scene file or demo project, camera or None, profile, extra arguments, environment)"""
    out = [(f"demo-{d}", f"demos/{d}", None, "", [], {}) for d in DEMOS]
    out += [(f"museum-{c:02}", "parity-base.json", c, "full", [], {}) for c in range(17)]
    for name, (_, cameras) in VARIANTS.items():
        out += [(f"v-{name}-{c:02}", f"parity-{name}.json", c, "hdr" if name.startswith("vsm") else "full", [], {})
                for c in cameras]
    out += [(f"rtrefl-{m}", "parity-rt.json", 3, "full", ["--rt-reflections", m], {}) for m in ("ssr", "hybrid", "full")]
    out += [("low-06", "parity-water.json", 5, "low", [], {}), ("basic-06", "parity-water.json", 5, "baseline", [], {})]
    for name, env in SWITCHES.items():
        out += [(f"e-{name}-{c:02}", "parity-base.json", c, "full", [], env) for c in (0, 5)]
    return out


def program(folder, names):
    for name in names:
        for path in (folder / name, folder / f"{name}.exe", folder / f"{name}.app/Contents/MacOS/{name}"):
            if path.is_file():
                return str(path)
    sys.exit(f"none of {', '.join(names)} in the --bin folder")


def capture(a):
    bench = program(a.bin, ("aiverse_renderbench",))
    client = program(a.bin, ("aiverse_client", "AiverseGame"))
    a.out.mkdir(parents=True, exist_ok=True)
    scene = a.out.parent / "parity-scene"
    prepare_scene(a.content / "museum", scene)

    def run(shot):
        name, source, camera, profile, extra, env = shot
        image = a.out / f"{name}.ppm"
        image.unlink(missing_ok=True)
        e = dict(os.environ, AIVERSE_SEED="7", AIVERSE_ENGINE_DIR=str(a.content), AIVERSE_AUDIO="off",
                 AIVERSE_NO_FOCUS="1", AIVERSE_BACKGROUND="1", **env)
        if a.gfx:
            e["AIVERSE_GFX"] = a.gfx
        if camera is None:
            e.update(AIVERSE_SCREENSHOT=str(image), AIVERSE_EXIT_AFTER_FRAMES="90")
            cmd = [client, "--project", str(a.content / source), "--map", "0"]
        else:
            cmd = [bench, "--scene", str(scene / source), "--profile", profile, "--camera", str(camera), "--warmup", "24",
                   "--samples", "30", "--freeze-time", "0.5", "--output", str(a.out / f"{name}.json"),
                   "--capture", str(image), *extra]
        with open(a.out / f"{name}.log", "w") as log:
            try:
                code = subprocess.run(cmd, env=e, stdout=log, stderr=subprocess.STDOUT, timeout=a.timeout, cwd=a.out).returncode
            except subprocess.TimeoutExpired:
                code = "timeout"
        note = ""
        if name.startswith("v-vsm") and "off" not in name and code == 0:
            shadow = json.loads((a.out / f"{name}.json").read_text(encoding="utf-8")).get("sunVsm", {})
            note = "" if shadow.get("admitted") else f" VIRTUAL SHADOW OFF: {shadow.get('reason')}"
        return name, code, image.is_file(), note

    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        for name, code, saved, note in pool.map(run, [s for s in shots() if a.filter in s[0]]):
            bad += not saved or code != 0 or bool(note)
            print(f"{name:32} exit {code} {'saved' if saved else 'NO IMAGE'}{note}", flush=True)
    print(f"failed: {bad}")
    return 1 if bad else 0


def pixels(path):
    """Size and RGB bytes of a binary PPM."""
    data = path.read_bytes()
    magic, width, height, depth, body = data.split(None, 4) if data[:2] == b"P6" else (None,) * 5
    if magic is None or depth != b"255":
        sys.exit(f"{path.name}: not an 8-bit P6 image")
    count = int(width) * int(height) * 3
    return (int(width), int(height)), data[-count:]


def compare(a):
    left, right = ({p.name for p in d.glob("*.ppm")} for d in (a.first, a.second))
    for name in sorted(left ^ right):
        print(f"{name}: only in one folder")
    different = 0
    for name in sorted(left & right):
        x, y = a.first / name, a.second / name
        if x.read_bytes() == y.read_bytes():
            continue
        different += 1
        (size, x), (other, y) = pixels(x), pixels(y)
        if size != other:
            print(f"{name}: size {size} against {other}")
            continue
        steps = [abs(p - q) for p, q in zip(x, y)]
        touched = sum(any(steps[i:i + 3]) for i in range(0, len(steps), 3))
        print(f"{name}: {300 * touched / len(steps):.3f}% of pixels differ, largest step {max(steps)}/255, "
              f"mean {sum(steps) / len(steps):.4f}")
    print(f"{len(left & right)} compared, {different} different, {len(left ^ right)} without a pair")
    return 1 if different or left ^ right or not left else 0


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="action", required=True)
    c = sub.add_parser("capture")
    c.add_argument("--bin", type=Path, required=True)
    c.add_argument("--out", type=Path, required=True)
    c.add_argument("--content", type=Path, default=Path(__file__).resolve().parents[2])
    c.add_argument("--gfx", choices=("gl", "vulkan"))
    c.add_argument("--filter", default="")
    c.add_argument("--jobs", type=int, default=1)
    c.add_argument("--timeout", type=int, default=300)
    d = sub.add_parser("compare")
    d.add_argument("first", type=Path)
    d.add_argument("second", type=Path)
    a = p.parse_args()
    if a.action == "compare":
        return compare(a)
    a.bin, a.out, a.content = (x.resolve() for x in (a.bin, a.out, a.content))
    return capture(a)


if __name__ == "__main__":
    sys.exit(main())

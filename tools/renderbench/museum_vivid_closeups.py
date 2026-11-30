#!/usr/bin/env python3
"""Close-up test cameras for the VIVID humans of a generated museum scene (hall 6 portraits).

  python3 museum_vivid_closeups.py <scene.json> <out.json> [--metahumans <dir>] [--only face,hair,eyes]

For every imported human of scene["vivid"]["humans"] (standOn, yawDegrees) adds cameras
"face-<name>" (0.55 m, fov 30), "eyes-<name>" (0.45 m, fov 12) and "hair-<name>" (0.61 m, 35 deg to the
side, from above, fov 24) in front of the face, like the round-5 VIVID review shots. The head height is
0.935 x the package height (metahumans/index.json "height") or the measured round-5 value per name.
With --metahumans the humans' package / materials paths are pointed at that prepared folder
(museum_metahumans.py output), so one scene can be rendered with "before" and "after" packages.
Test tool only: writes a new scene file, never changes the input.
"""
import argparse
import json
import math
from pathlib import Path

# Head (eye-line) height above the floor measured on the round-5 packages (scene v3, 2026-11-30).
HEAD = {"ada": 1.53275, "taro": 1.64495, "bo": 1.701, "bruce": 1.85065}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("scene"); ap.add_argument("out")
    ap.add_argument("--metahumans"); ap.add_argument("--only", default="face,eyes,hair")
    a = ap.parse_args()
    scene = json.loads(Path(a.scene).read_text())
    heights = {}
    index = None
    if a.metahumans:
        index = {p["name"]: p for p in json.loads((Path(a.metahumans) / "index.json").read_text())["packages"]}
        heights = {k: float(v.get("height", 0)) for k, v in index.items()}
    kinds = set(a.only.split(","))
    cams = [c for c in scene.get("cameras", []) if not c.get("name", "").split("-")[0] in ("face", "eyes", "hair")]
    for h in scene.get("vivid", {}).get("humans", []):
        if h.get("kind") != "imported" or "standOn" not in h:
            continue
        name = h["id"].split("-", 1)[-1]
        if index is not None and name in index:
            h["package"] = index[name]["model"]
            if index[name].get("materials"):
                h["materials"] = index[name]["materials"]
        x, y, z = h["standOn"]
        head = y + (HEAD.get(name) or 0.935 * (heights.get(name) or 1.75))
        yaw = math.radians(float(h.get("yawDegrees", 0)))

        def cam(kind, dist, side, dy_target, dy_eye, fov):
            t = [x, head + dy_target, z]
            ang = yaw + math.radians(side)
            return {"name": f"{kind}-{name}", "eye": [x + dist * math.sin(ang), t[1] + dy_eye, z + dist * math.cos(ang)],
                    "target": t, "fovYDegrees": fov}
        if "face" in kinds:
            cams.append(cam("face", 0.55, 0, 0.0, 0.03, 30))
        if "eyes" in kinds:
            cams.append(cam("eyes", 0.45, 0, -0.03, 0.01, 12))
        if "hair" in kinds:
            cams.append(cam("hair", 0.61, 35, 0.07, 0.06, 24))
    scene["cameras"] = cams
    Path(a.out).write_text(json.dumps(scene))
    for i, c in enumerate(cams):
        if c["name"].split("-")[0] in kinds:
            print(i, c["name"])


if __name__ == "__main__":
    main()

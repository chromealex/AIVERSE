"""Coastal meadow for the museum, using TerraWeave clumps from the same vegetation export."""
import json
import math
from pathlib import Path
import random
import sys

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "terrain"))
from grass_clump_field import merge_prototypes, yaw_quat

# The first nine patches are the atrium. Extra prototypes sample its flat, fully
# covered margins. Their local roots are lowered back to coastal ground below.
PROTOTYPES = ("grass-10.gltf", "grass-11.gltf", "grass-12.gltf")


def field_patches():
    meadow = {"preset": "meadow", "species": [
        {"preset": "meadowFine", "weightPermille": 520, "heightCm": 58, "halfWidthMm": 10},
        {"preset": "broadBlade", "weightPermille": 340, "heightCm": 74, "halfWidthMm": 15},
        {"preset": "tallDry", "weightPermille": 140, "heightCm": 90, "halfWidthMm": 9}],
        "clumps": {"spacingCm": 32, "radiusCm": 25, "gapPermille": 25}}
    for sp, mid, tip in zip(meadow["species"],
                            ([89, 129, 48], [68, 112, 40], [124, 134, 62]),
                            ([148, 176, 83], [112, 155, 63], [175, 167, 92])):
        sp.update(midColor=mid, tipColor=tip, halfWidthMm=sp["halfWidthMm"] + 6)
    return [dict(minX=x, minZ=z, maxX=x+200, maxZ=z+200, blades=1350,
                 meadow=meadow, bladeSegments=2)
            for x, z in [(-210, -210), (10, -210), (-100, 75)]]


def placements(grid, step):
    rng = random.Random(2718)
    angles = grid.shape[1]
    for i in range(-25, 26):
        for j in range(-25, 26):
            x, z = (3.7 * (q + rng.uniform(-.23, .23)) for q in (i, j))
            r = math.hypot(x, z)
            if not 34 < r < 94 or (x > 18 and abs(z) < 11):
                continue
            a = math.atan2(z, x) % math.tau
            ring, sector = int(r / step), int(a * angles / math.tau) % angles
            y = float(grid[ring:ring+2, [sector, (sector+1) % angles]].min())
            if y < -1.45:
                continue
            vigor = .5 + .25*math.sin(x*.31+z*.09) + .25*math.cos(z*.37-x*.12)
            yaw = rng.uniform(0, math.tau)
            width = rng.uniform(2.26, 2.78)
            height = 1.20 * rng.uniform(.84, 1.16) * (.80 + .60*vigor)
            # Native patches are 2 m squares with the origin in one corner.
            dx = width * (math.cos(yaw) + math.sin(yaw))
            dz = width * (math.cos(yaw) - math.sin(yaw))
            yield rng.randrange(len(PROTOTYPES)), [x-dx, y-.30*height-.045, z-dz], yaw, [width, height, width]


def bind_field(scene, recipe):
    near = recipe["terra"]["nearGround"]
    grid = np.fromfile(scene / near["file"], dtype=np.float32).reshape(near["rings"], near["angles"])
    dest = scene / "coast"
    dest.mkdir(exist_ok=True)
    doc, bases = merge_prototypes([scene / "terra" / name for name in PROTOTYPES], dest, [155, 70])
    # Viewed from above the roof, the near blades project below a pixel.
    # Start with the exporter's width-compensated middle LOD. Keep the last
    # tier attached to it and discard back faces with inverted sky normals.
    # The atrium binder recognizes its blade ribbons by material name.
    # Coastal instances use the exported middle and distant LODs instead.
    doc["materials"][0]["name"] = "TerraWeave Coastal Grass"
    doc["materials"][0]["doubleSided"] = False
    doc["materials"][0]["pbrMetallicRoughness"]["baseColorFactor"] = [.57, .92, .66, 1]
    for i, base in enumerate(bases):
        middle, distant = doc["meshes"][base]["extras"].pop("rtsLods")
        bases[i] = middle["mesh"]
        doc["meshes"][bases[i]].setdefault("extras", {})["rtsLods"] = [distant]
    for k, pos, yaw, scale in placements(grid, near["stepM"]):
        doc["scenes"][0]["nodes"].append(len(doc["nodes"]))
        doc["nodes"].append(dict(mesh=bases[k], translation=[round(v, 3) for v in pos],
                                 rotation=yaw_quat(yaw), scale=[round(v, 3) for v in scale]))
    (dest / "field.gltf").write_text(json.dumps(doc, separators=(",", ":")))
    (dest / "field.gltf.batching.json").write_text(json.dumps(
        dict(autoLod=True, independentShadowLod=True, cullPixels=9)))
    recipe["models"].append(dict(id="terra-coast", path="coast/field.gltf", bake=False))
    if recipe.get("streaming", {}).get("enabled"):
        # Prefetch on the stairs. Keep the field out of the indoor draw list.
        from museum_arch import ROOF_TOP
        recipe["streaming"]["cells"].append(dict(id="coast-field", models=["terra-coast"],
            bounds={"min": [-96, ROOF_TOP, -96], "max": [96, ROOF_TOP+15, 96]},
            prefetchDistance=4, unloadDistance=6, minResidentSeconds=3, releaseDelaySeconds=4))

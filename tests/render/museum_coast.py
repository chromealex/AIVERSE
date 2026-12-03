"""Check the actual landscape export and the common sea datum without baking a museum."""
import json
import math
from pathlib import Path
import sys
import tempfile
from unittest.mock import patch

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/renderbench"))
import museum_showcase as museum
import museum_meadow as meadow
import museum_macro as macro


def main():
    with patch.object(museum, "terra_ground_material", return_value={}):
        land = museum.terra_recipe()
    ocean, = museum.ocean_recipe()["surfaces"]
    forest = land["terraweaveForest"]
    assert ocean["kind"] == "ocean" and ocean["oceanLod"] == "rings"
    assert forest["seaLevelCm"] == ocean["surfaceY"] * 100
    assert forest["seaLevelCm"] < land["treeLineMinCm"] < museum.A.GROUND_Y * 100
    assert (2 * forest["radiusChunks"] + 1) ** 2 <= forest["maxResidentChunks"] <= 32
    assert forest["cullRangeCm"] <= 16000
    extent = land["terrainTiles"]["extentM"]
    assert ocean["oceanPatchRadius"] > math.sqrt(2) * extent
    for peak in land["peaks"]:
        for axis in "XZ":
            assert abs(peak[axis.lower() + "Cm"]) + peak["radius" + axis + "cm"] < extent * 100
    floor = museum.ocean_floor()
    assert len(floor.i) == 6
    assert all(y < land["terrain"]["baseHeightCm"]/100 - 8.5 and
               abs(x) > museum.OCEAN_FAR and abs(z) > museum.OCEAN_FAR for x, y, z in floor.p)
    snapshot = museum.ground_snapshot()
    assert len(snapshot["patches"]) == 9 + len(meadow.PROTOTYPES)
    assert all(p["meadow"]["preset"] == "meadow" for p in snapshot["patches"][9:])
    museum.A.landscape()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "shore.bin"
        museum.write_terra_near_ground(path)
        near = land["nearGround"]
        grid = np.fromfile(path, dtype=np.float32).reshape(near["rings"], near["angles"])
        assert np.isfinite(grid).all()
        # Use real field assembly with minimal native-style LOD chains. A nested
        # chain is invalid in the scene loader even if the root is never drawn.
        root = Path(tmp)
        (root / "terra").mkdir()
        for name in meadow.PROTOTYPES:
            prototype = dict(buffers=[], bufferViews=[], accessors=[], materials=[{"pbrMetallicRoughness": {}}],
                             nodes=[dict(mesh=0)], meshes=[dict(primitives=[]) for _ in range(3)])
            prototype["meshes"][0]["extras"] = {"rtsLods": [{"mesh": 1}, {"mesh": 2}]}
            (root / "terra" / name).write_text(json.dumps(prototype))
        scene = dict(terra=dict(nearGround=dict(near, file=path.name)), models=[],
                     streaming=dict(enabled=True, cells=[]))
        meadow.bind_field(root, scene)
        # Re-running planter preparation must leave the batched coastline alone.
        recipe = dict(scene, model="hall.glb")
        with patch.object(macro, "bind_model") as bind:
            macro.bind_scene(root, recipe, root)
            bind.assert_not_called()
        assert scene["streaming"]["cells"][0]["models"] == [scene["models"][0]["id"]]
        doc = json.loads((root / scene["models"][0]["path"]).read_bytes())
        assert len({n["mesh"] for n in doc["nodes"]}) == len(meadow.PROTOTYPES)
        for mesh in doc["meshes"]:
            for lod in mesh.get("extras", {}).get("rtsLods", []):
                assert not doc["meshes"][lod["mesh"]].get("extras", {}).get("rtsLods")
        field = list(meadow.placements(grid, near["stepM"]))
        assert field == list(meadow.placements(grid, near["stepM"]))
        assert 1200 <= len(field) <= 2000
        assert {i for i, *_ in field} == set(range(len(meadow.PROTOTYPES)))
        for _, (x, y, z), yaw, (w, h, _) in field:
            x += w * (math.cos(yaw) + math.sin(yaw))
            z += w * (math.cos(yaw) - math.sin(yaw))
            assert 33.99 < math.hypot(x, z) < 94.01
            assert not (x > 18 and abs(z) < 11)
            assert y + .30*h > ocean["surfaceY"]
        assert grid[:int(75 / near["stepM"])].min() > ocean["surfaceY"]
        assert grid[-1].max() < ocean["surfaceY"]
        assert np.allclose(grid[0], museum.A.GROUND_Y)
    print("Coast export, shoreline, island extent and forest budget OK")


if __name__ == "__main__":
    main()

"""Check the actual landscape export and the common sea datum without baking a museum."""
import math
from pathlib import Path
import sys
import tempfile
from unittest.mock import patch

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/renderbench"))
import museum_showcase as museum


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
    museum.A.landscape()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "shore.bin"
        museum.write_terra_near_ground(path)
        near = land["nearGround"]
        grid = np.fromfile(path, dtype=np.float32).reshape(near["rings"], near["angles"])
        assert np.isfinite(grid).all()
        assert grid[:int(75 / near["stepM"])].min() > ocean["surfaceY"]
        assert grid[-1].max() < ocean["surfaceY"]
        assert np.allclose(grid[0], museum.A.GROUND_Y)
    print("Coast export, shoreline, island extent and forest budget OK")


if __name__ == "__main__":
    main()

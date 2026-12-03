"""Check colony geometry on inclined bark, optionally inspect a cooked museum oak."""
import argparse
import json
from pathlib import Path

import numpy as np

from arbor_moss import FORMS, bark_hits, colony
from museum_oak import export_oak


def check_geometry():
    # Two overlapping surfaces. The nearer face must win with either winding.
    xy = np.array([[-1., -1.], [1., -1.], [1., 1.], [-1., 1.]])
    front = np.column_stack((xy, 1. + xy[:, 0]*.3))
    p = np.vstack((front, front*.5))
    faces = np.array([[0, 1, 2], [0, 3, 2], [4, 5, 6], [4, 7, 6]])
    normal = np.array([-.3, 0., 1.])/np.sqrt(1.09)
    total = np.zeros(3, dtype=int)
    for form in FORMS:
        tiers, info = colony(p, faces, [0, 0], form, 123)
        repeated, _ = colony(p, faces, [0, 0], form, 123)
        n = info["leaves"]
        counts = info["triangles"]
        assert counts[0] > counts[1] > counts[2]
        total += counts
        for part, other in zip(tiers, repeated):
            assert np.array_equal(part.p, other.p) and part.i == other.i and part.c == other.c
            assert np.isfinite(part.p).all() and np.isfinite(part.n).all()
            assert np.allclose(np.linalg.norm(part.n, axis=1), 1.)
            assert np.shape(part.c) == (len(part.p), 4)
            assert min(part.i) == 0 and max(part.i) < len(part.p)
        # The pad boundary is embedded in the front bark surface. Its
        # centre protrudes, and each coarse organ keeps the same apex.
        sides = (24, 16, 12) if form == "creeping" else (46, 32, 28)
        for tier, sectors in zip(tiers, sides):
            rim = tier.p[-sectors:]
            assert np.allclose(rim @ normal - normal[2], -.00022*normal[2])
            assert np.max(tier.p @ normal - normal[2]) > 0.
        n = FORMS[form][1]*FORMS[form][2]
        near = tiers[0].p[:7*n].reshape(-1, 7, 3)
        middle = tiers[1].p[:3*n].reshape(-1, 3, 3)
        assert np.array_equal(near[:, -1], middle[:, -1])
        assert np.allclose(near[:, :2].mean(1), middle[:, :2].mean(1))
        assert np.mean(np.array(tiers[0].c)[:7*n:7, 1]) < np.mean(np.array(tiers[0].c)[6:7*n:7, 1])*.1
    assert (total <= [90000, 18000, 1200]).all()
    try:
        bark_hits(p, faces, np.array([[2., 0.]]))
    except ValueError:
        pass
    else:
        raise AssertionError("Missing bark accepted")
    print("Moss geometry, grounding, determinism and tier budgets", total.tolist())


def check_cook(folder):
    report = export_oak(folder)
    files = [folder / name for name in ("oak.bin", "oak.gltf", "metrics.json")]
    stamps = [p.stat().st_mtime_ns for p in files]
    assert export_oak(folder) == report
    assert stamps == [p.stat().st_mtime_ns for p in files]
    doc = json.loads(files[1].read_bytes())
    active = {n["mesh"] for n in doc["nodes"]}
    colonies = [i for i in active if doc["meshes"][i]["name"].startswith("Moss ")]
    assert len(colonies) == len(FORMS) == len(report["moss"])
    for i in colonies:
        group = doc["meshes"][i]
        form = group["name"].split()[1]
        a, b = group["extras"]["aiverseLods"]
        assert a["maxPixels"] > b["maxPixels"] > 0
        assert {a["mesh"], b["mesh"]}.isdisjoint(active)
        for tier, j in enumerate([i, a["mesh"], b["mesh"]]):
            prim, = doc["meshes"][j]["primitives"]
            assert doc["materials"][prim["material"]]["name"] == "Moss shoots"
            assert doc["accessors"][prim["indices"]]["count"] == 3*report["moss"][form]["triangles"][tier]
    print("Oak cache and active moss groups", sorted(report["moss"]))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--oak", type=Path)
    args = parser.parse_args()
    check_geometry()
    if args.oak:
        check_cook(args.oak)

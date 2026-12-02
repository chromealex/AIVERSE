"""Verify the shipped museum's bindings and the native close-up frame reports."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path

from museum_macro import bind_scene


def verify(scene, captures):
    recipe = json.loads((scene / "scene.json").read_bytes())
    assert recipe["macroMode"] == "auto"
    models = [scene / recipe["model"], scene / "landscape.gltf"]
    models.extend(scene / m["path"] for m in recipe["models"] if m.get("id", "").startswith("terra-"))

    def digest():
        return [hashlib.sha256(path.read_bytes()).digest() for path in models]

    before = digest()
    assets = Path(__file__).resolve().parents[2] / "demos/museum/macro"
    bind_scene(scene, recipe, assets)
    assert before == digest(), "packaged material binding was incomplete"
    counts = Counter()
    for path in models:
        doc = json.loads(path.read_bytes())
        for mat in doc["materials"]:
            profile = mat.get("extras", {}).get("aiverseMacro")
            if profile:
                counts[mat["name"]] += 1
                for binding in (mat["normalTexture"], profile.get("heightTexture")):
                    if binding:
                        image = doc["textures"][binding["index"]]["source"]
                        assert (path.parent / doc["images"][image]["uri"]).is_file()
    assert counts == {"Soil": 1, "Meadow": 1, "TerraWeave Bark": 1,
                      "TerraWeave Foliage": 1, "TerraWeave Meadow Grass": 9}, counts
    print("Museum material bindings and texture references verified:", dict(counts))
    for name, tier in (("oak", 2), ("grass", 2), ("soil", 3)):
        report = json.loads((captures / (name + "-report.json")).read_bytes())
        assert report["complete"] and not report["assetWarnings"] and report["frames"]
        for frame in report["frames"]:
            assert frame["macroAutoDetail"] and not frame["macroModelError"]
            assert frame["macroDetailDraws"][tier] > 0
        print(name, "MACRO", tier, report["device"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scene", type=Path)
    parser.add_argument("captures", type=Path)
    args = parser.parse_args()
    verify(args.scene, args.captures)

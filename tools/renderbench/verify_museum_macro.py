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
    assert all(m.get("id") != "macro-meadow-blade" for m in recipe["models"])
    assert sum(m.get("id") == "macro-soil-relief" for m in recipe["models"]) == 1
    assert recipe.get("macroShadowRadius") != 14., "walk uses local planter shadow bounds"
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
            if mat.get("name") == "TerraWeave Meadow Grass":
                assert profile and profile["mode"] == "normalHeight"
                transmission = mat["extras"]["aiverseSubsurface"]
                assert transmission["strength"] > 0 and transmission["backlight"] > 0
                assert all(doc["materials"][primitive["material"]] == mat
                           for mesh in doc["meshes"] for primitive in mesh["primitives"])
            if profile:
                counts[mat["name"]] += 1
                for binding in (mat["normalTexture"], profile.get("heightTexture")):
                    if binding:
                        image = doc["textures"][binding["index"]]["source"]
                        assert (path.parent / doc["images"][image]["uri"]).is_file()
    expected = {"Soil": 1, "Meadow": 1, "TerraWeave Meadow Grass": 9}
    for name in ("bark", "branch bark", "shoot bark", "leaf lamina", "leaf sunlit growth", "leaf mature"):
        expected["Terra oak " + name] = 1
    assert counts == expected, counts
    oak = json.loads((scene / "oak/oak.gltf").read_bytes())
    soil = json.loads((scene / "specimens/soil-relief.gltf").read_bytes())
    profile = soil["materials"][0]["extras"]["aiverseMacro"]
    bark = next(m for m in oak["materials"] if m["name"] == "Terra oak bark")
    wood = bark["extras"]["aiverseMacro"]
    assert wood["mode"] == "normalHeight" and wood["maxDisplacementMetres"] == .010
    assert bark["normalTexture"]["index"] != wood["heightTexture"]["index"]
    from PIL import Image
    for channel in ("albedo", "normal"):
        with Image.open(scene / f"specimens/soil_{channel}.png") as image:
            assert image.size == (4096, 4096)
    layer, = [m for m in recipe["models"] if m.get("id") == "macro-soil-relief"]
    grid = layer["detailGrid"]
    assert grid["radius"] == 4.3 and grid["center"] == [0., 0.]
    assert profile["tileMetres"] == [grid["step"]]*2
    primary = json.loads(models[0].read_bytes())
    bed, = [m for m in primary["materials"] if m["name"] == "Soil"]
    base = bed["pbrMetallicRoughness"]["baseColorTexture"]
    transform = base["extensions"]["KHR_texture_transform"]
    from macro_vegetation_profiles import SAND_TILE
    for i, x in enumerate(layer["translation"][::2]):
        scale = transform["scale"][i] / SAND_TILE[i]
        assert abs(scale*grid["step"] - 1) < 1e-6
        assert abs((x*scale + transform["offset"][i]) % 1 - .5) < 1e-6
    def image_path(doc, ref):
        return doc["images"][doc["textures"][ref["index"]]["source"]]["uri"]
    for model in (primary, soil):
        material = bed if model is primary else soil["materials"][0]
        maps = material["pbrMetallicRoughness"]
        macro = material["extras"]["aiverseMacro"]
        assert macro["grain"] == profile["grain"]
        for ref, suffix in ((maps["baseColorTexture"], "albedo"), (maps["metallicRoughnessTexture"], "orm"),
                            (material["normalTexture"], "normal"), (macro["heightTexture"], "height")):
            prefix = "specimens/" if model is primary else ""
            assert image_path(model, ref) == prefix + "soil_" + suffix + ".png"
    grain = profile["grain"]
    assert profile["mode"] == "granular" and grain["layoutVersion"] == 10
    assert 0 < grain["minDiameter"] < grain["maxDiameter"] <= 2*grain["cellMetres"]
    assert 0 < grain["maxHeight"] <= .000039 <= profile["maxDisplacementMetres"]
    for model in (oak, soil):
        active = {node["mesh"] for node in model["nodes"] if "mesh" in node}
        assert active
        for index in active:
            mesh = model["meshes"][index]
            if mesh["name"].startswith("Oak wood"):
                continue
            level, = mesh["extras"]["aiverseLods"]
            assert level["mesh"] not in active and level["maxPixels"] > 0
            near = mesh["primitives"][0]
            far = model["meshes"][level["mesh"]]["primitives"][0]
            assert near["material"] == far["material"]
            assert model["accessors"][near["indices"]]["count"] > model["accessors"][far["indices"]]["count"]
    for mesh in oak["meshes"]:
        if mesh["name"].startswith("leaf"):
            mat = oak["materials"][mesh["primitives"][0]["material"]]
            assert mat["doubleSided"] and mat["alphaMode"] == "OPAQUE"
            assert mat["extras"]["aiverseSubsurface"]["localLights"]
            assert mat["extras"]["aiverseMacro"]["mode"] == "normalHeight"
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

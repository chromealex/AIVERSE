"""Bind the native MACRO profiles to the museum's existing glTF materials."""
import copy
import filecmp
import json
from pathlib import Path
import shutil

from macro_vegetation_profiles import SAND_TILE, grass_profile, soil_profile

PLANTER_CENTER = (-3.382, .30, .620)


def texture(doc, directory, source):
    dest = directory / "textures" / ("museum_" + source.name)
    dest.parent.mkdir(exist_ok=True)
    if not dest.exists() or not filecmp.cmp(source, dest, shallow=False):
        shutil.copyfile(source, dest)
    return texture_reference(doc, "textures/" + dest.name)


def texture_reference(doc, filename):
    image = {"uri": filename}
    images = doc.setdefault("images", [])
    if image not in images:
        images.append(image)
    item = {"source": images.index(image)}
    textures = doc.setdefault("textures", [])
    if item not in textures:
        textures.append(item)
    return {"index": textures.index(item)}


def bind_soil(doc, directory, assets, mat):
    """Share the insert's material and align its centre to the planter fan UVs."""
    src = assets / "specimens"
    bed = json.loads((src / "soil-relief.gltf").read_bytes())
    source = bed["materials"][0]
    profile = copy.deepcopy(source["extras"]["aiverseMacro"])
    tile = profile["tileMetres"]
    transform = dict(scale=[a/b for a, b in zip(SAND_TILE, tile)],
                     offset=[round((.5-x/b) % 1, 9) for x, b in zip(PLANTER_CENTER[::2], tile)])
    dest = directory / "specimens"
    dest.mkdir(exist_ok=True)

    def shared(info, transform_uv=True):
        image = bed["textures"][info["index"]]["source"]
        name = bed["images"][image]["uri"]
        target = dest / name
        if not target.exists() or not filecmp.cmp(src / name, target, shallow=False):
            shutil.copy2(src / name, target)
        ref = texture_reference(doc, "specimens/" + name)
        if transform_uv:
            ref["extensions"] = {"KHR_texture_transform": transform}
        return ref

    used = doc.setdefault("extensionsUsed", [])
    if "KHR_texture_transform" not in used:
        used.append("KHR_texture_transform")
    profile["heightTexture"] = shared(profile["heightTexture"], False)
    pbr = dict(source["pbrMetallicRoughness"])
    for key in ("baseColorTexture", "metallicRoughnessTexture"):
        pbr[key] = shared(pbr[key])
    mat.update(pbrMetallicRoughness=pbr, normalTexture=shared(source["normalTexture"]),
               occlusionTexture=shared(source["occlusionTexture"]))
    return profile


def bind_model(path, assets):
    doc = json.loads(path.read_bytes())
    changed = False
    count = 0
    for mat in doc.get("materials", []):
        name = mat.get("name")
        if name == "Soil":
            before = copy.deepcopy(mat)
            profile = bind_soil(doc, path.parent, assets, mat)
            changed |= mat != before
        elif name in ("Meadow", "TerraWeave Meadow Grass"):
            grass = name == "TerraWeave Meadow Grass"
            prefix = "grass" if grass else "soil"
            maps = assets / "specimens" if grass else assets
            normal = texture(doc, path.parent, maps / (prefix + "_normal.png"))
            height = texture(doc, path.parent, maps / (prefix + "_height.png"))
            profile = grass_profile(height) if grass else soil_profile(height)
            if grass:
                pbr = mat["pbrMetallicRoughness"]
                for key, file in (("baseColorTexture", "grass_albedo.png"), ("metallicRoughnessTexture", "grass_orm.png")):
                    info = texture(doc, path.parent, maps / file)
                    if pbr.get(key) != info:
                        pbr[key] = info
                        changed = True
                transmission = mat.setdefault("extras", {}).setdefault("aiverseSubsurface", {})
                for key, value in {"preset": "grass", "mode": "thin", "thinTransmission": .50,
                                   "strength": .12, "wrap": .22, "backlight": .50,
                                   "color": [.56, .84, .30], "mfp": [.00012, .00028, .00010],
                                   "transmissionTint": [1, 1, .76], "localLights": True,
                                   "thickness": .00016, "thicknessChannel": "r",
                                   "thicknessTexture": texture(doc, path.parent, maps / "grass_thickness.png")}.items():
                    if transmission.get(key) != value:
                        transmission[key] = value
                        changed = True
            if name == "Meadow":
                profile["tileMetres"] = [6., 6.]  # Existing outdoor albedo repeats every six metres.
            if mat.get("normalTexture") != normal:
                mat["normalTexture"] = normal
                changed = True
        elif name == "TerraWeave Bark" and "normalTexture" in mat:
            pbr = mat.get("pbrMetallicRoughness", {})
            base = pbr.get("baseColorTexture")
            if base is None:
                continue
            image = doc["textures"][base["index"]]["source"]
            if Path(doc["images"][image].get("uri", "")).name != "oak_bark_basecolor.png":
                continue
            normal = texture(doc, path.parent, assets / "oak_normal.png")
            height = texture(doc, path.parent, assets / "oak_height.png")
            profile = dict(version=1, mode="normalHeight", maxDetail=3, tileMetres=[.24, .36],
                           maxDisplacementMetres=.002, heightTexture=height)
            # Arbor wraps one source tile around the mature trunk. At the museum's
            # 0.58 scale its circumference is about 1.7 m and one axial UV unit
            # spans about 0.58 m. Match the 24 x 36 cm bark scan on that trunk.
            transform = {"scale": [7., 1.6]}
            for info in (base, pbr.get("metallicRoughnessTexture"), mat.get("occlusionTexture")):
                if info is not None:
                    extensions = info.setdefault("extensions", {})
                    if extensions.get("KHR_texture_transform") != transform:
                        extensions["KHR_texture_transform"] = transform
                        changed = True
            # MACRO height inherits the material UV and accepts a plain texture index.
            normal["extensions"] = {"KHR_texture_transform": transform}
            used = doc.setdefault("extensionsUsed", [])
            if "KHR_texture_transform" not in used:
                used.append("KHR_texture_transform")
                changed = True
            if mat.get("normalTexture") != normal:
                mat["normalTexture"] = normal
                changed = True
        elif name == "TerraWeave Foliage" and "normalTexture" in mat:
            profile = dict(version=1, mode="normal", maxDetail=1, tileMetres=[.036, .072],
                           maxDisplacementMetres=.00018)
        else:
            continue
        extras = mat.setdefault("extras", {})
        if extras.get("aiverseMacro") != profile:
            extras["aiverseMacro"] = profile
            changed = True
        count += 1
    if changed:
        path.write_text(json.dumps(doc, separators=(",", ":"), ensure_ascii=False), encoding="utf-8")
    return count


def bind_scene(scene, recipe, assets):
    primary = scene / recipe["model"]
    if primary.suffix == ".gltf" and bind_model(primary, assets):
        recipe["macroMode"] = "auto"
        # The walk spans the entire building. A planter-sized moving sun
        # map drops the far wall of the 38 m gallery during an approach.
        # Only dedicated close-up tours should request local bounds.
        if recipe.get("macroShadowRadius") == recipe.get("macroShadowMinRadius") == 14.0:
            for key in ("macroShadowRadius", "macroShadowMinRadius", "macroShadowPrecision"):
                recipe.pop(key, None)
    landscape = scene / "landscape.gltf"
    if landscape.exists():
        bind_model(landscape, assets)
    for model in recipe["models"]:
        if model.get("id", "").startswith("terra-"):
            path = scene / model["path"]
            if path.suffix == ".gltf":
                bind_model(path, assets)


def bind_planter_details(scene, recipe, assets):
    """Repeat the relief over the bed, using the same UV origin as the base."""
    dest = scene / "specimens"
    dest.mkdir(exist_ok=True)
    for source in (assets / "specimens").glob("soil*"):
        target = dest / source.name
        if not target.exists() or not filecmp.cmp(source, target, shallow=False):
            shutil.copy2(source, target)
    models = recipe["models"]
    models[:] = [model for model in models if model.get("id") not in
                 ("macro-meadow-blade", "macro-soil-relief")]
    models.append({"id": "macro-soil-relief", "path": "specimens/soil-relief.gltf",
                   "translation": list(PLANTER_CENTER), "bake": False,
                   "detailGrid": {"step": .04, "center": [0., 0.], "radius": 4.3}})

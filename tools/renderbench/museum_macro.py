"""Bind the native MACRO profiles to the museum's existing glTF materials."""
import filecmp
import json
from pathlib import Path
import shutil

from macro_vegetation_profiles import grass_profile, soil_profile


def texture(doc, directory, source):
    dest = directory / "textures" / ("museum_" + source.name)
    dest.parent.mkdir(exist_ok=True)
    if not dest.exists() or not filecmp.cmp(source, dest, shallow=False):
        shutil.copyfile(source, dest)
    image = {"uri": "textures/" + dest.name}
    images = doc.setdefault("images", [])
    if image not in images:
        images.append(image)
    item = {"source": images.index(image)}
    textures = doc.setdefault("textures", [])
    if item not in textures:
        textures.append(item)
    return {"index": textures.index(item)}


def bind_model(path, assets):
    doc = json.loads(path.read_bytes())
    changed = False
    count = 0
    for mat in doc.get("materials", []):
        name = mat.get("name")
        if name in ("Soil", "Meadow", "TerraWeave Meadow Grass"):
            grass = name == "TerraWeave Meadow Grass"
            prefix = "grass" if grass else "soil"
            normal = texture(doc, path.parent, assets / (prefix + "_normal.png"))
            height = texture(doc, path.parent, assets / (prefix + "_height.png"))
            profile = grass_profile(height) if grass else soil_profile(height)
            if name == "Soil":
                # The canonical pigment and roughness follow the same grains as the height field.
                pbr = mat["pbrMetallicRoughness"]
                maps = dict(baseColorTexture=texture(doc, path.parent, assets / "soil_albedo.png"),
                            metallicRoughnessTexture=texture(doc, path.parent, assets / "soil_orm.png"),
                            baseColorFactor=[1, 1, 1, 1], roughnessFactor=1)
                if any(pbr.get(key) != value for key, value in maps.items()):
                    pbr.update(maps)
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
    landscape = scene / "landscape.gltf"
    if landscape.exists():
        bind_model(landscape, assets)
    for model in recipe["models"]:
        if model.get("id", "").startswith("terra-"):
            path = scene / model["path"]
            if path.suffix == ".gltf":
                bind_model(path, assets)

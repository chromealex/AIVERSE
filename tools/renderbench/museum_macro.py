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
    # The flat fan otherwise reflects an uninterrupted sky across the bed.
    # Retain its filtered colour and leave height and grains to the closer levels.
    profile["maxDetail"] = 1
    profile["appearance"].update(dielectricIor=1.17, diffuseCoupling=.15)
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


def comb_ribbons(positions, normals, uv, offset):
    """Reduce crossing with a common, slowly varying lean in world space."""
    import numpy as np
    start = np.flatnonzero((uv[:, 0] == 0) & (uv[:, 1] == 0))
    lengths = np.diff(np.r_[start, len(uv)])
    if not len(start) or start[0] or not np.isin(lengths, (3,5,7,9)).all():
        return False
    roots = (positions[start] + positions[start+1])*.5
    x, z = (roots[:, [0,2]] + np.asarray(offset)[[0,2]]).T
    # Group short basal leaves with their parent even on the one-segment LOD.
    basal = np.r_[False, np.linalg.norm(np.diff(roots,axis=0),axis=1)<.0001] & (lengths==3)
    lean = np.stack((.18*np.sin(3*x+2*z)+.064*np.cos(6*z),
                     .16*np.cos(2*x-3*z)+.064*np.sin(5*x)),axis=1)
    for size in np.unique(lengths):
        mask = lengths==size
        ids = start[mask,None]+np.arange(size)
        p = positions[ids]
        sides = p[:,:-1].reshape(len(p),-1,2,3)
        mid = np.concatenate((sides.mean(axis=2), p[:,-1:]),axis=1)
        base = mid[:,0:1]
        delta = mid-base
        reach = np.where(basal[mask],.17,.24)[:,None,None]
        drift = lean[mask,None,:]
        old = delta[:,:,[0,2]]
        shift = (reach-1)*old + delta[:,:,1:2]*drift
        # Keep transverse width and the precise centre of every root.
        adjusted = p.copy()
        adjusted[:,:,[0,2]] += np.repeat(shift,2,axis=1)[:,:size]
        adjusted[basal[mask],-1,1] -= .54*delta[basal[mask],-1,1]
        # Winding is (left, right, next left). An upward shading normal
        # from the meadow export can point through the back of the blade.
        # Fold each side gently around the new longitudinal tangent.
        def unit(v):
            return v/np.maximum(np.linalg.norm(v, axis=2, keepdims=True), 1e-9)
        spine = adjusted[:, :-1].reshape(len(p), -1, 2, 3)
        line = np.concatenate((spine.mean(axis=2), adjusted[:, -1:]), axis=1)
        across = unit(spine[:, :, 1] - spine[:, :, 0])
        across = np.concatenate((across, across[:, -1:]), axis=1)
        facing = unit(np.cross(across, np.gradient(line, axis=1)))
        fold = np.stack((facing-.16*across, facing+.16*across), axis=2)
        normals[ids] = unit(fold.reshape(len(p), -1, 3)[:, :size])
        normals[ids[:, -1]] = facing[:, -1]
        positions[ids] = adjusted
    return True


def vertex_array(doc, path, a, channels):
    import numpy as np
    view = doc["bufferViews"][a["bufferView"]]
    if a["componentType"] != 5126 or "byteStride" in view:
        return None
    file = path.parent / doc["buffers"][view["buffer"]]["uri"]
    if not file.is_file():
        return None
    offset = view.get("byteOffset", 0) + a.get("byteOffset", 0)
    return np.fromfile(file, dtype="<f4", count=a["count"]*channels, offset=offset).reshape(-1,channels)


def shape_blades(doc, path, attrs, offset):
    if offset is None or not all(k in attrs for k in ("POSITION", "NORMAL", "TEXCOORD_0")):
        return False
    pos, normal, uv = [doc["accessors"][attrs[k]] for k in ("POSITION", "NORMAL", "TEXCOORD_0")]
    if pos.get("name") == "Museum blade positions":
        return False
    if (pos["type"], normal["type"], uv["type"]) != ("VEC3", "VEC3", "VEC2"):
        return False
    points = vertex_array(doc, path, pos, 3)
    normals = vertex_array(doc, path, normal, 3)
    coords = vertex_array(doc, path, uv, 2)
    if points is None or normals is None or coords is None:
        return False
    if not comb_ribbons(points, normals, coords, offset):
        return False
    name = f"{path.stem}-ribbons-{attrs['POSITION']}.bin"
    with (path.parent / name).open("wb") as f:
        points.tofile(f)
        normals.tofile(f)
    doc["buffers"].append(dict(uri=name, byteLength=points.nbytes+normals.nbytes))
    for key, data, byte_offset in (("POSITION", points, 0), ("NORMAL", normals, points.nbytes)):
        doc["bufferViews"].append(dict(buffer=len(doc["buffers"])-1, byteOffset=byte_offset,
                                       byteLength=data.nbytes, target=34962))
        a = dict(bufferView=len(doc["bufferViews"])-1, componentType=5126, count=len(data), type="VEC3")
        if key == "POSITION":
            a.update(name="Museum blade positions", min=data.min(axis=0).tolist(), max=data.max(axis=0).tolist())
        attrs[key] = len(doc["accessors"])
        doc["accessors"].append(a)
    return True


def blade_pigment(doc, path, attrs):
    """Keep the original linear root pigment from being darkened twice by the leaf map."""
    import numpy as np
    if "COLOR_0" not in attrs or "TEXCOORD_0" not in attrs:
        return False
    color = doc["accessors"][attrs["COLOR_0"]]
    if color.get("name") == "Museum blade pigment":
        return False
    uv = doc["accessors"][attrs["TEXCOORD_0"]]
    if color["type"] != "VEC4" or uv["type"] != "VEC2" or uv["count"] != color["count"]:
        return False
    rgba, coords = vertex_array(doc, path, color, 4), vertex_array(doc, path, uv, 2)
    if rgba is None or coords is None:
        return False
    # The tip already has enough reflected light. Retain dry blade hue and alpha.
    basal = np.clip(1. - coords[:,1]/.63, 0., 1.)
    green = np.clip((rgba[:,1]-rgba[:,0]) / np.maximum(rgba[:,1], .001)*3., 0., 1.)
    rgba[:,:3] += (basal**2 * green)[:,None]*np.array([.038,.218,.026])
    np.clip(rgba, 0., 1., out=rgba)
    name = f"{path.stem}-color-{attrs['COLOR_0']}.bin"
    rgba.tofile(path.parent / name)
    doc["buffers"].append(dict(uri=name, byteLength=rgba.nbytes))
    doc["bufferViews"].append(dict(buffer=len(doc["buffers"])-1, byteLength=rgba.nbytes, target=34962))
    doc["accessors"].append(dict(bufferView=len(doc["bufferViews"])-1, componentType=5126,
                                 count=len(rgba), type="VEC4", name="Museum blade pigment"))
    attrs["COLOR_0"] = len(doc["accessors"])-1
    return True


def bind_model(path, assets, offset=None):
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
                # Terra meadow exports a constant +X placeholder. The native
                # importer builds a blade-aligned basis from the ribbon UVs.
                for mesh in doc.get("meshes", []):
                    for primitive in mesh["primitives"]:
                        if doc["materials"][primitive.get("material", 0)] is mat:
                            changed |= shape_blades(doc, path, primitive["attributes"], offset)
                            changed |= blade_pigment(doc, path, primitive["attributes"])
                            changed |= primitive["attributes"].pop("TANGENT", None) is not None
                # Keep the thin green sheath visible under grazing illumination.
                profile["appearance"].update(dielectricIor=1.21, diffuseCoupling=.12,
                                             firstScaleMetres=.00012)
                pbr = mat["pbrMetallicRoughness"]
                for key, file in (("baseColorTexture", "grass_albedo.png"), ("metallicRoughnessTexture", "grass_orm.png")):
                    info = texture(doc, path.parent, maps / file)
                    if key == "baseColorTexture":
                        # One 16 mm chart stretched over a whole culm loses its cells.
                        info["extensions"] = {"KHR_texture_transform": {"scale": [1., 10.]}}
                        used = doc.setdefault("extensionsUsed", [])
                        if "KHR_texture_transform" not in used:
                            used.append("KHR_texture_transform")
                    if pbr.get(key) != info:
                        pbr[key] = info
                        changed = True
                transmission = mat.setdefault("extras", {}).setdefault("aiverseSubsurface", {})
                for key, value in {"preset": "grass", "mode": "thin", "thinTransmission": .55, "anisotropy": .34,
                                   "strength": .21, "wrap": .22, "backlight": .72,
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
                bind_model(path, assets, model.get("translation", [0,0,0]))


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
                   "detailGrid": {"step": .04, "center": [0., 0.], "radius": 4.3, "grouped": True}})

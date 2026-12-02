"""Cook spatially bounded Arbor specimens and a repeatable multi-object camera route."""
import argparse
import copy
import json
import shutil
import sys
from pathlib import Path

import numpy as np
from PIL import Image

from bark_plates import apply_plates, bake_plates
from bark_specimens import BARK_TILE, Branch, camera, unit

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "models"))
from autolod import Asset, generate


def write_json(path, value):
    path.write_text(json.dumps(value, separators=(",", ":")) + "\n")


def compact_mobile(doc, path):
    """Drop superseded worker meshes and pack only the live vertex and index streams."""
    live = {node["mesh"] for node in doc["nodes"]}
    for index in tuple(live):
        live.update(level["mesh"] for level in doc["meshes"][index]["extras"]["rtsLods"])
    mesh_ids = {old: new for new, old in enumerate(sorted(live))}
    doc["meshes"] = [doc["meshes"][index] for index in sorted(live)]
    streams = set()
    for node in doc["nodes"]:
        node["mesh"] = mesh_ids[node["mesh"]]
    for mesh in doc["meshes"]:
        for level in mesh.get("extras", {}).get("rtsLods", []):
            level["mesh"] = mesh_ids[level["mesh"]]
        for prim in mesh["primitives"]:
            streams.update([prim["indices"], *prim["attributes"].values()])
    ids = {old: new for new, old in enumerate(sorted(streams))}
    buffers = [(path.parent / entry["uri"]).read_bytes() for entry in doc["buffers"]]
    packed = bytearray()
    accessors, views = [], []
    for old in sorted(streams):
        acc = dict(doc["accessors"][old])
        view = dict(doc["bufferViews"][acc["bufferView"]])
        data = buffers[view["buffer"]]
        offset = view.get("byteOffset", 0)
        packed.extend(bytes(-len(packed) % 4))
        acc["bufferView"] = len(views)
        views.append(dict(view, buffer=0, byteOffset=len(packed)))
        accessors.append(acc)
        packed.extend(data[offset:offset+view["byteLength"]])
    for mesh in doc["meshes"]:
        for prim in mesh["primitives"]:
            prim["indices"] = ids[prim["indices"]]
            prim["attributes"] = {key: ids[index] for key, index in prim["attributes"].items()}
    binary = path.with_suffix(".bin")
    binary.write_bytes(packed)
    doc.update(accessors=accessors, bufferViews=views, buffers=[dict(uri=binary.name, byteLength=len(packed))])


def cook(source, folder, branch, worker, height):
    asset = Asset(source)
    doc = copy.deepcopy(asset.doc)
    source_primitives = doc["meshes"][0]["primitives"]
    doc.update(nodes=[], meshes=[], bufferViews=[], accessors=[])
    blob = bytearray()

    def accessor(data, typ):
        index = typ == "SCALAR"
        packed = np.asarray(data, dtype="<u4" if index else "<f4")
        view = len(doc["bufferViews"])
        doc["bufferViews"].append(dict(buffer=0, byteOffset=len(blob), byteLength=packed.nbytes))
        blob.extend(packed.tobytes())
        spec = dict(bufferView=view, componentType=5125 if index else 5126, count=len(packed), type=typ)
        if typ == "VEC3":
            spec.update(min=packed.min(0).tolist(), max=packed.max(0).tolist())
        doc["accessors"].append(spec)
        return len(doc["accessors"]) - 1

    segments = [[] for _ in range(12)]
    sparse = [[] for _ in segments]
    medium = [[] for _ in segments]
    for primitive in source_primitives:
        attrs = {key: np.asarray(asset.values(idx)) for key, idx in primitive["attributes"].items()}
        faces = np.asarray(asset.values(primitive["indices"])).reshape(-1, 3)
        station = (attrs["POSITION"] - branch.centres[0]) @ branch.axis / branch.length
        face_station = station[faces].mean(1)
        if source.stem == "moss" and primitive["material"] in (1, 2):
            # Keep each complete organ in one local mesh at every distance.
            stride = 10 if primitive["material"] == 1 else 12
            face_station = station[faces[:, 0] // stride * stride]
        owners = np.clip((face_station * len(segments)).astype(int), 0, len(segments)-1)
        for i, segment in enumerate(segments):
            selected = faces[owners == i]
            if not len(selected):
                continue
            vertices, indices = np.unique(selected.ravel(), return_inverse=True)
            local = {key: accessor(values[vertices], "VEC" + str(values.shape[1])) for key, values in attrs.items()}
            section = dict(attributes=local, indices=accessor(indices, "SCALAR"), material=primitive["material"])
            segment.append(section)
            if source.stem == "moss" and primitive["material"] in (1, 2):
                if primitive["material"] == 1:
                    medium[i].append(section)
                    sparse[i].append(section)
                else:
                    # Reuse the base, midrib, margins and tip of every leaf.
                    # Four triangles retain the central fold; two retain the silhouette.
                    leaves = np.unique(selected[:, 0] // 12)[:, None, None] * 12
                    folded = [[1,5,4],[1,4,3],[3,4,10],[4,5,10]]
                    flat = [[1,5,3],[3,5,10]]
                    for chain, pattern in ((medium,folded),(sparse,flat)):
                        corners = np.searchsorted(vertices, leaves + np.array(pattern))
                        chain[i].append(dict(section, indices=accessor(corners.ravel(), "SCALAR")))

    for i, primitives in enumerate(segments):
        doc["nodes"].append(dict(mesh=i))
        doc["meshes"].append(dict(name=f"{source.stem} section {i}", primitives=primitives))
    doc["scenes"][0]["nodes"] = list(range(len(segments)))
    stem = source.stem + "-sections"
    doc["buffers"] = [dict(uri=stem+".bin", byteLength=len(blob))]
    (folder / (stem+".bin")).write_bytes(blob)
    # Large scanned displacement is already in the branch mesh.
    texture = len(doc["textures"])
    doc["textures"].append(dict(source=len(doc["images"])))
    doc["images"].append(dict(uri=height.name))
    normal_index = len(doc["textures"])
    doc["textures"].append(dict(source=len(doc["images"])))
    doc["images"].append(dict(uri="mobile-bark-normal.png"))
    doc["materials"][0]["normalTexture"] = dict(index=normal_index)
    profile = dict(version=1, mode="granular", maxDetail=3, tileMetres=list(BARK_TILE),
                   maxDisplacementMetres=.000004, heightTexture=dict(index=texture),
                   density=.55, grain=dict(seed=17829, cellMetres=.00012, minDiameter=.000035, maxDiameter=.00008, maxHeight=.000004),
                   appearance=dict(strength=.04, firstScaleMetres=.0012, minScaleMetres=.00015))
    doc["materials"][0]["extras"] = dict(aiverseMacro=profile)
    baseline = copy.deepcopy(asset.doc)
    baseline.update(materials=copy.deepcopy(doc["materials"]), images=doc["images"], textures=doc["textures"])
    write_json(folder / (source.stem+"-full.gltf"), baseline)
    write_json(folder / (source.stem+"-full.gltf.batching.json"), dict(autoLod=False, mergeRigid=False))
    write_json(folder / (stem+".gltf"), doc)
    mobile = folder / (source.stem+"-mobile.gltf")
    generate(folder / (stem+".gltf"), mobile, worker)
    doc = json.loads(mobile.read_text())
    for maximum in (2, 1):
        material = copy.deepcopy(doc["materials"][0])
        material["name"] += f" LOD{3-maximum}"
        material["extras"]["aiverseMacro"]["maxDetail"] = maximum
        doc["materials"].append(material)
    for section_index, mesh in enumerate(doc["meshes"][:len(segments)]):
        for i, level in enumerate(mesh.get("extras", {}).get("rtsLods", [])):
            level["maxPixels"] = (1200, 340, 100)[i]
            for primitive in doc["meshes"][level["mesh"]]["primitives"]:
                if primitive["material"] == 0:
                    primitive["material"] = len(doc["materials"]) - (2 if i == 0 else 1)
        levels = mesh["extras"]["rtsLods"]
        if sparse[section_index]:
            bark = copy.deepcopy(doc["meshes"][levels[-1]["mesh"]]["primitives"][0])
            bark["material"] = len(doc["materials"]) - 1
            mid_bark = copy.deepcopy(doc["meshes"][levels[0]["mesh"]]["primitives"][0])
            mid_bark["material"] = len(doc["materials"]) - 2
            levels[:] = [dict(mesh=len(doc["meshes"]), maxPixels=1200)]
            doc["meshes"].append(dict(primitives=[mid_bark, *medium[section_index]]))
            levels.append(dict(mesh=len(doc["meshes"]), maxPixels=340))
            doc["meshes"].append(dict(primitives=[bark, *sparse[section_index]]))
    apply_plates(doc)
    compact_mobile(doc, mobile)
    write_json(mobile, doc)
    write_json(Path(str(mobile)+".batching.json"), dict(autoLod=False, mergeRigid=False, independentShadowLod=True))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("specimens", "height", "worker", "output"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    folder = args.output.resolve()
    folder.mkdir(parents=True, exist_ok=True)
    branch = Branch(np.asarray(Image.open(args.height).convert("L"))/255)
    for path in [args.height, *args.specimens.glob("*.png")]:
        shutil.copy(path, folder / path.name)
    # The granular material path accepts matched height/normal images up to 512.
    # Retain high-resolution displacement in the source geometry.
    mobile_height = folder/"mobile-bark-height.png"
    Image.open(args.height).convert("L").resize((512,512), Image.Resampling.BOX).save(mobile_height)
    normal = Image.open(folder/"terra_apple_bark_normal.png").convert("RGB")
    averaged = np.asarray(normal.resize((512,512), Image.Resampling.BOX))/127.5 - 1
    Image.fromarray(np.uint8(np.rint((unit(averaged)+1)*127.5))).save(folder/"mobile-bark-normal.png")
    bake_plates(folder)
    for name in ("moss", "vine"):
        source = args.specimens / (name+".gltf")
        shutil.copy(source, folder / source.name)
        shutil.copy(source.with_suffix(".bin"), folder / (name+".bin"))
        cook(source, folder, branch, args.worker, mobile_height)
    route = []
    vine_offset = np.array([.09, .025, -.08])
    for name, station, distance in (("overview", .5, .82), ("moss", .51, .049),
                                    ("tip", .035, .005), ("vine", .5, .065), ("return", .5, .82)):
        hit, normal = branch.at(station, branch.front)
        if name == "vine":
            hit = hit + vine_offset
        pose = camera(hit, unit(normal+.22*branch.axis), distance, 42, .00015)
        if name == "tip":
            pose["target"] = (hit+.018*branch.axis).tolist()
        pose["name"] = name
        route.append(pose)
    write_json(folder/"route.json", dict(minDistanceMetres=.001, shots=[
        {"from": a, "to": b, "duration": 1.5} for a,b in zip(route, route[1:])]))
    original = json.loads((args.specimens/"moss-macro-moss.json").read_text())
    for variant, suffix in (("original",""), ("before","-full"), ("after","-mobile")):
        scene = dict(original, id="bark-"+variant, model="moss"+suffix+".gltf", cameras=route,
                     models=[dict(id="twiner", path="vine"+suffix+".gltf", translation=vine_offset.tolist())])
        if suffix:
            scene["macroMode"] = "auto"
        if variant == "after":
            scene["modelOptimization"] = dict(lod=True, instancing=True, multiDraw=True, rigidHeroTriangleBudget=90000, rigidHeroRadiusMetres=.055)
        write_json(folder/(variant+".json"), scene)


if __name__ == "__main__":
    main()

"""Export the connected TerraWeave oak for the museum's mature canopy."""
import json
from pathlib import Path
from types import SimpleNamespace

import numpy as np


def export_oak(directory):
    from museum_showcase import Scene
    from terra_apple_geometry import load_terra_tree, ROLES, native_tree, textured_oak_blades
    from terra_tree_materials import TREE_PROFILES, leaf_half_width
    from terra_bark_material import BARK_TILE, build_shoot_materials
    from terra_tree_materials import build_terra_tree_materials, build_terra_sprig_material

    directory = Path(directory)
    directory.mkdir(parents=True, exist_ok=True)
    output = directory / "oak.gltf"
    metadata = directory / "metrics.json"
    modules = Path(__file__).parent
    sources = [Path(__file__), modules / "assets/terra-oak-2718.bin.gz",
               modules / "terra_apple_geometry.py", modules / "terra_tree_materials.py",
               modules / "terra_bark_material.py"]
    if output.exists() and metadata.exists() and output.with_suffix(".bin").exists():
        if all(source.stat().st_mtime < metadata.stat().st_mtime for source in sources):
            doc = json.loads(output.read_bytes())
            if all((directory / image["uri"]).is_file() for image in doc["images"]):
                return json.loads(metadata.read_bytes())
    tree = load_terra_tree("oak", detail="textured")
    scene = Scene()
    bark_tile = (.72, .90)
    scene.materials.extend(build_terra_tree_materials(directory, scene.tex, "oak", bark_tile=bark_tile))
    scene.materials.extend(build_shoot_materials(directory, scene.tex, "oak"))

    def add(name, part, faces, material):
        vertices, local = np.unique(faces, return_inverse=True)
        mesh = SimpleNamespace(p=part["position"][vertices], n=part["normal"][vertices],
                               uv=part["uv"][vertices], i=local.reshape(-1).tolist())
        if material == 0:
            # Only mature wood uses the wider scan. Young bark retains its
            # native metric chart, even at a junction with a larger branch.
            mesh.uv *= np.asarray(BARK_TILE) / np.asarray(bark_tile)
        scene.add(name, mesh, material)

    for stage in np.unique(tree["barkStage"]):
        faces = tree["bark"]["indices"][tree["barkStage"] == stage]
        add(f"Oak wood {stage}", tree["bark"], faces, 0 if stage == 0 else int(stage) + len(ROLES))
    # Bound each native LOD decision to a spatial group of shoots. A single
    # canopy-sized bound would retain the finest level across the atrium.
    rows = native_tree("oak")[4]
    lods = []
    for index, role in enumerate(ROLES, 1):
        records = tree["geometryProof"]["leaves"][role]
        palette = rows["id"] % 100
        selected = rows[np.where(palette < 49, 1, np.where(palette < 82, 2, 3)) == index]
        assert len(records) == len(selected)
        coarse = tree[role]
        faces = coarse["indices"].reshape(len(records), -1, 3)
        cells = np.floor(selected["base"] / 1.6).astype(int)
        _, groups = np.unique(cells, axis=0, return_inverse=True)
        for group_id in np.unique(groups):
            members = np.flatnonzero(groups.ravel() == group_id)
            fine = textured_oak_blades(None, selected[members], TREE_PROFILES["oak"],
                                       leaf_half_width, close=True)
            name = f"{role}-{group_id}"
            base = len(scene.objects)
            mesh = SimpleNamespace(p=fine["position"], n=fine["normal"], uv=fine["uv"],
                                   i=fine["indices"].reshape(-1).tolist())
            scene.add(name, mesh, index)
            add(name + "-far", coarse, faces[members], index)
            diameter = float(np.linalg.norm(np.ptp(mesh.p, axis=0)))
            lods.append((base, max(48., diameter * 320.)))
        scene.materials[index]["doubleSided"] = True
        scene.materials[index]["extras"]["aiverseSubsurface"]["localLights"] = True
    scene.materials.append(build_terra_sprig_material(directory, scene.tex, "oak"))
    scene.write(output)
    doc = json.loads(output.read_bytes())
    hidden = set()
    for base, threshold in lods:
        doc["meshes"][base]["extras"] = {"aiverseLods": [{"mesh": base+1, "maxPixels": threshold}]}
        hidden.add(base+1)
    doc["nodes"] = [node for node in doc["nodes"] if node["mesh"] not in hidden]
    doc["scenes"][0]["nodes"] = list(range(len(doc["nodes"])))
    output.write_text(json.dumps(doc, separators=(",", ":")))
    near_triangles = sum(doc["accessors"][prim["indices"]]["count"] // 3
                         for node in doc["nodes"] for prim in doc["meshes"][node["mesh"]]["primitives"])
    result = dict(lodGroups=len(lods), leaves=tree["leafCount"], shoots=tree["shootCount"],
                  triangles=near_triangles, distantTriangles=tree["triangles"], cameras=tree["cameras"])
    metadata.write_text(json.dumps(result))
    return result

"""Export the connected TerraWeave oak for the museum's mature canopy."""
import copy
import json
from pathlib import Path
from types import SimpleNamespace

import numpy as np


def displace_bark(mesh, height_path, bound):
    """Resolve coarse plates in the silhouette while keeping open collars seated."""
    from PIL import Image

    with Image.open(height_path) as image:
        height = np.asarray(image.convert("L"), dtype=float)/255.
    faces = np.asarray(mesh.i).reshape(-1, 3)
    data = np.column_stack((mesh.p, mesh.n, mesh.uv)).astype(float)
    for _ in range(3):
        edges = faces[:, [[0,1],[1,2],[2,0]]].reshape(-1,2)
        unique, indices = np.unique(np.sort(edges,axis=1), axis=0, return_inverse=True)
        ab, bc, ca = (indices.reshape(-1,3) + len(data)).T
        data = np.vstack((data, data[unique].mean(axis=1)))
        a,b,c = faces.T
        faces = np.vstack([np.column_stack(t) for t in
                           ((a,ab,ca),(ab,b,bc),(ca,bc,c),(ab,bc,ca))])

    p, n, uv = np.split(data, [3,6], axis=1)
    n /= np.maximum(np.linalg.norm(n,axis=1,keepdims=True), 1e-9)
    # Identical seam vertices can have different U coordinates. Pin all
    # open boundaries so UV splits and branch collars cannot pull apart.
    edges = faces[:, [[0,1],[1,2],[2,0]]].reshape(-1,2)
    unique, counts = np.unique(np.sort(edges,axis=1), axis=0, return_counts=True)
    limit = np.full(len(p), bound)
    lengths = np.linalg.norm(p[unique[:,0]]-p[unique[:,1]],axis=1)
    for end in unique.T:
        np.minimum.at(limit, end, .28*lengths)
    limit[unique[counts==1]] = 0
    xy = uv * height.shape[::-1] - .5
    x,y = np.floor(xy).astype(int).T
    fx,fy = (xy - np.floor(xy)).T
    def row(j):
        values = height[j % height.shape[0], x % height.shape[1]]
        return values*(1-fx) + height[j % height.shape[0], (x+1) % height.shape[1]]*fx
    relief = (2*((1-fy)*row(y) + fy*row(y+1))-1)*bound
    mesh.p = p + n*np.clip(relief,-limit,limit)[:,None]
    mesh.n, mesh.uv, mesh.i = n, uv, faces.ravel().tolist()


def export_oak(directory):
    from museum_showcase import Scene
    from arbor_moss import add_moss, tint_fissures
    from terra_apple_geometry import load_terra_tree, ROLES, native_tree, textured_oak_blades
    from terra_tree_materials import TREE_PROFILES, leaf_half_width
    from terra_bark_material import BARK_TILE, build_shoot_materials
    from terra_tree_materials import build_terra_tree_materials, build_terra_sprig_material

    directory = Path(directory)
    directory.mkdir(parents=True, exist_ok=True)
    output = directory / "oak.gltf"
    policy = directory / "oak.gltf.batching.json"
    metadata = directory / "metrics.json"
    modules = Path(__file__).parent
    sources = [Path(__file__), modules / "assets/terra-oak-2718.bin.gz",
               modules / "terra_apple_geometry.py", modules / "terra_tree_materials.py",
               modules / "terra_bark_material.py", modules / "arbor_moss.py", modules / "bark_specimens.py"]
    if policy.exists() and output.exists() and metadata.exists() and output.with_suffix(".bin").exists():
        if all(source.stat().st_mtime < metadata.stat().st_mtime for source in sources):
            doc = json.loads(output.read_bytes())
            cached = json.loads(metadata.read_bytes())
            if cached.get("moss") and all((directory / image["uri"]).is_file() for image in doc["images"]):
                return cached
    from terra_apple_geometry import separate_oak_blades
    rows = separate_oak_blades(native_tree("oak")[4])
    tree = load_terra_tree("oak", detail="textured", oak_rows=rows)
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
            profile = scene.materials[0]["extras"]["aiverseMacro"]
            displace_bark(mesh, directory / "textures/terra_oak_bark_height.png",
                          profile["maxDisplacementMetres"])
        scene.add(name, mesh, material)

    for stage in np.unique(tree["barkStage"]):
        faces = tree["bark"]["indices"][tree["barkStage"] == stage]
        add(f"Oak wood {stage}", tree["bark"], faces, 0 if stage == 0 else int(stage) + len(ROLES))
    # Bound each native LOD decision to a spatial group of shoots. A single
    # canopy-sized bound would retain the finest level across the atrium.
    lods = []
    for index, role in enumerate(ROLES, 1):
        leaf = scene.materials[index]
        leaf["doubleSided"] = True
        leaf["extras"]["aiverseSubsurface"]["localLights"] = True
        # Share all texture indices and transmission across the crossfade.
        # The distant mesh never schedules analytic height or fine relief.
        distant = copy.deepcopy(leaf)
        distant["name"] += " textured"
        del distant["extras"]["aiverseMacro"]
        far_material = len(scene.materials)
        scene.materials.append(distant)
        records = tree["geometryProof"]["leaves"][role]
        palette = rows["id"] % 100
        selected = rows[np.where(palette < 49, 1, np.where(palette < 82, 2, 3)) == index]
        assert len(records) == len(selected)
        coarse = tree[role]
        faces = coarse["indices"].reshape(len(records), -1, 3)
        cells = np.floor(selected["base"] / .55).astype(int)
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
            add(name + "-far", coarse, faces[members], far_material)
            diameter = float(np.linalg.norm(np.ptp(mesh.p, axis=0)))
            lods.append((base, max(48., diameter * 2800.)))
    scene.materials.append(build_terra_sprig_material(directory, scene.tex, "oak"))
    wood = next(mesh for name, mesh, *_ in scene.objects if name == "Oak wood 0")
    tint_fissures(wood, directory / "textures/terra_oak_bark_height.png")
    moss_chains, moss = add_moss(scene, wood, [
        ("cushion", (-.038, .788), 2718), ("creeping", (-.006, .827), 2731),
        ("turf", (.022, .785), 2777)])
    scene.write(output)
    doc = json.loads(output.read_bytes())
    hidden = set()
    for base, threshold in lods:
        doc["meshes"][base]["extras"] = {"aiverseLods": [{"mesh": base+1, "maxPixels": threshold}]}
        hidden.add(base+1)
    for base, levels in moss_chains:
        doc["meshes"][base]["extras"] = {"aiverseLods": levels}
        hidden.update(level["mesh"] for level in levels)
    doc["nodes"] = [node for node in doc["nodes"] if node["mesh"] not in hidden]
    doc["scenes"][0]["nodes"] = list(range(len(doc["nodes"])))
    output.write_text(json.dumps(doc, separators=(",", ":")))
    near_triangles = sum(doc["accessors"][prim["indices"]]["count"] // 3
                         for node in doc["nodes"] for prim in doc["meshes"][node["mesh"]]["primitives"])
    result = dict(moss=moss, lodGroups=len(lods), leaves=tree["leafCount"], shoots=tree["shootCount"],
                  triangles=near_triangles, distantTriangles=tree["triangles"] + sum(m["triangles"][-1] for m in moss.values()), cameras=tree["cameras"])
    policy.write_text(json.dumps({"independentShadowLod": True}) + "\n")
    metadata.write_text(json.dumps(result))
    return result

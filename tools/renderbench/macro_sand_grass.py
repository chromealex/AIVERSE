#!/usr/bin/env python3
"""Deterministic MACRO sand/grass renderbench scene, authored in metres.

Requires Python 3, numpy and Pillow. No external assets or per-grain mesh.
Generated files: scene.gltf/bin, scene.json, scene-off.json, tour.json,
textures, asset-manifest.json. Grass is ordinary curved leaf geometry.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path

import numpy as np
from PIL import Image

SEED = 20261201
SAND_TILE = (.08, .08)
LEAF_TILE = (.0032, .016)
SAND_RELIEF = .00035
LEAF_RELIEF = .000025
SIZE = 256
Z = np.linspace(-2., 2., 81)


def dump(path, data):
    path.write_text(json.dumps(data, indent=2, allow_nan=False) + "\n")


def unit(x):
    return x / max(float(np.linalg.norm(x)), 1e-12)


def edge(z, sign):
    # Piecewise-linear boundary shared by mesh and root placement.
    center = .045*np.sin(1.7*Z) + .015*np.sin(5.1*Z)
    width = .60 + .035*np.sin(3.2*Z + 0.6) + .012*np.sin(11.7*Z)
    return float(np.interp(z, Z, center + sign*width))


def noise(rng, nx, ny, n=SIZE):
    """Periodic value noise; independent physical sampling axes."""
    g = rng.random((ny, nx))
    x = (np.arange(n)+.5)*nx/n
    y = (np.arange(n)+.5)*ny/n
    ix, iy = x.astype(int), y.astype(int)
    a, b = x-ix, y-iy
    a, b = a*a*(3-2*a), b*b*(3-2*b)
    left = g[iy[:, None] % ny, ix[None, :] % nx]
    right = g[iy[:, None] % ny, (ix[None, :]+1) % nx]
    lower = g[(iy[:, None]+1) % ny, ix[None, :] % nx]
    diagonal = g[(iy[:, None]+1) % ny, (ix[None, :]+1) % nx]
    return (left*(1-a)+right*a)*(1-b[:, None]) + (lower*(1-a)+diagonal*a)*b[:, None]


def srgb(x):
    return np.where(x <= .0031308, 12.92*x, 1.055*np.maximum(x, 0)**(1/2.4)-.055)


def normal_map(h, tile):
    # Same tangent-space convention as the existing MACRO material gallery:
    # both UV slopes are negated; GLTF importer owns the tangent sign.
    dy = (np.roll(h, -1, 0)-np.roll(h, 1, 0))/(2*tile[1]/h.shape[0])
    dx = (np.roll(h, -1, 1)-np.roll(h, 1, 1))/(2*tile[0]/h.shape[1])
    v = np.stack((-dx, -dy, np.ones_like(h)), axis=-1)
    return .5+.5*v/np.linalg.norm(v, axis=-1, keepdims=True)


def maps(out):
    rng = np.random.default_rng(SEED)
    textures = out / "textures"
    textures.mkdir(exist_ok=True)
    records = {}

    def save(name, value, semantic, bound):
        arr = np.asarray(value)
        if arr.ndim == 2:
            arr = np.repeat(arr[..., None], 3, axis=-1)
        assert np.isfinite(arr).all() and arr.shape == (SIZE, SIZE, 3)
        filename = name + ".png"
        target = textures / filename
        Image.fromarray(np.uint8(np.round(np.clip(arr, 0, 1)*255))).save(target)
        records[name] = dict(uri="textures/"+filename, semantic=semantic,
                             runtimeBound=bound, width=SIZE, height=SIZE,
                             sha256=hashlib.sha256(target.read_bytes()).hexdigest())
        return records[name]["uri"]

    def pbr(prefix, color, height, roughness, tile, amplitude, height_bound):
        # Store a normalized signed linear height; reconstruct matching normals
        # from the same quantized height for explicit normalHeight import.
        q = np.round(np.clip(.5+.5*height/amplitude, 0, 1)*255)/255
        h = (2*q-1)*amplitude if height_bound else height
        return dict(
            albedo=save(prefix+"_albedo", srgb(color), "sRGB base color", True),
            normal=save(prefix+"_normal", normal_map(h, tile), "linear tangent normal", True),
            orm=save(prefix+"_orm", np.stack((np.ones_like(roughness), roughness,
                     np.zeros_like(roughness)), -1), "linear AO/roughness/metallic", True),
            height=save(prefix+"_height", q, "linear signed height", height_bound))

    low, mid, fine = noise(rng, 3, 3), noise(rng, 9, 7), noise(rng, 47, 43)
    _, v = np.meshgrid((np.arange(SIZE)+.5)/SIZE, (np.arange(SIZE)+.5)/SIZE)
    ripple = .5+.5*np.sin(2*np.pi*(3*v+.7*low))
    substrate = .35*ripple+.38*mid+.27*fine
    sand_h = SAND_RELIEF*.65*(2*substrate-1)
    # Base reflects aggregate sand, not a second image of individual MACRO grains.
    mix = .45*low+.35*mid+.20*fine
    sand_color = np.array([.24, .147, .073]) + mix[..., None]*np.array([.22, .17, .11])
    sand = pbr("sand", sand_color, sand_h, .78+.18*fine, SAND_TILE, SAND_RELIEF, False)

    u, v = np.meshgrid((np.arange(SIZE)+.5)/SIZE, (np.arange(SIZE)+.5)/SIZE)
    variation = noise(rng, 9, 3)
    midrib = np.maximum(0, np.cos(2*np.pi*(u-.5)))**90
    fibres = .5+.5*np.cos(2*np.pi*(19*u+.08*np.sin(2*np.pi*v)))
    striae = .5+.5*np.cos(2*np.pi*(43*u+.15*np.sin(2*np.pi*v)))
    leaf_h = LEAF_RELIEF*(.68*midrib+.33*(fibres-.5)+.18*(striae-.5))
    leaf_color = (np.array([.028, .115, .012])
                  + (variation*.6+fibres*.4)[..., None]*np.array([.045, .12, .023])
                  + midrib[..., None]*np.array([.055, .052, .017]))
    grass = pbr("grass", leaf_color, leaf_h, .38+.24*variation, LEAF_TILE, LEAF_RELIEF, True)
    grass["thickness"] = save("grass_thickness", .35+.45*midrib+.08*variation,
         "linear leaf thickness factor; bound through the free occlusion slot", True)
    direction = np.broadcast_to(np.array([.5, 1., .5]), (SIZE, SIZE, 3))
    save("grass_direction", direction, "linear tangent-space longitudinal fibre direction", False)

    # Real distribution field used by the root generator, not a shader sampler.
    # X [-1.25,1.25], Z [-2,2]; RGB grayscale, linear.
    xs = np.linspace(-1.25, 1.25, SIZE)
    zs = np.linspace(-2, 2, SIZE)
    xx, zz = np.meshgrid(xs, zs)
    left = np.interp(zs, Z, [edge(z, -1) for z in Z])[:, None]
    right = np.interp(zs, Z, [edge(z, 1) for z in Z])[:, None]
    outside = (xx < left) | (xx > right)
    d = outside*(.40+.60*noise(rng, 29, 43))
    save("grass_density", d, "linear world-space vegetation density [x,z]", False)
    return sand, grass, d, records


class Mesh:
    def __init__(self):
        self.p, self.n, self.uv, self.i, self.colors = [], [], [], [], []

    def vertex(self, p, n, uv):
        self.p.append(tuple(p))
        self.n.append(tuple(n))
        self.uv.append(tuple(uv))

    def quad(self, a, b, c, d):
        self.i.extend((a, b, c, a, c, d))

    def arrays(self):
        p = np.asarray(self.p, dtype="<f4")
        n = np.asarray(self.n, dtype="<f4")
        uv = np.asarray(self.uv, dtype="<f4")
        i = np.asarray(self.i, dtype="<u4").reshape(-1, 3)
        assert len(p) and len(i) and i.max() < len(p)
        assert np.isfinite(p).all() and np.isfinite(n).all() and np.isfinite(uv).all()
        face = np.cross(p[i[:, 1]]-p[i[:, 0]], p[i[:, 2]]-p[i[:, 0]])
        assert np.all(np.linalg.norm(face, axis=1) > 1e-12)
        flip = np.sum(face*(n[i[:, 0]]+n[i[:, 1]]+n[i[:, 2]]), axis=1) < 0
        i[flip] = i[flip][:, [0, 2, 1]]
        return p, n, uv, i.reshape(-1)


def ground(a, b, z0, z1):
    mesh = Mesh()
    for z in Z[z0:z1+1]:
        for x in (a(z), b(z)):
            mesh.vertex((x, 0., z), (0., 1., 0.), (x/SAND_TILE[0], z/SAND_TILE[1]))
    for k in range(z1-z0):
        mesh.quad(2*k, 2*k+1, 2*k+3, 2*k+2)
    return mesh


def blade(mesh, root, direction, height, lean, width, rig_nodes, steps=12):
    """Developable tapered LOD0 leaf: transverse metres and exact segment arc.
    The central ridge is normalHeight relief, not a second base-mesh slope.
    WindRig uses vertex COLOR_0 as a packed node ID and flutter weight.
    """
    base = len(mesh.p)
    direction = unit(np.array([direction[0], 0., direction[1]]))
    side = np.array([-direction[2], 0., direction[0]])
    root = np.asarray(root)
    node = len(rig_nodes)
    tip = root + direction*lean + np.array([0.,height,0.])
    rig_nodes.append(dict(pivot=root.tolist(), tip=tip.tolist()))
    previous = root
    arc = 0.
    hero = None
    for j in range(steps+1):
        t = j/steps
        center = root + direction*lean*t*t + np.array([0., height*(1.55*t-.55*t*t), 0.])
        tangent = unit(2*lean*t*direction + np.array([0., height*(1.55-1.10*t), 0.]))
        normal = unit(np.cross(side, tangent))
        arc += float(np.linalg.norm(center-previous))
        previous = center
        half = .5*width*max(.025, (1-t)**.60)*(0.76+.24*math.sin(math.pi*t))
        for k in (-1, 0, 1):
            p = center + side*(k*half)
            mesh.vertex(p, normal, (.5+k*half/LEAF_TILE[0], arc/LEAF_TILE[1]))
            # First-party WindRig encoding; base root has no flutter.
            mesh.colors.append(((node&255)/255., (node>>8)/255., .06*t*t, t))
            if j == round(.6*steps) and k == 0:
                hero = (p, normal)
    for j in range(steps):
        for k in range(2):
            a = base+3*j+k
            mesh.quad(a, a+1, a+4, a+3)
    return hero


def build(out):
    sand, grass, density, records = maps(out)
    rng = np.random.default_rng(SEED+1)
    images, textures, materials, objects = [], [], [], []

    def tex(uri):
        if uri not in images:
            images.append(uri)
            textures.append({"source": len(images)-1, "sampler": 0})
        return {"index": images.index(uri)}

    def material(name, colors, data=None, profile=None, double=False):
        m = {"name": name, "doubleSided": double, "alphaMode": "OPAQUE",
             "pbrMetallicRoughness": {"baseColorFactor": [*colors, 1],
                                      "metallicFactor": 0, "roughnessFactor": 1}}
        if data:
            m["pbrMetallicRoughness"].update(baseColorTexture=tex(data["albedo"]),
                                             metallicRoughnessTexture=tex(data["orm"]))
            m["occlusionTexture"] = tex(data["orm"])
            m["normalTexture"] = dict(tex(data["normal"]), scale=1)
        if profile:
            m["extras"] = {"aiverseMacro": profile}
        materials.append(m)
        return len(materials)-1

    sand_profile = dict(version=1, mode="granular", tileMetres=list(SAND_TILE),
                        maxDisplacementMetres=SAND_RELIEF, maxDetail=3, density=.94,
                        grain=dict(seed=6968129, cellMetres=.00043, minDiameter=.00014,
                                   maxDiameter=.00039, maxHeight=.00018, minAspect=.48,
                                   layoutVersion=4, microShadowStrength=.65),
                        appearance=dict(strength=.60, chroma=.22, firstScaleMetres=.0015,
                                        minScaleMetres=.000002, grainTint=.65, grainMix=.80))
    sm = material("Fine quartz sand - MACRO granular", (1, 1, 1), sand, sand_profile)
    soil = material("Darker shoulder soil", (.095, .061, .031))
    leaf_profile = dict(version=1, mode="normalHeight", tileMetres=list(LEAF_TILE),
                        maxDisplacementMetres=LEAF_RELIEF, maxDetail=3,
                        heightTexture=tex(grass["height"]),
                        appearance=dict(strength=.10, chroma=.08, firstScaleMetres=.0006,
                                        minScaleMetres=.000002))
    gm = [material("Grass blade "+str(i), tone, grass, leaf_profile, True)
          for i, tone in enumerate(((.70, .83, .68), (1., 1., 1.), (1., .82, .58)))]
    for mi in gm:
        leaf = materials[mi]
        # ORM's neutral occlusion is implicit; reserve tex4 for leaf thickness.
        leaf.pop("occlusionTexture", None)
        leaf["extras"]["aiverseSubsurface"] = dict(
            preset="grass", mode="thin", thinTransmission=.42,
            transmissionTint=[1., 1., .76], thickness=.00016,
            thicknessChannel="r", thicknessTexture=tex(grass["thickness"]),
            anisotropy=.25, ior=1.33, ambientTransmission=True)


    # Bounded pieces keep projected-detail selection local, with continuous
    # metric UVs across the sand charts. No overlapping ground surfaces.
    for j in range(0, len(Z)-1, 5):
        e = min(j+5, len(Z)-1)
        objects.append(("Sand_%02d"%j, ground(lambda z:edge(z, -1), lambda z:edge(z, 1), j, e), sm))
        objects.append(("SoilL_%02d"%j, ground(lambda z:-1.25, lambda z:edge(z, -1), j, e), soil))
        objects.append(("SoilR_%02d"%j, ground(lambda z:edge(z, 1), lambda z:1.25, j, e), soil))

    # Blades form variable-density small tufts, with the path-side ones leaning
    # inward. Each root stays on soil; the leaf, not the root, crosses the seam.
    groups = {}
    rig_nodes = []
    hero_root = np.array([edge(.10, 1)+.010, .0003, .10])
    count = 0
    overhang = 0
    for sign in (-1, 1):
        for j in range(3200):
            z = rng.uniform(-1.98, 1.98)
            # Favor the first 12 cm of shoulder without creating a perfect line.
            offset = rng.uniform(.002, .63) if j%3 else rng.uniform(.002, .12)
            x = edge(z, sign)+sign*offset
            if abs(x) > 1.24 or np.linalg.norm(np.array([x, .0003, z])-hero_root) < .040:
                continue
            row = int(np.clip(round((z+2)/4*(SIZE-1)), 0, SIZE-1))
            col = int(np.clip(round((x+1.25)/2.5*(SIZE-1)), 0, SIZE-1))
            if rng.random() > max(.20, density[row, col]):
                continue
            for _ in range(int(rng.integers(3, 7))):
                bz = z+rng.uniform(-.009, .009)
                bx = x+rng.uniform(-.008, .008)
                if (not -2 < bz < 2 or abs(bx)>1.25
                        or sign*(bx-edge(bz, sign)) < .001
                        or np.linalg.norm(np.array([bx, .0003, bz])-hero_root)<.035):
                    continue
                theta = rng.uniform(0, 2*math.pi)
                direction = np.array([math.cos(theta), math.sin(theta)])
                distance = sign*(bx-edge(bz, sign))
                if distance < .055:
                    direction = unit(direction*.35+np.array([-sign, 0.]))
                h = rng.uniform(.030, .067)
                lean = rng.uniform(.012, .050)
                width = rng.uniform(.0015, .0031)
                mat = int(rng.integers(len(gm)))
                key = (sign, int((bz+2)*4), mat)
                mesh = groups.setdefault(key, Mesh())
                blade(mesh, (bx, .0003, bz), direction, h, lean, width, rig_nodes)
                count += 1
                tipz = bz+direction[1]*lean
                tipx = bx+direction[0]*lean
                overhang += int(sign*(tipx-edge(tipz, sign)) < 0)

    hero_mesh = Mesh()
    target, normal = blade(hero_mesh, hero_root, (-1, 0), .052, .047, .0030, rig_nodes, steps=32)
    objects.append(("Hero_Overhanging_Leaf", hero_mesh, gm[1]))
    count += 1
    overhang += 1
    for key, mesh in sorted(groups.items()):
        objects.append(("Grass_%s_%02d_%d"%("L" if key[0]<0 else "R", key[1], key[2]), mesh, gm[key[2]]))
    assert count > 3000 and overhang > 100 and target[0] < edge(target[2], 1)

    blob = bytearray()
    views, accessors, meshes, nodes = [], [], [], []
    def push(arr, typ, ctype, target_type, bounds=False):
        blob.extend(b"\0"*((-len(blob))%4))
        raw = arr.tobytes()
        views.append(dict(buffer=0, byteOffset=len(blob), byteLength=len(raw), target=target_type))
        blob.extend(raw)
        a = dict(bufferView=len(views)-1, componentType=ctype, count=len(arr), type=typ)
        if bounds:
            a.update(min=arr.min(axis=0).tolist(), max=arr.max(axis=0).tolist())
        accessors.append(a)
        return len(accessors)-1

    triangles = 0
    for name, mesh, mat in objects:
        p, n, uv, i = mesh.arrays()
        attrs = dict(POSITION=push(p, "VEC3", 5126, 34962, True),
                     NORMAL=push(n, "VEC3", 5126, 34962),
                     TEXCOORD_0=push(uv, "VEC2", 5126, 34962))
        if mesh.colors:
            assert len(mesh.colors)==len(p)
            attrs["COLOR_0"]=push(np.asarray(mesh.colors,dtype="<f4"),"VEC4",5126,34962)
        meshes.append(dict(name=name, primitives=[dict(attributes=attrs,
                          indices=push(i, "SCALAR", 5125, 34963), material=mat)]))
        nodes.append(dict(name=name, mesh=len(meshes)-1))
        triangles += len(i)//3
    (out/"scene.bin").write_bytes(blob)
    dump(out/"scene.gltf", dict(asset=dict(version="2.0", generator="AIVERSE MACRO sand/grass"),
         scene=0, scenes=[dict(nodes=list(range(len(nodes))))], nodes=nodes, meshes=meshes,
         materials=materials, images=[dict(uri=u) for u in images], textures=textures,
         samplers=[dict(magFilter=9729, minFilter=9987, wrapS=10497, wrapT=10497)],
         buffers=[dict(uri="scene.bin", byteLength=len(blob))], bufferViews=views, accessors=accessors))
    dump(out/"scene.gltf.batching.json", dict(autoLod=False, mergeRigid=False, geometryPool="dedicated"))
    assert len(rig_nodes)==count and count<=65534
    dump(out/"wind-rig.json", dict(version=1,nodes=rig_nodes))

    def cam(name, eye, target, fov=42):
        eye, target = np.asarray(eye), np.asarray(target)
        assert np.linalg.norm(eye-target) >= .0015
        return dict(name=name, eye=eye.tolist(), target=target.tolist(), fovYDegrees=fov)

    cameras = [
        cam("01_path", (.10, .38, 1.75), (0., .10, -.9), 48),
        cam("02_grass_edge", (edge(.10,1)-.14, .12, .32), (edge(.10,1), .025, .10)),
        cam("03_sand_20cm", (.00, .18, .16), (.00, 0., .10)),
        cam("04_sand_8mm", (.00, .008, .103), (.00, 0., .10), 38),
        cam("05_sand_2mm", (.00, .002, .1007), (.00, 0., .10), 38),
        cam("06_grass_blade", target+normal*.026+np.array([0, .008, .005]), target),
        cam("07_grass_4mm", target+normal*.004+np.array([0, 0, .0008]), target, 37),
    ]
    recipe = dict(id="macro-sand-grass", model="scene.gltf", width=1920, height=1080,
                  fovYDegrees=42, near=.0007, far=12, cameras=cameras, macroMode="auto",
                  sunDirection=[.75, .52, -.41], sunColor=[1., .91, .75], sunIntensity=2.1,
                  skyColor=[.34, .41, .49], groundColor=[.13, .11, .08], clearColor=[.22,.31,.40],
                  materialQuality="high", modelOptimization=dict(lod=False, instancing=False),
                  look=dict(shadowMapSize=4096, shadowSoftness=.35, screenBounce=False),
                  modelWindRig=dict(rigFile="wind-rig.json",
                      materials=[materials[i]["name"] for i in gm], windX=1.6,windZ=.6,
                      gust=.35, metresPerMps=.0004,
                      profile=dict(levels=[dict(mask="branch", stiffness=.55, flex=.6)])),
                  dynamicGI=dict(backend="cpu", origin=[-1.5,-.15,-2.5],
                      dimensions=[6,3,10], spacing=.5, samples=16, distance=3.0,
                      cpuBudgetMs=4., cascades=1, scroll=False,
                      sunDirection=[.75,.52,-.41], sunColor=[1.,.91,.75],
                      sunIntensity=2.1, skyColor=[.34,.41,.49], skyIntensity=.35),
                  postfx=dict(hdr="on", physicalSky=dict(
                      enabled=True, clouds=True, godRays=True, metersPerUnit=1,
                      rayleigh=1., mie=.85, sunRadiance=14., cloudBase=1500.,
                      cloudThickness=1200., cloudScale=2400., coverage=.36,
                      extinction=.0025, anisotropy=.65, windX=5., windZ=1.5,
                      haze=.000012, rayDistance=8000.),
                      effects=[
                          dict(type="ambientOcclusion", radius=.05, intensity=.45,
                               power=1.2, bias=.05, maxPixels=16),
                          dict(type="autoExposure", keyValue=.18, minEV=-2., maxEV=2.,
                               centerWeight=.75, centerRadius=.4, highlightRejection=.55),
                          dict(type="temporalResolve", historyWeight=.72, jitterPixels=.35,
                               historyConfidence=.85, renderScale=1., reconstructionSharpness=.12),
                          dict(type="bloom", threshold=2.5, knee=.45, intensity=.16, radius=.45),
                          dict(type="colorGrade", contrast=1.04, saturation=1.03, temperature=.025),
                          dict(type="smaa")]))
    dump(out/"scene.json", recipe)
    dump(out/"scene-off.json", dict(recipe, id="macro-sand-grass-off", macroMode="off"))
    # Retreat from sand before moving to the leaf; no interpolation through soil.
    order = [0, 1, 2, 3, 4, 3, 2, 1, 5, 6, 5, 1, 0]
    shots = [dict(**{"from":cameras[a], "to":cameras[b]}, duration=3.0)
             for a, b in zip(order, order[1:])]
    dump(out/"tour.json", dict(minDistanceMetres=.0015, shots=shots))
    manifest = dict(version=1, seed=SEED, units="metres", triangles=triangles, blades=count,
                    overhangingBlades=overhang, heroLeafTarget=target.tolist(),
                    sandProfile=sand_profile, grassProfile=leaf_profile,
                    maps=records, unboundAuthoringMaps=["sand_height",
                                                         "grass_direction","grass_density"],
                    densityUsedByGenerator=True, windRigNodes=len(rig_nodes), nativeEvidence=False)
    dump(out/"asset-manifest.json", manifest)
    return manifest


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out", type=Path)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    m = build(args.out)
    print("MACRO sand/grass: %d LOD0 triangles, %d blades, %d overhangs -> %s"
          % (m["triangles"], m["blades"], m["overhangingBlades"], args.out))

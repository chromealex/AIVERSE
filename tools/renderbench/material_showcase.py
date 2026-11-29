#!/usr/bin/env python3
"""Generate the AIVERSE material showcase scene (glTF + PBR textures + renderbench recipe).

A studio set in the spirit of the classic Unity/Unreal material rooms: a wooden plinth with
metal and dielectric spheres, a glass cube and sphere, a mirror-steel cube, an emissive cube,
a polished concrete floor that reflects everything, a softbox and coloured key/rim lights.

Usage: python3 material_showcase.py <output-folder>
Writes showcase.gltf, showcase.bin, textures/*.png, scene.json and tour.json.
Everything is procedural (numpy + Pillow); no downloaded assets.
"""
import json
import math
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

OUT = Path(sys.argv[1] if len(sys.argv) > 1 else ".")
TEX = OUT / "textures"
RNG = np.random.default_rng(20261129)

# ----------------------------------------------------------------------------------- textures

def fbm(size, octaves, base_freq, persistence=0.55, aniso=(1.0, 1.0)):
    """Periodic fractal noise in [0,1] via spectral filtering (tiles seamlessly)."""
    fy = np.fft.fftfreq(size)[:, None] * size * aniso[1]
    fx = np.fft.fftfreq(size)[None, :] * size * aniso[0]
    r = np.sqrt(fx * fx + fy * fy) + 1e-6
    out = np.zeros((size, size))
    amp, freq = 1.0, base_freq
    for _ in range(octaves):
        band = np.exp(-((np.log2(r) - math.log2(freq)) ** 2) / 0.5)
        spec = np.fft.fft2(RNG.standard_normal((size, size))) * band
        layer = np.real(np.fft.ifft2(spec))
        out += amp * layer / (layer.std() + 1e-9)
        amp *= persistence
        freq *= 2
    out -= out.min()
    return out / out.max()


def normal_from_height(h, strength):
    dx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * 0.5 * strength
    dy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * 0.5 * strength
    n = np.stack([-dx, dy, np.ones_like(h)], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    return n * 0.5 + 0.5


def save(name, arr):
    TEX.mkdir(parents=True, exist_ok=True)
    Image.fromarray(np.clip(arr * 255 + 0.5, 0, 255).astype(np.uint8)).save(TEX / name, optimize=True)
    return "textures/" + name


def srgb(linear):
    return np.where(linear <= 0.0031308, linear * 12.92, 1.055 * np.power(np.maximum(linear, 0), 1 / 2.4) - 0.055)


def orm(rough, metal=0.0, occ=1.0):
    return np.stack([np.full_like(rough, occ), rough, np.full_like(rough, metal)], -1)


def wood(size=1024, planks=5):
    v = np.arange(size)[:, None] / size
    u = np.arange(size)[None, :] / size
    plank = np.floor(v * planks).astype(int) % planks
    local = (v * planks) % 1.0
    warp = fbm(size, 3, 2, aniso=(3.0, 1.0))
    fine = fbm(size, 3, 48, aniso=(0.05, 1.0))
    offset = RNG.random(planks)[plank]
    rings = np.sin((local * 4.0 + warp * 2.2 + offset * 13) * 2 * math.pi)
    grain = np.clip(0.5 + 0.5 * rings, 0, 1) ** 2 * 0.7 + fine * 0.3
    tones = np.array([[0.20, 0.10, 0.05], [0.25, 0.13, 0.065], [0.17, 0.085, 0.045],
                      [0.28, 0.15, 0.08], [0.22, 0.115, 0.06]])
    base = tones[plank % len(tones)]
    lin = base * (0.55 + 0.75 * grain[..., None])
    gap = np.minimum(local, 1 - local) * size / planks
    seam = np.clip(gap / 2.5, 0, 1)
    # Plank ends: staggered butt joints along u.
    end = ((u + offset * 0.7) % 0.5) * size
    seam = np.minimum(seam, np.clip(np.minimum(end, size * 0.5 - end) / 2.0, 0, 1))
    lin = lin * (0.25 + 0.75 * seam[..., None])
    rough = 0.38 + 0.22 * (1 - grain) + 0.35 * (1 - seam)
    height = seam * 0.8 + grain * 0.2
    return (save("wood_albedo.png", srgb(lin)), save("wood_orm.png", orm(np.clip(rough, 0, 1))),
            save("wood_normal.png", normal_from_height(height, 6.0)))


def concrete(size=1024):
    big = fbm(size, 3, 2)
    mid = fbm(size, 4, 12)
    fine = fbm(size, 3, 96)
    pores = (fbm(size, 2, 160) > 0.82).astype(float)
    lin = 0.06 + 0.035 * big + 0.025 * mid + 0.015 * fine - 0.02 * pores
    lin = np.stack([lin * 1.00, lin * 0.98, lin * 0.95], -1)
    # Polished, slightly patchy: wet-look areas are glossier.
    rough = np.clip(0.16 + 0.22 * fbm(size, 3, 3) + 0.08 * fine + 0.3 * pores, 0.05, 1)
    height = mid * 0.4 + fine * 0.6 - pores * 0.8
    return (save("concrete_albedo.png", srgb(lin)), save("concrete_orm.png", orm(rough)),
            save("concrete_normal.png", normal_from_height(height, 1.2)))


def plaster(size=512):
    h = fbm(size, 4, 8)
    lin = 0.30 + 0.04 * fbm(size, 3, 4)
    lin = np.stack([lin * 1.0, lin * 0.96, lin * 0.90], -1)
    return (save("plaster_albedo.png", srgb(lin)), save("plaster_orm.png", orm(0.85 + 0.1 * h)),
            save("plaster_normal.png", normal_from_height(h, 2.0)))


def brushed(size=512):
    streak = fbm(size, 3, 64, aniso=(0.04, 1.0))  # stretched along u
    rough = 0.28 + 0.22 * streak
    h = streak
    return (save("brushed_orm.png", orm(rough, metal=1.0)), save("brushed_normal.png", normal_from_height(h, 1.5)))

# ----------------------------------------------------------------------------------- geometry

class Mesh:
    def __init__(self):
        self.p, self.n, self.uv, self.i = [], [], [], []

    def quad_grid(self, coords_a, coords_b, point, normal, uv):
        base = len(self.p)
        for b in coords_b:
            for a in coords_a:
                self.p.append(point(a, b)); self.n.append(normal(a, b)); self.uv.append(uv(a, b))
        w = len(coords_a)
        for j in range(len(coords_b) - 1):
            for k in range(w - 1):
                v0 = base + j * w + k
                self.i += [v0, v0 + w, v0 + 1, v0 + 1, v0 + w, v0 + w + 1]

    @property
    def triangles(self):
        return len(self.i) // 3


def rounded_box(size, radius, uv_scale=1.0, bevel_steps=2):
    """Box with rounded edges/corners: face grid concentrated in the bevel zone."""
    h = np.array(size) * 0.5
    r = min(radius, *(h * 0.95))
    m = Mesh()
    def coords(half):
        inner = half - r
        steps = [inner + r * math.sin(math.pi / 2 * s / bevel_steps) for s in range(bevel_steps + 1)]
        return [-x for x in reversed(steps)] + steps
    def surface(q):
        q = np.array(q, float)
        inner = np.clip(q, -(h - r), h - r)
        d = q - inner
        ln = np.linalg.norm(d)
        n = d / ln if ln > 1e-9 else np.zeros(3)
        return inner + n * r, n
    axes = [(0, 1, 2), (1, 2, 0), (2, 0, 1)]
    for ax, a1, a2 in axes:
        for sign in (1, -1):
            ca, cb = coords(h[a1]), coords(h[a2])
            if sign < 0:
                ca = list(reversed(ca))
            def q(a, b, ax=ax, a1=a1, a2=a2, sign=sign):
                v = [0, 0, 0]; v[ax] = sign * h[ax]; v[a1] = a; v[a2] = b
                return v
            m.quad_grid(ca, cb,
                        lambda a, b, q=q: surface(q(a, b))[0].tolist(),
                        lambda a, b, q=q, ax=ax, sign=sign: (lambda n: n if np.linalg.norm(n) > 0 else
                                                             np.eye(3)[ax] * sign)(surface(q(a, b))[1]).tolist(),
                        lambda a, b, a1=a1, a2=a2: [a * uv_scale + 0.5, -b * uv_scale + 0.5])
    return m


def sphere(radius, seg=28, rings=14):
    m = Mesh()
    lat = [math.pi * j / rings for j in range(rings + 1)]
    lon = [2 * math.pi * k / seg for k in range(seg + 1)]
    def n(a, b):
        return [math.sin(b) * math.cos(a), math.cos(b), -math.sin(b) * math.sin(a)]
    m.quad_grid(lon, lat, lambda a, b: [radius * c for c in n(a, b)], n,
                lambda a, b: [a / (2 * math.pi), b / math.pi])
    return m


def plane(w, d, uv_scale, y=0.0):
    m = Mesh()
    m.quad_grid([-w / 2, w / 2], [-d / 2, d / 2], lambda a, b: [a, y, b], lambda a, b: [0, 1, 0],
                lambda a, b: [a * uv_scale, b * uv_scale])
    return m


def wall(w, hgt, uv_scale):
    """Vertical wall in the XY plane facing +Z, bottom at y=0."""
    m = Mesh()
    m.quad_grid([-w / 2, w / 2], [0, hgt], lambda a, b: [a, b, 0], lambda a, b: [0, 0, 1],
                lambda a, b: [a * uv_scale, -b * uv_scale])
    m.i = [x for t in zip(m.i[0::3], m.i[2::3], m.i[1::3]) for x in t]
    return m

# ----------------------------------------------------------------------------------- glTF

def quat_y(deg):
    a = math.radians(deg) / 2
    return [0, math.sin(a), 0, math.cos(a)]


def quat_x(deg):
    a = math.radians(deg) / 2
    return [math.sin(a), 0, 0, math.cos(a)]


def build():
    wood_tex = wood()
    conc_tex = concrete()
    plas_tex = plaster()
    brush_tex = brushed()

    images, textures = [], []
    def tex(uri):
        if uri not in images:
            images.append(uri); textures.append({"source": len(images) - 1, "sampler": 0})
        return {"index": images.index(uri)}

    materials = []
    def mat(name, color, metal, rough, alpha=1.0, albedo=None, ormt=None, normal=None, nscale=1.0,
            emissive=None, strength=None, blend=False):
        m = {"name": name, "pbrMetallicRoughness": {"baseColorFactor": list(color) + [alpha],
                                                     "metallicFactor": metal, "roughnessFactor": rough}}
        if albedo: m["pbrMetallicRoughness"]["baseColorTexture"] = tex(albedo)
        if ormt: m["pbrMetallicRoughness"]["metallicRoughnessTexture"] = tex(ormt)
        if normal: m["normalTexture"] = dict(tex(normal), scale=nscale)
        if emissive:
            m["emissiveFactor"] = emissive
            if strength: m["extensions"] = {"KHR_materials_emissive_strength": {"emissiveStrength": strength}}
        if blend: m["alphaMode"] = "BLEND"
        materials.append(m)
        return len(materials) - 1

    M = {
        "floor": mat("PolishedConcrete", (1, 1, 1), 0, 1, albedo=conc_tex[0], ormt=conc_tex[1], normal=conc_tex[2], nscale=0.6),
        "wall": mat("Plaster", (1, 1, 1), 0, 1, albedo=plas_tex[0], ormt=plas_tex[1], normal=plas_tex[2], nscale=0.5),
        "wood": mat("Walnut", (1, 1, 1), 0, 1, albedo=wood_tex[0], ormt=wood_tex[1], normal=wood_tex[2], nscale=0.8),
        "chrome": mat("Chrome", (0.95, 0.95, 0.95), 1, 0.05),
        "gold": mat("PolishedGold", (1.0, 0.766, 0.336), 1, 0.16),
        "copper": mat("BrushedCopper", (0.955, 0.638, 0.538), 1, 1, ormt=brush_tex[0], normal=brush_tex[1], nscale=0.7),
        "lacquer": mat("RedLacquer", (0.62, 0.035, 0.03), 0, 0.12),
        "ceramic": mat("WhiteCeramic", (0.86, 0.85, 0.82), 0, 0.28),
        "steel": mat("BrushedSteel", (0.78, 0.78, 0.79), 1, 1, ormt=brush_tex[0], normal=brush_tex[1], nscale=0.6),
        "glass": mat("ClearGlass", (0.16, 0.2, 0.22), 0, 0.02, alpha=0.18, blend=True),
        "tinted": mat("AmberGlass", (0.45, 0.16, 0.02), 0, 0.03, alpha=0.32, blend=True),
        "neon": mat("NeonCyan", (0.02, 0.05, 0.06), 0, 0.4, emissive=[0.15, 0.85, 1.0], strength=14),
        "softbox": mat("Softbox", (0.9, 0.9, 0.9), 0, 1, emissive=[1.0, 0.94, 0.86], strength=6),
        "rubber": mat("BlackRubber", (0.025, 0.025, 0.027), 0, 0.72),
        "jade": mat("Jade", (0.12, 0.42, 0.28), 0, 0.22),
    }

    objects = []  # (name, mesh, material, translation, rotation)
    objects.append(("Floor", plane(26, 26, 0.5), M["floor"], [0, 0, 0], None))
    objects.append(("BackWall", wall(26, 9, 0.5), M["wall"], [0, 0, -5.5], None))
    objects.append(("LeftWall", wall(26, 9, 0.5), M["wall"], [-8.5, 0, 0], quat_y(90)))
    # Wooden plinth and a low step in front of it.
    objects.append(("Plinth", rounded_box((5.6, 0.55, 1.5), 0.05, 0.35, 2), M["wood"], [0, 0.275, -0.2], None))
    objects.append(("PlinthBase", rounded_box((5.9, 0.08, 1.8), 0.02, 0.35, 1), M["rubber"], [0, 0.04, -0.2], None))
    # Material spheres on the plinth.
    for k, key in enumerate(["chrome", "gold", "copper", "lacquer", "ceramic"]):
        objects.append(("Sphere" + materials[M[key]]["name"], sphere(0.38), M[key], [-2.1 + k * 1.05, 0.55 + 0.38, -0.2], None))
    # Floor props.
    objects.append(("GlassCube", rounded_box((0.95, 0.95, 0.95), 0.06, 1, 2), M["glass"], [-2.5, 0.475, 1.9], quat_y(24)))
    objects.append(("GlassSphere", sphere(0.42), M["tinted"], [-1.15, 0.42, 2.45], None))
    objects.append(("SteelCube", rounded_box((0.85, 0.85, 0.85), 0.05, 1, 2), M["steel"], [2.45, 0.425, 1.7], quat_y(-28)))
    objects.append(("NeonCube", rounded_box((0.42, 0.42, 0.42), 0.04, 1, 2), M["neon"], [0.55, 0.21, 2.15], quat_y(12)))
    objects.append(("JadeCube", rounded_box((0.5, 0.5, 0.5), 0.04, 1, 2), M["jade"], [3.4, 0.25, 2.7], quat_y(40)))
    # A stack on the left: wood block, rubber block and a small chrome cube.
    objects.append(("WoodBlock", rounded_box((1.3, 1.3, 1.3), 0.06, 0.4, 2), M["wood"], [-5.2, 0.65, -0.6], quat_y(-12)))
    objects.append(("RubberBlock", rounded_box((0.8, 0.8, 0.8), 0.06, 1, 2), M["rubber"], [-5.05, 1.7, -0.55], quat_y(17)))
    objects.append(("ChromeCube", rounded_box((0.45, 0.45, 0.45), 0.04, 1, 2), M["chrome"], [-4.95, 2.325, -0.5], quat_y(-8)))
    # Softbox above the set (seen in every glossy reflection).
    softbox = rounded_box((3.2, 0.06, 1.4), 0.02, 1, 1)
    objects.append(("Softbox", softbox, M["softbox"], [-1.2, 5.2, 1.6], quat_x(18)))

    blob = bytearray(); views, accessors, meshes, nodes = [], [], [], []
    def push(data, fmt, count, typ, ctype, target, minmax=None):
        while len(blob) % 4: blob.append(0)
        off = len(blob); blob.extend(data)
        views.append({"buffer": 0, "byteOffset": off, "byteLength": len(data), "target": target})
        acc = {"bufferView": len(views) - 1, "componentType": ctype, "count": count, "type": typ}
        if minmax: acc["min"], acc["max"] = minmax
        accessors.append(acc)
        return len(accessors) - 1
    total = 0
    for name, mesh, mi, t, q in objects:
        p = np.array(mesh.p, np.float32); n = np.array(mesh.n, np.float32); uv = np.array(mesh.uv, np.float32)
        n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
        idx = np.array(mesh.i, np.uint32).reshape(-1, 3)
        face = np.cross(p[idx[:, 1]] - p[idx[:, 0]], p[idx[:, 2]] - p[idx[:, 0]])
        flip = (face * (n[idx[:, 0]] + n[idx[:, 1]] + n[idx[:, 2]])).sum(1) < 0
        idx[flip] = idx[flip][:, [0, 2, 1]]
        idx = idx.reshape(-1)
        pa = push(p.tobytes(), None, len(p), "VEC3", 5126, 34962, (p.min(0).tolist(), p.max(0).tolist()))
        na = push(n.tobytes(), None, len(n), "VEC3", 5126, 34962)
        ua = push(uv.tobytes(), None, len(uv), "VEC2", 5126, 34962)
        ia = push(idx.tobytes(), None, len(idx), "SCALAR", 5125, 34963)
        meshes.append({"name": name, "primitives": [{"attributes": {"POSITION": pa, "NORMAL": na, "TEXCOORD_0": ua},
                                                      "indices": ia, "material": mi}]})
        node = {"name": name, "mesh": len(meshes) - 1, "translation": t}
        if q: node["rotation"] = q
        nodes.append(node)
        total += mesh.triangles
    (OUT / "showcase.bin").write_bytes(bytes(blob))
    gltf = {"asset": {"version": "2.0", "generator": "AIVERSE tools/renderbench/material_showcase.py"},
            "extensionsUsed": ["KHR_materials_emissive_strength"],
            "scene": 0, "scenes": [{"nodes": list(range(len(nodes)))}], "nodes": nodes, "meshes": meshes,
            "materials": materials, "images": [{"uri": u} for u in images], "textures": textures,
            "samplers": [{"magFilter": 9729, "minFilter": 9987, "wrapS": 10497, "wrapT": 10497}],
            "buffers": [{"uri": "showcase.bin", "byteLength": len(blob)}], "bufferViews": views, "accessors": accessors}
    (OUT / "showcase.gltf").write_text(json.dumps(gltf, indent=1))
    return total

# ----------------------------------------------------------------------------------- recipe

CAMERAS = [
    {"name": "Hero", "eye": [5.6, 2.3, 7.2], "target": [-0.3, 0.75, -0.1], "fovYDegrees": 40},
    {"name": "Spheres", "eye": [1.35, 1.05, 2.35], "target": [-0.45, 0.85, -0.2], "fovYDegrees": 36},
    {"name": "Glass", "eye": [-0.2, 0.95, 4.6], "target": [-2.2, 0.5, 1.9], "fovYDegrees": 34},
    {"name": "FloorReflections", "eye": [3.9, 0.32, 5.0], "target": [-0.6, 0.65, -0.2], "fovYDegrees": 46},
    {"name": "Stack", "eye": [-2.4, 1.6, 3.4], "target": [-5.0, 1.3, -0.6], "fovYDegrees": 38},
]


def recipe(triangles):
    lights = [
        # Warm key under the softbox, cool rim from the back right, neon fill, warm wall kicker.
        {"position": [-1.2, 4.6, 1.9], "color": [1.0, 0.86, 0.7], "radius": 10, "intensity": 3.2},
        {"position": [4.6, 3.2, -3.4], "color": [0.45, 0.62, 1.0], "radius": 10, "intensity": 2.4},
        {"position": [0.55, 0.45, 2.15], "color": [0.15, 0.85, 1.0], "radius": 3.2, "intensity": 1.6},
        {"position": [-6.8, 1.2, 2.5], "color": [1.0, 0.55, 0.3], "radius": 7, "intensity": 1.2},
    ]
    return {
        "id": "aiverse-material-showcase-v1",
        "model": "showcase.gltf",
        "width": 1920, "height": 1080,
        "fovYDegrees": 40, "near": 0.05, "far": 80,
        "sunDirection": [0.55, 0.62, 0.56],
        "sunColor": [1.0, 0.88, 0.74], "sunIntensity": 1.8,
        "skyColor": [0.27, 0.27, 0.28], "groundColor": [0.09, 0.08, 0.07],
        "cameras": CAMERAS,
        "pointLights": lights,
        "luma": {"backend": "auto", "quality": "high"},
        "dynamicGI": {"backend": "cpu", "origin": [-8, 0.2, -5], "dimensions": [10, 4, 7], "spacing": 1.6,
                      "samples": 32, "distance": 24, "cascades": 1, "scroll": False, "cpuBudgetMs": 4,
                      "sunDirection": [0.55, 0.62, 0.56], "sunColor": [1.0, 0.9, 0.78], "sunIntensity": 2.2,
                      "skyColor": [0.2, 0.2, 0.21], "skyIntensity": 0.3},
        "look": {"shadowSoftness": 0.6, "shadowMapSize": 4096},
        "postfx": {
            "hdr": "on",
            "effects": [
                {"type": "ambientOcclusion", "radius": 0.55, "intensity": 1.0, "power": 1.4},
                {"type": "screenSpaceReflections", "maxDistance": 14, "steps": 48, "thickness": 0.12,
                 "minNormalY": 0.6, "intensity": 1.0, "edgeFade": 0.12, "roughness": 0.5},
                {"type": "bloom", "threshold": 1.1, "intensity": 0.32},
                {"type": "temporalResolve", "minQuality": "high", "historyWeight": 0.88},
                {"type": "colorGrade", "contrast": 1.12, "saturation": 1.1, "temperature": 0.03},
                {"type": "vignette", "intensity": 0.38},
                {"type": "smaa"}
            ]
        },
        "materialQuality": "high",
        "showcase": {"triangles": triangles, "generator": "tools/renderbench/material_showcase.py"}
    }


def tour():
    c = {x["name"]: {k: x[k] for k in ("eye", "target", "fovYDegrees")} for x in CAMERAS}
    def mid(a, b, t):
        return {k: [a[k][i] * (1 - t) + b[k][i] * t for i in range(3)] if k != "fovYDegrees" else a[k] * (1 - t) + b[k] * t for k in a}
    orbit = {"eye": [-1.5, 2.6, 7.5], "target": [-0.6, 0.8, -0.1], "fovYDegrees": 40}
    return {"shots": [
        {"from": c["Hero"], "to": orbit, "duration": 7},
        {"from": orbit, "to": c["Glass"], "duration": 5},
        {"from": c["Glass"], "to": c["Spheres"], "duration": 6},
        {"from": c["Spheres"], "to": c["FloorReflections"], "duration": 6},
        {"from": c["FloorReflections"], "to": c["Stack"], "duration": 6},
        {"from": c["Stack"], "to": c["Hero"], "duration": 7},
    ]}


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    tris = build()
    (OUT / "scene.json").write_text(json.dumps(recipe(tris), indent=2))
    (OUT / "tour.json").write_text(json.dumps(tour(), indent=2))
    print(f"material showcase: {tris} triangles -> {OUT}")

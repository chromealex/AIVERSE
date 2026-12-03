#!/usr/bin/env python3
"""Hall 5 content: the LOD gallery (LOD, autoLOD and STRATA side by side).

Hall frame (museum_rooms/__init__.py): 11 m wide, 38 m deep (u 0..38), floor at 9.0 m; the three
STRATA sculptures stand at the front (hall["strataFront"]: u 5..8). Behind them a yellow
observation line crosses the floor; rows of identical high-poly objects stand 2, 5, 10, 20 m and
as far as the hall allows (35 m requested) beyond it, so LOD switches are seen while walking:

  left of the aisle   statue without LOD | statue, autoLOD chain | statue, STRATA clusters
  right of the aisle  vehicle, autoLOD   | foliage clump, autoLOD | ornament, autoLOD

autoLOD chains come from the engine's own tool (tools/models/autolod.py with the meshoptimizer
worker aiverse_lod_simplify). The generator writes LOD0 sources; `autolod` below (run.command
calls it after building the worker) writes `<name>.lod.gltf` and switches the scene to them. Until
then the renderer's runtime autoLOD (AIVERSE_RUNTIME_AUTOLOD, the same meshoptimizer) builds the
chains at load. The statue without LOD has `<file>.batching.json {"autoLod": false}`.

Every asset is one recipe model entry (ctx.model, id "lod-<asset>", "bake": false) with
"instances" (apps/renderbench/ModelInstances.h): loaded once, one ModelDraw with a persistentId per
object; it streams with hall 5's cell (data.streamModelIds, museum_showcase.add_streaming).
apps/renderbench/LodExhibit.h (data.lodExhibit) reports per frame what the renderer selected
(levels, dithered transitions, triangles) in the run JSON and toggles the LOD-levels view (key L,
Renderer3D studio debug mode 10) with an on-screen legend. STRATA copies go into strata.json
(data.strataInstances).

Usage (standalone):  python3 lod_gallery.py autolod <scene-folder> --worker <aiverse_lod_simplify>
"""
import json
import math
import subprocess
import sys
from pathlib import Path

import numpy as np

TAU = 2 * math.pi
REPO = Path(__file__).resolve().parents[3]
REQUESTED_DISTANCES = [2.0, 5.0, 10.0, 20.0, 35.0]
OBSERVATION_U = 9.2                     # behind the STRATA sculptures (u 5..8)
COLUMNS = [  # (id, asset, kind, v) — kind: none | autolod | strata
    ("statue-nolod", "statue_nolod", "none", -4.5),
    ("statue-autolod", "statue", "autolod", -3.1),
    ("statue-strata", "statue", "strata", -1.7),
    ("vehicle-autolod", "vehicle", "autolod", 1.7),
    ("foliage-autolod", "foliage", "autolod", 3.1),
    ("ornament-autolod", "ornament", "autolod", 4.5),
]
PLINTH = (0.8, 0.22, 0.8)
PERSISTENT_ID_BASE = 0x4C4F440000          # "LOD" << 16: stable ModelDraw ids (exact in JSON doubles)
# Renderer3D::lodDebugColor (linear) -> sRGB bytes for the legend sign.
LOD_COLORS = [(0.10, 0.80, 0.20), (0.95, 0.85, 0.10), (1.00, 0.45, 0.05), (0.90, 0.08, 0.08), (0.75, 0.10, 0.85),
              (0.50, 0.50, 0.53)]


# ----------------------------------------------------------------------------------- meshes

def noise3(p, freq, seed, waves=20):
    """Smooth 3D noise from summed random plane waves (vectorised, deterministic)."""
    rng = np.random.default_rng(seed)
    out = np.zeros(len(p))
    for k in range(waves):
        d = rng.standard_normal(3); d /= np.linalg.norm(d)
        out += np.sin(p @ d * freq * (1 + 0.6 * k ** 0.5) + rng.random() * TAU) / (1 + 0.35 * k)
    return out / 4.0


def smooth_normals(v, f):
    n = np.zeros_like(v)
    fn = np.cross(v[f[:, 1]] - v[f[:, 0]], v[f[:, 2]] - v[f[:, 0]])
    for k in range(3):
        np.add.at(n, f[:, k], fn)
    return n / np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)


def revolve(ys, radius, n_t):
    """Closed, welded surface of revolution: rings at heights ys (radius[i, j] at angle j) plus a
    pole vertex at each end. Periodic in angle (no duplicated seam), outward winding."""
    n_y = len(ys)
    t = np.arange(n_t) * TAU / n_t
    x = radius * np.cos(t)[None, :]
    z = radius * np.sin(t)[None, :]
    y = np.repeat(np.asarray(ys, float)[:, None], n_t, 1)
    v = np.stack([x, y, z], -1).reshape(-1, 3)
    bottom, top = len(v), len(v) + 1
    v = np.vstack([v, [[0, ys[0], 0], [0, ys[-1], 0]]])
    i, j = np.meshgrid(np.arange(n_y - 1), np.arange(n_t), indexing="ij")
    a = i * n_t + j; b = i * n_t + (j + 1) % n_t; c = (i + 1) * n_t + (j + 1) % n_t; d = (i + 1) * n_t + j
    f = [np.stack([a, c, b], -1).reshape(-1, 3), np.stack([a, d, c], -1).reshape(-1, 3)]
    j = np.arange(n_t)
    f.append(np.stack([np.full(n_t, bottom), j, (j + 1) % n_t], -1))
    last = (n_y - 1) * n_t
    f.append(np.stack([np.full(n_t, top), last + (j + 1) % n_t, last + j], -1))
    return v, np.concatenate(f).astype(np.int64)


def orient_outward(v, f):
    """Flip the whole mesh if its signed volume is negative (closed meshes only)."""
    vol = np.einsum("ij,ij->i", v[f[:, 0]], np.cross(v[f[:, 1]], v[f[:, 2]])).sum()
    return f if vol > 0 else f[:, [0, 2, 1]]


def statue():
    """Abstract standing figure, 1.7 m: base, draped body, shoulders, neck, head. ~165 k triangles."""
    n_y, n_t = 322, 256
    ys = np.linspace(0.0, 1.70, n_y)
    ctrl_y = [0.0, 0.02, 0.10, 0.13, 0.45, 0.80, 1.05, 1.28, 1.36, 1.40, 1.46, 1.52, 1.60, 1.66, 1.70]
    ctrl_r = [0.20, 0.31, 0.31, 0.22, 0.17, 0.20, 0.25, 0.27, 0.16, 0.065, 0.075, 0.105, 0.11, 0.085, 0.02]
    r0 = np.interp(ys, ctrl_y, ctrl_r)[:, None]
    t = np.arange(n_t) * TAU / n_t
    T, Y = np.meshgrid(t, ys)
    body = (Y > 0.13) & (Y < 1.36)
    r = r0 * (1 + 0.10 * np.cos(2 * T) * body)                                   # oval torso
    r = r + body * (0.010 * np.sin(13 * T + 9 * Y) + 0.006 * np.sin(27 * T - 4 * Y))   # drapery folds
    v, f = revolve(ys, r, n_t)
    d = noise3(v * np.array([1, 0.6, 1]), 6.0, 11) * 0.012 + noise3(v, 22.0, 12) * 0.004
    rad = np.linalg.norm(v[:, [0, 2]], axis=1, keepdims=True)
    out = np.where(rad > 1e-6, v[:, [0, 2]] / np.maximum(rad, 1e-6), 0)
    v[:, [0, 2]] += out * d[:, None]
    return v, orient_outward(v, f)


def ico(level):
    t = (1 + 5 ** 0.5) / 2
    v = np.array([[-1, t, 0], [1, t, 0], [-1, -t, 0], [1, -t, 0], [0, -1, t], [0, 1, t], [0, -1, -t], [0, 1, -t],
                  [t, 0, -1], [t, 0, 1], [-t, 0, -1], [-t, 0, 1]], float)
    f = np.array([[0, 11, 5], [0, 5, 1], [0, 1, 7], [0, 7, 10], [0, 10, 11], [1, 5, 9], [5, 11, 4], [11, 10, 2],
                  [10, 7, 6], [7, 1, 8], [3, 9, 4], [3, 4, 2], [3, 2, 6], [3, 6, 8], [3, 8, 9], [4, 9, 5],
                  [2, 4, 11], [6, 2, 10], [8, 6, 7], [9, 8, 1]])
    v /= np.linalg.norm(v, axis=1, keepdims=True)
    for _ in range(level):
        e = np.sort(np.concatenate([f[:, [0, 1]], f[:, [1, 2]], f[:, [2, 0]]]), 1)
        uniq, inv = np.unique(e, axis=0, return_inverse=True)
        inv = inv.reshape(-1)
        mid = v[uniq[:, 0]] + v[uniq[:, 1]]; mid /= np.linalg.norm(mid, axis=1, keepdims=True)
        base = len(v); v = np.vstack([v, mid]); n = len(f)
        a, b, c = inv[:n] + base, inv[n:2 * n] + base, inv[2 * n:] + base
        f = np.vstack([np.stack([f[:, 0], a, c], 1), np.stack([f[:, 1], b, a], 1),
                       np.stack([f[:, 2], c, b], 1), np.stack([a, b, c], 1)])
    return v, f


def torus(R, r, n_u, n_v):
    u = np.arange(n_u) * TAU / n_u; w = np.arange(n_v) * TAU / n_v
    U, W = np.meshgrid(u, w, indexing="ij")
    v = np.stack([(R + r * np.cos(W)) * np.cos(U), r * np.sin(W), (R + r * np.cos(W)) * np.sin(U)], -1).reshape(-1, 3)
    i, j = np.meshgrid(np.arange(n_u), np.arange(n_v), indexing="ij")
    a = i * n_v + j; b = ((i + 1) % n_u) * n_v + j; c = ((i + 1) % n_u) * n_v + (j + 1) % n_v; d = i * n_v + (j + 1) % n_v
    return v, np.concatenate([np.stack([a, b, c], -1).reshape(-1, 3), np.stack([a, c, d], -1).reshape(-1, 3)])


def merge(parts):
    vs, fs, off = [], [], 0
    for v, f in parts:
        vs.append(v); fs.append(f + off); off += len(v)
    return np.vstack(vs), np.vstack(fs)


def vehicle():
    """Car-like body (length along +X, 1.5 m) on four wheels. Body ~82 k, wheels ~12 k triangles."""
    v, f = ico(6)
    p = np.sign(v) * np.abs(v) ** 0.45                                   # boxy superellipsoid
    p = p * np.array([0.75, 0.2, 0.33])
    cab = np.exp(-((p[:, 0] + 0.05) / 0.32) ** 4) * (p[:, 1] > 0)          # cabin on the roof
    p[:, 1] += cab * 0.17
    p[:, 1] += 0.36
    wheels = []
    for x in (-0.47, 0.47):
        for z in (-0.33, 0.33):
            tv, tf = torus(0.13, 0.055, 72, 20)
            tv = tv[:, [0, 2, 1]] * np.array([1, 1, 1])                    # axle along Z
            tv = tv + np.array([x, 0.19, z])
            wheels.append((tv, orient_outward(tv - tv.mean(0), tf)))
    wv, wf = merge(wheels)
    return [(p, orient_outward(p, f)), (wv, wf)]


def foliage():
    """Clump of tapered curved stalks with leaves, 0.95 m. Every part is a closed mesh."""
    rng = np.random.default_rng(41)
    parts = []
    for k in range(110):
        ang = rng.random() * TAU; lean = rng.uniform(0.1, 0.55); h = rng.uniform(0.55, 0.95)
        n_y, n_t = 22, 7
        s = np.linspace(0, 1, n_y)
        rad = 0.012 * (1 - s) + 0.0015
        sv, sf = revolve(s * h, np.repeat(rad[:, None], n_t, 1), n_t)
        y = sv[:, 1] / h
        bend = lean * y ** 1.6 * h
        sv[:, 0] += bend * math.cos(ang); sv[:, 2] += bend * math.sin(ang)
        sv[:, 0] += rng.normal(0, 0.06); sv[:, 2] += rng.normal(0, 0.06)
        parts.append((sv, orient_outward(sv - sv.mean(0), sf)))
        for leaf in range(2):
            lv, lf = ico(2)
            lv = lv * np.array([0.07, 0.008, 0.025])
            a2 = ang + rng.normal(0, 0.8)
            c, s2 = math.cos(a2), math.sin(a2)
            lv = lv @ np.array([[c, 0, s2], [0, 1, 0], [-s2, 0, c]]).T
            t = rng.uniform(0.45, 0.9)
            idx = int(t * (n_y - 1)) * n_t
            lv = lv + sv[idx] + np.array([0.04 * c, 0, 0.04 * s2])
            parts.append((lv, orient_outward(lv - lv.mean(0), lf)))
    v, f = merge(parts)
    return v, f


def ornament():
    """Architectural capital: fluted shaft top, acanthus lobes, abacus. ~170 k triangles."""
    n_y, n_t = 268, 320
    ys = np.linspace(0.0, 0.72, n_y)
    ctrl_y = [0.0, 0.02, 0.10, 0.14, 0.40, 0.55, 0.58, 0.62, 0.70, 0.72]
    ctrl_r = [0.18, 0.21, 0.21, 0.18, 0.24, 0.31, 0.33, 0.33, 0.33, 0.20]
    r0 = np.interp(ys, ctrl_y, ctrl_r)[:, None]
    t = np.arange(n_t) * TAU / n_t
    T, Y = np.meshgrid(t, ys)
    flutes = -0.012 * np.clip(np.cos(20 * T), 0, 1) ** 2 * ((Y > 0.14) & (Y < 0.30))
    band = np.exp(-((Y - 0.40) / 0.09) ** 2)
    leaves = 0.05 * np.clip(np.cos(8 * T), 0, 1) ** 3 * band + 0.035 * np.clip(np.cos(8 * T + math.pi), 0, 1) ** 3 * np.exp(-((Y - 0.50) / 0.07) ** 2)
    veins = 0.004 * np.sin(48 * T) * band
    square = ((Y > 0.58) * (1 / np.maximum(np.abs(np.cos(T)), np.abs(np.sin(T))) - 1) * 0.33)   # square abacus
    r = r0 + flutes + leaves + veins + square
    v, f = revolve(ys, r, n_t)
    return v, orient_outward(v, f)


def write_gltf(path, parts, materials):
    """parts: [(vertices, faces, material index)] -> one mesh, one primitive per part."""
    path.parent.mkdir(parents=True, exist_ok=True)
    blob, views, accessors, prims = bytearray(), [], [], []
    tris = 0
    for v, f, mi in parts:
        v = np.asarray(v, np.float32)
        n = smooth_normals(v.astype(np.float64), f).astype(np.float32)
        idx = np.asarray(f, np.uint32).reshape(-1)
        base = len(accessors)
        for data, count, typ, ctype, target, mm in ((v.tobytes(), len(v), "VEC3", 5126, 34962, (v.min(0).tolist(), v.max(0).tolist())),
                                                   (n.tobytes(), len(n), "VEC3", 5126, 34962, None),
                                                   (idx.tobytes(), len(idx), "SCALAR", 5125, 34963, None)):
            while len(blob) % 4:
                blob.append(0)
            views.append({"buffer": 0, "byteOffset": len(blob), "byteLength": len(data), "target": target})
            blob.extend(data)
            a = {"bufferView": len(views) - 1, "componentType": ctype, "count": count, "type": typ}
            if mm:
                a["min"], a["max"] = mm
            accessors.append(a)
        prims.append({"attributes": {"POSITION": base, "NORMAL": base + 1}, "indices": base + 2, "material": mi})
        tris += len(f)
    bin_path = path.with_suffix(".bin")
    bin_path.write_bytes(bytes(blob))
    g = {"asset": {"version": "2.0", "generator": "AIVERSE tools/renderbench/museum_rooms/lod_gallery.py"}, "scene": 0,
         "scenes": [{"nodes": [0]}], "nodes": [{"name": path.stem, "mesh": 0}],
         "meshes": [{"name": path.stem, "primitives": prims}], "materials": materials,
         "buffers": [{"uri": bin_path.name, "byteLength": len(blob)}], "bufferViews": views, "accessors": accessors}
    path.write_text(json.dumps(g))
    return tris


def pbr(name, rgb, metal, rough):
    return {"name": name, "pbrMetallicRoughness": {"baseColorFactor": list(rgb) + [1], "metallicFactor": metal, "roughnessFactor": rough}}


# Camera LOD independent of the sun shadow map: otherwise the shadow pass (one 4096 map over the whole
# museum) holds every far object at the same level and the far rows stop coarsening.
BATCHING = {"independentShadowLod": True}


def write_batching(gltf_path):
    Path(str(gltf_path) + ".batching.json").write_text(json.dumps(BATCHING, indent=1))


def write_assets(out):
    """LOD0 sources in <scene>/lod/. Returns {asset: triangles}."""
    lod = out / "lod"
    counts = {}
    sv, sf = statue()
    counts["statue"] = write_gltf(lod / "statue.gltf", [(sv, sf, 0)], [pbr("StatueMarble", (0.82, 0.80, 0.76), 0, 0.35)])
    # Same geometry without any LOD: shares statue.bin, runtime autoLOD switched off for this file.
    doc = json.loads((lod / "statue.gltf").read_text())
    doc["nodes"][0]["name"] = doc["meshes"][0]["name"] = "statue_nolod"
    (lod / "statue_nolod.gltf").write_text(json.dumps(doc))
    (lod / "statue_nolod.gltf.batching.json").write_text(json.dumps({"autoLod": False}, indent=1))
    counts["statue_nolod"] = counts["statue"]
    (bv, bf), (wv, wf) = vehicle()
    counts["vehicle"] = write_gltf(lod / "vehicle.gltf", [(bv, bf, 0), (wv, wf, 1)],
                                   [pbr("CarPaint", (0.55, 0.06, 0.05), 0.4, 0.3), pbr("Tyre", (0.03, 0.03, 0.03), 0, 0.8)])
    fv, ff = foliage()
    counts["foliage"] = write_gltf(lod / "foliage.gltf", [(fv, ff, 0)], [pbr("Foliage", (0.16, 0.40, 0.10), 0, 0.6)])
    ov, of = ornament()
    counts["ornament"] = write_gltf(lod / "ornament.gltf", [(ov, of, 0)], [pbr("CapitalPlaster", (0.80, 0.76, 0.68), 0, 0.7)])
    for name in ("statue", "vehicle", "foliage", "ornament"):     # runtime-autoLOD path
        write_batching(lod / f"{name}.gltf")
    return counts


# ----------------------------------------------------------------------------------- signs

def _fonts():
    for d in (REPO / "third_party/fonts/inter", Path(__file__).resolve().parents[1] / "fonts"):
        if (d / "Inter-SemiBold.ttf").exists():
            return d / "Inter-SemiBold.ttf", d / "Inter-Regular.ttf"
    raise FileNotFoundError("Inter fonts (third_party/fonts/inter)")


def _srgb(c):
    return tuple(int(round(255 * (12.92 * x if x <= 0.0031308 else 1.055 * x ** (1 / 2.4) - 0.055))) for x in c)


def sign_png(path, title, lines, accent, swatches=None, size=(1600, 900)):
    from PIL import Image, ImageDraw, ImageFont
    bold, reg = _fonts()
    W, H = size
    img = Image.new("RGB", (W, H), (14, 15, 18))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 22, H], fill=accent)
    big = ImageFont.truetype(str(bold), 84 if H >= 600 else 120)
    small = ImageFont.truetype(str(reg), 46)
    d.text((80, 60), title, font=big, fill=(245, 244, 240))
    y = 200
    for k, line in enumerate(lines):
        x = 80
        if swatches:
            d.rectangle([80, y + 6, 140, y + 52], fill=_srgb(swatches[k]))
            x = 170
        d.text((x, y), line, font=small, fill=(200, 204, 210)); y += 72
    if H >= 600:
        d.text((80, H - 80), "AIVERSE · native renderbench", font=ImageFont.truetype(str(reg), 32), fill=(120, 126, 134))
    path.parent.mkdir(parents=True, exist_ok=True)
    img.save(path, optimize=True)


def panel(ctx, w, h):
    m = ctx.Tris()
    m.quad([-w / 2, -h / 2, 0], [w / 2, -h / 2, 0], [w / 2, h / 2, 0], [-w / 2, h / 2, 0], [0, 0, 1],
           ((0, 1), (1, 1), (1, 0), (0, 0)))
    return m


def add_sign(ctx, name, png, u, y, v, extra_yaw, w, h):
    mat = {"name": f"LodSign_{name}", "color": (0.02, 0.02, 0.02), "metal": 0.0, "rough": 0.6, "albedo": png,
           "emissive": [1, 1, 1], "strength": 1.6, "emissive_tex": png}
    ctx.add(f"Sign_{name}", panel(ctx, w, h), mat, u, y, v, extra_yaw, collide=False)
    # Dark frame just behind the panel (local -Z of the panel after the same yaw).
    e = math.radians(extra_yaw)
    du, dv = -0.03 * math.sin(e), -0.03 * math.cos(e)
    ctx.add(f"SignFrame_{name}", ctx.arch.sign_frame(w, h, .05, .04), "dark", u + du, y, v + dv, extra_yaw, collide=False)


# ----------------------------------------------------------------------------------- hall content

def plan_distances(depth):
    """Requested distances from the observation line, clipped to the hall (the last row moves to
    the back of the hall when 35 m does not fit)."""
    far = depth - 1.0 - OBSERVATION_U
    out = []
    for d in REQUESTED_DISTANCES:
        d = min(d, far)
        if not out or d > out[-1] + 1.5:
            out.append(round(d, 2))
    return out


def row_marking(ctx, half, observation=False):
    """Filter stripe coverage in a wide transparent margin at grazing angles."""
    from PIL import Image
    tex = Path(ctx.textures) / "lod_marking.png"
    # A 1/32 duty cycle preserves the 30/60 mm paint widths after mipmapping.
    rgba = np.full((4, 256, 4), 255, dtype=np.uint8)
    rgba[..., 3] = 0
    rgba[:, 124:132, 3] = 255
    Image.fromarray(rgba).save(tex)
    w, z = (.96 if observation else .48), half-.2
    mesh = ctx.Tris()
    mesh.quad([-w,0,-z], [-w,0,z], [w,0,z], [w,0,-z], [0,1,0],
              ((0,0),(0,1),(1,1),(1,0)))
    mat = dict(name="LodObservationLine" if observation else "LodRowLine",
               albedo="textures/lod_marking.png", blend=True,
               color=(.4,.3,.05) if observation else (.3,.3,.3), metal=0., rough=.8,
               emissive=[1.,.75,.15] if observation else [.6,.6,.65],
               strength=3. if observation else 1.5)
    return mesh, mat


def build(hall, ctx):
    depth = float(hall["size"]["depth"]); half = float(hall["size"]["width"]) / 2
    counts = write_assets(Path(ctx.out))
    distances = plan_distances(depth)
    tex = Path(ctx.textures)
    objects, strata_instances, instances = [], [], {}
    for row, dist in enumerate(distances):
        u = OBSERVATION_U + dist
        for cid, asset, kind, v in COLUMNS:
            v = max(-half + 0.6, min(half - 0.6, v))
            ctx.add(f"Plinth_{cid}_{row}", ctx.box(*PLINTH), "stone", u, PLINTH[1] / 2, v, 0.0, collide=True)
            pos = [round(x, 5) for x in ctx.local(u, PLINTH[1], v)]
            oid = f"{cid}-{dist:g}m"
            yaw = ctx.yaw(0.0 if asset == "vehicle" else 25.0 * row)
            if kind == "strata":
                strata_instances.append({"id": oid, "model": "lod/statue.gltf", "position": pos,
                                         "rotation": [0, yaw, 0], "scale": [1, 1, 1], "strata": True})
            else:
                pid = PERSISTENT_ID_BASE + len(objects) + 1
                instances.setdefault(asset, []).append({"translation": pos, "yawDegrees": yaw, "persistentId": pid})
                objects.append({"id": oid, "asset": asset, "modelId": f"lod-{asset}", "kind": kind, "column": cid,
                                "distance": dist, "position": pos, "yawDegrees": yaw, "persistentId": pid})
        # Distance plate at the left wall, facing the observation line.
        png = tex / f"lod_dist_{row}.png"
        sign_png(png, f"{dist:g} m", [], (240, 200, 60), size=(600, 300))
        add_sign(ctx, f"dist{row}", f"textures/{png.name}", u, 1.25, -half + 0.35, -90.0, 0.6, 0.3)
        ctx.add(f"RowLine_{row}", *row_marking(ctx, half), u-.75, .006, 0., 0.,
                collide=False, emissive=True)
    kinds = {asset: kind for _, asset, kind, _ in COLUMNS if kind != "strata"}   # statue: autolod (STRATA copies use strata.json)
    for asset, inst in instances.items():
        ctx.model({"id": f"lod-{asset}", "path": f"lod/{asset}.gltf", "bake": False, "instances": inst,
                   "lodGallery": {"source": f"lod/{asset}.gltf", "kind": kinds[asset]}})
    # Observation line (yellow) and the signs.
    ctx.add("ObservationLine", *row_marking(ctx, half, True), OBSERVATION_U, .006, 0., 0.,
            collide=False, emissive=True)
    sign_png(tex / "sign_lod_gallery.png", "LOD and AutoLOD Gallery",
             ["Identical models stand " + ", ".join(f"{d:g}" for d in distances[:-1]) + f" and {distances[-1]:g} m from the yellow line.",
              "AutoLOD blends meshoptimizer levels with dithering.",
              "STRATA selects clusters by their size on screen.",
              "The far-left statue keeps full detail for comparison.",
              "Press L to colour the models by level of detail."], (120, 220, 140))
    add_sign(ctx, "lod_gallery", "textures/sign_lod_gallery.png", OBSERVATION_U - 0.4, 1.75, -half + 0.06, 0.0, 2.4, 1.35)
    sign_png(tex / "sign_lod_legend.png", "L · Levels of Detail",
             ["LOD0 · Full detail", "LOD1 · About 50% of the triangles", "LOD2 · About 25%",
              "LOD3 · About 12%", "LOD4+ / STRATA · Coarsest clusters", "Grey · No LOD"],
             (240, 200, 60), swatches=LOD_COLORS)
    add_sign(ctx, "lod_legend", "textures/sign_lod_legend.png", OBSERVATION_U - 0.4, 1.75, half - 0.06, 180.0, 2.4, 1.35)
    # One light for the far half (the scene budget allows one more; the front is lit by the hall lights).
    ctx.light(OBSERVATION_U + 17.0, 3.6, 0.0, (1.0, 0.95, 0.88), 18.0, 4.5, "gallery")
    eye = (OBSERVATION_U - 0.6, 1.65, 0.0)
    ctx.camera("Hall5-LOD", eye, (OBSERVATION_U + 16.0, 0.7, 0.0), 58)
    ctx.camera("Hall5-LOD-levels", eye, (OBSERVATION_U + 16.0, 0.7, 0.0), 58)
    return {
        "lodExhibit": {
            "objects": objects,
            "strataIds": [s["id"] for s in strata_instances],
            "assetTriangles": counts,
            "distances": distances,
            "requestedDistances": REQUESTED_DISTANCES,
            "observationU": OBSERVATION_U,
            "lodSource": "runtime",           # 'offline' after `lod_gallery.py autolod` (run.command)
            "lodFadeWidth": 0.15,
            "levelsCameras": ["Hall5-LOD-levels"],
            "toggleKey": "L",
        },
        "strataInstances": strata_instances,
        "streamModelIds": [f"lod-{a}" for a in instances],
    }


# ----------------------------------------------------------------------------------- autolod step

def find_exhibit(scene):
    for hall in scene.get("museum", {}).get("halls", []):
        data = hall.get("data") or {}
        if "lodExhibit" in data:
            return data["lodExhibit"]
    return scene.get("lodExhibit")


def autolod(scene_dir, worker):
    """Run the engine's autoLOD tool on every autolod asset and point the scene at the chains."""
    scene_dir = Path(scene_dir)
    path = scene_dir / "scene.json"
    scene = json.loads(path.read_text())
    ex = find_exhibit(scene)
    if not ex:
        print("lod_gallery: no lodExhibit in scene.json"); return 0
    tool = REPO / "tools/models/autolod.py"
    reports, outputs = {}, []
    for entry in scene.get("models", []):
        info = entry.get("lodGallery")
        if not info or info.get("kind") != "autolod":
            continue
        src = info["source"]
        out = src[:-len(".gltf")] + ".lod.gltf"
        if not (scene_dir / out).exists() or (scene_dir / out).stat().st_mtime < (scene_dir / src).stat().st_mtime:
            subprocess.run([sys.executable, str(tool), str(scene_dir / src), str(scene_dir / out), "--worker", str(worker)], check=True)
        write_batching(scene_dir / out)
        report = scene_dir / (out[:-len(".gltf")] + ".lods.json")
        reports[src] = json.loads(report.read_text()) if report.exists() else None
        entry["path"] = out
        outputs.append(out)
    ex["lodSource"] = "offline"
    ex["autolodReports"] = reports
    path.write_text(json.dumps(scene, indent=1))
    print("lod_gallery: autoLOD chains ->", ", ".join(outputs))
    return 0


if __name__ == "__main__":
    import argparse
    p = argparse.ArgumentParser(description="LOD gallery: offline autoLOD step")
    p.add_argument("command", choices=["autolod"])
    p.add_argument("scene", type=Path)
    p.add_argument("--worker", required=True, type=Path)
    a = p.parse_args()
    sys.exit(autolod(a.scene, a.worker))

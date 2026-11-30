#!/usr/bin/env python3
"""Writes the renderbench scene of the RT reflections captures (rt/reflections, 2026-11-29).

    python3 tools/renderbench/rt_reflections_scene.py <out-dir> [off|ssr|hybrid|full] [--size WxH]
        [--floor-roughness R] [--mirror-wall] [--glass]

Creates <out-dir>/{floor,cube,sphere,pillar}.glb (procedural, no external assets) and
<out-dir>/scene-<mode>.json. The camera looks down at a polished metal floor; a yellow emissive
panel hangs ABOVE and BEHIND the camera (never rasterized): only ray-traced reflections can show it.
SSR shows only what is on screen. Modes differ only in the "postfx" block:
  off    : no reflection effect (bloom keeps the post chain active)
  ssr    : screenSpaceReflections (surface G-buffer normals)
  hybrid : screenSpaceReflections + rayTracedReflections mode hybrid
  full   : rayTracedReflections mode full
--floor-roughness R : floor roughness (default 0.06; 0.3-0.45 shows the denoiser at work, rt/denoise)
--mirror-wall       : a mirror wall behind the objects (roughness 0.02) facing the camera: with the
                      metal floor it forms a mirror corner, reflections of reflections need "bounces" >= 2
--glass             : a blue alpha-blended glass cube (alpha 0.35) between the camera and the pillar
                      (rt/shading-complete): the floor reflects it through rayTracedReflections "glass": true
--energy            : sun-energy check (rt/fixes-m3): white mirror floor (metallic 1, roughness 0.02) and a
                      horizontal camera at the red cube's mid height, so the cube's sun-lit front face is seen
                      above the horizon and only that face in the mirror below it;
                      tools/renderbench/rt_reflection_energy.py compares the two (target: ratio 0.9 .. 1.1)
The same JSON block works in any scene (game / map "postfx" key), see
docs/handoffs/rt-reflections-2026-11-29.md.
"""
import json
import math
import os
import struct
import sys


def glb(path, positions, normals, uvs, indices, material):
    def pack(fmt, values):
        return b"".join(struct.pack(fmt, *v) if isinstance(v, (tuple, list)) else struct.pack(fmt, v) for v in values)

    blobs = [pack("<3f", positions), pack("<3f", normals), pack("<2f", uvs), pack("<I", indices)]
    offsets, binary = [], b""
    for b in blobs:
        offsets.append(len(binary))
        binary += b + b"\0" * ((4 - len(b) % 4) % 4)
    lo = [min(p[i] for p in positions) for i in range(3)]
    hi = [max(p[i] for p in positions) for i in range(3)]
    doc = {
        "asset": {"version": "2.0", "generator": "aiverse rt_reflections_scene.py"},
        "scene": 0, "scenes": [{"nodes": [0]}], "nodes": [{"mesh": 0, "name": os.path.basename(path)}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0, "NORMAL": 1, "TEXCOORD_0": 2}, "indices": 3, "material": 0}]}],
        "materials": [material],
        "buffers": [{"byteLength": len(binary)}],
        "bufferViews": [{"buffer": 0, "byteOffset": offsets[i], "byteLength": len(blobs[i])} for i in range(4)],
        "accessors": [
            {"bufferView": 0, "componentType": 5126, "count": len(positions), "type": "VEC3", "min": lo, "max": hi},
            {"bufferView": 1, "componentType": 5126, "count": len(normals), "type": "VEC3"},
            {"bufferView": 2, "componentType": 5126, "count": len(uvs), "type": "VEC2"},
            {"bufferView": 3, "componentType": 5125, "count": len(indices), "type": "SCALAR"},
        ],
    }
    js = json.dumps(doc).encode()
    js += b" " * ((4 - len(js) % 4) % 4)
    out = struct.pack("<III", 0x46546C67, 2, 12 + 8 + len(js) + 8 + len(binary))
    out += struct.pack("<II", len(js), 0x4E4F534A) + js + struct.pack("<II", len(binary), 0x004E4942) + binary
    with open(path, "wb") as f:
        f.write(out)


def box(sx, sy, sz):
    pos, nrm, uv, idx = [], [], [], []
    faces = [((1, 0, 0), (0, 0, -1), (0, 1, 0)), ((-1, 0, 0), (0, 0, 1), (0, 1, 0)), ((0, 1, 0), (1, 0, 0), (0, 0, -1)),
             ((0, -1, 0), (1, 0, 0), (0, 0, 1)), ((0, 0, 1), (1, 0, 0), (0, 1, 0)), ((0, 0, -1), (-1, 0, 0), (0, 1, 0))]
    for n, a, b in faces:
        base = len(pos)
        for u, v in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
            p = [n[i] + a[i] * u + b[i] * v for i in range(3)]
            pos.append((p[0] * sx * 0.5, p[1] * sy * 0.5, p[2] * sz * 0.5))
            nrm.append(n)
            uv.append(((u + 1) * 0.5, (v + 1) * 0.5))
        idx += [base, base + 1, base + 2, base, base + 2, base + 3]
    return pos, nrm, uv, idx


def sphere(r, rings=32, segs=64):
    pos, nrm, uv, idx = [], [], [], []
    for i in range(rings + 1):
        th = math.pi * i / rings
        for j in range(segs + 1):
            ph = 2 * math.pi * j / segs
            n = (math.sin(th) * math.cos(ph), math.cos(th), math.sin(th) * math.sin(ph))
            pos.append(tuple(c * r for c in n))
            nrm.append(n)
            uv.append((j / segs, i / rings))
    for i in range(rings):
        for j in range(segs):
            a = i * (segs + 1) + j
            b = a + segs + 1
            idx += [a, b, a + 1, a + 1, b, b + 1]
    return pos, nrm, uv, idx


def material(name, color, metallic, roughness, emissive=None, alpha=None):
    m = {"name": name, "pbrMetallicRoughness": {"baseColorFactor": list(color) + [1.0 if alpha is None else alpha],
                                                 "metallicFactor": metallic, "roughnessFactor": roughness}, "doubleSided": True}
    if emissive:
        m["emissiveFactor"] = list(emissive)
    if alpha is not None:
        m["alphaMode"] = "BLEND"
    return m


POSTFX = {
    "off": [{"type": "bloom", "threshold": 2.0, "intensity": 0.15}],
    "ssr": [{"type": "bloom", "threshold": 2.0, "intensity": 0.15},
            {"type": "screenSpaceReflections", "intensity": 1.0, "surfaceGBuffer": 1}],
    "hybrid": [{"type": "bloom", "threshold": 2.0, "intensity": 0.15},
               {"type": "screenSpaceReflections", "intensity": 1.0, "surfaceGBuffer": 1},
               {"type": "rayTracedReflections", "mode": "hybrid", "resolutionScale": 0.5, "maxRoughness": 0.5}],
    "full": [{"type": "bloom", "threshold": 2.0, "intensity": 0.15},
             {"type": "rayTracedReflections", "mode": "full", "resolutionScale": 0.5, "maxRoughness": 0.5}],
}


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    out = sys.argv[1]
    modes = [sys.argv[2]] if len(sys.argv) > 2 and not sys.argv[2].startswith("--") else list(POSTFX)
    width, height = 640, 360
    if "--size" in sys.argv:
        width, height = (int(v) for v in sys.argv[sys.argv.index("--size") + 1].split("x"))
    floor_rough = 0.06
    if "--floor-roughness" in sys.argv:
        floor_rough = float(sys.argv[sys.argv.index("--floor-roughness") + 1])
    mirror_wall = "--mirror-wall" in sys.argv
    glass = "--glass" in sys.argv
    energy = "--energy" in sys.argv
    os.makedirs(out, exist_ok=True)
    plane = ([(-12, 0, -12), (12, 0, -12), (12, 0, 12), (-12, 0, 12)], [(0, 1, 0)] * 4,
             [(0, 0), (6, 0), (6, 6), (0, 6)], [0, 2, 1, 0, 3, 2])
    glb(os.path.join(out, "floor.glb"), *plane, material("floor", (1.0, 1.0, 1.0) if energy else (0.85, 0.86, 0.9), 1.0,
                                                         0.02 if energy else floor_rough))
    glb(os.path.join(out, "mirror.glb"), *box(12.0, 4.0, 0.1), material("mirror", (0.95, 0.95, 0.97), 1.0, 0.02))
    glb(os.path.join(out, "cube.glb"), *box(1.2, 1.2, 1.2), material("red", (0.85, 0.08, 0.06), 0.0, 0.55))
    glb(os.path.join(out, "sphere.glb"), *sphere(0.7), material("gold", (1.0, 0.76, 0.33), 1.0, 0.25))
    glb(os.path.join(out, "pillar.glb"), *box(0.5, 3.0, 0.5), material("teal", (0.1, 0.55, 0.6), 0.0, 0.7))
    glb(os.path.join(out, "glass.glb"), *box(1.0, 1.0, 1.0), material("glass", (0.3, 0.6, 1.0), 0.0, 0.05, alpha=0.35))
    glb(os.path.join(out, "panel.glb"), *box(6.0, 0.2, 2.0), material("lamp", (1.0, 0.85, 0.2), 0.0, 1.0, emissive=(4.0, 3.2, 0.6)))
    for mode in modes:
        scene = {
            "id": f"rt-reflections-{mode}",
            "model": "floor.glb",
            "models": [
                {"path": "cube.glb", "translation": [-1.6, 0.6, -1.0]},
                {"path": "sphere.glb", "translation": [1.4, 0.7, -0.6]},
                {"path": "pillar.glb", "translation": [0.0, 1.5, -3.5]},
                # Above and behind the camera: off screen, visible only through ray-traced reflections.
                {"path": "panel.glb", "translation": [0.0, 4.5, 6.0]},
                {"path": "pillar.glb", "translation": [-2.5, 1.5, 7.0]},
            ],
            "width": width, "height": height, "fovYDegrees": 55, "near": 0.05, "far": 80,
            "sunDirection": [0.4, 1.0, 0.3], "sunColor": [1.0, 0.96, 0.9], "sunIntensity": 2.2,
            "skyColor": [0.35, 0.42, 0.55], "groundColor": [0.18, 0.17, 0.16],
            "cameras": [{"name": "down", "eye": [0.0, 2.6, 3.4], "target": [0.0, 0.0, -1.2]}],
            "postfx": {"hdr": "on", "effects": POSTFX[mode]},
        }
        if mirror_wall:
            scene["models"].append({"path": "mirror.glb", "translation": [0.0, 2.0, -5.5]})
        if glass:
            scene["models"].append({"path": "glass.glb", "translation": [0.1, 0.5, -2.2]})
        if energy:   # eye at the cube's mid height (cube: -1.6, 0..1.2, -1.0), looking straight at its +z face
            scene["cameras"] = [{"name": "energy", "eye": [-1.6, 0.6, 2.0], "target": [-1.6, 0.6, -1.0]}]
        with open(os.path.join(out, f"scene-{mode}.json"), "w") as f:
            json.dump(scene, f, indent=1)
    print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())

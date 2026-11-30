#!/usr/bin/env python3
"""Sun-energy check of ray-traced reflections on a capture (rt/fixes-m3, 2026-11-30).

    python3 tools/renderbench/rt_reflection_energy.py <captures dir> [name ...]

Reads <captures dir>/rt-reflections-<name>.ppm (default names: full hybrid ssr, those that exist) taken of the
built-in scene with --energy (tools/renderbench/rt_reflections.command, RT_SCENE_ARGS="--energy"): a horizontal
camera at the red cube's mid height over a white mirror floor. Red pixels above the image centre row (the horizon)
are the cube's sun-lit front face, red pixels below it are that face in the mirror. Prints the median linear
luminance of both (interior pixels only, no antialiased edges) and their ratio; exit 1 when a full / hybrid ratio
is outside 0.9 .. 1.1. Before rt/fixes-m3 the Metal ray hits had flipped normals: the lit face was shaded as
unlit (dark maroon) and the ratio was far below 0.9.
"""
import os
import sys


def read_ppm(path):
    with open(path, "rb") as f:
        data = f.read()
    parts, pos = [], 0
    while len(parts) < 4:   # magic, width, height, max (comments are not written by renderbench)
        while data[pos:pos + 1].isspace():
            pos += 1
        end = pos
        while not data[end:end + 1].isspace():
            end += 1
        parts.append(data[pos:end])
        pos = end
    if parts[0] != b"P6" or int(parts[3]) != 255:
        raise ValueError(f"{path}: not an 8-bit P6 PPM")
    w, h = int(parts[1]), int(parts[2])
    return w, h, data[pos + 1:pos + 1 + w * h * 3]


def lin(v):
    v /= 255.0
    return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4


def measure(path):
    w, h, px = read_ppm(path)

    def rgb(x, y):
        i = (y * w + x) * 3
        return px[i], px[i + 1], px[i + 2]

    def red(c):
        return c[0] > 40 and c[0] > 1.8 * c[1] and c[0] > 1.8 * c[2]

    lum = ([], [])
    horizon = h // 2
    for y in range(1, h - 1):
        for x in range(1, w - 1):
            if all(red(rgb(x + dx, y + dy)) for dx, dy in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1))):
                r, g, b = rgb(x, y)
                lum[0 if y < horizon else 1].append(0.2126 * lin(r) + 0.7152 * lin(g) + 0.0722 * lin(b))
    med = [sorted(v)[len(v) // 2] if v else 0.0 for v in lum]
    return len(lum[0]), med[0], len(lum[1]), med[1]


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    cap = sys.argv[1]
    names = sys.argv[2:] or ["full", "hybrid", "ssr"]
    status = 0
    for name in names:
        path = os.path.join(cap, f"rt-reflections-{name}.ppm")
        if not os.path.exists(path):
            continue
        n0, face, n1, refl = measure(path)
        ratio = refl / face if face > 0 and refl > 0 else 0.0
        ok = 0.9 <= ratio <= 1.1
        print(f"{name:8s} face {n0:6d} px median {face:.4f} | reflection {n1:6d} px median {refl:.4f} | ratio {ratio:.3f}"
              f"{'' if name == 'ssr' else ('  OK' if ok else '  OUT OF 0.9..1.1')}")
        if name != "ssr" and not ok:
            status = 1
    return status


if __name__ == "__main__":
    sys.exit(main())

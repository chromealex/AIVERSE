#!/usr/bin/env python3
"""Name the TLAS instance under pixels of an RT debug capture (rt/phantoms, 2026-11-30).

    python3 tools/renderbench/rt_debug_identify.py <capture.ppm> <report.json> x,y [x,y ...]

<capture.ppm> / <report.json> come from tools/renderbench/rt_debug.command (views instance or reflection) or
aiverse_renderbench --rt-debug instance|reflection --capture ... --output .... Every TLAS row r is drawn in
rtDebugInstanceColor(r) (report rayTracing.instanceList[].debugColor). The instance view shows that colour exactly;
the reflection view passes through PRISMA tone mapping, so the colours are compared by hue (normalised RGB) and
the three nearest rows are printed with origin, model, node, mesh, material and world bounds. Pick the one whose
bounds fit the place in the picture.
"""
import json
import sys


def read_ppm(path):
    data = open(path, "rb").read()
    parts, pos = [], 0
    while len(parts) < 4:
        while data[pos:pos + 1].isspace():
            pos += 1
        end = pos
        while not data[end:end + 1].isspace():
            end += 1
        parts.append(data[pos:end])
        pos = end
    w, h = int(parts[1]), int(parts[2])
    return w, h, data[pos + 1:pos + 1 + w * h * 3]


def norm(c):
    s = float(sum(c)) or 1.0
    return [v / s for v in c]


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    w, h, px = read_ppm(sys.argv[1])
    lst = json.load(open(sys.argv[2])).get("rayTracing", {}).get("instanceList", [])
    if not lst:
        print("no rayTracing.instanceList in the report")
        return 1
    for arg in sys.argv[3:]:
        x, y = (int(v) for v in arg.split(","))
        i = (y * w + x) * 3
        c = list(px[i:i + 3])
        exact = [e for e in lst if e["debugColor"] == c]
        nc = norm(c)
        ranked = exact or sorted(lst, key=lambda e: sum((a - b) ** 2 for a, b in zip(nc, norm(e["debugColor"]))))[:3]
        print(f"pixel {x},{y} colour {c}{' (exact)' if exact else ''}:")
        for e in ranked:
            print(f"  row {e['row']:5d} {e['origin']:10s} model '{e['model']}' node '{e['node']}' mesh '{e['mesh']}' "
                  f"material '{e['material']}' mask {e['mask']} bounds {e['boundsMin']}..{e['boundsMax']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

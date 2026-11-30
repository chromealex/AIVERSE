#!/usr/bin/env python3
"""Geometry checks for a generated museum scene folder (no engine needed).

  python3 tools/renderbench/museum_check.py <scene dir> [--plot out.png]

Checks museum.gltf (walk collision + shadow casters) and, for overlaps, detail.gltf:
  * glTF structure: accessors in range, finite positions, bounds;
  * degenerate triangles (area < 1e-8 m^2: the walk drops them, Box3D rejects them);
  * coplanar overlapping floors/ceilings: two horizontal surfaces of museum.gltf facing the
    same way covering the same 4 cm cell within 8 mm of each other (z-fighting);
  * a walk profile: floor height along the autopilot route, the route to the roof and into the light corridor,
    max step (must stay below the 0.35 m step height) and minimum headroom (> 1.9 m);
  * the oculus rim / roof seam: every roof-underside vertex on the oculus circle is also a rim
    vertex (no T-junction cracks).
Exit code 1 if a check fails. --plot writes a top-down plot of floors (colour = height).
"""
import json
import math
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))


def interior_visibility(vols, p, n):
    """Python twin of engine/render/InteriorVolumes.h skyVisibility (hemisphere ambient share at p, normal n)."""
    def smooth(e0, e1, x):
        t = min(max((x - e0) / (e1 - e0), 0.0), 1.0)
        return t * t * (3 - 2 * t)
    vis = 1.0
    for v in vols:
        q = [p[k] - v["center"][k] for k in range(3)]
        y = math.radians(v.get("yawDegrees", 0.0)); c, s = math.cos(y), math.sin(y)
        local = (q[0] * c + q[2] * s, q[1], -q[0] * s + q[2] * c)
        o = [max(abs(local[k]) - v["halfSize"][k], 0.0) for k in range(3)]
        w = 1 - smooth(0, max(v.get("blend", 0.3), 1e-3), math.sqrt(sum(x * x for x in o)))
        if w <= 0:
            continue
        inside = v.get("skyVisibility", 0.05)
        if "portal" in v:
            d = [v["portal"]["point"][k] - p[k] for k in range(3)]; r = math.sqrt(sum(x * x for x in d))
            near = 1 - smooth(0, v["portal"].get("radius", 4), r)
            facing = 0.5 + 0.5 * (sum(n[k] * d[k] for k in range(3)) / r if r > 1e-4 else 1.0)
            inside += (1 - inside) * near * near * facing
        vis = min(vis, 1 + (inside - 1) * w)
    return vis


def load(path):
    g = json.loads(path.read_text())
    blob = (path.parent / g["buffers"][0]["uri"]).read_bytes()
    out = []
    def acc(i, comps, fmt):
        a = g["accessors"][i]; v = g["bufferViews"][a["bufferView"]]
        off = v.get("byteOffset", 0) + a.get("byteOffset", 0)
        n = a["count"] * comps
        assert off + n * 4 <= len(blob), "accessor out of range"
        return np.frombuffer(blob, dtype=fmt, count=n, offset=off).reshape(-1, comps) if comps > 1 else np.frombuffer(blob, dtype=fmt, count=n, offset=off)
    for node in g["nodes"]:
        mesh = g["meshes"][node["mesh"]]
        for prim in mesh["primitives"]:
            p = acc(prim["attributes"]["POSITION"], 3, np.float32).astype(np.float64)
            idx = acc(prim["indices"], 1, np.uint32).reshape(-1, 3)
            assert idx.max() < len(p), "index out of range"
            q = node.get("rotation", [0, 0, 0, 1])
            yaw = 2 * math.atan2(q[1], q[3])
            c, s = math.cos(yaw), math.sin(yaw)
            R = np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
            w = p @ R.T + np.array(node.get("translation", [0, 0, 0]))
            mat = g["materials"][prim["material"]]
            out.append((node["name"], w, idx, mat.get("alphaMode", "OPAQUE") == "BLEND"))
    return out


def tris_of(meshes, opaque_only=True):
    T, names = [], []
    for name, w, idx, blend in meshes:
        if opaque_only and blend:
            continue
        T.append(w[idx]); names += [name] * len(idx)
    return np.concatenate(T), np.array(names)


def _key(gx, gz):
    return (gx + 50000) * 200000 + (gz + 50000)


def raster(T, cell, up_sign):
    """(cell key, height, tri id) for horizontal-ish triangles facing up_sign, sampled at cell centres."""
    n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
    ln = np.linalg.norm(n, axis=1) + 1e-12
    ny = n[:, 1] / ln
    sel = np.nonzero(ny * up_sign > 0.97)[0]
    keys, hs, ids = [], [], []
    for t in sel:
        a, b, c = T[t]
        lo = np.floor(np.minimum(np.minimum(a, b), c)[[0, 2]] / cell).astype(int)
        hi = np.floor(np.maximum(np.maximum(a, b), c)[[0, 2]] / cell).astype(int)
        gx, gz = np.meshgrid(np.arange(lo[0], hi[0] + 1), np.arange(lo[1], hi[1] + 1), indexing="ij")
        px, pz = (gx.ravel() + 0.5) * cell, (gz.ravel() + 0.5) * cell
        d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
        if abs(d) < 1e-14:
            continue
        l1 = ((b[2] - c[2]) * (px - c[0]) + (c[0] - b[0]) * (pz - c[2])) / d
        l2 = ((c[2] - a[2]) * (px - c[0]) + (a[0] - c[0]) * (pz - c[2])) / d
        l3 = 1 - l1 - l2
        m = (l1 > 1e-6) & (l2 > 1e-6) & (l3 > 1e-6)
        if not m.any():
            continue
        y = l1[m] * a[1] + l2[m] * b[1] + l3[m] * c[1]
        keys.append(_key(gx.ravel()[m].astype(np.int64), gz.ravel()[m].astype(np.int64))); hs.append(y); ids.append(np.full(m.sum(), t))
    return np.concatenate(keys), np.concatenate(hs), np.concatenate(ids)


def overlaps(T, names, up_sign, cell=0.04, tol=0.008):
    k, h, i = raster(T, cell, up_sign)
    order = np.lexsort((h, k))
    k, h, i = k[order], h[order], i[order]
    same = (k[1:] == k[:-1]) & (np.abs(h[1:] - h[:-1]) < tol) & (i[1:] != i[:-1])
    bad = np.nonzero(same)[0]
    pairs = {}
    for j in bad:
        key = tuple(sorted((names[i[j]], names[i[j + 1]])))
        pairs[key] = pairs.get(key, 0) + 1
    return pairs, (k, h, i)


def floor_at(grid, x, z, y_max, cell=0.04):
    k, h, _ = grid
    key = _key(int(math.floor(x / cell)), int(math.floor(z / cell)))
    lo, hi = np.searchsorted(k, key), np.searchsorted(k, key, side="right")
    ys = h[lo:hi]
    ys = ys[ys <= y_max]
    return ys.max() if len(ys) else None


def ceiling_above(grid, x, z, y_min, cell=0.04):
    k, h, _ = grid
    key = _key(int(math.floor(x / cell)), int(math.floor(z / cell)))
    lo, hi = np.searchsorted(k, key), np.searchsorted(k, key, side="right")
    ys = h[lo:hi]
    ys = ys[ys > y_min]
    return ys.min() if len(ys) else None


def walk_profile(up, down, route, start_y=0.0, step=0.1):
    """Follow a polyline, tracking the floor below the feet (step-up <= 0.35 m)."""
    y, worst_step, worst_head, gaps, pts = start_y, 0.0, 99.0, 0, []
    for (x0, z0), (x1, z1) in zip(route, route[1:]):
        n = max(1, int(math.hypot(x1 - x0, z1 - z0) / step))
        for s in range(n):
            x, z = x0 + (x1 - x0) * s / n, z0 + (z1 - z0) * s / n
            f = floor_at(up, x, z, y + 0.36)
            if f is None:                       # a cell centre exactly on a shared edge: try a neighbour
                f = floor_at(up, x + 0.04, z, y + 0.36)
            if f is None:
                gaps += 1; continue
            worst_step = max(worst_step, f - y)
            y = f
            c = ceiling_above(down, x, z, y + 0.05)
            if c is not None:
                worst_head = min(worst_head, c - y)
            pts.append((x, z, y))
    return worst_step, worst_head, gaps, pts


def light_grid_texels(recipe):
    """Mirror of engine/render/StaticLightGrid.h build(): one texel per cell, two per light in each cell its
    sphere touches, 1 + 6*res^2 (+1 for bounce emitters, counted) per shadowed light, 107 per GI probe cell.
    The renderer throws "static shadow atlas budget exceeded" above 4194304."""
    lights = recipe.get("pointLights") or recipe.get("lights") or []
    gi = recipe.get("dynamicGI") or {}
    if gi.get("dimensions"):
        lo = np.array(gi["origin"], float); dims = gi["dimensions"]; cell = float(gi["spacing"])
    else:
        return 0, 4194304
    cells = dims[0] * dims[1] * dims[2]
    used = cells + cells * 107
    for l in lights:
        p, r = np.array(l["position"], float), float(l.get("radius", 0))
        a = np.maximum(np.floor((p - r - lo) / cell).astype(int), 0)
        b = np.minimum(np.floor((p + r - lo) / cell).astype(int), np.array(dims) - 1)
        for x in range(a[0], b[0] + 1):
            for y in range(a[1], b[1] + 1):
                for z in range(a[2], b[2] + 1):
                    mn = lo + np.array([x, y, z]) * cell
                    q = np.clip(p, mn, mn + cell)
                    if ((q - p) ** 2).sum() <= r * r:
                        used += 2
        res = l.get("shadowResolution", 128) if l.get("castShadows", True) else 0
        if res:
            used += 2 + 6 * res * res
    return used, 4194304


def main():
    scene = Path(sys.argv[1])
    plot = sys.argv[sys.argv.index("--plot") + 1] if "--plot" in sys.argv else None
    ok = True
    arch = load(scene / "museum.gltf")
    T, names = tris_of(arch)
    assert np.isfinite(T).all(), "non-finite positions"
    area = 0.5 * np.linalg.norm(np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0]), axis=1)
    deg = int((area < 1e-8).sum())
    print(f"museum.gltf: {len(T)} triangles, bounds {T.reshape(-1, 3).min(0).round(2)} .. {T.reshape(-1, 3).max(0).round(2)}, degenerate {deg}")
    ok &= deg == 0
    for f in ("detail.gltf", "landscape.gltf"):
        if (scene / f).exists():
            m = load(scene / f); Td, _ = tris_of(m, False)
            a = 0.5 * np.linalg.norm(np.cross(Td[:, 1] - Td[:, 0], Td[:, 2] - Td[:, 0]), axis=1)
            # draw-only: degenerate pole triangles of material_showcase spheres are harmless here
            print(f"{f}: {len(Td)} triangles, degenerate {int((a < 1e-8).sum())} (draw-only, informational)")
    for label, sign in (("floors (up)", 1), ("ceilings (down)", -1)):
        pairs, grid = overlaps(T, names, sign)
        if sign > 0: up = grid
        else: down = grid
        total = sum(pairs.values())
        print(f"coplanar overlaps, {label}: {total} cells" + ("" if not pairs else " " + str(sorted(pairs.items(), key=lambda x: -x[1])[:8])))
        ok &= total == 0
    import museum_arch as A
    route = [(p[0], p[2]) for p in json.loads((scene / "scene.json").read_text())["walk"]["autopilot"]["waypoints"]]
    st, hd, gaps, pts1 = walk_profile(up, down, [(0.0, 7.2)] + route)
    print(f"autopilot route: max step {st:.3f} m, min headroom {hd:.2f} m, floor gaps {gaps}, end height {pts1[-1][2]:.3f}")
    ok &= st < 0.35 and hd > 1.9 and gaps == 0
    roof = [(0.0, 7.2)] + route[:6]                 # around the sign and the planter, as the autopilot
    phi = -0.15
    while phi < A.STAIR_END + 0.4:
        roof.append((9.5 * math.cos(phi), 9.5 * math.sin(phi))); phi += 0.05
    roof.append((7.0 * math.cos(phi), 7.0 * math.sin(phi)))
    st, hd, gaps, pts2 = walk_profile(up, down, roof)
    print(f"route to the roof: max step {st:.3f} m, min headroom {hd:.2f} m, floor gaps {gaps}, end height {pts2[-1][2]:.3f} (roof deck {A.ROOF_TOP})")
    ok &= st < 0.35 and hd > 1.9 and gaps == 0 and abs(pts2[-1][2] - A.ROOF_TOP) < 1e-3
    dark = [(0.0, 7.2), (-6.4, 1.0), (-4.5, -6.0), (0.0, -9.0), (0.0, -13.4), (5.0, -13.4), (7.5, -16.5)]
    st, hd, gaps, pts3 = walk_profile(up, down, dark)
    print(f"route into the dark room: max step {st:.3f} m, min headroom {hd:.2f} m, floor gaps {gaps}")
    ok &= st < 0.35 and hd > 1.9 and gaps == 0
    if A.CORRIDOR_U1 > 0:                           # light corridor: atrium -> ramp foot -> hall 1 -> its back door -> far end
        cor = [(0.0, 7.2)] + route[:6] + [(9.39, -1.42), (10.6, -0.3), (12.5, -0.8), (15.4, -3.5), (17.6, -3.5), (21.0, -0.4),
                                          (A.CORRIDOR_U0 + 0.8, 0.0), (A.CORRIDOR_U1 - 0.5, 0.0)]
        st, hd, gaps, pts4 = walk_profile(up, down, cor)
        print(f"route into the light corridor: max step {st:.3f} m, min headroom {hd:.2f} m, floor gaps {gaps}, end height {pts4[-1][2]:.3f}")
        ok &= st < 0.35 and hd > 1.9 and gaps == 0 and abs(pts4[-1][2]) < 1e-3
    rim = {tuple(np.round(v, 4)) for n, w, idx, _ in arch if n == "RoofParapets" for v in w if abs(math.hypot(v[0], v[2]) - A.OCULUS) < 1e-4 and abs(v[1] - A.WALL_TOP) < 1e-4}
    under = {tuple(np.round(v, 4)) for n, w, idx, _ in arch if n == "RoofUnderside" for v in w if abs(math.hypot(v[0], v[2]) - A.OCULUS) < 1e-4}
    missing = len(under - rim)
    print(f"oculus seam: {len(under)} underside vertices on the rim circle, {missing} without a matching rim vertex")
    ok &= missing == 0 and len(under) > 0
    used, budget = light_grid_texels(json.loads((scene / "scene.json").read_text()))
    print(f"static light grid texels: {used} of {budget} (grid cells, light lists, point shadows, GI probes)")
    ok &= used <= budget
    recipe = json.loads((scene / "scene.json").read_text())
    vols = recipe.get("interiorVolumes", [])
    if vols:                                        # occluded hemisphere ambient: open spaces 1, closed rooms dark
        cams = {c["name"]: c for c in recipe["cameras"]}
        open_eyes = [cams[n]["eye"] for n in ("Atrium", "Terrace", "Roof", "Oculus", "Ramp") if n in cams]
        open_vis = min(interior_visibility(vols, e, [0, 1, 0]) for e in open_eyes) if open_eyes else 1.0
        dark = interior_visibility(vols, cams["DarkRoom"]["target"], [0, 1, 0]) if "DarkRoom" in cams else 0.0
        gi = interior_visibility(vols, cams["Hall3-GI"]["target"], [0, 1, 0]) if "Hall3-GI" in cams else 0.0
        print(f"interior volumes: {len(vols)}, sky visibility at open cameras min {open_vis:.3f}, dark room {dark:.3f}, hall 3 centre {gi:.3f}")
        ok &= len(vols) <= 12 and open_vis > 0.999 and dark < 0.05 and gi < 0.2
    if plot:
        import matplotlib; matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        k, h, _ = up
        last = np.r_[k[1:] != k[:-1], True]            # topmost surface per cell (sorted by height)
        k, h = k[last][::4], h[last][::4]
        x, z = (k // 200000 - 50000 + 0.5) * 0.04, (k % 200000 - 50000 + 0.5) * 0.04
        fig, ax = plt.subplots(figsize=(14, 14))
        sc = ax.scatter(x, z, c=h, s=0.2, cmap="viridis", vmin=-0.1, vmax=16.5)
        for pts, col in ((pts1, "r"), (pts2, "m"), (pts3, "orange")):
            ax.plot([p[0] for p in pts], [p[1] for p in pts], col, lw=1)
        ax.set_aspect("equal"); ax.set_xlim(-25, 52); ax.set_ylim(-25, 56)
        fig.colorbar(sc, label="floor height (m), topmost wins")
        ax.set_title("museum.gltf upward surfaces (top-down) and walk routes")
        fig.savefig(plot, dpi=110)
        print("plot:", plot)
    print("RESULT:", "OK" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())

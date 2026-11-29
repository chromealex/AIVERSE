#!/usr/bin/env python3
"""Generate the AIVERSE museum: a walkable renderbench scene.

A round atrium (radius 11 m) open to the sky through an oculus, with a spiral ramp climbing
2.5 turns along the wall. Five themed halls branch off the ramp, one per half turn, and a
terrace closes the ramp at the top. A sign at every entrance says what the hall shows.

  hall 1  (0.00 m)  PBR materials           hall 4  (6.75 m)  glass and reflections
  hall 2  (2.25 m)  Luma direct light       hall 5  (9.00 m)  STRATA virtual geometry
  hall 3  (4.50 m)  dynamic GI (Cornell)    terrace (11.25 m) atrium: volumetric light, TerraWeave

The TerraWeave tree and grass in the atrium are exported by the engine's own
aiverse_terraweave_vegetation tool (see demos/museum/run.command); this script writes the
ground snapshot for it and leaves a placeholder entry in scene.json that run.command fills.

Usage: python3 museum_showcase.py <output-folder> [--no-strata]
Writes museum.gltf (architecture: collision + Luma casters), detail.gltf (high-poly props),
strata/*.gltf + strata.json (GeometryScene with STRATA on), textures/, scene.json, tour.json,
terra-ground.json. Needs numpy and Pillow; fonts come from third_party/fonts/inter.
"""
import json
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

OUT = Path(sys.argv[1] if len(sys.argv) > 1 else "museum")
WITH_STRATA = "--no-strata" not in sys.argv[2:]
sys.argv = [sys.argv[0], str(OUT)]          # material_showcase reads its output folder from argv
sys.path.insert(0, str(Path(__file__).resolve().parent))
import material_showcase as ms               # noqa: E402  (shared textures and primitives)

REPO = Path(__file__).resolve().parents[2]
_FONTS = next((d for d in (REPO / "third_party/fonts/inter", Path(__file__).resolve().parent / "fonts") if (d / "Inter-SemiBold.ttf").exists()),
              REPO / "third_party/fonts/inter")
FONT_BOLD = _FONTS / "Inter-SemiBold.ttf"
FONT_REG = _FONTS / "Inter-Regular.ttf"
TAU = 2 * math.pi

R_IN, R_OUT = 8.0, 11.0          # ramp band (parapet on R_IN, outer wall on R_OUT)
RISE = 4.5                       # metres per turn
TURNS = 2.5
TOP = RISE * TURNS               # 11.25: terrace
WALL_TOP = TOP + 3.75            # 15.0: roof
OCULUS = 4.2
SLAB = 0.4
SEG = 60                         # segments per turn
LIGHT_SCALE = 0.35               # recipe intensities were tuned for Luma; the light grid is brighter
DOOR_W, DOOR_H = 3.2, 3.2
ROOM_U0, ROOM_U1, ROOM_V, ROOM_H = 11.0, 22.0, 5.5, 4.0


# ----------------------------------------------------------------------------------- frames

def to_world(u, y, v, theta):
    """Hall-local (u outward, v across, y up) -> world for a hall facing angle theta."""
    c, s = math.cos(theta), math.sin(theta)
    return [u * c - v * s, y, u * s + v * c]


def yaw_quat(deg):
    a = math.radians(deg) / 2
    return [0, math.sin(a), 0, math.cos(a)]


def height_at(phi):
    return RISE * phi / TAU


# ----------------------------------------------------------------------------------- meshes

class Tris(ms.Mesh):
    """Free-form triangle soup with per-vertex normals and uvs (flat or smooth)."""
    def quad(self, a, b, c, d, n, uv=((0, 0), (1, 0), (1, 1), (0, 1))):
        base = len(self.p)
        for p, t in zip((a, b, c, d), uv):
            self.p.append(list(p)); self.n.append(list(n)); self.uv.append(list(t))
        self.i += [base, base + 1, base + 2, base, base + 2, base + 3]


def ring_wall(radius, y0, y1, a0, a1, inward=True, uv_scale=0.5):
    m = Tris()
    for k in range(SEG):
        p0 = a0 + (a1 - a0) * k / SEG
        p1 = a0 + (a1 - a0) * (k + 1) / SEG
        n0 = [-math.cos(p0), 0, -math.sin(p0)] if inward else [math.cos(p0), 0, math.sin(p0)]
        q = [[radius * math.cos(p0), y0, radius * math.sin(p0)], [radius * math.cos(p1), y0, radius * math.sin(p1)],
             [radius * math.cos(p1), y1, radius * math.sin(p1)], [radius * math.cos(p0), y1, radius * math.sin(p0)]]
        s0, s1 = p0 * radius * uv_scale, p1 * radius * uv_scale
        m.quad(*q, n0, ((s0, -y0 * uv_scale), (s1, -y0 * uv_scale), (s1, -y1 * uv_scale), (s0, -y1 * uv_scale)))
    return m


def outer_wall(doors):
    """Cylinder R_OUT facing inward, 0..WALL_TOP, with door holes: doors = [(theta, y0)]."""
    m = Tris()
    half = DOOR_W / 2 / R_OUT
    n_seg = 144
    for k in range(n_seg):
        p0, p1 = TAU * k / n_seg, TAU * (k + 1) / n_seg
        mid = (p0 + p1) / 2
        holes = sorted((y0, y0 + DOOR_H) for th, y0 in doors
                       if abs((mid - th + math.pi) % TAU - math.pi) < half)
        spans, y = [], 0.0
        for h0, h1 in holes:
            if h0 > y: spans.append((y, h0))
            y = max(y, h1)
        if y < WALL_TOP: spans.append((y, WALL_TOP))
        n = [-math.cos(mid), 0, -math.sin(mid)]
        for y0, y1 in spans:
            q = [[R_OUT * math.cos(p0), y0, R_OUT * math.sin(p0)], [R_OUT * math.cos(p1), y0, R_OUT * math.sin(p1)],
                 [R_OUT * math.cos(p1), y1, R_OUT * math.sin(p1)], [R_OUT * math.cos(p0), y1, R_OUT * math.sin(p0)]]
            s0, s1 = p0 * R_OUT / BLOCK_U, p1 * R_OUT / BLOCK_U
            m.quad(*q, n, ((s0, -y0 / BLOCK_V), (s1, -y0 / BLOCK_V), (s1, -y1 / BLOCK_V), (s0, -y1 / BLOCK_V)))
    return m


def annulus(r0, r1, y, up=True, n_seg=96, uv_scale=0.5):
    m = Tris()
    for k in range(n_seg):
        p0, p1 = TAU * k / n_seg, TAU * (k + 1) / n_seg
        pts = [[r0 * math.cos(p0), y, r0 * math.sin(p0)], [r1 * math.cos(p0), y, r1 * math.sin(p0)],
               [r1 * math.cos(p1), y, r1 * math.sin(p1)], [r0 * math.cos(p1), y, r0 * math.sin(p1)]]
        m.quad(*pts, [0, 1 if up else -1, 0], [(p[0] * uv_scale, p[2] * uv_scale) for p in pts])
    return m


def ramp():
    """Helical slab from phi=0 (floor) to the top, a flat terrace after it and a parapet."""
    deck, under, kerb, glass, rail = Tris(), Tris(), Tris(), Tris(), Tris()
    steps = int(SEG * TURNS)
    terrace_steps = int(SEG * 0.45)
    total = steps + terrace_steps
    def h(k):
        return height_at(TAU * min(k, steps) / SEG)
    for k in range(total):
        p0, p1 = TAU * k / SEG, TAU * (k + 1) / SEG
        y0, y1 = h(k), h(k + 1)
        c0, s0, c1, s1 = math.cos(p0), math.sin(p0), math.cos(p1), math.sin(p1)
        # Deck (walkable top), slightly wider than the wall gap so the outer edge is sealed.
        ro = R_OUT + 0.05
        a, b = [R_IN * c0, y0, R_IN * s0], [ro * c0, y0, ro * s0]
        c, d = [ro * c1, y1, ro * s1], [R_IN * c1, y1, R_IN * s1]
        arc0, arc1 = p0 * 9.5 * 0.5, p1 * 9.5 * 0.5
        deck.quad(a, d, c, b, [0, 1, 0], ((0, arc0), (0, arc1), (1.5, arc1), (1.5, arc0)))
        # Underside and inner edge.
        bu0, bu1 = p0 * 9.5 / BLOCK_U, p1 * 9.5 / BLOCK_U
        if y0 > 0.01 or y1 > 0.01:
            under.quad([R_IN * c0, y0 - SLAB, R_IN * s0], [ro * c0, y0 - SLAB, ro * s0],
                       [ro * c1, y1 - SLAB, ro * s1], [R_IN * c1, y1 - SLAB, R_IN * s1], [0, -1, 0],
                       ((bu0, 0), (bu0, 3 / BLOCK_V), (bu1, 3 / BLOCK_V), (bu1, 0)))
            under.quad([R_IN * c0, y0 - SLAB, R_IN * s0], [R_IN * c1, y1 - SLAB, R_IN * s1],
                       [R_IN * c1, y1, R_IN * s1], [R_IN * c0, y0, R_IN * s0], [-c0, 0, -s0],
                       ((bu0, 0), (bu1, 0), (bu1, SLAB / BLOCK_V), (bu0, SLAB / BLOCK_V)))
        # Railing: concrete kerb (0.12 m), clear glass panel, steel handrail on top. The kerb and the
        # rail are opaque, so they stay in the walking collision; glass is not collidable.
        kh, gh, rh = 0.12, 1.0, 1.06
        ri, rp = R_IN - 0.02, R_IN + 0.14
        def band(mesh, r, h0, h1, n_sign):
            pts = [[r * c0, y0 + h0, r * s0], [r * c1, y1 + h0, r * s1], [r * c1, y1 + h1, r * s1], [r * c0, y0 + h1, r * s0]]
            n = [n_sign * c0, 0, n_sign * s0]
            mesh.quad(*(pts if n_sign < 0 else [pts[0], pts[3], pts[2], pts[1]]), n,
                      ((bu0, h0 / BLOCK_V), (bu1, h0 / BLOCK_V), (bu1, h1 / BLOCK_V), (bu0, h1 / BLOCK_V)))
        def cap(mesh, ra, rb, h):
            mesh.quad([ra * c0, y0 + h, ra * s0], [ra * c1, y1 + h, ra * s1], [rb * c1, y1 + h, rb * s1], [rb * c0, y0 + h, rb * s0], [0, 1, 0])
        band(kerb, ri, -SLAB, kh, -1); band(kerb, rp, 0, kh, 1); cap(kerb, ri, rp, kh)
        gm = R_IN + 0.06
        band(glass, gm, kh, gh, -1); band(glass, gm + 0.02, kh, gh, 1)
        rr0, rr1 = R_IN + 0.0, R_IN + 0.12
        band(rail, rr0, gh, rh, -1); band(rail, rr1, gh, rh, 1); cap(rail, rr0, rr1, rh)
        rail.quad([rr0 * c0, y0 + gh, rr0 * s0], [rr1 * c0, y0 + gh, rr1 * s0], [rr1 * c1, y1 + gh, rr1 * s1], [rr0 * c1, y1 + gh, rr0 * s1], [0, -1, 0])
    return deck, under, kerb, glass, rail


def box(sx, sy, sz, uv=0.5):
    """Plain cuboid (12 triangles): architecture must stay inside Luma's 8192 caster triangles."""
    m = Tris(); x, y, z = sx / 2, sy / 2, sz / 2
    P = lambda a, b, c: [a * x, b * y, c * z]
    for n, q in (([1, 0, 0], (P(1, -1, -1), P(1, 1, -1), P(1, 1, 1), P(1, -1, 1))),
                 ([-1, 0, 0], (P(-1, -1, 1), P(-1, 1, 1), P(-1, 1, -1), P(-1, -1, -1))),
                 ([0, 1, 0], (P(-1, 1, -1), P(-1, 1, 1), P(1, 1, 1), P(1, 1, -1))),
                 ([0, -1, 0], (P(-1, -1, 1), P(-1, -1, -1), P(1, -1, -1), P(1, -1, 1))),
                 ([0, 0, 1], (P(-1, -1, 1), P(1, -1, 1), P(1, 1, 1), P(-1, 1, 1))),
                 ([0, 0, -1], (P(1, -1, -1), P(-1, -1, -1), P(-1, 1, -1), P(1, 1, -1)))):
        w = [abs(q[1][k] - q[0][k]) for k in range(3)]; h = [abs(q[3][k] - q[0][k]) for k in range(3)]
        m.quad(*q, n, ((0, 0), (max(w) * uv * 2, 0), (max(w) * uv * 2, max(h) * uv * 2), (0, max(h) * uv * 2)))
    return m


def hall_shell(theta, floor_y):
    """Floor, ceiling, three walls and an end wall with the door, in world space."""
    m, f, c = Tris(), Tris(), Tris()
    u0, u1, v, h = ROOM_U0 - 0.35, ROOM_U1, ROOM_V, ROOM_H
    W = lambda u, y, vv: to_world(u, y, vv, theta)
    dirx = to_world(1, 0, 0, theta); dirz = to_world(0, 0, 1, theta)
    neg = lambda a: [-a[0], -a[1], -a[2]]
    f.quad(W(u0, floor_y, -v), W(u0, floor_y, v), W(u1, floor_y, v), W(u1, floor_y, -v), [0, 1, 0],
           ((u0 * .5, -v * .5), (u0 * .5, v * .5), (u1 * .5, v * .5), (u1 * .5, -v * .5)))
    c.quad(W(u0, floor_y + h, -v), W(u1, floor_y + h, -v), W(u1, floor_y + h, v), W(u0, floor_y + h, v), [0, -1, 0])
    def wall_quad(a, b, cc, d, n, w, hh):
        m.quad(a, b, cc, d, n, ((0, 0), (w / BLOCK_U, 0), (w / BLOCK_U, -hh / BLOCK_V), (0, -hh / BLOCK_V)))
    y0, y1 = floor_y, floor_y + h
    wall_quad(W(u1, y0, v), W(u1, y0, -v), W(u1, y1, -v), W(u1, y1, v), neg(dirx), 2 * v, h)       # back
    wall_quad(W(u0, y0, v), W(u1, y0, v), W(u1, y1, v), W(u0, y1, v), neg(dirz), u1 - u0, h)       # side +v
    wall_quad(W(u1, y0, -v), W(u0, y0, -v), W(u0, y1, -v), W(u1, y1, -v), dirz, u1 - u0, h)        # side -v
    d = DOOR_W / 2
    ue = ROOM_U0 + 0.02
    for va, vb in ((-v, -d), (d, v)):                                                                # end wall
        wall_quad(W(ue, y0, va), W(ue, y0, vb), W(ue, y1, vb), W(ue, y1, va), dirx, vb - va, h)
    wall_quad(W(ue, y0 + DOOR_H, -d), W(ue, y0 + DOOR_H, d), W(ue, y1, d), W(ue, y1, -d), dirx, 2 * d, h - DOOR_H)
    return m, f, c


BLOCK_U, BLOCK_V = 2.4, 1.8      # metres covered by one tile: 2 x 2 cast panels of 1.2 x 0.9 m


def concrete_blocks(tint=(1.0, 1.0, 1.0), name="blocks", style="ties", w=1024, h=768):
    """Architectural concrete panels, 2 x 2 per tile (1.2 x 0.9 m each). Styles after the references:
    ties   - light cloudy grey cast concrete, three tie holes along each vertical edge;
    dark   - charcoal panels, soft lighter clouds and vertical water marks, no holes;
    studs  - blotchy trowelled microcement with chrome stud caps near the panel corners."""
    rng = np.random.default_rng({"ties": 77, "dark": 91, "studs": 53}[style])
    y, x = np.mgrid[0:h, 0:w] / np.array([h, w])[:, None, None]
    pu, pv = (x * 2) % 1.0, (y * 2) % 1.0
    panel = (np.floor(x * 2) + 2 * np.floor(y * 2)).astype(int)
    shade = (0.93 + 0.12 * rng.random(4))[panel]
    def up(a):
        return np.array(Image.fromarray((a * 255).astype(np.uint8)).resize((w, h), Image.BICUBIC)) / 255.0
    cloud = up(ms.fbm(512, 5, 2.5, persistence=0.62))
    blot = up(ms.fbm(512, 4, 7, persistence=0.6))
    fine = up(ms.fbm(512, 3, 90))
    pores = (up(ms.fbm(512, 2, 170)) > 0.8).astype(float)
    metal = np.zeros_like(x)
    if style == "ties":
        lin = 0.46 * shade * (0.80 + 0.30 * cloud - 0.24 * np.clip(blot - 0.55, 0, 1) + 0.05 * fine) - 0.06 * pores
    elif style == "dark":
        drip = up(ms.fbm(512, 3, 5, aniso=(1.0, 0.07)))
        lin = 0.07 * shade * (0.6 + 1.1 * cloud ** 2 + 0.3 * drip + 0.06 * fine)
        pores *= 0.3
    else:  # studs: blotchy trowel marks with sharp-ish patch edges
        patch = np.clip((blot - 0.45) * 3.5, 0, 1) ** 1.5
        speck = np.clip((up(ms.fbm(512, 3, 30)) - 0.55) * 6, 0, 1)
        lin = 0.30 * shade * (1.05 - 0.38 * patch - 0.18 * speck + 0.18 * cloud + 0.05 * fine) - 0.04 * pores
    jx = np.minimum(pu, 1 - pu) * (w / 2); jy = np.minimum(pv, 1 - pv) * (h / 2)
    joint = np.clip((np.minimum(jx, jy) - 0.6) / 1.6, 0, 1)
    hole, ring = np.ones_like(x), np.zeros_like(x)
    pw, ph = w / 2, h / 2
    if style == "ties":
        for cx in (0.075, 0.925):
            for cy in (0.17, 0.5, 0.83):
                d = np.hypot((pu - cx) * pw, (pv - cy) * ph)
                hole = np.minimum(hole, np.clip((d - 4.0) / 1.5, 0, 1))
                ring = np.maximum(ring, np.clip(1 - np.abs(d - 7.0) / 2.5, 0, 1))
    if style == "studs":
        for cx in (0.05, 0.95):
            for cy in (0.07, 0.93):
                d = np.hypot((pu - cx) * pw, (pv - cy) * ph)
                metal = np.maximum(metal, np.clip((6.5 - d) / 1.2, 0, 1))
    lin = lin * (0.35 + 0.65 * joint) * (0.25 + 0.75 * hole) * (1 - 0.12 * ring)
    rgb = np.stack([lin * tint[0], lin * tint[1] * 0.99, lin * tint[2] * 0.97], -1)
    rgb = rgb * (1 - metal[..., None]) + 0.85 * metal[..., None]          # chrome caps
    rough = np.clip(0.72 + 0.12 * fine + 0.1 * pores + 0.15 * (1 - hole), 0, 1) * (1 - metal) + 0.25 * metal
    if style == "studs":
        rough = rough * 0.85                                               # sealed microcement sheen
    height = joint * 0.6 + hole * 0.4 - pores * 0.15 + fine * 0.05 + metal * 0.5
    ms.TEX.mkdir(parents=True, exist_ok=True)
    def save(fname, arr):
        Image.fromarray(np.clip(arr * 255 + 0.5, 0, 255).astype(np.uint8)).save(ms.TEX / fname, optimize=True)
        return "textures/" + fname
    ormap = np.stack([np.ones_like(rough), rough, metal], -1)
    return (save(f"{name}_albedo.png", ms.srgb(rgb)), save(f"{name}_orm.png", ormap),
            save(f"{name}_normal.png", ms.normal_from_height(height, 4.0)))


# ----------------------------------------------------------------------------------- wear

def scratch_mask(w, h, seed, count, length=(0.02, 0.18), width=(1, 2), arcs=True, dents=0):
    """Thin random scratches (and optional dents/chips) as a float mask 0..1, tiling-safe."""
    from PIL import ImageFilter
    rng = np.random.default_rng(seed)
    img = Image.new("L", (w * 2, h * 2), 0)          # draw at 2x, wrap by folding the 4 quadrants
    d = ImageDraw.Draw(img)
    for _ in range(count):
        x, y = rng.random() * w + w / 2, rng.random() * h + h / 2
        ang = rng.random() * math.pi if rng.random() < 0.6 else rng.normal(0.3, 0.25)   # many share a direction
        L = rng.uniform(*length) * w
        bend = rng.normal(0, 0.25) if arcs else 0
        pts = []
        for k in range(9):
            t = k / 8 - 0.5
            a = ang + bend * t
            pts.append((x + math.cos(a) * L * t, y + math.sin(a) * L * t))
        d.line(pts, fill=int(rng.uniform(90, 255)), width=int(rng.integers(width[0], width[1] + 1)))
    for _ in range(dents):
        x, y = rng.random() * w + w / 2, rng.random() * h + h / 2
        r = rng.uniform(1.5, 6) * w / 1024
        d.ellipse([x - r, y - r * rng.uniform(.5, 1), x + r, y + r], fill=int(rng.uniform(120, 255)))
    img = img.filter(ImageFilter.GaussianBlur(0.6))
    a = np.asarray(img, np.float32) / 255
    out = a[h // 2:h // 2 + h, w // 2:w // 2 + w].copy()
    out += np.roll(a[:h // 2 + 0, :], 0, 0)[:0].sum() if False else 0
    # fold the margins back so scratches crossing the tile edge continue on the other side
    full = np.zeros((h, w), np.float32)
    for oy in (0, h):
        for ox in (0, w):
            full = np.maximum(full, np.roll(np.roll(a[oy:oy + h, ox:ox + w], -(h // 2) if oy == 0 else h // 2, 0),
                                            -(w // 2) if ox == 0 else w // 2, 1))
    return np.maximum(out, full)


def apply_wear(albedo=None, orm=None, normal=None, seed=1, count=300, rough_add=0.3, light=0.0, dark=0.0,
               depth=0.0, dents=0, length=(0.02, 0.18), width=(1, 2), rough_base=None):
    """Burn scratches into existing PNG maps (albedo lighten/darken, ORM roughness, normal grooves)."""
    def load(uri):
        return np.asarray(Image.open(OUT / uri).convert("RGB"), np.float32) / 255
    def store(uri, arr):
        Image.fromarray(np.clip(arr * 255 + 0.5, 0, 255).astype(np.uint8)).save(OUT / uri, optimize=True)
    ref = load(orm or albedo)
    h, w = ref.shape[:2]
    m = scratch_mask(w, h, seed, count, length, width, dents=dents)
    if albedo and (light or dark):
        a = load(albedo); a = a * (1 - dark * m[..., None]) + light * m[..., None] * (1 - a); store(albedo, a)
    if orm:
        o = load(orm)
        if rough_base is not None: o[..., 1] = rough_base
        o[..., 1] = np.clip(o[..., 1] + rough_add * m, 0, 1); store(orm, o)
    if normal and depth:
        n = load(normal) * 2 - 1
        gy, gx = np.gradient(m)
        n[..., 0] += gx * depth; n[..., 1] -= gy * depth
        n /= np.linalg.norm(n, axis=-1, keepdims=True); store(normal, n * 0.5 + 0.5)


def wear_orm(name, rough, metal, seed, count):
    """Shared ORM for untextured polished metals: base roughness plus fine scuffs."""
    ms.TEX.mkdir(parents=True, exist_ok=True)
    arr = np.stack([np.ones((512, 512)), np.full((512, 512), rough), np.full((512, 512), metal)], -1)
    Image.fromarray((arr * 255 + .5).astype(np.uint8)).save(ms.TEX / f"{name}.png")
    apply_wear(orm=f"textures/{name}.png", seed=seed, count=count, rough_add=0.35, length=(0.01, 0.12), width=(1, 1))
    return f"textures/{name}.png"


def sign_texture(name, title, lines, accent):
    W, H = 1600, 900
    img = Image.new("RGB", (W, H), (14, 15, 18))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 22, H], fill=accent)
    big = ImageFont.truetype(str(FONT_BOLD), 92)
    small = ImageFont.truetype(str(FONT_REG), 50)
    d.text((80, 70), title, font=big, fill=(245, 244, 240))
    y = 230
    for line in lines:
        d.text((80, y), line, font=small, fill=(200, 204, 210)); y += 76
    d.text((80, H - 90), "AIVERSE · native renderbench", font=ImageFont.truetype(str(FONT_REG), 34), fill=(120, 126, 134))
    ms.TEX.mkdir(parents=True, exist_ok=True)
    img.save(ms.TEX / f"sign_{name}.png", optimize=True)
    return f"textures/sign_{name}.png"


# ----------------------------------------------------------------------------------- STRATA sculptures

def icosphere(level):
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
        mid = v[uniq[:, 0]] + v[uniq[:, 1]]
        mid /= np.linalg.norm(mid, axis=1, keepdims=True)
        base = len(v)
        v = np.vstack([v, mid])
        n = len(f)
        a, b, c = inv[:n] + base, inv[n:2 * n] + base, inv[2 * n:] + base
        f = np.vstack([np.stack([f[:, 0], a, c], 1), np.stack([f[:, 1], b, a], 1),
                       np.stack([f[:, 2], c, b], 1), np.stack([a, b, c], 1)])
    return v, f


def smooth_normals(v, f):
    n = np.zeros_like(v)
    fn = np.cross(v[f[:, 1]] - v[f[:, 0]], v[f[:, 2]] - v[f[:, 0]])
    for k in range(3):
        np.add.at(n, f[:, k], fn)
    return n / np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-12)


def noise3(p, freq, seed):
    """Cheap smooth 3D value noise from summed random plane waves (vectorised)."""
    rng = np.random.default_rng(seed)
    out = np.zeros(len(p))
    for k in range(24):
        d = rng.standard_normal(3); d /= np.linalg.norm(d)
        f = freq * (1 + 0.6 * k ** 0.5)
        out += np.sin(p @ d * f + rng.random() * TAU) / (1 + 0.35 * k)
    return out / 4.0


def sculpture_idol():
    v, f = icosphere(7)                                    # 0.33 M triangles
    d = noise3(v, 3.0, 1) * 0.12 + noise3(v, 11.0, 2) * 0.035 + np.abs(noise3(v, 34.0, 3)) * 0.012
    v = v * (1 + d)[:, None] * np.array([0.75, 1.15, 0.75])
    return v, f


def sculpture_knot(n_u=1400, n_v=180):
    u = np.linspace(0, TAU, n_u, endpoint=False)
    w = np.linspace(0, TAU, n_v, endpoint=False)
    p, q = 3, 4
    def curve(t):
        r = 2 + np.cos(q * t)
        return np.stack([r * np.cos(p * t), -np.sin(q * t), r * np.sin(p * t)], -1) * 0.32
    c = curve(u); dc = curve(u + 1e-3) - c
    tvec = dc / np.linalg.norm(dc, axis=1, keepdims=True)
    nvec = np.cross(tvec, [0, 1, 0]); nvec /= np.linalg.norm(nvec, axis=1, keepdims=True)
    bvec = np.cross(tvec, nvec)
    ripple = 0.13 + 0.025 * np.sin(u[:, None] * 60 + w[None, :] * 3) + 0.012 * np.sin(w[None, :] * 14 - u[:, None] * 9)
    pts = c[:, None, :] + ripple[..., None] * (np.cos(w)[None, :, None] * nvec[:, None, :] + np.sin(w)[None, :, None] * bvec[:, None, :])
    v = pts.reshape(-1, 3)
    i, j = np.meshgrid(np.arange(n_u), np.arange(n_v), indexing="ij")
    a = i * n_v + j; b = ((i + 1) % n_u) * n_v + j; cc = ((i + 1) % n_u) * n_v + (j + 1) % n_v; d = i * n_v + (j + 1) % n_v
    f = np.concatenate([np.stack([a, b, cc], -1).reshape(-1, 3), np.stack([a, cc, d], -1).reshape(-1, 3)])
    return v, f                                           # 0.50 M triangles


def sculpture_shell(n_u=1100, n_v=260):
    u = np.linspace(0, 6 * math.pi, n_u)
    w = np.linspace(0, TAU, n_v)
    U, Wv = np.meshgrid(u, w, indexing="ij")
    e = np.exp(0.11 * U)
    r = 0.06 * e * (1 + 0.04 * np.sin(Wv * 22))
    x = (0.05 * e + r * np.cos(Wv)) * np.cos(U)
    z = (0.05 * e + r * np.cos(Wv)) * np.sin(U)
    y = 0.09 * e + r * np.sin(Wv) - 0.15 * e
    v = np.stack([x, -y, z], -1).reshape(-1, 3)
    v = v / np.abs(v).max() * 0.95
    i, j = np.meshgrid(np.arange(n_u - 1), np.arange(n_v - 1), indexing="ij")
    a = i * n_v + j; b = (i + 1) * n_v + j; c = (i + 1) * n_v + j + 1; d = i * n_v + j + 1
    f = np.concatenate([np.stack([a, b, c], -1).reshape(-1, 3), np.stack([a, c, d], -1).reshape(-1, 3)])
    return v, f                                           # 0.57 M triangles


def write_dense_gltf(path, v, f, material):
    v = v.astype(np.float32)
    v[:, 1] -= v[:, 1].min()                             # stand on y = 0
    n = smooth_normals(v.astype(np.float64), f).astype(np.float32)
    idx = f.astype(np.uint32).reshape(-1)
    blob = v.tobytes() + n.tobytes() + idx.tobytes()
    lv, ln = len(v) * 12, len(n) * 12
    path.parent.mkdir(parents=True, exist_ok=True)
    path.with_suffix(".bin").write_bytes(blob)
    g = {"asset": {"version": "2.0", "generator": "AIVERSE museum_showcase.py"}, "scene": 0,
         "scenes": [{"nodes": [0]}], "nodes": [{"name": path.stem, "mesh": 0}],
         "meshes": [{"primitives": [{"attributes": {"POSITION": 0, "NORMAL": 1}, "indices": 2, "material": 0}]}],
         "materials": [material],
         "buffers": [{"uri": path.with_suffix(".bin").name, "byteLength": len(blob)}],
         "bufferViews": [{"buffer": 0, "byteOffset": 0, "byteLength": lv, "target": 34962},
                         {"buffer": 0, "byteOffset": lv, "byteLength": ln, "target": 34962},
                         {"buffer": 0, "byteOffset": lv + ln, "byteLength": len(idx) * 4, "target": 34963}],
         "accessors": [{"bufferView": 0, "componentType": 5126, "count": len(v), "type": "VEC3",
                        "min": v.min(0).tolist(), "max": v.max(0).tolist()},
                       {"bufferView": 1, "componentType": 5126, "count": len(n), "type": "VEC3"},
                       {"bufferView": 2, "componentType": 5125, "count": len(idx), "type": "SCALAR"}]}
    path.write_text(json.dumps(g))
    return len(f), float(v[:, 1].max())


# ----------------------------------------------------------------------------------- glTF writer

class Scene:
    def __init__(self):
        self.images, self.textures, self.materials, self.objects = [], [], [], []
        self.mat_index = {}

    def tex(self, uri):
        if uri not in self.images:
            self.images.append(uri); self.textures.append({"source": len(self.images) - 1, "sampler": 0})
        return {"index": self.images.index(uri)}

    def mat(self, name, color, metal, rough, alpha=1.0, albedo=None, ormt=None, normal=None, nscale=1.0,
            emissive=None, strength=None, blend=False, emissive_tex=None):
        if name in self.mat_index:
            return self.mat_index[name]
        m = {"name": name, "pbrMetallicRoughness": {"baseColorFactor": list(color) + [alpha],
                                                     "metallicFactor": metal, "roughnessFactor": rough}}
        if albedo: m["pbrMetallicRoughness"]["baseColorTexture"] = self.tex(albedo)
        if ormt: m["pbrMetallicRoughness"]["metallicRoughnessTexture"] = self.tex(ormt)
        if normal: m["normalTexture"] = dict(self.tex(normal), scale=nscale)
        if emissive:
            m["emissiveFactor"] = emissive
            if emissive_tex: m["emissiveTexture"] = self.tex(emissive_tex)
            if strength: m["extensions"] = {"KHR_materials_emissive_strength": {"emissiveStrength": strength}}
        if blend: m["alphaMode"] = "BLEND"
        self.materials.append(m)
        self.mat_index[name] = len(self.materials) - 1
        return self.mat_index[name]

    def add(self, name, mesh, mi, t=(0, 0, 0), yaw=0.0):
        self.objects.append((name, mesh, mi, list(t), yaw))

    def write(self, path):
        blob = bytearray(); views, accessors, meshes, nodes = [], [], [], []
        def push(data, count, typ, ctype, target, minmax=None):
            while len(blob) % 4: blob.append(0)
            off = len(blob); blob.extend(data)
            views.append({"buffer": 0, "byteOffset": off, "byteLength": len(data), "target": target})
            acc = {"bufferView": len(views) - 1, "componentType": ctype, "count": count, "type": typ}
            if minmax: acc["min"], acc["max"] = minmax
            accessors.append(acc)
            return len(accessors) - 1
        total = 0
        for name, mesh, mi, t, yaw in self.objects:
            if not mesh.i:
                continue
            p = np.array(mesh.p, np.float32); n = np.array(mesh.n, np.float32); uv = np.array(mesh.uv, np.float32)
            n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
            idx = np.array(mesh.i, np.uint32).reshape(-1, 3)
            face = np.cross(p[idx[:, 1]] - p[idx[:, 0]], p[idx[:, 2]] - p[idx[:, 0]])
            flip = (face * (n[idx[:, 0]] + n[idx[:, 1]] + n[idx[:, 2]])).sum(1) < 0
            idx[flip] = idx[flip][:, [0, 2, 1]]
            idx = idx.reshape(-1)
            pa = push(p.tobytes(), len(p), "VEC3", 5126, 34962, (p.min(0).tolist(), p.max(0).tolist()))
            na = push(n.tobytes(), len(n), "VEC3", 5126, 34962)
            ua = push(uv.tobytes(), len(uv), "VEC2", 5126, 34962)
            ia = push(idx.tobytes(), len(idx), "SCALAR", 5125, 34963)
            meshes.append({"name": name, "primitives": [{"attributes": {"POSITION": pa, "NORMAL": na, "TEXCOORD_0": ua},
                                                          "indices": ia, "material": mi}]})
            node = {"name": name, "mesh": len(meshes) - 1, "translation": t}
            if yaw: node["rotation"] = yaw_quat(yaw)
            nodes.append(node)
            total += len(idx) // 3
        bin_name = path.with_suffix(".bin").name
        path.with_suffix(".bin").write_bytes(bytes(blob))
        g = {"asset": {"version": "2.0", "generator": "AIVERSE tools/renderbench/museum_showcase.py"},
             "extensionsUsed": ["KHR_materials_emissive_strength"],
             "scene": 0, "scenes": [{"nodes": list(range(len(nodes)))}], "nodes": nodes, "meshes": meshes,
             "materials": self.materials, "images": [{"uri": u} for u in self.images], "textures": self.textures,
             "samplers": [{"magFilter": 9729, "minFilter": 9987, "wrapS": 10497, "wrapT": 10497}],
             "buffers": [{"uri": bin_name, "byteLength": len(blob)}], "bufferViews": views, "accessors": accessors}
        if not self.images:
            for k in ("images", "textures", "samplers"):
                g.pop(k)
        path.write_text(json.dumps(g))
        return total


# ----------------------------------------------------------------------------------- build

HALLS = [  # (theta, floor) — one per half turn along the ramp
    ("materials", 0.0, 0.0),
    ("light", math.pi, RISE * 0.5),
    ("gi", 0.0, RISE),
    ("glass", math.pi, RISE * 1.5),
    ("strata", 0.0, RISE * 2),
]


def build(with_strata=True):
    wood = ms.wood(); conc = ms.concrete(); plas = ms.plaster(); brush = ms.brushed()
    blocks = concrete_blocks(); blocks_dark = concrete_blocks(name="blocks_dark", style="dark")
    blocks_studs = concrete_blocks(name="blocks_studs", style="studs")
    # Wear: nothing in a used museum is factory-new.
    apply_wear(conc[0], conc[1], conc[2], seed=11, count=170, rough_add=0.32, light=0.06, depth=5, dents=40,
               length=(0.02, 0.22))                                       # scuffed polished floor
    apply_wear(wood[0], wood[1], wood[2], seed=12, count=260, rough_add=0.3, light=0.18, depth=5, dents=60)
    apply_wear(None, brush[0], brush[1], seed=13, count=500, rough_add=0.25, depth=3, length=(0.01, 0.1), width=(1, 1))
    for b, sd in ((blocks, 14), (blocks_dark, 15), (blocks_studs, 19)):                        # chipped arrises, pits, rubs
        apply_wear(b[0], b[1], b[2], seed=sd, count=40, rough_add=0.1, dark=0.08, depth=2, dents=25, length=(0.01, 0.05), width=(1, 1))
    worn_chrome = wear_orm("worn_chrome_orm", 0.05, 1.0, 16, 320)
    worn_gold = wear_orm("worn_gold_orm", 0.16, 1.0, 17, 500)
    worn_mirror = wear_orm("worn_mirror_orm", 0.03, 1.0, 18, 350)
    arch, detail = Scene(), Scene()
    lights, cameras, signs = [], [], []

    # Materials shared by both glTFs (each file keeps its own table).
    def M(s, key):
        table = {
            "floor": lambda: s.mat("PolishedConcrete", (1, 1, 1), 0, 1, albedo=conc[0], ormt=conc[1], normal=conc[2], nscale=0.6),
            "plaster": lambda: s.mat("Plaster", (1, 1, 1), 0, 1, albedo=plas[0], ormt=plas[1], normal=plas[2], nscale=0.5),
            "white": lambda: s.mat("GalleryWhite", (0.72, 0.71, 0.69), 0, 0.85),
            "blocks": lambda: s.mat("ConcreteBlocks", (1, 1, 1), 0, 1, albedo=blocks[0], ormt=blocks[1], normal=blocks[2], nscale=0.8),
            "blocksDark": lambda: s.mat("ConcreteBlocksDark", (1, 1, 1), 0, 1, albedo=blocks_dark[0], ormt=blocks_dark[1], normal=blocks_dark[2], nscale=0.8),
            "blocksStuds": lambda: s.mat("ConcreteStuds", (1, 1, 1), 0, 1, albedo=blocks_studs[0], ormt=blocks_studs[1], normal=blocks_studs[2], nscale=0.8),
            "led": lambda: s.mat("LedStrip", (0.9, 0.9, 0.9), 0, 1, emissive=[1.0, 0.96, 0.9], strength=16),
            "railglass": lambda: s.mat("RailingGlass", (0.1, 0.16, 0.16), 0, 0.02, alpha=0.14, blend=True),
            "dark": lambda: s.mat("Charcoal", (0.05, 0.05, 0.055), 0, 0.7),
            "wood": lambda: s.mat("Walnut", (1, 1, 1), 0, 1, albedo=wood[0], ormt=wood[1], normal=wood[2], nscale=0.8),
            "steel": lambda: s.mat("BrushedSteel", (0.78, 0.78, 0.79), 1, 1, ormt=brush[0], normal=brush[1], nscale=0.6),
            "chrome": lambda: s.mat("Chrome", (0.95, 0.95, 0.95), 1, 1, ormt=worn_chrome),
            "gold": lambda: s.mat("PolishedGold", (1.0, 0.766, 0.336), 1, 1, ormt=worn_gold),
            "copper": lambda: s.mat("BrushedCopper", (0.955, 0.638, 0.538), 1, 1, ormt=brush[0], normal=brush[1], nscale=0.7),
            "lacquer": lambda: s.mat("RedLacquer", (0.62, 0.035, 0.03), 0, 0.12),
            "ceramic": lambda: s.mat("WhiteCeramic", (0.86, 0.85, 0.82), 0, 0.28),
            "rubber": lambda: s.mat("BlackRubber", (0.025, 0.025, 0.027), 0, 0.72),
            "jade": lambda: s.mat("Jade", (0.12, 0.42, 0.28), 0, 0.22),
            "red": lambda: s.mat("CornellRed", (0.63, 0.06, 0.05), 0, 0.9),
            "green": lambda: s.mat("CornellGreen", (0.12, 0.45, 0.09), 0, 0.9),
            "mirror": lambda: s.mat("Mirror", (0.97, 0.97, 0.97), 1, 1, ormt=worn_mirror),
            "glass": lambda: s.mat("ClearGlass", (0.16, 0.2, 0.22), 0, 0.02, alpha=0.18, blend=True),
            "amber": lambda: s.mat("AmberGlass", (0.45, 0.16, 0.02), 0, 0.03, alpha=0.32, blend=True),
            "teal": lambda: s.mat("TealGlass", (0.02, 0.3, 0.32), 0, 0.03, alpha=0.3, blend=True),
            "violet": lambda: s.mat("VioletGlass", (0.25, 0.05, 0.4), 0, 0.03, alpha=0.3, blend=True),
            "soil": lambda: s.mat("Soil", (0.09, 0.06, 0.04), 0, 0.95),
            "stone": lambda: s.mat("Travertine", (0.55, 0.5, 0.43), 0, 0.6),
            "softbox": lambda: s.mat("Softbox", (0.9, 0.9, 0.9), 0, 1, emissive=[1.0, 0.94, 0.86], strength=6),
            "neonC": lambda: s.mat("NeonCyan", (0.02, 0.05, 0.06), 0, 0.4, emissive=[0.15, 0.85, 1.0], strength=14),
            "neonM": lambda: s.mat("NeonMagenta", (0.06, 0.02, 0.05), 0, 0.4, emissive=[1.0, 0.15, 0.7], strength=14),
            "neonA": lambda: s.mat("NeonAmber", (0.06, 0.04, 0.02), 0, 0.4, emissive=[1.0, 0.55, 0.12], strength=14),
            "lamp": lambda: s.mat("LampPanel", (0.9, 0.9, 0.9), 0, 1, emissive=[1.0, 0.95, 0.88], strength=8),
        }
        return table[key]()

    # --- atrium architecture ---
    doors = [(th, y) for _, th, y in HALLS]
    arch.add("AtriumFloor", annulus(0, R_OUT + 0.1, 0.0, True, 96, 0.5), M(arch, "floor"))
    arch.add("OuterWall", outer_wall(doors), M(arch, "blocks"))
    arch.add("Roof", annulus(OCULUS, R_OUT + 0.1, WALL_TOP, False, 96, 1 / BLOCK_U), M(arch, "blocks"))
    arch.add("OculusRim", ring_wall(OCULUS, WALL_TOP, WALL_TOP + 0.9, 0, TAU, True, 1 / BLOCK_U), M(arch, "blocks"))
    deck, under, kerb, rail_glass, rail = ramp()
    arch.add("RampDeck", deck, M(arch, "floor"))
    arch.add("RampUnder", under, M(arch, "blocks"))
    arch.add("RampKerb", kerb, M(arch, "blocks"))
    arch.add("RampRail", rail, M(arch, "steel"))
    detail.add("RampGlass", rail_glass, M(detail, "railglass"))
    # Planter in the centre: stone rim, soil; the TerraWeave tree and grass stand on it.
    arch.add("PlanterRim", ring_wall(4.6, 0, 0.42, 0, TAU, False), M(arch, "stone"))
    arch.add("PlanterRimInner", ring_wall(4.3, 0.3, 0.42, 0, TAU, True), M(arch, "stone"))
    arch.add("PlanterTop", annulus(4.3, 4.6, 0.42, True, 72), M(arch, "stone"))
    arch.add("PlanterSoil", annulus(0, 4.3, 0.3, True, 72), M(arch, "soil"))
    # Vertical LED slots in the drum wall (between the doors) and a light line under the handrail.
    for k in range(10):
        a = TAU * (k + 0.5) / 10 + 0.12
        if min(abs((a - th + math.pi) % TAU - math.pi) for _, th, _ in HALLS) < 0.35:
            continue
        y0 = 0.4 + (k % 3) * 1.2
        arch.add(f"DrumLed{k}", box(0.04, WALL_TOP - y0 - 0.6, 0.02), M(arch, "led"),
                 [(R_OUT - 0.012) * math.cos(a), (WALL_TOP + y0 - 0.6) / 2, (R_OUT - 0.012) * math.sin(a)], -math.degrees(a) - 90)
    handrail_led = Tris()
    for k in range(int(SEG * TURNS) + int(SEG * 0.45)):
        p0, p1 = TAU * k / SEG, TAU * (k + 1) / SEG
        y0, y1 = height_at(min(p0, TAU * TURNS)) + 0.985, height_at(min(p1, TAU * TURNS)) + 0.985
        r = R_IN + 0.125
        handrail_led.quad([r * math.cos(p0), y0, r * math.sin(p0)], [r * math.cos(p0), y0 + 0.03, r * math.sin(p0)],
                          [r * math.cos(p1), y1 + 0.03, r * math.sin(p1)], [r * math.cos(p1), y1, r * math.sin(p1)],
                          [math.cos(p0), 0, math.sin(p0)])
    detail.add("HandrailLed", handrail_led, M(detail, "led"))
    # Benches around the planter.
    for k in range(4):
        a = TAU * (k + 0.5) / 4
        arch.add(f"Bench{k}", box(2.4, 0.45, 0.6), M(arch, "wood"), [6.2 * math.cos(a), 0.225, 6.2 * math.sin(a)],
                 -math.degrees(a) - 90)

    # --- halls: shells, door jambs, lamps, signs, content ---
    signs_text = {
        "materials": ("Зал 1 · Материалы PBR", ["glTF metal/roughness, карты нормалей и ORM.",
                      "Хром, золото, медь, лак, керамика, орех, сталь.", "Отражения моделей и SSR на полированном бетоне."], (230, 180, 90)),
        "light": ("Зал 2 · Прямой свет Luma", ["GPU-освещение: до 4096 источников, GGX.", "Трассированные тени от каждой лампы:",
                  "цветные тени смешиваются на стене и полу."], (120, 160, 255)),
        "gi": ("Зал 3 · Динамический GI", ["LUMA: один отскок рассеянного света.", "Красная и зелёная стены окрашивают",
               "белые блоки — классический Cornell box."], (220, 70, 60)),
        "glass": ("Зал 4 · Стекло и отражения", ["Прозрачные материалы, френель,", "зеркала и экранные отражения (SSR).",
                  "Цветное стекло на зеркальном полу."], (90, 200, 210)),
        "strata": ("Зал 5 · STRATA", ["Виртуальная геометрия: скульптуры", "по 0,3–0,6 млн треугольников.",
                   "Кластеры выбираются по размеру на экране."], (180, 120, 255)),
        "atrium": ("Атриум", ["Солнце через окулюс: объёмный свет.", "Дерево Arbor и трава TerraWeave.",
                   "Пандус ведёт к пяти залам и террасе."], (120, 200, 120)),
        "welcome": ("Музей AIVERSE", ["Клик — захват мыши, WASD — идти,", "Shift — бег, Space — прыжок,",
                    "F — полёт (E/Q вверх/вниз), Esc — выход."], (240, 240, 240)),
    }

    def sign(name, pos, facing_deg, scene=arch):
        title, lines, accent = signs_text[name]
        uri = sign_texture(name, title, lines, accent)
        mi = scene.mat(f"Sign_{name}", (0.02, 0.02, 0.02), 0, 0.6, albedo=uri, emissive=[1, 1, 1], strength=1.6,
                       emissive_tex=uri)
        panel = Tris()
        w, h = 2.4, 1.35
        panel.quad([-w / 2, -h / 2, 0], [w / 2, -h / 2, 0], [w / 2, h / 2, 0], [-w / 2, h / 2, 0], [0, 0, 1],
                   ((0, 1), (1, 1), (1, 0), (0, 0)))
        frame = box(w + 0.12, h + 0.12, 0.05)
        scene.add(f"Sign_{name}", panel, mi, pos, facing_deg)
        back = [pos[0] - 0.03 * math.sin(math.radians(facing_deg)), pos[1], pos[2] - 0.03 * math.cos(math.radians(facing_deg))]
        scene.add(f"SignFrame_{name}", frame, M(scene, "dark"), back, facing_deg)
        signs.append(name)

    def facing_center_deg(theta):
        # Panel normal +Z rotated by yaw a -> (sin a, 0, cos a); face the atrium axis: -(cos t, sin t).
        return math.degrees(math.atan2(-math.cos(theta), -math.sin(theta)))

    for name, th, fy in HALLS:
        shell, fl, ce = hall_shell(th, fy)
        wall_m = "blocksDark" if name in ("light", "strata") else ("white" if name == "gi" else "blocksStuds")
        arch.add(f"Hall_{name}_Walls", shell, M(arch, wall_m))
        arch.add(f"Hall_{name}_Floor", fl, M(arch, "mirror" if name == "glass" else ("white" if name == "gi" else "floor")))
        arch.add(f"Hall_{name}_Ceiling", ce, M(arch, "white" if name == "gi" else "blocks"))
        for side in (-1, 1):
            arch.add(f"Hall_{name}_Jamb{side}", box(0.5, DOOR_H + 0.2, 0.3), M(arch, "stone"),
                     to_world(ROOM_U0 - 0.05, fy + (DOOR_H + 0.2) / 2, side * (DOOR_W / 2 + 0.15), th), -math.degrees(th))
        arch.add(f"Hall_{name}_Lintel", box(0.5, 0.35, DOOR_W + 0.6), M(arch, "stone"),
                 to_world(ROOM_U0 - 0.05, fy + DOOR_H + 0.15, 0, th), -math.degrees(th))
        # Sign on the atrium wall next to the door (+v side), facing the centre.
        a = th + (DOOR_W / 2 + 1.7) / R_OUT
        sign(name, [(R_OUT - 0.08) * math.cos(a), fy + 1.75, (R_OUT - 0.08) * math.sin(a)], facing_center_deg(a))
        # Linear LED slots (after the reference): two ceiling lines that run down the back wall,
        # and broken vertical slots on the side walls. Emissive geometry; a few real lights wash the walls.
        yaw = -math.degrees(th)
        for v in (-2.2, 2.2):
            arch.add(f"Hall_{name}_CeilLed{v}", box(ROOM_U1 - ROOM_U0 - 1.2, 0.02, 0.04), M(arch, "led"),
                     to_world((ROOM_U0 + ROOM_U1) / 2 + 0.3, fy + ROOM_H - 0.012, v, th), yaw)
            arch.add(f"Hall_{name}_BackLed{v}", box(0.02, ROOM_H - 0.05, 0.04), M(arch, "led"),
                     to_world(ROOM_U1 - 0.012, fy + (ROOM_H - 0.05) / 2, v, th), yaw)
        for k, (u, y0, y1) in enumerate(((13.0, 0.0, 2.1), (14.6, 1.3, 4.0), (17.4, 0.0, 4.0), (19.6, 0.6, 2.8), (21.0, 2.0, 4.0))):
            for side in (-1, 1):
                if (k + (side > 0)) % 2 and k != 2:
                    continue                                           # staggered, not mirrored
                arch.add(f"Hall_{name}_WallLed{k}{side}", box(0.04, y1 - y0, 0.02), M(arch, "led"),
                         to_world(u, fy + (y0 + y1) / 2, side * (ROOM_V - 0.012), th), yaw)
        if name not in ("light", "gi"):
            for v in (-1, 1):
                lights.append(dict(position=to_world(17.0, fy + 2.0, v * (ROOM_V - 0.5), th), color=[1.0, 0.95, 0.88], radius=6.5, intensity=2.4))
        W = lambda u, y, v, th=th, fy=fy: to_world(u, fy + y, v, th)
        yaw0 = -math.degrees(th)

        if name == "materials":
            arch.add("Plinth", ms.rounded_box((1.5, 0.55, 5.6), 0.05, 0.35, 1), M(arch, "wood"), W(16.5, 0.275, 0), yaw0)
            for k, key in enumerate(["chrome", "gold", "copper", "lacquer", "ceramic"]):
                detail.add(f"Sphere_{key}", ms.sphere(0.38, 40, 20), M(detail, key), W(16.5, 0.55 + 0.38, -2.1 + 1.05 * k), 0)
            arch.add("SteelCube", ms.rounded_box((0.85,) * 3, 0.05, 1, 1), M(arch, "steel"), W(13.6, 0.425, -2.6), yaw0 + 28)
            arch.add("JadeCube", ms.rounded_box((0.5,) * 3, 0.04, 1, 1), M(arch, "jade"), W(13.2, 0.25, 2.8), yaw0 + 40)
            arch.add("WoodBlock", ms.rounded_box((1.3,) * 3, 0.06, 0.4, 1), M(arch, "wood"), W(20.4, 0.65, 3.6), yaw0 - 12)
            arch.add("RubberBlock", ms.rounded_box((0.8,) * 3, 0.06, 1, 1), M(arch, "rubber"), W(20.4, 1.7, 3.6), yaw0 + 17)
            detail.add("GlassCube", ms.rounded_box((0.95,) * 3, 0.06, 1, 2), M(detail, "glass"), W(14.3, 0.475, 1.2), yaw0 + 24)
            detail.add("NeonCube", ms.rounded_box((0.42,) * 3, 0.04, 1, 2), M(detail, "neonC"), W(13.0, 0.21, 0.2), yaw0 + 12)
            arch.add("Softbox", box(1.4, 0.06, 3.2), M(arch, "softbox"), W(15.0, 3.6, 0), yaw0)
            lights += [dict(position=W(15.2, 3.3, 0), color=[1.0, 0.86, 0.7], radius=9, intensity=4.0),
                       dict(position=W(13.0, 0.45, 0.2), color=[0.15, 0.85, 1.0], radius=2.6, intensity=1.2)]
            cameras.append(dict(name="Hall1-Materials", eye=W(12.2, 1.6, 3.8), target=W(17.0, 0.9, -0.6), fovYDegrees=50))

        if name == "light":
            for i in range(3):
                for j in range(3):
                    h = 0.6 + 0.5 * ((i + j) % 3)
                    arch.add(f"Pillar{i}{j}", box(0.6, h, 0.6), M(arch, "white"), W(14.5 + 2.6 * i, h / 2, -2.6 + 2.6 * j), yaw0 + 15 * (i - j))
            for k, (key, v) in enumerate((("neonC", -5.4), ("neonM", 5.4))):
                arch.add(f"NeonStrip{k}", box(9.0, 0.08, 0.05), M(arch, key), W(16.5, 2.2, v + (0.03 if v < 0 else -0.03)), yaw0)
            arch.add("NeonStripBack", box(0.05, 0.08, 8.0), M(arch, "neonA"), W(ROOM_U1 - 0.04, 2.6, 0), yaw0)
            for color, (u, v) in zip(([1, 0.12, 0.08], [0.1, 1, 0.2], [0.15, 0.3, 1], [1, 0.6, 0.1], [0.9, 0.1, 1]),
                                     ((14.0, -3.8), (19.0, -3.8), (16.5, 0.0), (14.0, 3.8), (19.0, 3.8))):
                lights.append(dict(position=W(u, 2.6, v), color=color, radius=8, intensity=5.0))
                detail.add("Bulb", ms.sphere(0.07, 12, 6), detail.mat(f"Bulb{len(lights)}", (0.1, 0.1, 0.1), 0, 1,
                           emissive=color, strength=30), W(u, 2.6, v), 0)
            cameras.append(dict(name="Hall2-Luma", eye=W(12.0, 1.7, 0.0), target=W(18.0, 0.6, 0.0), fovYDegrees=55))

        if name == "gi":
            # Cornell box inside the hall: red and green side panels, white back and blocks.
            arch.add("CornellRed", box(7.0, 3.9, 0.08), M(arch, "red"), W(17.5, 1.95, -ROOM_V + 0.05), yaw0)
            arch.add("CornellGreen", box(7.0, 3.9, 0.08), M(arch, "green"), W(17.5, 1.95, ROOM_V - 0.05), yaw0)
            arch.add("TallBlock", box(1.6, 3.0, 1.6), M(arch, "white"), W(19.0, 1.5, -1.8), yaw0 + 18)
            arch.add("ShortBlock", box(1.6, 1.5, 1.6), M(arch, "white"), W(16.4, 0.75, 1.6), yaw0 - 17)
            detail.add("GiSphere", ms.sphere(0.55, 40, 20), M(detail, "ceramic"), W(15.0, 0.55, -2.0), 0)
            lights.append(dict(position=W(17.5, 3.55, 0), color=[1.0, 0.92, 0.82], radius=12, intensity=9.0))
            cameras.append(dict(name="Hall3-GI", eye=W(11.8, 1.8, 0.0), target=W(18.5, 1.4, 0.0), fovYDegrees=58))

        if name == "glass":
            for k, (key, u, v, s) in enumerate((("glass", 14.5, -2.0, 1.1), ("amber", 16.8, 2.2, 0.9),
                                                ("teal", 19.2, -1.2, 1.3), ("violet", 18.0, 3.6, 0.7))):
                detail.add(f"GlassBlock{k}", ms.rounded_box((s, s * 1.6, s), 0.05, 1, 2), M(detail, key), W(u, s * 0.8, v), yaw0 + 20 * k)
            detail.add("ChromeSphere", ms.sphere(0.6, 40, 20), M(detail, "chrome"), W(16.6, 0.6, -0.4), 0)
            detail.add("GoldSphere", ms.sphere(0.35, 32, 16), M(detail, "gold"), W(14.0, 0.35, 2.4), 0)
            arch.add("MirrorWall", box(0.05, 3.0, 7.0), M(arch, "mirror"), W(ROOM_U1 - 0.05, 1.9, 0), yaw0)
            lights += [dict(position=W(15.0, 3.5, 0), color=[0.95, 0.95, 1.0], radius=9, intensity=2.4)]
            cameras.append(dict(name="Hall4-Glass", eye=W(12.0, 1.3, -3.5), target=W(17.5, 0.8, 1.0), fovYDegrees=52))

        if name == "strata":
            for k, v in enumerate((-3.2, 0.0, 3.2)):
                arch.add(f"StrataPlinth{k}", box(1.6, 0.8, 1.6), M(arch, "stone"), W(17.5, 0.4, v), yaw0)
            lights += [dict(position=W(15.0, 3.6, 0), color=[1.0, 0.92, 0.84], radius=9, intensity=2.6)]
            cameras.append(dict(name="Hall5-STRATA", eye=W(12.4, 1.7, 0.0), target=W(17.5, 1.3, 0.0), fovYDegrees=60))

    # Atrium signs and the terrace.
    sign("welcome", [1.9, 1.55, 6.3], math.degrees(math.atan2(-1.9, 1.0)))   # beside the spawn, facing it
    arch.add("WelcomeStand", box(0.12, 0.9, 0.12), M(arch, "dark"), [1.93, 0.45, 6.28], 0)
    a = math.pi - (DOOR_W / 2 + 1.7) / R_OUT
    sign("atrium", [(R_OUT - 0.08) * math.cos(a), TOP + 1.75, (R_OUT - 0.08) * math.sin(a)], facing_center_deg(a))
    lights += [dict(position=[0, 9.5, 0], color=[1.0, 0.95, 0.85], radius=14, intensity=2.0)]
    for k in range(4):                     # warm uplights in the planter rim and on the ramp
        a = TAU * (k + 0.25) / 4
        lights.append(dict(position=[5.2 * math.cos(a), 0.8, 5.2 * math.sin(a)], color=[1.0, 0.85, 0.65], radius=9, intensity=2.2))
        lights.append(dict(position=[9.5 * math.cos(a), height_at(a + TAU) + 2.8, 9.5 * math.sin(a)], color=[1.0, 0.92, 0.8], radius=8, intensity=1.6))
    cameras += [dict(name="Atrium", eye=[0.0, 1.6, 7.4], target=[0.0, 6.0, 0.0], fovYDegrees=66),
                dict(name="Terrace", eye=[-8.5, TOP + 1.9, 1.2], target=[0.0, 1.5, 0.0], fovYDegrees=62),
                dict(name="Ramp", eye=[9.5 * math.cos(1.25 * math.pi), height_at(1.25 * math.pi) + 1.65, 9.5 * math.sin(1.25 * math.pi)],
                     target=[5.0, 6.5, 5.0], fovYDegrees=62)]

    tris_arch = arch.write(OUT / "museum.gltf")
    split_detail_by_hall(detail)          # streaming: per-hall detail_<hall>.gltf, cells in STREAM_CELLS
    tris_detail = detail.write(OUT / "detail.gltf")

    strata = None
    if with_strata:
        th, fy = HALLS[4][1], HALLS[4][2]
        items = [("idol", sculpture_idol, {"name": "Basalt", "pbrMetallicRoughness": {"baseColorFactor": [0.12, 0.11, 0.1, 1], "metallicFactor": 0, "roughnessFactor": 0.55}}, -3.2, 1.25),
                 ("knot", sculpture_knot, {"name": "Bronze", "pbrMetallicRoughness": {"baseColorFactor": [0.78, 0.5, 0.26, 1], "metallicFactor": 1, "roughnessFactor": 0.3}}, 0.0, 1.0),
                 ("shell", sculpture_shell, {"name": "Marble", "pbrMetallicRoughness": {"baseColorFactor": [0.86, 0.84, 0.8, 1], "metallicFactor": 0, "roughnessFactor": 0.25}}, 3.2, 1.6)]
        instances, counts = [], {}
        for key, fn, material, v, scale in items:
            vv, ff = fn()
            n, height = write_dense_gltf(OUT / "strata" / f"{key}.gltf", vv, ff, material)
            counts[key] = n
            instances.append({"id": key, "model": f"strata/{key}.gltf", "position": to_world(17.5, fy + 0.8, v, th),
                              "rotation": [0, 25.0 * (len(instances) - 1), 0], "scale": [scale] * 3, "strata": True})
        strata = {"version": 1, "strata": {"enabled": True, "select": "all", "cooked": "strata/cooked"}, "instances": instances}
        (OUT / "strata.json").write_text(json.dumps(strata, indent=1))
        strata = dict(strata, triangles=counts)

    return tris_arch, tris_detail, lights, cameras, strata


def ground_snapshot():
    """Authoring snapshot for aiverse_terraweave_vegetation: a flat 9 x 9 m bed at y = 0.30."""
    step, cols = 50, 19                       # cm
    origin = -450
    heights, cover = [], []
    for r in range(cols):
        for c in range(cols):
            x, z = origin + c * step, origin + r * step
            heights.append(30)
            d = math.hypot(x, z)
            cover.append(0 if d > 415 else (1000 if d > 70 else 300))
    patches = []
    for px in range(3):
        for pz in range(3):
            x0, z0 = origin + 25 + px * 283, origin + 25 + pz * 283
            patches.append({"minX": x0, "minZ": z0, "maxX": x0 + 283, "maxZ": z0 + 283, "blades": 8192})
    return {"originXcm": origin, "originZcm": origin, "stepCm": step, "columns": cols, "rows": cols,
            "heightCm": heights, "coverPermille": cover, "patches": patches, "meadow": "lushMeadow"}


def autopilot_route():
    wp = [[-0.6, 5.3], [3.3, 3.9], [5.3, 0.9], [5.2, -2.2], [7.2, -2.6], [9.0, -3.0]]
    phi = -0.15
    while phi <= math.pi + 1e-6:
        wp.append([round(9.5 * math.cos(phi), 3), round(9.5 * math.sin(phi), 3)]); phi += 0.25
    wp += [[-9.6, 0.15], [-12.5, 0.0], [-15.0, 0.0]]
    return [[x, 0, z] for x, z in wp]


def recipe(tris_arch, lights, cameras, with_strata):
    sun = [0.16, 1.0, 0.1]
    r = {
        "id": "aiverse-museum-v1",
        "model": "museum.gltf",
        "width": 1920, "height": 1080, "fovYDegrees": 60, "near": 0.05, "far": 200,
        "sunDirection": sun, "sunColor": [1.0, 0.93, 0.82], "sunIntensity": 4.5,
        "skyColor": [0.3, 0.33, 0.38], "groundColor": [0.08, 0.075, 0.07],
        "clearColor": [0.55, 0.68, 0.85],
        "cameras": cameras,
        "pointLights": [dict(l, intensity=round(l["intensity"] * LIGHT_SCALE, 3)) for l in lights],
        "models": [
            {"path": "detail.gltf", "bake": False},
            {"id": "terra-tree", "path": "terra/TREE_PLACEHOLDER.gltf", "translation": [0, 0.3, 0], "bake": False, "optional": True},
            {"id": "terra-grass", "path": "terra/GRASS_PLACEHOLDER.gltf", "translation": [0, 0, 0], "bake": False, "optional": True},
        ],
        # Per-pixel point lights with baked cube shadows (static museum): full resolution, no temporal
        # noise. Luma's screen-space light buffer is capped at 32-64 k pixels (1/8 of 1080p).
        "staticPointLightGrid": True, "staticPointShadows": True, "pointShadowResolution": 128,
        "staticLightCellSize": 1.5,
        "dynamicGI": {"backend": "cpu", "origin": [-22, 0.5, -22], "dimensions": [19, 7, 19], "spacing": 2.5,
                      "samples": 32, "distance": 24, "cascades": 1, "scroll": False, "cpuBudgetMs": 6,
                      "sunDirection": sun, "sunColor": [1.0, 0.93, 0.82], "sunIntensity": 3.2,
                      "skyColor": [0.45, 0.55, 0.7], "skyIntensity": 0.5},
        "volumetricLight": {"enabled": True, "density": 0.05, "anisotropy": 0.65, "maxDistance": 45, "steps": 28,
                            "tint": [1.0, 0.94, 0.84], "ambient": [0.02, 0.022, 0.026], "ambientDensity": 0.02},
        "look": {"shadowSoftness": 0.35, "shadowMapSize": 4096},
        "postfx": {
            "hdr": "on",
            "physicalSky": {"enabled": True, "clouds": True, "godRays": False, "coverage": 0.35},
            "effects": [
                {"type": "ambientOcclusion", "radius": 0.6, "intensity": 1.0, "power": 1.4},
                {"type": "screenSpaceReflections", "maxDistance": 18, "steps": 48, "thickness": 0.15,
                 "minNormalY": 0.6, "intensity": 0.9, "edgeFade": 0.12, "roughness": 0.4},
                {"type": "bloom", "threshold": 1.1, "intensity": 0.3},
                {"type": "temporalResolve", "minQuality": "high", "historyWeight": 0.88},
                {"type": "colorGrade", "contrast": 1.1, "saturation": 1.08, "temperature": 0.02},
                {"type": "vignette", "intensity": 0.3},
                {"type": "smaa"}
            ]
        },
        "materialQuality": "high",
        "walk": {"start": [0.0, 0.05, 7.2], "yawDegrees": 180, "eyeHeight": 1.65, "walkSpeed": 3.2, "runSpeed": 6.5,
                 # AIVERSE_WALK_AUTOPILOT=1 (run.command walktest): around the sign and the planter, up the ramp into hall 2.
                 "autopilot": {"waypoints": autopilot_route()}},
        "museum": {"architectureTriangles": tris_arch, "generator": "tools/renderbench/museum_showcase.py"},
    }
    if with_strata:
        r["geometryScene"] = "strata.json"
    add_streaming(r, with_strata)
    return r


# ----------------------------------------------------------------------------------- streaming

STREAM_CELLS = []   # filled by split_detail_by_hall: (hall name, model id, file, bounds, portal)


def hall_bounds(theta, fy):
    """World AABB of a hall (door face at u = ROOM_U0 - 0.35, back wall at ROOM_U1)."""
    pts = [to_world(u, y, v, theta) for u in (ROOM_U0 - 0.35, ROOM_U1) for y in (fy, fy + ROOM_H) for v in (-ROOM_V, ROOM_V)]
    return [round(min(p[k] for p in pts), 3) for k in range(3)], [round(max(p[k] for p in pts), 3) for k in range(3)]


def _copy_object(dst, src, obj):
    """Add one object of Scene `src` to Scene `dst` with its material and only the textures it uses."""
    m = json.loads(json.dumps(src.materials[obj[2]]))
    for slot in (m.get("pbrMetallicRoughness", {}), m):
        for key in ("baseColorTexture", "metallicRoughnessTexture", "normalTexture", "emissiveTexture"):
            if key in slot:
                slot[key] = dict(slot[key], index=dst.tex(src.images[slot[key]["index"]])["index"])
    if m["name"] not in dst.mat_index:
        dst.materials.append(m); dst.mat_index[m["name"]] = len(dst.materials) - 1
    dst.add(obj[0], obj[1], dst.mat_index[m["name"]], obj[3], obj[4])


def split_detail_by_hall(detail):
    """Move every detail object standing inside a hall into that hall's own glTF (streamed with the
    hall); the rest (atrium: ramp glass, handrail LED) stays in detail.gltf, always resident, and
    keeps only the materials and textures it still uses."""
    for name, th, fy in HALLS:
        lo, hi = hall_bounds(th, fy)
        inside = lambda t: all(lo[k] - 0.05 <= t[k] <= hi[k] + 0.05 for k in range(3))
        part = Scene()
        for obj in detail.objects:
            if inside(obj[3]):
                _copy_object(part, detail, obj)
        if not part.objects:
            continue
        file = f"detail_{name}.gltf"
        part.write(OUT / file)
        door = to_world(ROOM_U0 - 0.35, fy, 0, th)
        STREAM_CELLS.append((name, f"detail-{name}", file, (lo, hi), (door, to_world(-1, 0, 0, th))))
    in_any_hall = lambda t: any(all(hall_bounds(th, fy)[0][k] - 0.05 <= t[k] <= hall_bounds(th, fy)[1][k] + 0.05 for k in range(3))
                                for _, th, fy in HALLS)
    rest = Scene()
    for obj in detail.objects:
        if not in_any_hall(obj[3]):
            _copy_object(rest, detail, obj)
    detail.images, detail.textures, detail.materials, detail.mat_index, detail.objects = \
        rest.images, rest.textures, rest.materials, rest.mat_index, rest.objects


def add_streaming(r, with_strata):
    """Recipe "streaming" block (apps/renderbench/BenchStreaming.h): one cell per hall, seen only
    through its door (portal plane). Distances are to the hall box; prefetch early enough that the
    content is resident before it can be seen through the door from the ramp or the atrium."""
    cells = []
    for name, model_id, file, (lo, hi), (door, normal) in STREAM_CELLS:
        r["models"].append({"id": model_id, "path": file, "bake": False})
        cells.append({"id": f"hall-{name}", "bounds": {"min": lo, "max": hi},
                      "portal": {"point": [round(x, 3) for x in door], "normal": [round(x, 3) for x in normal]},
                      "prefetchDistance": 26, "unloadDistance": 34, "minResidentSeconds": 3, "models": [model_id]})
    if with_strata:
        th, fy = HALLS[4][1], HALLS[4][2]
        cell = next((c for c in cells if c["id"] == "hall-strata"), None)
        if cell is None:
            lo, hi = hall_bounds(th, fy)
            cell = {"id": "hall-strata", "bounds": {"min": lo, "max": hi},
                    "portal": {"point": [round(x, 3) for x in to_world(ROOM_U0 - 0.35, fy, 0, th)],
                               "normal": [round(x, 3) for x in to_world(-1, 0, 0, th)]},
                    "minResidentSeconds": 3, "models": []}
            cells.append(cell)
        cell.update(geometryScene=True, prefetchDistance=30, unloadDistance=38)   # ~1.4 M triangles: start earlier
    if cells:
        r["streaming"] = {"enabled": True, "lookaheadSeconds": 1.5, "publishPerFrame": 1, "cells": cells}


def tour(cameras):
    c = {x["name"]: {k: x[k] for k in ("eye", "target", "fovYDegrees")} for x in cameras}
    order = ["Atrium", "Hall1-Materials", "Ramp", "Hall2-Luma", "Hall3-GI", "Hall4-Glass", "Hall5-STRATA", "Terrace", "Atrium"]
    return {"shots": [{"from": c[a], "to": c[b], "duration": 6} for a, b in zip(order, order[1:])]}


if __name__ == "__main__":
    with_strata = WITH_STRATA
    OUT.mkdir(parents=True, exist_ok=True)
    ta, td, lights, cameras, strata = build(with_strata)
    (OUT / "scene.json").write_text(json.dumps(recipe(ta, lights, cameras, with_strata), indent=1))
    (OUT / "tour.json").write_text(json.dumps(tour(cameras), indent=1))
    (OUT / "terra-ground.json").write_text(json.dumps(ground_snapshot()))
    print(f"museum: architecture {ta} triangles, detail {td}, lights {len(lights)}, cameras {len(cameras)}"
          + (f", STRATA {sum(strata['triangles'].values())} triangles" if strata else "") + f" -> {OUT}")

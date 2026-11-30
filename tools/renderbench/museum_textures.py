"""Museum textures: cast-concrete wall panels with real fixings, polished floor, wear decals, ground.

Everything is anti-aliased (analytic shapes with a one-pixel soft edge, supersampled strokes) so
mipmaps stay clean and close-ups (30 cm) hold up. Wear is not baked into tiling surfaces any more:
floors stay clean and wear lives in alpha decals placed where people walk (thresholds, benches,
the ramp walking line); see museum_arch.wear_decals.
"""
import math

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

import material_showcase as ms


def _save(name, arr, mode=None):
    ms.TEX.mkdir(parents=True, exist_ok=True)
    data = np.clip(arr * 255 + 0.5, 0, 255).astype(np.uint8)
    Image.fromarray(data, mode).save(ms.TEX / name, optimize=False, compress_level=6)
    return "textures/" + name


def _resize(a, w, h):
    """Bicubic resample of a periodic float field (keeps tiling, no blocky upsampling)."""
    img = Image.fromarray(a.astype(np.float32), "F")
    return np.asarray(img.resize((w, h), Image.BICUBIC), np.float32)


def _noise(w, h, octaves, freq, persistence=0.55, aniso=(1.0, 1.0), base=1024):
    return np.clip(_resize(ms.fbm(base, octaves, freq, persistence, aniso), w, h), 0, 1)


def _smooth(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0, 1)
    return t * t * (3 - 2 * t)


def _normal(height_mm, mm_per_px):
    """Tangent-space normal map from a height field in millimetres (periodic)."""
    s = 1.0 / mm_per_px
    dx = (np.roll(height_mm, -1, 1) - np.roll(height_mm, 1, 1)) * 0.5 * s
    dy = (np.roll(height_mm, -1, 0) - np.roll(height_mm, 1, 0)) * 0.5 * s
    n = np.stack([-dx, dy, np.ones_like(height_mm)], -1)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    return n * 0.5 + 0.5


def _blur(a, sigma):
    """Periodic separable Gaussian blur (keeps the tile seamless)."""
    r = max(1, int(math.ceil(sigma * 3)))
    k = np.exp(-0.5 * (np.arange(-r, r + 1) / sigma) ** 2); k /= k.sum()
    out = np.zeros_like(a, dtype=np.float32)
    for i, w in enumerate(k):
        out += w * np.roll(a, i - r, 1)
    a, out = out, np.zeros_like(out)
    for i, w in enumerate(k):
        out += w * np.roll(a, i - r, 0)
    return out


# ----------------------------------------------------------------------------------- walls

TILE_U, TILE_V = 2.4, 1.8        # metres per tile: 2 x 2 cast panels of 1.2 x 0.9 m


def concrete_panels(style="ties", name="blocks", w=2048, h=1536):
    """Cast-concrete wall panels (2 x 2 per tile) with a regular fixing grid per panel.

    ties  - light cast concrete, 3 x 2 cone tie holes per panel (12 mm deep cones, mortar plug,
            faint staining halo and a short run-off streak under some holes);
    dark  - charcoal panels, flush plugged ties (slight recess) on the same grid, water marks;
    studs - trowelled microcement with domed chrome caps 60 mm in from each panel corner.
    Returns (albedo, orm, normal) uris; the ORM red channel is real ambient occlusion."""
    rng = np.random.default_rng({"ties": 77, "dark": 91, "studs": 53}[style])
    mm = TILE_U * 1000 / w                                    # millimetres per pixel (~1.17)
    y, x = np.mgrid[0:h, 0:w].astype(np.float32)
    xm, ym = x * mm, y * mm                                   # millimetres in the tile
    pw, ph = 1200.0, 900.0
    pu, pv = xm % pw, ym % ph                                 # position inside the panel (mm)
    panel = (np.floor(xm / pw) + 2 * np.floor(ym / ph)).astype(int)
    shade = (0.95 + 0.08 * rng.random(4))[panel]
    cloud = _noise(w, h, 5, 2.5, 0.62)
    blot = _noise(w, h, 4, 7, 0.6)
    fine = _noise(w, h, 3, 60, 0.5, base=1024)
    micro = _noise(w, h, 2, 220, 0.5, base=2048) if w >= 2048 else fine
    # Panel joints: 8 mm V-groove (anti-aliased by the linear profile).
    dj = np.minimum(np.minimum(pu, pw - pu), np.minimum(pv, ph - pv))
    groove = np.clip(1 - dj / 4.0, 0, 1)                     # 1 in the joint, 0 beyond 4 mm
    height = -3.0 * groove ** 1.5 + 0.06 * (micro - 0.5) + 0.25 * (fine - 0.5)
    ao = 1 - 0.55 * groove
    stain = np.zeros_like(x); metal = np.zeros_like(x); plug = np.zeros_like(x)
    if style in ("ties", "dark"):
        cols, rows = (150.0, 600.0, 1050.0), (225.0, 675.0)
        for cx in cols:
            for cy in rows:
                d = np.hypot(pu - cx, pv - cy)
                if style == "ties":
                    ro, rb, depth = 16.0, 7.0, 12.0
                    cone = np.clip((ro - d) / (ro - rb), 0, 1)       # 0 at the rim, 1 at the plug
                    height += -depth * cone
                    ao *= 1 - 0.65 * cone ** 1.3
                    plug = np.maximum(plug, _smooth(rb + 0.8, rb - 0.8, d))
                    halo = _smooth(45.0, 17.0, d) * 0.5
                    # Short run-off streak below some holes (v grows downward in the texture).
                    run = _smooth(14.0, 4.0, np.abs(pu - cx)) * _smooth(0, 20, pv - cy) * _smooth(160, 40, pv - cy)
                    stain = np.maximum(stain, halo + 0.35 * run * (0.4 + 0.6 * fine))
                else:
                    r = 13.0
                    disc = _smooth(r + 0.7, r - 0.7, d)
                    height += -0.8 * disc
                    ao *= 1 - 0.12 * _smooth(r + 1.5, r - 0.5, d) * (1 - _smooth(r - 0.5, r - 2.5, d))
                    plug = np.maximum(plug, disc)
                    stain = np.maximum(stain, _smooth(40.0, 14.0, d) * 0.35)
    if style == "studs":
        for cx in (60.0, pw - 60.0):
            for cy in (60.0, ph - 60.0):
                d = np.hypot(pu - cx, pv - cy)
                r = 11.0
                dome = np.sqrt(np.clip(1 - (d / r) ** 2, 0, 1))
                height += 4.0 * dome
                cap = _smooth(r + 0.7, r - 0.7, d)
                metal = np.maximum(metal, cap)
                ao *= 1 - 0.35 * _smooth(r + 5.0, r, d) * (1 - cap)         # contact shadow ring
                stain = np.maximum(stain, _smooth(30.0, 12.0, d) * 0.25)
    height = _blur(height, 0.6)                                # one-pixel anti-aliasing of edges
    # Owner (2026-11-30): "everything is covered in dirt" - the cloud / blot terms read as dark stains on every
    # wall once the eye adapts. Cast concrete varies softly: about +-8 % here (was +-25..45 %).
    if style == "ties":
        lin = 0.44 * shade * (0.89 + 0.12 * cloud - 0.08 * np.clip(blot - 0.55, 0, 1) + 0.05 * fine)
        lin = lin * (1 - 0.18 * stain) * (1 - 0.25 * plug) + 0.02 * plug
    elif style == "dark":
        drip = _noise(w, h, 3, 5, 0.55, aniso=(1.0, 0.07))
        lin = 0.07 * shade * (0.8 + 0.3 * cloud + 0.12 * drip + 0.06 * fine)
        lin = lin * (1 + 0.25 * plug) * (1 - 0.1 * stain)
    else:
        patch = np.clip((blot - 0.45) * 3.5, 0, 1) ** 1.5
        speck = _smooth(0.6, 0.75, _noise(w, h, 3, 30))
        lin = 0.30 * shade * (1.0 - 0.14 * patch - 0.08 * speck + 0.08 * cloud + 0.05 * fine)
        lin = lin * (1 - 0.12 * stain)
    lin = lin * (0.55 + 0.45 * ao) * (1 - 0.3 * groove)
    rgb = np.stack([lin, lin * 0.99, lin * 0.97], -1)
    rgb = rgb * (1 - metal[..., None]) + 0.82 * metal[..., None]
    rough = np.clip(0.74 + 0.1 * fine + 0.08 * plug - 0.06 * stain, 0, 1)
    if style == "studs":
        rough = rough * 0.85
    rough = rough * (1 - metal) + 0.18 * metal
    ormap = np.stack([np.clip(ao, 0, 1), rough, metal], -1)
    return (_save(f"{name}_albedo.png", ms.srgb(rgb)), _save(f"{name}_orm.png", ormap),
            _save(f"{name}_normal.png", _normal(height, mm)))


# ----------------------------------------------------------------------------------- floor

FLOOR_TILE = 4.0                  # metres per floor tile (world-planar UVs: uv = xz / FLOOR_TILE)


def polished_floor(size=2048):
    """Polished concrete without baked wear: soft clouds, fine aggregate, smooth gloss variation.
    Roughness stays in 0.42..0.56 (owner 2026-11-30: "floors almost a mirror" - honed concrete / stone: a
    blurred, dim sheen, never a readable image) and never crosses a reflection cut-off in patches."""
    big = _noise(size, size, 3, 2, base=1024)
    mid = _noise(size, size, 4, 10, base=1024)
    fine = ms.fbm(size, 3, 140)
    agg = ms.fbm(size, 2, 320)
    light = _smooth(0.66, 0.8, agg)
    dark = _smooth(0.66, 0.8, 1 - agg)
    lin = 0.072 + 0.03 * big + 0.018 * mid + 0.008 * fine + 0.016 * light - 0.01 * dark
    rgb = np.stack([lin * 1.0, lin * 0.98, lin * 0.95], -1)
    gloss = _noise(size, size, 3, 3, base=1024)
    rough = np.clip(0.44 + 0.08 * gloss + 0.03 * fine + 0.02 * dark, 0.42, 0.56)
    height = 0.15 * mid + 0.08 * fine - 0.12 * dark
    mm = FLOOR_TILE * 1000 / size
    return (_save("floor_albedo.png", ms.srgb(rgb)), _save("floor_orm.png", np.stack([np.ones_like(rough), rough, np.zeros_like(rough)], -1)),
            _save("floor_normal.png", _normal(height * 0.6, mm)))


# ----------------------------------------------------------------------------------- wear

def _strokes(w, h, rng, count, centers, length_px, width_px, angle_of, wrap_v=False, ss=3):
    """Anti-aliased tapered strokes (scratches), drawn supersampled; returns float mask 0..1."""
    W, H = w * ss, h * ss
    img = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(img)
    for _ in range(count):
        cx, cy, spread = centers[rng.integers(len(centers))]
        x = (cx + rng.normal(0, spread)) * W
        y = (cy + rng.normal(0, spread)) * H
        ang = angle_of(rng)
        L = rng.uniform(*length_px) * ss
        bend = rng.normal(0, 0.18)
        peak = rng.uniform(0.35, 1.0)
        wid = max(1, int(round(rng.uniform(*width_px) * ss)))
        n = 10
        pts = []
        for k in range(n + 1):
            t = k / n - 0.5
            a = ang + bend * t
            pts.append((x + math.cos(a) * L * t, y + math.sin(a) * L * t))
        for k in range(n):                                       # taper: fade in, fade out
            t = (k + 0.5) / n
            val = int(255 * peak * math.sin(math.pi * t) ** 0.7)
            offs = (0,) if not wrap_v else (-H, 0, H)
            for o in offs:
                d.line([(pts[k][0], pts[k][1] + o), (pts[k + 1][0], pts[k + 1][1] + o)], fill=val, width=wid)
    img = img.filter(ImageFilter.GaussianBlur(ss * 0.35)).resize((w, h), Image.LANCZOS)
    return np.asarray(img, np.float32) / 255


def _smudges(w, h, rng, count, centers, ss=2):
    """Soft dark rubber heel marks: short thick blurred strokes."""
    W, H = w * ss, h * ss
    img = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(img)
    for _ in range(count):
        cx, cy, spread = centers[rng.integers(len(centers))]
        x, y = (cx + rng.normal(0, spread)) * W, (cy + rng.normal(0, spread)) * H
        a = rng.random() * math.pi
        L = rng.uniform(0.012, 0.035) * W
        d.line([(x - math.cos(a) * L / 2, y - math.sin(a) * L / 2), (x + math.cos(a) * L / 2, y + math.sin(a) * L / 2)],
               fill=int(rng.uniform(50, 150)), width=max(2, int(rng.uniform(0.002, 0.006) * W)))
    img = img.filter(ImageFilter.GaussianBlur(ss * 5.0)).resize((w, h), Image.LANCZOS)
    return np.asarray(img, np.float32) / 255


def scuff_decal(name="wear_scuff", size=1024, seed=5):
    """Round wear patch for a threshold / bench / stair head: clustered scratches mostly along the
    walking direction (texture v), a few heel marks, soft irregular edge. RGBA, straight alpha."""
    rng = np.random.default_rng(seed)
    y, x = (np.mgrid[0:size, 0:size].astype(np.float32) + 0.5) / size
    edge = _noise(size, size, 3, 3, base=512)
    r = np.hypot((x - 0.5) / 0.5, (y - 0.5) / 0.5)
    mask = _smooth(1.0, 0.45, r + 0.45 * (edge - 0.5))
    centers = [(0.5 + rng.normal(0, 0.12), 0.5 + rng.normal(0, 0.12), 0.12) for _ in range(5)]
    along = lambda g: math.pi / 2 + g.normal(0, 0.35) if g.random() < 0.8 else g.random() * math.pi
    s = _strokes(size, size, rng, 110, centers, (0.02 * size, 0.12 * size), (0.6, 1.4), along)
    hair = _strokes(size, size, rng, 160, centers, (0.01 * size, 0.05 * size), (0.4, 0.8), along)
    sm = _smudges(size, size, rng, 9, centers)
    scratch = np.clip(s * 0.9 + hair * 0.45, 0, 1)
    dull = 0.10 * mask * (0.5 + edge)                            # foot-traffic dulling haze
    a = np.clip(mask * np.maximum(np.maximum(scratch * 0.75, sm * 0.35), dull), 0, 1)
    col = np.where((sm * 0.35 > scratch * 0.75)[..., None], 0.035, 0.42)
    col = np.broadcast_to(col, (size, size, 3)).copy()
    col[..., 2] *= 0.96
    return _save(f"{name}.png", np.concatenate([ms.srgb(col), a[..., None]], -1), "RGBA")


def walkway_decal(name="wear_walkway", w=512, h=2048, seed=6):
    """Strip along the ramp walking line (u across, v along; tiles in v): scratches and dulling
    concentrated in the middle of the strip, fading out to both sides."""
    rng = np.random.default_rng(seed)
    u = (np.arange(w, dtype=np.float32) + 0.5) / w
    across = _smooth(0.0, 0.35, u) * _smooth(1.0, 0.65, u)
    var = _noise(w, h, 3, 4, base=512)
    mask = across[None, :] * (0.55 + 0.45 * var)
    centers = [(0.5, k / 8 + 0.0625, 0.16) for k in range(8)]
    along = lambda g: math.pi / 2 + g.normal(0, 0.18)
    s = _strokes(w, h, rng, 260, centers, (0.02 * h, 0.08 * h), (0.6, 1.3), along, wrap_v=True)
    hair = _strokes(w, h, rng, 300, centers, (0.008 * h, 0.03 * h), (0.4, 0.8), along, wrap_v=True)
    scratch = np.clip(s * 0.8 + hair * 0.4, 0, 1)
    a = np.clip(mask * np.maximum(scratch * 0.7, 0.09 * var), 0, 1)
    col = np.full((h, w, 3), 0.42, np.float32)
    return _save(f"{name}.png", np.concatenate([ms.srgb(col), a[..., None]], -1), "RGBA")


# ----------------------------------------------------------------------------------- roof

ROOF_TILE = 24.0                  # metres: one texture over the whole roof deck (puddles do not repeat)


def roof_deck(size=2048, seed=21):
    """Weathered, dry roof concrete (matte, roughness 0.82..0.92) with a few rain puddles: in a puddle the
    concrete is darker (wet albedo), the surface is a flat water film (roughness 0.05, flat normal) and
    reflects the sky; a damp rim (roughness ~0.45) around each. Deck UVs: world xz / ROOF_TILE + 0.5."""
    rng = np.random.default_rng(seed)
    big = _noise(size, size, 3, 3, base=1024)
    mid = _noise(size, size, 4, 24, base=1024)
    fine = ms.fbm(size, 3, 220)
    lin = 0.16 * (0.9 + 0.12 * big + 0.06 * mid + 0.04 * fine)
    rough = np.clip(0.86 + 0.05 * fine - 0.03 * big, 0.82, 0.92)
    height = 0.25 * mid + 0.12 * fine                          # mm: coarse broom finish
    # Puddles: a handful of shallow low spots on the deck ring (radius 4.8..10.6 m from the centre).
    m_per_px = ROOF_TILE / size
    yy, xx = np.mgrid[0:size, 0:size].astype(np.float32)
    wx, wz = (xx + 0.5) * m_per_px - ROOF_TILE / 2, (yy + 0.5) * m_per_px - ROOF_TILE / 2
    wob = _noise(size, size, 3, 18, base=1024) - 0.5
    depth = np.full((size, size), -10.0, np.float32)
    for k in range(9):
        a = rng.uniform(0, 2 * math.pi); r = rng.uniform(5.6, 9.8)
        cx, cz = r * math.cos(a), r * math.sin(a)
        rx, rz = rng.uniform(0.6, 1.6), rng.uniform(0.4, 1.1)
        t = rng.uniform(0, math.pi)
        du, dv = wx - cx, wz - cz
        u, v = du * math.cos(t) + dv * math.sin(t), -du * math.sin(t) + dv * math.cos(t)
        d = np.sqrt((u / rx) ** 2 + (v / rz) ** 2) + 0.35 * wob
        depth = np.maximum(depth, 1.0 - d)
    water = _smooth(0.0, 0.06, depth)                          # the water film
    damp = _smooth(-0.25, 0.0, depth)                          # wet rim around it
    lin = lin * (1 - 0.45 * damp)                              # wet concrete is darker
    rough = rough * (1 - damp) + 0.45 * damp
    rough = rough * (1 - water) + 0.05 * water
    height = height * (1 - water) + float(height.mean()) * water   # flat water surface
    rgb = np.stack([lin, lin * 0.985, lin * 0.96], -1)
    orm = np.stack([np.ones_like(rough), np.clip(rough, 0, 1), np.zeros_like(rough)], -1)
    mm = ROOF_TILE * 1000 / size
    # Wet-surface mask of the engine planar mirror over the deck (owner 2026-11-30: "puddles must reflect"):
    # red = water film, laid out over the mirror rectangle (u from +x to -x, v from -z to +z: columns flipped).
    mask = np.clip(water + 0.35 * damp * (1 - water), 0, 1)[:, ::-1]
    return (_save("roof_albedo.png", ms.srgb(rgb)), _save("roof_orm.png", orm), _save("roof_normal.png", _normal(height, mm)),
            _save("roof_puddles_mask.png", np.stack([mask, mask, mask], -1)))


# ----------------------------------------------------------------------------------- outside

def ground_tiles(size=1024):
    """Meadow ground (tinted by vertex colour) and large plaza paving slabs."""
    g1 = ms.fbm(size, 4, 6); g2 = ms.fbm(size, 3, 40); g3 = ms.fbm(size, 2, 150)
    lin = 0.55 + 0.25 * g1 + 0.15 * g2 + 0.1 * g3
    grass = _save("ground_albedo.png", ms.srgb(np.stack([lin * 0.9, lin, lin * 0.8], -1) * 0.45))
    # Paving: 1.2 x 1.2 m slabs, 4 x 4 per 4.8 m tile, 5 mm joints.
    y, x = np.mgrid[0:size, 0:size].astype(np.float32) * (4800.0 / size)
    px, py = x % 1200, y % 1200
    dj = np.minimum(np.minimum(px, 1200 - px), np.minimum(py, 1200 - py))
    joint = _smooth(5.0, 1.0, dj)
    slab = (np.floor(x / 1200) * 7 + np.floor(y / 1200) * 13) % 5
    tone = 0.30 + 0.025 * slab + 0.05 * g1 + 0.03 * g3
    tone = tone * (1 - 0.6 * joint)
    pave = _save("paving_albedo.png", ms.srgb(np.stack([tone, tone * 0.97, tone * 0.92], -1)))
    h = -2.5 * joint + 0.3 * g3
    pn = _save("paving_normal.png", _normal(h, 4800.0 / size))
    return grass, pave, pn


# ----------------------------------------------------------------------------------- wood veneer

VENEER_PANEL_W, VENEER_H = 0.6, 4.0          # metres: one leaf, floor to ceiling of a hall


def _field(rng, w, h, gw, gh, sigma=1.0):
    """Smooth random field in [-1, 1]: a gw x gh grid of random values, blurred, bicubic up to w x h."""
    g = _blur(rng.standard_normal((gh, gw)).astype(np.float32), sigma)
    g /= np.abs(g).max() + 1e-6
    return _resize(g, w, h)


def wood_veneer(name="veneer", panels=4, pw=512, h=4096, seed=31):
    """Flat-cut teak veneer for floor-to-ceiling wall panels (owner reference 2026-11-30).

    One texture holds `panels` different leaves side by side, each 0.6 m wide and 4 m tall, so a panel
    maps its whole height without vertical repeats (~1 mm per pixel). The grain is modelled, not
    painted: growth rings of a log cut by a plane slightly tilted to its axis give the cathedral
    arches in the middle of the leaf and straight grain at its edges; ring spacing, the cut depth and
    the pith line wander; latewood bands are darker and a little harder (raised after brushing);
    vessel pores are short vertical dark streaks, denser in the earlywood; long mineral streaks and a
    per-leaf tone shift break up the colour. Height (mm) drives the normal map; pores and the eased
    leaf edges are rougher and occluded. Uses its own RNG so other museum textures do not change.
    """
    rng = np.random.default_rng(seed)
    mx, my = VENEER_PANEL_W / pw, VENEER_H / h                     # metres per pixel
    W = panels * pw
    albedo = np.zeros((h, W, 3), np.float32); height = np.zeros((h, W), np.float32)
    rough = np.zeros((h, W), np.float32); occ = np.ones((h, W), np.float32)
    # Teak, oiled: honey earlywood, deeper brown latewood (sRGB -> linear).
    lin = lambda c: (np.array(c, np.float32) / 255.0) ** 2.2
    early, late, pore_c = lin((184, 124, 72)), lin((128, 76, 38)), lin((70, 40, 20))
    ys = (np.arange(h, dtype=np.float32) * my)[:, None]
    for k in range(panels):
        x = (np.arange(pw, dtype=np.float32) * mx)[None, :]
        # Pith line (where the arches point) wanders across the leaf; the cut depth grows along the
        # leaf with a varying slope, so a new arch tip appears every 0.3-0.8 m.
        cx = 0.3 + rng.uniform(-0.08, 0.08) + 0.06 * _field(rng, 1, h, 1, 7, 1.0)
        depth = rng.uniform(0.07, 0.12) + np.cumsum(0.022 + 0.012 * _field(rng, 1, h, 1, 9, 1.0), 0) * my
        warp = 0.0025 * _field(rng, pw, h, 4, 16, 1.0) + 0.0005 * _field(rng, pw, h, 40, 600, 0.8)
        R = np.sqrt((x + warp - cx) ** 2 + depth[::-1] ** 2)                 # arch tips point up
        # Ring coordinate with uneven spacing (8-16 mm on the face: the cut crosses rings at a shallow
        # angle); the jitter depends on the ring radius only, so neighbouring rings stay parallel.
        sp = 0.011
        knots = np.cumsum(rng.uniform(0.6, 1.5, 400)); knots *= 400 / knots[-1]
        ring = np.interp(R / sp, np.arange(400, dtype=np.float32), knots).astype(np.float32)
        t = ring % 1.0
        lw = _smooth(0.62, 0.9, t) * (1.0 - _smooth(0.96, 1.0, t))           # latewood band
        year = np.floor(ring).astype(np.int64)
        lw *= 0.6 + 0.4 * (np.sin(year * 2.399) * 0.5 + 0.5)                 # some years darker
        # Vessel pores: sparse random dots stretched vertically, denser in the earlywood.
        dots = (rng.random((h, pw)) < 0.012 * (1.3 - lw)).astype(np.float32)
        pores = np.clip(_blur_aniso(dots, 0.4, 4.0) * 6.0, 0, 1) * 0.5
        # Fibres: fine streaks along the grain, a few per millimetre, visible from ~30 cm.
        fib = _blur_aniso(rng.standard_normal((h, pw)).astype(np.float32), 0.7, 14.0)
        fib /= np.abs(fib).max() / 3 + 1e-6
        fib = np.clip(fib, -1, 1)
        # Mineral streaks and figure along the leaf; per-leaf tone shift.
        streak = _field(rng, pw, h, 24, 10, 1.0)
        figure = _field(rng, pw, h, 5, 30, 1.0)
        tone = rng.uniform(0.9, 1.08)
        c = early[None, None, :] * (1 - lw[..., None]) + late[None, None, :] * lw[..., None]
        c = c * (tone * (1.0 + 0.14 * streak + 0.10 * figure + 0.07 * fib))[..., None]
        c = c * (1 - 0.55 * pores[..., None]) + pore_c[None, None, :] * 0.55 * pores[..., None] * 0.6
        # Eased leaf edges (1.5 mm chamfer) so the shadow gaps read in close-ups.
        e = np.minimum(x, VENEER_PANEL_W - mx - x)
        edge = 1.0 - _smooth(0.0, 0.0025, e)
        hgt = 0.08 * lw - 0.2 * pores - 0.8 * edge + 0.02 * figure + 0.03 * fib
        sl = slice(k * pw, (k + 1) * pw)
        albedo[:, sl] = c * (1 - 0.25 * edge[..., None]); height[:, sl] = hgt
        # Matte oiled finish (owner 2026-11-30: "why is the wood so glossy"): 0.62-0.9, a soft satin sheen
        # only at grazing angles; latewood a touch smoother, open pores and eased edges duller.
        rough[:, sl] = np.clip(0.68 - 0.04 * lw + 0.2 * pores + 0.12 * edge + 0.03 * streak, 0.62, 0.92)
        occ[:, sl] = 1.0 - 0.18 * pores - 0.25 * edge
    mm = 1000 * (mx + my) / 2
    orm = np.stack([occ, rough, np.zeros_like(rough)], -1)
    return (_save(f"{name}_albedo.png", ms.srgb(albedo)), _save(f"{name}_orm.png", orm),
            _save(f"{name}_normal.png", _normal(height, mm)))


def _blur_aniso(a, sx, sy):
    """Separable Gaussian blur with different horizontal/vertical sigma (periodic)."""
    out = a
    for axis, s in ((1, sx), (0, sy)):
        r = max(1, int(math.ceil(s * 3)))
        k = np.exp(-0.5 * (np.arange(-r, r + 1) / s) ** 2); k /= k.sum()
        acc = np.zeros_like(out, dtype=np.float32)
        for i, w in enumerate(k):
            acc += w * np.roll(out, i - r, axis)
        out = acc
    return out


def _blur_fft(a, sx, sy):
    """Periodic anisotropic Gaussian blur through the FFT (seamless, fast for large sigmas)."""
    h, w = a.shape
    fy = np.fft.fftfreq(h)[:, None]; fx = np.fft.fftfreq(w)[None, :]
    k = np.exp(-2 * (math.pi ** 2) * ((fx * sx) ** 2 + (fy * sy) ** 2))
    return np.real(np.fft.ifft2(np.fft.fft2(a) * k)).astype(np.float32)


def wood_tileable(name="teak_tile", size=2048, tile_m=1.0, seed=37):
    """Seamless quarter-sawn teak for furniture (plinths, benches, blocks): near-parallel growth rings with
    uneven spacing and contrast, a slow periodic wander, ray flecks, pores and fibres; one tile per `tile_m`
    metres (~0.5 mm per pixel), grain along U. Everything is periodic (integer ring count, FFT blurs), so
    boxes of any size tile without seams or stretching (owner 2026-11-30: "wood stretched in places")."""
    rng = np.random.default_rng(seed)
    mm = tile_m * 1000 / size
    lin = lambda c: (np.array(c, np.float32) / 255.0) ** 2.2
    early, late = lin((184, 124, 72)), lin((120, 70, 35))
    y = np.arange(size, dtype=np.float32)[:, None] / size           # across the grain (V)
    x = np.arange(size, dtype=np.float32)[None, :] / size           # along the grain (U)
    rings = 80                                                       # ~12 mm average on a 1 m tile
    # Uneven spacing: a periodic warp of the across-grain coordinate (growth years of different width).
    yw = y.copy()
    for k in (1, 2, 3, 5, 7):
        yw = yw + rng.uniform(0.002, 0.006) / k * np.sin(2 * math.pi * (k * y + rng.random()))
    # Slow along-grain wander, a fraction of a ring to two rings, still periodic.
    wander = np.zeros((size, size), np.float32)
    for kx, ky, amp in ((1, 1, 1.6), (1, 2, 0.8), (2, 1, 0.5), (3, 2, 0.2)):
        wander += amp * np.sin(2 * math.pi * (kx * x + ky * y + rng.random()))
    ring = yw * rings + wander
    t = ring % 1.0
    year = np.floor(ring).astype(np.int64) % rings
    strength = (0.35 + 0.65 * rng.random(rings) ** 1.5)[year]       # some years barely show, some are bold
    lw = _smooth(0.6, 0.88, t) * (1.0 - _smooth(0.95, 1.0, t)) * strength
    dots = (rng.random((size, size)) < 0.010 * (1.3 - lw)).astype(np.float32)
    pores = np.clip(_blur_fft(dots, 7.0, 0.5) * 9.0, 0, 1) * 0.45      # short streaks along U
    fib = _blur_fft(rng.standard_normal((size, size)).astype(np.float32), 30.0, 0.8)
    fib = np.clip(fib / (np.abs(fib).max() / 3 + 1e-6), -1, 1)
    fleck = np.clip(_blur_fft((rng.random((size, size)) < 0.0012).astype(np.float32), 5.0, 2.0) * 40, 0, 1) * 0.3
    tone = _blur_fft(rng.standard_normal((size, size)).astype(np.float32), 220, 60); tone /= np.abs(tone).max() + 1e-6
    band = _blur_fft(rng.standard_normal((size, size)).astype(np.float32), 600, 25); band /= np.abs(band).max() + 1e-6
    c = early[None, None, :] * (1 - lw[..., None]) + late[None, None, :] * lw[..., None]
    c = c * (1.0 + 0.10 * tone + 0.10 * band + 0.06 * fib + 0.12 * fleck)[..., None] * (1 - 0.5 * pores[..., None])
    hgt = 0.08 * lw - 0.2 * pores + 0.03 * fib + 0.02 * fleck
    rough = np.clip(0.68 - 0.04 * lw + 0.2 * pores + 0.03 * tone, 0.6, 0.9)
    occ = 1.0 - 0.18 * pores
    orm = np.stack([occ, rough, np.zeros_like(rough)], -1)
    return (_save(f"{name}_albedo.png", ms.srgb(c)), _save(f"{name}_orm.png", orm), _save(f"{name}_normal.png", _normal(hgt, mm)))

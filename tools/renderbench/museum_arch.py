"""Museum architecture: watertight drum, spiral ramp with flat landings, portals, roof, stair,
dark room, hall exteriors, landscape and wear decals.

All circular geometry samples one shared angle list (ANGLES: a uniform grid plus every door, hole
and tower edge), so floors, walls, the roof and the oculus rim share exact vertices: no
T-junction cracks, no overlapping coplanar floors. Curved sweeps carry smooth normals.

Frames: world y up; a hall/room at angle theta uses local u (outward), v (across), see to_world.
"""
import math

import numpy as np

import material_showcase as ms
from macro_vegetation_profiles import SAND_TILE

TAU = 2 * math.pi

# ----------------------------------------------------------------------------------- layout

R_IN, R_OUT = 8.0, 11.0          # ramp band: parapet on R_IN, drum inner face on R_OUT
WALL_T = 0.4
R_W = R_OUT + WALL_T             # drum outer face; halls start here (end wall plane u = R_W)
RISE = 4.5                       # metres per turn
TURNS = 2.5
TOP = RISE * TURNS               # 11.25: terrace
WALL_TOP = TOP + 3.75            # 15.0: roof underside
ROOF_T = 0.4
ROOF_TOP = WALL_TOP + ROOF_T     # 15.4: walkable roof deck
PARAPET = ROOF_TOP + 1.05        # 16.45: parapet / oculus rim / stairwell upstand tops
OCULUS = 4.2
RIM_T = 0.3
SLAB = 0.4                       # ramp slab
KERB_IN, KERB_OUT = R_IN - 0.04, R_IN + 0.16
SEG = 240                        # angle samples per turn (1.5 degrees)
DOOR_W, DOOR_H = 3.2, 3.2
LANDING = 0.2                    # landing half angle (rad): +-2.2 m along the drum wall
EASE = 0.15                      # fraction of each ramp flight used to ease into / out of landings
HALL_V, HALL_U1, HALL_H = 5.5, 22.0, 4.0
EXT_T = 0.25                     # hall exterior shell thickness
GROUND_Y = -0.02
BLOCK_U, BLOCK_V = 2.4, 1.8
FLOOR_TILE = 4.0

HALL_ANGLES = [0.0, math.pi, 0.0, math.pi, 0.0, 0.5 * math.pi]
HALL_FLOORS = [0.0, RISE * 0.5, RISE, RISE * 1.5, RISE * 2, RISE * 0.25]
# Hall depth (u from the drum outer face R_W to the back wall) and half width per hall index.
HALL_DEPTH = [HALL_U1 - R_W] * 4 + [38.0, 42.0]          # hall 5: long LOD gallery; hall 6: range
HALL_HALF = [HALL_V] * 5 + [6.0]
HALL_HEIGHT = [HALL_H] * 5 + [4.5]
# Hall 6 (animation + shooting range): front area u 0..12 (full width), lane u 12..42, 6 m wide.
RANGE_FRONT, RANGE_LANE_HALF = 12.0, 3.0
# Flat landings on the ramp: (centre angle, height). Every hall door sits on one; flights between
# them are eased; the terrace follows the last one.
LANDINGS = sorted([(0.0, 0.0), (0.5 * math.pi, RISE * 0.25), (math.pi, RISE * 0.5), (2 * math.pi, RISE),
                   (3 * math.pi, RISE * 1.5), (4 * math.pi, RISE * 2), (5 * math.pi, TOP)])

# Roof stair: continues the spiral from the terrace up to the roof deck through a roof opening.
STAIR_N = 24                                        # risers
STAIR_RISE = (ROOF_TOP - TOP) / STAIR_N             # 0.173 m
STAIR_DPHI = 0.30 / 9.5                             # 0.30 m treads on the walking line
STAIR_END = 6 * math.pi - 0.45                      # last riser (334 degrees), before hall 5's door
STAIR_START = STAIR_END - (STAIR_N - 1) * STAIR_DPHI
LINE_START = STAIR_START - STAIR_DPHI               # nosing line starts one tread before
HOLE_R = R_IN - 0.3                                 # stairwell inner edge (upstand on the roof)
HOLE_UP_T = 0.2
HOLE_DELTA = 0.2 / 9.5                              # radial upstand thickness (angle)

# Dark room (eye adaptation): at ground level under the first turn (ramp ~3.4 m above).
DARK_THETA = 1.5 * math.pi
DARK_DOOR_W, DARK_DOOR_H = 1.6, 2.4


def to_world(u, y, v, theta):
    c, s = math.cos(theta), math.sin(theta)
    return [u * c - v * s, y, u * s + v * c]


def wrap(a):
    return a % TAU


def doors():
    """[(theta, y0, half_width, height, kind)] of every opening in the drum."""
    d = [(th, fy, DOOR_W / 2, DOOR_H, "hall") for th, fy in zip(HALL_ANGLES, HALL_FLOORS)]
    d.append((DARK_THETA, 0.0, DARK_DOOR_W / 2, DARK_DOOR_H, "dark"))
    return d


def _build_angles():
    a = [TAU * k / SEG for k in range(SEG)]
    for th, _, half, _, _ in doors():
        for r in (R_OUT, R_W):
            da = math.asin(half / r)
            a += [th - da, th + da]
        a += [th - LANDING, th + LANDING]
    for th, half in zip(HALL_ANGLES, HALL_HALF):     # hall exterior side walls meet the drum
        da = math.asin((half + EXT_T) / R_W)
        a += [th - da, th + da]
    a += [STAIR_START, STAIR_END, LINE_START, hole_start() - HOLE_DELTA, hole_start()]
    a = sorted(set(round(wrap(x), 9) for x in a))
    out = []
    for x in a:                                        # merge near-duplicates (< 1 mm at R_OUT)
        if not out or x - out[-1] > 1e-4:
            out.append(x)
    if TAU - out[-1] < 1e-4:
        out.pop()
    return out


# ----------------------------------------------------------------------------------- heights

def _ease(t):
    """0..1 with quadratic ease at both ends over EASE, linear between (C1 continuous)."""
    e = EASE; m = 1 / (1 - e)
    if t <= 0: return 0.0
    if t >= 1: return 1.0
    if t < e: return m * t * t / (2 * e)
    if t > 1 - e: return 1 - m * (1 - t) ** 2 / (2 * e)
    return m * (t - e / 2)


def deck_height(phi):
    """Walkable ramp/terrace height: flat landings of +-LANDING around every hall door."""
    if phi >= LANDINGS[-1][0] - LANDING:
        return TOP
    for (c0, y0), (c1, y1) in zip(LANDINGS, LANDINGS[1:]):
        if phi <= c0 + LANDING:
            return y0
        if phi < c1 - LANDING:
            return y0 + (y1 - y0) * _ease((phi - (c0 + LANDING)) / (c1 - c0 - 2 * LANDING))
    return TOP


def stair_line(phi):
    return TOP + STAIR_RISE * (phi - LINE_START) / STAIR_DPHI


def top_line(phi):
    """Base of the kerb/railing: deck height, or the nosing line on the stair."""
    if phi <= LINE_START:
        return deck_height(phi)
    return min(stair_line(phi), ROOF_TOP)


def low_line(phi):
    """Lowest walking surface at phi (deck, or the lower tread under the nosing line)."""
    w = min(max((phi - LINE_START) / STAIR_DPHI, 0.0), 1.0)
    return top_line(phi) - STAIR_RISE * w


def under_line(phi):
    return low_line(phi) - SLAB


def hole_start():
    """Roof opening starts where the stair passes 2.25 m below the roof underside."""
    return LINE_START + (WALL_TOP - 2.25 - TOP) / STAIR_RISE * STAIR_DPHI


_DARK_EXT_V0, _DARK_EXT_V = -1.05, 11.25      # dark-room exterior shell span across (local v)
RAMP_START, RAMP_END = LANDING, STAIR_END
ANGLES = _build_angles()


def phis(a0, a1):
    """Unwrapped sample angles in [a0, a1] (shared grid plus both ends)."""
    out = [a0]
    k0 = int(math.floor(a0 / TAU)) - 1
    k1 = int(math.ceil(a1 / TAU)) + 1
    for k in range(k0, k1 + 1):
        for a in ANGLES:
            p = a + TAU * k
            if a0 + 1e-7 < p < a1 - 1e-7:
                out.append(p)
    out.append(a1)
    return sorted(out)


# ----------------------------------------------------------------------------------- mesh

class Tris(ms.Mesh):
    """Triangle soup with per-vertex normals and uvs; degenerate triangles are dropped."""

    def tri(self, a, b, c, n, uv=((0, 0), (1, 0), (1, 1))):
        e = np.cross(np.subtract(b, a), np.subtract(c, a))
        if float(np.dot(e, e)) < 1e-14:
            return
        ns = n if isinstance(n[0], (list, tuple)) else (n, n, n)
        base = len(self.p)
        for p, nn, t in zip((a, b, c), ns, uv):
            self.p.append(list(map(float, p))); self.n.append(list(map(float, nn))); self.uv.append(list(map(float, t)))
        self.i += [base, base + 1, base + 2]

    def quad(self, a, b, c, d, n, uv=((0, 0), (1, 0), (1, 1), (0, 1))):
        ns = n if isinstance(n[0], (list, tuple)) else (n, n, n, n)
        self.tri(a, b, c, (ns[0], ns[1], ns[2]), (uv[0], uv[1], uv[2]))
        self.tri(a, c, d, (ns[0], ns[2], ns[3]), (uv[0], uv[2], uv[3]))


def polar(r, a, y):
    return [r * math.cos(a), y, r * math.sin(a)]


def radial(a, s=1.0):
    return [s * math.cos(a), 0.0, s * math.sin(a)]


def planar_uv(p, tile=FLOOR_TILE):
    return (p[0] / tile, p[2] / tile)


def ring_band(mesh, rows, a_list, normal_fn, uv_fn):
    """Generic sweep: rows = [(r_fn(a), y_fn(a))...] polyline across; quads between neighbours."""
    for a0, a1 in zip(a_list, a_list[1:]):
        for j in range(len(rows) - 1):
            pa = [polar(rows[j][0](a), a, rows[j][1](a)) for a in (a0, a1)]
            pb = [polar(rows[j + 1][0](a), a, rows[j + 1][1](a)) for a in (a0, a1)]
            q = (pa[0], pa[1], pb[1], pb[0])
            ns = [normal_fn(a, j) for a in (a0, a1, a1, a0)]
            mesh.quad(*q, ns, [uv_fn(p, a, j) for p, a in zip(q, (a0, a1, a1, a0))])


def flat_sector(mesh, r0, r1, a0, a1, y, up=True, uv=planar_uv):
    """Annular sector at height y on the shared angle grid (two radial rings when wide)."""
    rings = [r0, r1] if r1 - r0 < 3.5 else [r0, (r0 + r1) / 2, r1]
    n = [0, 1 if up else -1, 0]
    for b0, b1 in zip(phis(a0, a1), phis(a0, a1)[1:]):
        for ra, rb in zip(rings, rings[1:]):
            q = (polar(ra, b0, y), polar(rb, b0, y), polar(rb, b1, y), polar(ra, b1, y))
            mesh.quad(*q, n, [uv(p) for p in q])


def _wall_v(y):
    # The roof deck and its parapet each end on a horizontal panel joint.
    if y >= ROOF_TOP:
        return -0.5 * (y - ROOF_TOP) / (PARAPET - ROOF_TOP)
    return (ROOF_TOP - y) / BLOCK_V


def cyl_face(mesh, r, a0, a1, y0, y1, inward=True):
    """Vertical cylinder piece with smooth radial normals and block-panel uvs."""
    if y1 - y0 < 1e-6:
        return
    s = -1 if inward else 1
    # Keep one continuous panel grid through the individual drum wedges.
    repeats = round(TAU * r / (BLOCK_U / 2)) / 2
    ps = phis(a0, a1)
    heights = [y0, ROOF_TOP, y1] if y0 < ROOF_TOP < y1 else [y0, y1]
    for b0, b1 in zip(ps, ps[1:]):
        u0, u1 = b0 * repeats / TAU, b1 * repeats / TAU
        for low, high in zip(heights, heights[1:]):
            q = (polar(r, b0, low), polar(r, b1, low), polar(r, b1, high), polar(r, b0, high))
            mesh.quad(*q, [radial(b0, s), radial(b1, s), radial(b1, s), radial(b0, s)],
                      ((u0, _wall_v(low)), (u1, _wall_v(low)), (u1, _wall_v(high)), (u0, _wall_v(high))))


def radial_face(mesh, a, r0, r1, y0, y1, facing):
    """Vertical end face of the roof opening, with whole panels across its width."""
    t = [-math.sin(a) * facing, 0.0, math.cos(a) * facing]
    u1 = max(1, round((r1 - r0) / (BLOCK_U / 2))) / 2
    q = (polar(r0, a, y0), polar(r1, a, y0), polar(r1, a, y1), polar(r0, a, y1))
    mesh.quad(*q, t, ((0, _wall_v(y0)), (u1, _wall_v(y0)), (u1, _wall_v(y1)), (0, _wall_v(y1))))


def box(sx, sy, sz, uv=0.5):
    """Plain cuboid (12 triangles), centred at the origin."""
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


def sign_frame(width, height, border, depth, along_v=False):
    """Four solid rails, with no depth-writing face underneath the lettering."""
    result = Tris()
    for sign in (-1, 1):
        for x, y, w, h in ((sign*(width+border)/2, 0, border, height),
                           (0, sign*(height+border)/2, width+2*border, border)):
            rail = box(depth, h, w) if along_v else box(w, h, depth)
            offset = [0, y, x] if along_v else [x, y, 0]
            start = len(result.p)
            result.p.extend((np.asarray(rail.p) + offset).tolist())
            result.n.extend(rail.n)
            result.uv.extend(rail.uv)
            result.i.extend(start+i for i in rail.i)
    return result


def local_quad(mesh, theta, pts, n_local, uv=None, tile=None):
    """Quad given in hall-local (u, y, v) coordinates; n_local = (nu, ny, nv)."""
    w = [to_world(u, y, v, theta) for u, y, v in pts]
    n = to_world(n_local[0], n_local[1], n_local[2], theta)
    if uv is None:
        if abs(n_local[1]) > 0.5:
            uv = [planar_uv(p, tile or FLOOR_TILE) for p in w]
        else:
            # wall: horizontal coordinate along the face, vertical = y
            horiz = [(u if abs(n_local[2]) > 0.5 else v) for u, _, v in pts]
            uv = [(hh / BLOCK_U, -y / BLOCK_V) for hh, (_, y, _) in zip(horiz, pts)]
    mesh.quad(*w, n, uv)


# ----------------------------------------------------------------------------------- drum

def _in_sector(a, a0, a1):
    return (a - a0) % TAU < (a1 - a0) % TAU


def drum():
    """Inner face (with door holes; continues up to the parapet over the stairwell), outer face,
    parapet cap. Returns walls mesh."""
    m = Tris()
    hs, he = wrap(hole_start()), wrap(STAIR_END)
    ds = doors()
    for b0, b1 in zip(ANGLES, ANGLES[1:] + [ANGLES[0] + TAU]):
        mid = (b0 + b1) / 2
        for r, inward in ((R_OUT, True), (R_W, False)):
            holes = []
            for th, y0, half, h, _ in ds:
                if abs((mid - th + math.pi) % TAU - math.pi) < math.asin(half / r):
                    holes.append((y0, y0 + h))
            if inward:
                spans = [(0.0, PARAPET)] if _in_sector(wrap(mid), hs, he) else [(0.0, WALL_TOP), (ROOF_TOP, PARAPET)]
            else:
                spans = [(GROUND_Y - 0.03, PARAPET)]
            for y0, y1 in spans:
                cuts = sorted(h for h in holes if h[1] > y0 and h[0] < y1)
                y = y0
                for h0, h1 in cuts:
                    if h0 > y: cyl_face(m, r, b0, b1, y, h0, inward)
                    y = max(y, h1)
                if y < y1: cyl_face(m, r, b0, b1, y, y1, inward)
        q = (polar(R_OUT, b0, PARAPET), polar(R_W, b0, PARAPET), polar(R_W, b1, PARAPET), polar(R_OUT, b1, PARAPET))
        m.quad(*q, [0, 1, 0], [planar_uv(p, BLOCK_U) for p in q])
    return m


def portal(theta, y0, half, height):
    """Clean door reveal through the drum: two planar jambs, soffit and threshold between the
    curved inner face and the hall's end-wall plane u = R_W. Returns (frame, threshold)."""
    frame, sill = Tris(), Tris()
    da = math.asin(half / R_OUT)
    ps = phis(theta - da, theta + da)
    for side in (-1, 1):
        u0 = math.sqrt(R_OUT ** 2 - half ** 2)
        v = side * half
        local_quad(frame, theta, [(u0, y0, v), (R_W, y0, v), (R_W, y0 + height, v), (u0, y0 + height, v)], (0, 0, -side),
                   uv=((u0 / 0.5, y0 / 0.5), (R_W / 0.5, y0 / 0.5), (R_W / 0.5, (y0 + height) / 0.5), (u0 / 0.5, (y0 + height) / 0.5)))
    for b0, b1 in zip(ps, ps[1:]):
        v0, v1 = R_OUT * math.sin(b0 - theta), R_OUT * math.sin(b1 - theta)
        u0, u1 = R_OUT * math.cos(b0 - theta), R_OUT * math.cos(b1 - theta)
        local_quad(sill, theta, [(u0, y0, v0), (u1, y0, v1), (R_W, y0, v1), (R_W, y0, v0)], (0, 1, 0))
        yt = y0 + height
        local_quad(frame, theta, [(u0, yt, v0), (R_W, yt, v0), (R_W, yt, v1), (u1, yt, v1)], (0, -1, 0),
                   uv=((u0 / 0.5, v0 / 0.5), (R_W / 0.5, v0 / 0.5), (R_W / 0.5, v1 / 0.5), (u1 / 0.5, v1 / 0.5)))
    return frame, sill


def ramp_foot_end():
    """Angle where the ramp underside leaves the floor; below it the ramp is a solid wedge."""
    p = RAMP_START
    while under_line(p) <= 0.0:
        p += 0.005
    return min(ANGLES, key=lambda a: abs(a - p) if a >= p else 9.0)


def atrium_floor():
    """Floor ring from the planter rim to the drum (shared angles; the planter covers the centre).
    The ramp foot (from RAMP_START until its underside clears the floor) stands on the floor
    directly: the floor is cut out there so the nearly flat first metres of the deck never lie
    within millimetres of another floor (no z-fighting)."""
    m = Tris()
    f0, f1 = RAMP_START, ramp_foot_end()
    flat_sector(m, 4.6, KERB_IN, 0.0, TAU, 0.0)
    flat_sector(m, KERB_IN, R_OUT, f1, f0 + TAU, 0.0)
    return m


def planter():
    stone, soil = Tris(), Tris()
    cyl_face(stone, 4.6, 0.0, TAU, 0.0, 0.42, inward=False)
    cyl_face(stone, 4.3, 0.0, TAU, 0.3, 0.42, inward=True)
    flat_sector(stone, 4.3, 4.6, 0.0, TAU, 0.42)
    for b0, b1 in zip(ANGLES, ANGLES[1:] + [TAU]):         # soil disc: fan from the centre
        a, b = polar(4.3, b0, 0.3), polar(4.3, b1, 0.3)
        soil.tri([0, 0.3, 0], a, b, [0, 1, 0], ((0, 0), planar_uv(a, SAND_TILE[0]), planar_uv(b, SAND_TILE[0])))
    return stone, soil


# ----------------------------------------------------------------------------------- ramp

def _deck_normal(a, r):
    e = 1e-4
    dh = (deck_height(a + e) - deck_height(a - e)) / (2 * e)
    t = np.array([-r * math.sin(a), dh, r * math.cos(a)])
    rd = np.array([math.cos(a), 0, math.sin(a)])
    n = np.cross(t, rd)
    n = n if n[1] > 0 else -n
    return list(n / np.linalg.norm(n))


def ramp():
    """Deck (flat landings at every hall, eased flights), underside, kerb, steel rail, glass,
    handrail LED line and the roof stair (treads, risers). Returns a dict of meshes."""
    deck, under, kerb, rail, glass, led, stair = Tris(), Tris(), Tris(), Tris(), Tris(), Tris(), Tris()
    deck_end = STAIR_START
    # Deck: flat landings / eased flights between the kerb and the drum face (shared angles).
    for b0, b1 in zip(phis(RAMP_START, deck_end), phis(RAMP_START, deck_end)[1:]):
        for ra, rb in ((KERB_OUT, 9.6), (9.6, R_OUT)):
            q = (polar(ra, b0, deck_height(b0)), polar(rb, b0, deck_height(b0)), polar(rb, b1, deck_height(b1)), polar(ra, b1, deck_height(b1)))
            deck.quad(*q, [_deck_normal(b0, ra), _deck_normal(b0, rb), _deck_normal(b1, rb), _deck_normal(b1, ra)], [planar_uv(p) for p in q])
    # Stair treads and risers (flat polar sectors on the shared grid within each tread).
    for k in range(STAIR_N):
        a = STAIR_START + k * STAIR_DPHI
        y_lo, y_hi = TOP + k * STAIR_RISE, TOP + (k + 1) * STAIR_RISE
        q = (polar(KERB_OUT, a, y_lo), polar(R_OUT, a, y_lo), polar(R_OUT, a, y_hi), polar(KERB_OUT, a, y_hi))
        stair.quad(*q, [math.sin(a), 0, -math.cos(a)],                   # riser faces down the stair
                   ((KERB_OUT / 0.6, y_lo / 0.6), (R_OUT / 0.6, y_lo / 0.6), (R_OUT / 0.6, y_hi / 0.6), (KERB_OUT / 0.6, y_hi / 0.6)))
        if k < STAIR_N - 1:
            flat_sector(stair, KERB_OUT, R_OUT, a, a + STAIR_DPHI, y_hi)
    # Underside (follows the lowest walking surface), from where it leaves the floor.
    ps = phis(RAMP_START, RAMP_END)
    for b0, b1 in zip(ps, ps[1:]):
        y0, y1 = under_line(b0), under_line(b1)
        if max(y0, y1) <= 0.0:
            continue
        y0, y1 = max(y0, 0.0), max(y1, 0.0)
        q = (polar(KERB_IN, b0, y0), polar(R_OUT, b0, y0), polar(R_OUT, b1, y1), polar(KERB_IN, b1, y1))
        under.quad(*q, [0, -1, 0], ((b0 * 9.5 / BLOCK_U, KERB_IN / BLOCK_V), (b0 * 9.5 / BLOCK_U, R_OUT / BLOCK_V),
                                    (b1 * 9.5 / BLOCK_U, R_OUT / BLOCK_V), (b1 * 9.5 / BLOCK_U, KERB_IN / BLOCK_V)))
    # Kerb: profile (r, base, dy) swept along the ramp, chamfered top, smooth along the sweep.
    prof = [(KERB_OUT, "low", 0.0), (KERB_OUT, "top", 0.12), (KERB_OUT - 0.02, "top", 0.14),
            (KERB_IN + 0.02, "top", 0.14), (KERB_IN, "top", 0.12), (KERB_IN, "under", 0.0)]
    base = {"top": top_line, "low": low_line, "under": lambda a: max(under_line(a), 0.0)}
    _sweep(kerb, prof, base, ps, closed=False, uv_scale=(1 / BLOCK_U, 1 / BLOCK_V))
    # Steel handrail: rounded 120 x 60 mm section centred on R_IN + 0.06, 1.0..1.06 above the line.
    rc, yc, hw, hh, cr = R_IN + 0.06, 1.03, 0.06, 0.03, 0.022
    rp = []
    for cx, cy, a0 in ((hw - cr, hh - cr, 0), (-(hw - cr), hh - cr, 90), (-(hw - cr), -(hh - cr), 180), (hw - cr, -(hh - cr), 270)):
        for da in (0, 90):
            ang = math.radians(a0 + da)
            rp.append((rc + cx + cr * math.cos(ang), "top", yc + cy + cr * math.sin(ang), math.cos(math.radians(a0 + da)), math.sin(math.radians(a0 + da))))
    _sweep(rail, rp, base, ps, closed=True, uv_scale=(2.0, 4.0), normals=True)
    # Glass panel and the LED line under the rail (draw-only, detail file).
    _sweep(glass, [(R_IN + 0.05, "top", 1.0), (R_IN + 0.05, "top", 0.14)], base, ps, closed=False, uv_scale=(1, 1))
    _sweep(glass, [(R_IN + 0.07, "top", 0.14), (R_IN + 0.07, "top", 1.0)], base, ps, closed=False, uv_scale=(1, 1))
    _sweep(led, [(R_IN + 0.115, "top", 0.975), (R_IN + 0.115, "top", 0.998)], base, ps, closed=False, uv_scale=(1, 1))
    # Both ends are visible from the atrium and roof. The lower end faces
    # against the sweep tangent, while the roof end faces along it.
    for a, sign in ((RAMP_START, -1), (RAMP_END, 1)):
        normal = [sign * -math.sin(a), 0, sign * math.cos(a)]
        for mesh, profile in ((rail, rp), (kerb, prof)):
            cap = [polar(r, a, base[b](a) + dy) for r, b, dy, *_ in profile]
            for k in range(1, len(cap) - 1):
                mesh.tri(cap[0], cap[k], cap[k + 1], normal)
        glass.quad(polar(R_IN + 0.05, a, top_line(a) + 0.14),
                   polar(R_IN + 0.07, a, top_line(a) + 0.14),
                   polar(R_IN + 0.07, a, top_line(a) + 1.0),
                   polar(R_IN + 0.05, a, top_line(a) + 1.0), normal)
    return dict(deck=deck, under=under, kerb=kerb, rail=rail, glass=glass, led=led, stair=stair)


def _sweep(mesh, prof, base, ps, closed, uv_scale, normals=False):
    """Sweep a cross-section along the ramp angles. prof: (r, base_key, dy[, nr, ny])."""
    pts = list(prof) + ([prof[0]] if closed else [])
    arc = lambda a: a * 9.5
    for b0, b1 in zip(ps, ps[1:]):
        for j in range(len(pts) - 1):
            p, q = pts[j], pts[j + 1]
            P = lambda e, a: polar(e[0], a, base[e[1]](a) + e[2])
            quad = (P(p, b0), P(p, b1), P(q, b1), P(q, b0))
            if normals:
                N = lambda e, a: [e[3] * math.cos(a), e[4], e[3] * math.sin(a)]
                ns = [N(p, b0), N(p, b1), N(q, b1), N(q, b0)]
            else:
                dr, dy = q[0] - p[0], q[2] - p[2]
                if abs(dr) < 1e-9 and p[1] != q[1]:
                    dy = 1.0 if (q[1], p[1]) in (("top", "low"), ("top", "under")) else -1.0
                nr, ny = dy, -dr                                  # profile normal (right of travel)
                ln = math.hypot(nr, ny) or 1.0
                nr, ny = nr / ln, ny / ln
                ns = [[nr * math.cos(a), ny, nr * math.sin(a)] for a in (b0, b1, b1, b0)]
            v0, v1 = j / max(1, len(pts) - 1), (j + 1) / max(1, len(pts) - 1)
            mesh.quad(*quad, ns, ((arc(b0) * uv_scale[0], v0), (arc(b1) * uv_scale[0], v0), (arc(b1) * uv_scale[0], v1), (arc(b0) * uv_scale[0], v1)))


# ----------------------------------------------------------------------------------- roof

def roof():
    """Roof slab (underside, walkable deck), thick oculus rim with parapet, stairwell opening with
    an L-shaped upstand, and the faces closing the opening. Returns (slab, deck, parapets)."""
    slab, deck, par = Tris(), Tris(), Tris()
    h0 = hole_start()
    hs, he = wrap(h0), wrap(STAIR_END)
    hu = wrap(h0 - HOLE_DELTA)
    # Underside: full ring except the opening (sector hs..he beyond HOLE_R).
    flat_sector(slab, OCULUS, HOLE_R, hs, hs + (he - hs) % TAU, WALL_TOP, up=False, uv=lambda p: planar_uv(p, BLOCK_U))
    flat_sector(slab, OCULUS, R_OUT, he, he + (hs - he) % TAU, WALL_TOP, up=False, uv=lambda p: planar_uv(p, BLOCK_U))
    # Walkable deck: ring from the rim to the parapet, minus the upstand + opening sector.
    # Deck UVs: one texture over the whole roof (museum_textures.roof_deck, ROOF_TILE 24 m: its puddles do not repeat).
    deck_uv = lambda p: (p[0] / 24.0 + 0.5, p[2] / 24.0 + 0.5)
    flat_sector(deck, OCULUS + RIM_T, R_OUT, he, he + (hu - he) % TAU, ROOF_TOP, uv=deck_uv)
    flat_sector(deck, OCULUS + RIM_T, HOLE_R - HOLE_UP_T, hu, hu + (he - hu) % TAU, ROOF_TOP, uv=deck_uv)
    # Oculus rim: inner face (sky side) from the underside to the parapet top, cap, roof-side face.
    cyl_face(par, OCULUS, 0.0, TAU, WALL_TOP, PARAPET, inward=True)
    flat_sector(par, OCULUS, OCULUS + RIM_T, 0.0, TAU, PARAPET, uv=lambda p: planar_uv(p, BLOCK_U))
    cyl_face(par, OCULUS + RIM_T, 0.0, TAU, ROOF_TOP, PARAPET, inward=False)
    # Stairwell: inner upstand along HOLE_R and a radial upstand at the opening start.
    a_end = hu + (he - hu) % TAU
    cyl_face(par, HOLE_R, hs, hs + (he - hs) % TAU, WALL_TOP, PARAPET, inward=False)       # faces the opening
    cyl_face(par, HOLE_R - HOLE_UP_T, hu, a_end, ROOF_TOP, PARAPET, inward=True)         # faces the roof
    flat_sector(par, HOLE_R - HOLE_UP_T, HOLE_R, hu, a_end, PARAPET, uv=lambda p: planar_uv(p, BLOCK_U))
    flat_sector(par, HOLE_R, R_OUT, hu, hs if hs > hu else hs + TAU, PARAPET, uv=lambda p: planar_uv(p, BLOCK_U))
    radial_face(par, hs, HOLE_R, R_OUT, WALL_TOP, PARAPET, +1)                            # faces the opening
    radial_face(par, hu, HOLE_R - HOLE_UP_T, R_OUT, ROOF_TOP, PARAPET, -1)               # faces the roof
    radial_face(par, he, HOLE_R - HOLE_UP_T, HOLE_R, ROOF_TOP, PARAPET, +1)              # inner upstand end
    # Opening end: slab edge between the upstand and the stair kerb; step under the stair top.
    radial_face(slab, he, HOLE_R, KERB_IN, WALL_TOP, ROOF_TOP, -1)
    radial_face(slab, he, KERB_OUT, R_OUT, under_line(STAIR_END), WALL_TOP, +1)
    return slab, deck, par


# ----------------------------------------------------------------------------------- halls

def hall_interior(theta, fy, u1=HALL_U1, v=HALL_V, h=HALL_H, back_door=None):
    """Floor, ceiling, back/side walls and the end wall with the door, from u = R_W outward.
    back_door=(half_width, height): a doorway centred in the back wall (hall 1 -> light corridor)."""
    walls, floor, ceil = Tris(), Tris(), Tris()
    u0 = R_W
    local_quad(floor, theta, [(u0, fy, -v), (u0, fy, v), (u1, fy, v), (u1, fy, -v)], (0, 1, 0))
    local_quad(ceil, theta, [(u0, fy + h, -v), (u1, fy + h, -v), (u1, fy + h, v), (u0, fy + h, v)], (0, -1, 0), tile=BLOCK_U)
    y0, y1 = fy, fy + h
    if back_door is None:
        local_quad(walls, theta, [(u1, y0, v), (u1, y0, -v), (u1, y1, -v), (u1, y1, v)], (-1, 0, 0))
    else:
        bd, bh = back_door
        for va, vb in ((v, bd), (-bd, -v)):
            local_quad(walls, theta, [(u1, y0, va), (u1, y0, vb), (u1, y1, vb), (u1, y1, va)], (-1, 0, 0))
        local_quad(walls, theta, [(u1, y0 + bh, bd), (u1, y0 + bh, -bd), (u1, y1, -bd), (u1, y1, bd)], (-1, 0, 0))
    local_quad(walls, theta, [(u0, y0, v), (u1, y0, v), (u1, y1, v), (u0, y1, v)], (0, 0, -1))
    local_quad(walls, theta, [(u1, y0, -v), (u0, y0, -v), (u0, y1, -v), (u1, y1, -v)], (0, 0, 1))
    d = DOOR_W / 2
    for va, vb in ((-v, -d), (d, v)):
        local_quad(walls, theta, [(u0, y0, va), (u0, y0, vb), (u0, y1, vb), (u0, y1, va)], (1, 0, 0))
    local_quad(walls, theta, [(u0, y0 + DOOR_H, -d), (u0, y0 + DOOR_H, d), (u0, y1, d), (u0, y1, -d)], (1, 0, 0))
    return walls, floor, ceil


def exterior_shell(theta, y0, y1, v0, v1, u1, bottom=False, back_hole=None):
    """Outside of a block attached to the drum: sides, back, flat top (front edge follows the drum
    outer face), optional flat bottom for raised blocks. Visible from the roof and the landscape.
    back_hole=(half_width, top_y): an opening in the back face from y0 to top_y (corridor door)."""
    m = Tris()
    def u_drum(v):
        return math.sqrt(max(R_W ** 2 - v ** 2, 0.0)) if abs(v) < R_W else None
    for v, s in ((v0, -1), (v1, 1)):
        ud = u_drum(v)
        ua = ud if ud is not None else R_W
        local_quad(m, theta, [(ua, y0, v), (u1, y0, v), (u1, y1, v), (ua, y1, v)], (0, 0, s))
    if back_hole is None:
        local_quad(m, theta, [(u1, y0, v0), (u1, y0, v1), (u1, y1, v1), (u1, y1, v0)], (1, 0, 0))
    else:
        hv, ht = back_hole
        for va, vb in ((v0, -hv), (hv, v1)):
            local_quad(m, theta, [(u1, y0, va), (u1, y0, vb), (u1, y1, vb), (u1, y1, va)], (1, 0, 0))
        local_quad(m, theta, [(u1, ht, -hv), (u1, ht, hv), (u1, y1, hv), (u1, y1, -hv)], (1, 0, 0))
    # Top: strip between the drum arc (shared angles) and the back line.
    a0 = theta + math.asin(max(-1, min(1, v0 / R_W)))
    a1 = theta + math.asin(max(-1, min(1, v1 / R_W)))
    ps = phis(a0, a1)
    for b0, b1 in zip(ps, ps[1:]):
        va, vb = R_W * math.sin(b0 - theta), R_W * math.sin(b1 - theta)
        ua, ub = R_W * math.cos(b0 - theta), R_W * math.cos(b1 - theta)
        local_quad(m, theta, [(ua, y1, va), (u1, y1, va), (u1, y1, vb), (ub, y1, vb)], (0, 1, 0), tile=BLOCK_U)
        if bottom:
            local_quad(m, theta, [(ua, y0, va), (ub, y0, vb), (u1, y0, vb), (u1, y0, va)], (0, -1, 0), tile=BLOCK_U)
    return m


def range_hall(theta, fy):
    """Hall 6 shell: a 12 x 12 m front area (animated characters) and a 30 m range lane, 6 m wide,
    with side walls, a firing-line counter and a sloped backstop (all collidable).
    Returns (walls, floor, ceiling, fittings)."""
    walls, floor, ceil, fit = Tris(), Tris(), Tris(), Tris()
    h = HALL_HEIGHT[5]
    V, L = HALL_HALF[5], RANGE_LANE_HALF
    u0, uf, u1 = R_W, R_W + RANGE_FRONT, R_W + HALL_DEPTH[5]
    for (a0, a1, b0, b1) in ((u0, uf, -V, V), (uf, u1, -L, L)):
        local_quad(floor, theta, [(a0, fy, b0), (a0, fy, b1), (a1, fy, b1), (a1, fy, b0)], (0, 1, 0))
        local_quad(ceil, theta, [(a0, fy + h, b0), (a1, fy + h, b0), (a1, fy + h, b1), (a0, fy + h, b1)], (0, -1, 0), tile=BLOCK_U)
    Wq = lambda pts, n: local_quad(walls, theta, pts, n)
    y0, y1 = fy, fy + h
    Wq([(u0, y0, V), (uf, y0, V), (uf, y1, V), (u0, y1, V)], (0, 0, -1))
    Wq([(uf, y0, -V), (u0, y0, -V), (u0, y1, -V), (uf, y1, -V)], (0, 0, 1))
    for s in (-1, 1):
        a, b = (s * L, s * V) if s > 0 else (s * V, s * L)
        Wq([(uf, y0, a), (uf, y0, b), (uf, y1, b), (uf, y1, a)], (-1, 0, 0))             # shoulders
        Wq([(uf, y0, s * L), (u1, y0, s * L), (u1, y1, s * L), (uf, y1, s * L)], (0, 0, -s))   # lane walls
    Wq([(u1, y0, L), (u1, y0, -L), (u1, y1, -L), (u1, y1, L)], (-1, 0, 0))
    d = DOOR_W / 2
    for va, vb in ((-V, -d), (d, V)):
        Wq([(u0, y0, va), (u0, y0, vb), (u0, y1, vb), (u0, y1, va)], (1, 0, 0))
    Wq([(u0, y0 + DOOR_H, -d), (u0, y0 + DOOR_H, d), (u0, y1, d), (u0, y1, -d)], (1, 0, 0))
    # Firing line: 1.05 m counter across the lane, 0.6 m deep, just past the shoulders.
    cu0, cu1 = uf + 0.4, uf + 1.0
    for pts, n in ((((cu0, y0, -L), (cu0, y0, L), (cu0, y0 + 1.05, L), (cu0, y0 + 1.05, -L)), (-1, 0, 0)),
                   (((cu1, y0, L), (cu1, y0, -L), (cu1, y0 + 1.05, -L), (cu1, y0 + 1.05, L)), (1, 0, 0)),
                   (((cu0, y0 + 1.05, -L), (cu0, y0 + 1.05, L), (cu1, y0 + 1.05, L), (cu1, y0 + 1.05, -L)), (0, 1, 0))):
        local_quad(fit, theta, list(pts), n)
    # Backstop: sloped berm against the back wall (2.5 m deep, up to 3.2 m), with its sides.
    bu0, bh = u1 - 2.5, 3.2
    ln = math.hypot(bh, 2.5)
    local_quad(fit, theta, [(bu0, y0, L), (bu0, y0, -L), (u1, y0 + bh, -L), (u1, y0 + bh, L)], (-bh / ln, 2.5 / ln, 0))
    return walls, floor, ceil, fit


# ----------------------------------------------------------------------------------- light corridor

# Long corridor of moving Luma lights behind hall 1 (theta 0, ground floor): it leaves hall 1's back
# wall through a doorway and runs outward under hall 5's overhanging LOD gallery (columns at
# |v| 4.6 stay outside it), 48 m long, 4.8 m wide, 4 m high. Local u from the drum outer face.
CORRIDOR_THETA = 0.0
CORRIDOR_DOOR_HALF, CORRIDOR_DOOR_H = 1.2, 3.0
CORRIDOR_HALF, CORRIDOR_H = 2.4, 4.0
CORRIDOR_U0 = R_W + HALL_DEPTH[0] + EXT_T        # 22.25: outer face of hall 1's back wall
CORRIDOR_U1 = CORRIDOR_U0 + 48.0                 # 70.25: far end wall
CORRIDOR_PILLARS = [CORRIDOR_U0 + 6.0 + 8.0 * k for k in range(6)]   # pairs at v = +-1.55


def corridor():
    """Corridor shell: floor, ceiling, side and end walls, the reveal through hall 1's back wall (jambs,
    soffit, threshold over the 0.25 m wall), and its exterior box. Returns (walls, floor, ceil, reveal, sill, shell)."""
    th = CORRIDOR_THETA
    walls, floor, ceil, reveal, sill, shell = Tris(), Tris(), Tris(), Tris(), Tris(), Tris()
    u0, u1, v, h = CORRIDOR_U0, CORRIDOR_U1, CORRIDOR_HALF, CORRIDOR_H
    d, dh = CORRIDOR_DOOR_HALF, CORRIDOR_DOOR_H
    local_quad(floor, th, [(u0, 0, -v), (u0, 0, v), (u1, 0, v), (u1, 0, -v)], (0, 1, 0))
    local_quad(ceil, th, [(u0, h, -v), (u1, h, -v), (u1, h, v), (u0, h, v)], (0, -1, 0), tile=BLOCK_U)
    local_quad(walls, th, [(u0, 0, v), (u1, 0, v), (u1, h, v), (u0, h, v)], (0, 0, -1))
    local_quad(walls, th, [(u1, 0, -v), (u0, 0, -v), (u0, h, -v), (u1, h, -v)], (0, 0, 1))
    local_quad(walls, th, [(u1, 0, v), (u1, 0, -v), (u1, h, -v), (u1, h, v)], (-1, 0, 0))
    for va, vb in ((-v, -d), (d, v)):                                     # entrance wall with the door
        local_quad(walls, th, [(u0, 0, va), (u0, 0, vb), (u0, h, vb), (u0, h, va)], (1, 0, 0))
    local_quad(walls, th, [(u0, dh, -d), (u0, dh, d), (u0, h, d), (u0, h, -d)], (1, 0, 0))
    ua = R_W + HALL_DEPTH[0]                                              # hall 1 back wall inner face
    for side in (-1, 1):
        local_quad(reveal, th, [(ua, 0, side * d), (u0, 0, side * d), (u0, dh, side * d), (ua, dh, side * d)], (0, 0, -side))
    local_quad(reveal, th, [(ua, dh, -d), (u0, dh, -d), (u0, dh, d), (ua, dh, d)], (0, -1, 0))
    local_quad(sill, th, [(ua, 0, -d), (ua, 0, d), (u0, 0, d), (u0, 0, -d)], (0, 1, 0))
    t, top = EXT_T, h + EXT_T
    for vv, s in ((-(v + t), -1), (v + t, 1)):
        local_quad(shell, th, [(u0, GROUND_Y - 0.03, vv), (u1 + t, GROUND_Y - 0.03, vv), (u1 + t, top, vv), (u0, top, vv)], (0, 0, s))
    local_quad(shell, th, [(u1 + t, GROUND_Y - 0.03, -(v + t)), (u1 + t, GROUND_Y - 0.03, v + t), (u1 + t, top, v + t), (u1 + t, top, -(v + t))], (1, 0, 0))
    local_quad(shell, th, [(u0, top, -(v + t)), (u0, top, v + t), (u1 + t, top, v + t), (u1 + t, top, -(v + t))], (0, 1, 0), tile=BLOCK_U)
    return walls, floor, ceil, reveal, sill, shell


def corridor_bounds(margin=0.0):
    """World AABB of the corridor interior (+ margin)."""
    pts = [to_world(u, y, vv, CORRIDOR_THETA) for u in (R_W + HALL_DEPTH[0], CORRIDOR_U1) for y in (0.0, CORRIDOR_H)
           for vv in (-CORRIDOR_HALF, CORRIDOR_HALF)]
    return ([round(min(p[k] for p in pts) - margin, 3) for k in range(3)],
            [round(max(p[k] for p in pts) + margin, 3) for k in range(3)])


def _flat_mask(x, z):
    """1 = landscape may rise, 0 = flat ground (under the corridor), smooth in between (8..16 m)."""
    lo, hi = corridor_bounds()
    dx = max(lo[0] - x, 0.0, x - hi[0]); dz = max(lo[2] - z, 0.0, z - hi[2])
    t = min(max((math.hypot(dx, dz) - 8.0) / 8.0, 0.0), 1.0)
    return t * t * (3 - 2 * t)


# ----------------------------------------------------------------------------------- dark room

DARK_H, DARK_ROOM_H = DARK_DOOR_H, 3.2
# Rectangles in local (u, v): corridor A out of the drum, corridor B turning +v, the room.
DARK_A = (R_W, 14.2, -0.8, 0.8)
DARK_B = (12.6, 14.2, 0.8, 4.0)
DARK_ROOM = (12.0, 20.0, 4.0, 11.0)


def dark_room():
    """Dog-leg corridor and a dark exhibition room (eye adaptation). Interior faces only face
    inward; the exterior shell closes it from outside. Returns (walls, floor, ceiling, shell)."""
    th = DARK_THETA
    walls, floor, ceil = Tris(), Tris(), Tris()
    h, H = DARK_H, DARK_ROOM_H
    for (u0, u1, v0, v1), hh in ((DARK_A, h), (DARK_B, h), (DARK_ROOM, H)):
        local_quad(floor, th, [(u0, 0, v0), (u0, 0, v1), (u1, 0, v1), (u1, 0, v0)], (0, 1, 0))
        local_quad(ceil, th, [(u0, hh, v0), (u1, hh, v0), (u1, hh, v1), (u0, hh, v1)], (0, -1, 0), tile=BLOCK_U)
    W = lambda pts, n: local_quad(walls, th, pts, n)
    uA0, uA1, vA0, vA1 = DARK_A
    uB0 = DARK_B[0]
    uR0, uR1, vR0, vR1 = DARK_ROOM
    W([(uA0, 0, vA0), (uA1, 0, vA0), (uA1, h, vA0), (uA0, h, vA0)], (0, 0, 1))          # A, -v side
    W([(uB0, 0, vA1), (uA0, 0, vA1), (uA0, h, vA1), (uB0, h, vA1)], (0, 0, -1))         # A, +v side
    W([(uA1, 0, vA0), (uA1, 0, DARK_B[3]), (uA1, h, DARK_B[3]), (uA1, h, vA0)], (-1, 0, 0))   # A+B far end
    W([(uB0, 0, DARK_B[3]), (uB0, 0, vA1), (uB0, h, vA1), (uB0, h, DARK_B[3])], (1, 0, 0))    # B, near side
    W([(uR0, 0, vR0), (uB0, 0, vR0), (uB0, H, vR0), (uR0, H, vR0)], (0, 0, 1))          # room wall v=4
    W([(uA1, 0, vR0), (uR1, 0, vR0), (uR1, H, vR0), (uA1, H, vR0)], (0, 0, 1))
    W([(uB0, h, vR0), (uA1, h, vR0), (uA1, H, vR0), (uB0, H, vR0)], (0, 0, 1))          # over the opening
    W([(uR1, 0, vR1), (uR0, 0, vR1), (uR0, H, vR1), (uR1, H, vR1)], (0, 0, -1))
    W([(uR0, 0, vR1), (uR0, 0, vR0), (uR0, H, vR0), (uR0, H, vR1)], (1, 0, 0))
    W([(uR1, 0, vR0), (uR1, 0, vR1), (uR1, H, vR1), (uR1, H, vR0)], (-1, 0, 0))
    shell = Tris()
    u0, u1, v0, v1, y0, y1 = R_W - 0.1, uR1 + EXT_T, _DARK_EXT_V0, _DARK_EXT_V, GROUND_Y - 0.03, H + EXT_T
    S = lambda pts, n: local_quad(shell, th, pts, n)
    S([(u0, y0, v0), (u1, y0, v0), (u1, y1, v0), (u0, y1, v0)], (0, 0, -1))
    S([(u1, y0, v1), (u0, y0, v1), (u0, y1, v1), (u1, y1, v1)], (0, 0, 1))
    S([(u1, y0, v0), (u1, y0, v1), (u1, y1, v1), (u1, y1, v0)], (1, 0, 0))
    S([(u0, y1, v0), (u1, y1, v0), (u1, y1, v1), (u0, y1, v1)], (0, 1, 0))
    # Front (towards the drum) with the corridor opening; inside the drum wall it is never seen.
    for va, vb, ya, yb in ((v0, vA0, y0, y1), (vA1, v1, y0, y1), (vA0, vA1, h, y1)):
        S([(u0, ya, vb), (u0, ya, va), (u0, yb, va), (u0, yb, vb)], (-1, 0, 0))
    return walls, floor, ceil, shell


# ----------------------------------------------------------------------------------- outside

def landscape(radius=360.0, seed=3):
    """Plaza (paving, flat) around the museum and meadow hills out to the horizon ring. The far
    ring rises 20-45 m so the horizon is land, not void (walk zFar is 400 m). Vertex colours tint
    the meadow (greener near, hazier far). Returns (plaza, meadow)."""
    rng = np.random.default_rng(seed)
    waves = [(rng.uniform(0, TAU), rng.integers(2, 9), rng.uniform(0.3, 1.0)) for _ in range(6)]
    def hill(r, a):
        t = min(max((r - 70) / 200, 0), 1)
        t = t * t * (3 - 2 * t)
        t2 = min(max((r - 35) / 40, 0), 1)
        w = sum(amp * math.sin(k * a + ph) for ph, k, amp in waves) / 3.0
        flat = _flat_mask(r * math.cos(a), r * math.sin(a))      # level ground under the light corridor
        return GROUND_Y + flat * (t * (22 + 14 * w) + t2 * 0.6 * math.sin(r * 0.05 + a * 3))
    landscape.hill = hill          # the same ground for hosts that continue it (museum_showcase: terra near ground)
    plaza, meadow = Tris(), Tris()
    P0 = 30.0
    flat_sector(plaza, R_W, P0, 0.0, TAU, GROUND_Y, uv=lambda p: planar_uv(p, 4.8))
    rings = [P0, 38, 48, 60, 75, 95, 120, 150, 185, 225, 270, 315, radius]
    n_ang = 96
    landscape.rings, landscape.n_ang = rings, n_ang
    col = lambda r: [0.42 + 0.1 * min(r / radius, 1), 0.5, 0.33 + 0.15 * min(r / radius, 1), 1.0]
    for i in range(len(rings) - 1):
        ra, rb = rings[i], rings[i + 1]
        steps = SEG if i == 0 else n_ang
        for k in range(steps):
            a0, a1 = TAU * k / steps, TAU * (k + 1) / steps
            pts = [polar(ra, a0, hill(ra, a0)), polar(rb, a0, hill(rb, a0)), polar(rb, a1, hill(rb, a1)), polar(ra, a1, hill(ra, a1))]
            e1, e2 = np.subtract(pts[2], pts[0]), np.subtract(pts[3], pts[1])
            n = np.cross(e2, e1); n = n / np.linalg.norm(n)
            if n[1] < 0: n = -n
            meadow.quad(*pts, list(n), [planar_uv(p, 6.0) for p in pts])
    meadow.c = [col(math.hypot(p[0], p[2])) for p in meadow.p]     # COLOR_0
    # The plaza ring's outer edge uses the shared grid, the meadow's first ring uses SEG uniform
    # angles: the grid is a superset, so plaza vertices may sit between meadow vertices on the same
    # circle (a T-junction on flat ground at equal height: no crack).
    return plaza, meadow


# ----------------------------------------------------------------------------------- wear decals

DECAL_LIFT = 0.004


def decal_quad(mesh, center, yaw_axis_u, size_u, size_v, y):
    """Flat decal quad centred at center (x, z), u along yaw_axis_u (unit xz vector)."""
    ux, uz = yaw_axis_u
    vx, vz = -uz, ux
    cx, cz = center
    pts = []
    for su, sv in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
        pts.append([cx + ux * su * size_u / 2 + vx * sv * size_v / 2, y, cz + uz * su * size_u / 2 + vz * sv * size_v / 2])
    mesh.quad(*pts, [0, 1, 0], ((0, 1), (1, 1), (1, 0), (0, 0)))


def wear_decals(benches):
    """Scuff patches where people actually walk and stop, plus a walking line up the ramp."""
    patches, walkway = Tris(), Tris()
    for th, fy, half, _, kind in doors():
        # Across the threshold: centred on the door line, a little into the landing.
        ax = (math.cos(th), math.sin(th))
        for u, s in ((R_OUT - 0.3, 2.6), (R_W + 0.9, 2.2)):
            c = to_world(u, 0, 0, th)
            decal_quad(patches, (c[0], c[2]), (-ax[1], ax[0]), (half * 2 + 0.8) * s / 2.6, 1.8 * s / 2.6, fy + DECAL_LIFT * 2)
    for pos, yaw_rad in benches:
        # In front of the bench (outer side, where feet rest) and at both ends.
        out = (math.cos(yaw_rad), math.sin(yaw_rad))
        c = (pos[0] + out[0] * 0.75, pos[2] + out[1] * 0.75)
        decal_quad(patches, c, (-out[1], out[0]), 3.0, 1.4, DECAL_LIFT * 2)
    for a, y in ((STAIR_START - 0.12, TOP), (STAIR_END + 0.13, ROOF_TOP)):        # stair foot / head
        c = polar(9.5, a, 0)
        decal_quad(patches, (c[0], c[2]), (math.cos(a), math.sin(a)), 2.6, 1.8, y + DECAL_LIFT * 2)
    c = (0.4, 6.4)                                                                     # spawn / sign
    decal_quad(patches, c, (1, 0), 2.4, 2.4, DECAL_LIFT * 2)
    # Walking line on the deck, 1.6 m wide, from the foot of the ramp to the stair.
    ps = phis(RAMP_START + 0.05, STAIR_START - 0.1)
    r0, r1 = 8.9, 10.5
    for b0, b1 in zip(ps, ps[1:]):
        q = (polar(r0, b0, deck_height(b0) + DECAL_LIFT), polar(r1, b0, deck_height(b0) + DECAL_LIFT),
             polar(r1, b1, deck_height(b1) + DECAL_LIFT), polar(r0, b1, deck_height(b1) + DECAL_LIFT))
        walkway.quad(*q, [_deck_normal(b0, r0), _deck_normal(b0, r1), _deck_normal(b1, r1), _deck_normal(b1, r0)],
                     ((0, b0 * 9.7 / 6.0), (1, b0 * 9.7 / 6.0), (1, b1 * 9.7 / 6.0), (0, b1 * 9.7 / 6.0)))
    return patches, walkway


def drum_led_spans(a):
    """Vertical LED slot spans on the drum at angle a: between successive ramp passes, never
    through the deck (the old slots ran through the slab)."""
    surfaces = []
    k = 0
    while a + TAU * k <= RAMP_END:
        p = a + TAU * k
        if p >= RAMP_START:
            surfaces.append((max(under_line(p), 0.0), top_line(p) + 0.0))
        k += 1
    spans, y = [], 0.35
    for lo, hi in sorted(surfaces):
        if lo - 0.35 > y + 0.6:
            spans.append((y, lo - 0.35))
        y = max(y, hi + 0.35)
    if WALL_TOP - 0.35 > y + 0.6:
        spans.append((y, WALL_TOP - 0.35))
    return spans

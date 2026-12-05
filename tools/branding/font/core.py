"""Shared state and helpers for the AIVERSE typeface.

All glyphs are drawn in wordmark units: cap height 100, baseline 0, y up (build_font.py scales by 7).
The stroke weights live in module globals that set_weight() rewrites before a glyph is built, so every
builder reads the current weight at call time."""
import math
from contextlib import contextmanager
from fontTools.svgLib.path import parse_path
from fontTools.pens.transformPen import TransformPen
from pathops import Path
from geom import rect, rrect, poly, U, D, I, xf, mirror_x, rot180, diamond  # noqa: F401  (re-exported)

CAP = 100        # cap height and ascender
XH = 72          # x-height
DSC = -26        # lowercase descender
CDSC = -22       # descender of Д, Ц, Щ
OV = 1           # overshoot of rounds: small, the rounds are squarish and flat on top
SL = 0.48        # the wordmark diagonal: dx per dy (about 64 degrees)
ITALIC = math.tan(math.radians(10))

# Stroke weights. Bold is the wordmark: stem 27, bar 22, diagonal 31 (measured horizontally).
WEIGHTS = {
    "Thin":    {"S": 6.5, "T": 5.5, "DW": 7.5, "wght": 100},
    "Light":   {"S": 12.5, "T": 10.5, "DW": 14.5, "wght": 300},
    "Regular": {"S": 19.0, "T": 15.5, "DW": 22.0, "wght": 400},
    "Bold":    {"S": 27.0, "T": 22.0, "DW": 31.0, "wght": 700},
    "Black":   {"S": 33.0, "T": 23.5, "DW": 37.0, "wght": 900},
}

S, T, DW = 27.0, 22.0, 31.0
WEIGHT = "Bold"


def set_weight(name):
    global S, T, DW, WEIGHT
    w = WEIGHTS[name]
    S, T, DW, WEIGHT = w["S"], w["T"], w["DW"], name


@contextmanager
def lowercase():
    """Lowercase strokes are a little lighter than the capitals."""
    global S, T, DW
    saved = S, T, DW
    # horizontal strokes stay thin enough for three bars and two counters in the x-height (e, з, в)
    S, T, DW = S * 0.92, min(T * 0.92, 0.25 * XH), DW * 0.92
    try:
        yield
    finally:
        S, T, DW = saved


def widen():
    """Weights heavier than the wordmark get wider letters so that the counters stay open:
    glyphs are drawn with stems divided by this factor, then stretched horizontally by it."""
    return 1 + 0.18 * max(0.0, (S - 27.0) / (WEIGHTS["Black"]["S"] - 27.0))


@contextmanager
def narrowed(f):
    global S, DW
    saved = S, DW
    S, DW = S / f, DW / f
    try:
        yield
    finally:
        S, DW = saved


def bolder():
    """0 for Thin .. 1 for Black: used to tune details that depend on weight."""
    return (S - WEIGHTS["Thin"]["S"]) / (WEIGHTS["Black"]["S"] - WEIGHTS["Thin"]["S"])


def tb():
    """Horizontal stroke of two-storey letters (B, З, 8, middle bars): thinner in the heavy weights so
    that both counters stay open."""
    return T * (1 - 0.25 * bolder() ** 2)


def mid(h=CAP):
    t = tb()
    return h / 2 - t / 2, h / 2 + t / 2


def inner(ro):
    """Inner corner radius for an outer radius: the counter stays rounded but tighter."""
    def one(r):
        if isinstance(r, (tuple, list)):
            return tuple(one(v) for v in r)
        return 0 if r == 0 else max(r - 0.72 * max(S, T), min(2.5, r))
    if isinstance(ro, (tuple, list)) and len(ro) == 4:
        return tuple(one(r) for r in ro)
    return one(ro)


def ring(x0, y0, x1, y1, ro, ri=None, sx=None, ty=None):
    sx = S if sx is None else sx
    ty = T if ty is None else ty
    half = min(x1 - x0, y1 - y0) / 2

    def clamp(r):
        if isinstance(r, (tuple, list)):
            return tuple(clamp(v) for v in r)
        return min(r, half)
    ro = clamp(ro)            # the counter follows the corner that is actually drawn
    ri = inner(ro) if ri is None else ri
    return D(rrect(x0, y0, x1, y1, ro), rrect(x0 + sx, y0 + ty, x1 - sx, y1 - ty, ri))


def bar(x0, y0, x1, y1, left=None, right="cut"):
    """Horizontal bar; a cut end follows the wordmark diagonal with the top edge reaching further."""
    h = (y1 - y0) * SL
    bl, tl, br, tr = x0, x0, x1, x1
    if right == "cut":
        br = x1 - h
    if left == "cut":
        bl = x0 + h
    return poly([(bl, y0), (br, y0), (tr, y1), (tl, y1)])


def cut_right(path, x, y0, y1):
    """Cut the right end of a horizontal stroke (y0..y1) ending at x on the wordmark diagonal."""
    h = (y1 - y0) * SL
    return D(path, poly([(x - h, y0 - 0.01), (x + 400, y0 - 0.01), (x + 400, y1 + 0.01), (x, y1 + 0.01)]))


def leg(xb, yb, yt, w=None, slope=SL):
    """Diagonal stroke: left edge from (xb, yb) rising with the given slope, horizontal width w."""
    w = DW if w is None else w
    xt = xb + (yt - yb) * slope
    return poly([(xb, yb), (xb + w, yb), (xt + w, yt), (xt, yt)])


def stroke_between(x0, y0, x1, y1, w=None):
    """Stroke from (x0, y0) to (x1, y1), horizontal ends, horizontal width w (left edges given)."""
    w = DW if w is None else w
    return poly([(x0, y0), (x0 + w, y0), (x1 + w, y1), (x1, y1)])


def dot_size():
    """Half diagonal of the diamond used for dots over i, j, ё and the diaeresis."""
    return 0.36 * S + 4.6


def parse_svg(d, height=CAP):
    p = Path()
    parse_path(d, TransformPen(p.getPen(), (1, 0, 0, -1, 0, height)))
    p.simplify()
    return p


# ---------------------------------------------------------------- anisotropic weight change

def _flatten(path, steps=10):
    contours, cur = [], []
    for verb, pts in path.segments:
        if verb == "moveTo":
            cur = [pts[0]]
        elif verb == "lineTo":
            cur.append(pts[0])
        elif verb == "qCurveTo":
            p0 = cur[-1]
            offs, end = pts[:-1], pts[-1]
            for k, c in enumerate(offs):
                if k == len(offs) - 1:
                    e = end
                else:
                    e = ((c[0] + offs[k + 1][0]) / 2, (c[1] + offs[k + 1][1]) / 2)
                for i in range(1, steps + 1):
                    t = i / steps
                    x = (1 - t) ** 2 * p0[0] + 2 * (1 - t) * t * c[0] + t * t * e[0]
                    y = (1 - t) ** 2 * p0[1] + 2 * (1 - t) * t * c[1] + t * t * e[1]
                    cur.append((x, y))
                p0 = e
        elif verb == "curveTo":
            p0 = cur[-1]
            c1, c2, e = pts
            for i in range(1, steps + 1):
                t = i / steps
                mt = 1 - t
                x = mt ** 3 * p0[0] + 3 * mt * mt * t * c1[0] + 3 * mt * t * t * c2[0] + t ** 3 * e[0]
                y = mt ** 3 * p0[1] + 3 * mt * mt * t * c1[1] + 3 * mt * t * t * c2[1] + t ** 3 * e[1]
                cur.append((x, y))
        elif verb in ("closePath", "endPath"):
            if len(cur) > 2:
                contours.append(cur)
            cur = []
    return contours


def _hull(points):
    pts = sorted(set(points))
    if len(pts) < 3:
        return pts

    def cross(o, a, b):
        return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])
    lo, hi = [], []
    for p in pts:
        while len(lo) >= 2 and cross(lo[-2], lo[-1], p) <= 0:
            lo.pop()
        lo.append(p)
    for p in reversed(pts):
        while len(hi) >= 2 and cross(hi[-2], hi[-1], p) <= 0:
            hi.pop()
        hi.append(p)
    return lo[:-1] + hi[:-1]


def morph(path, dx, dy):
    """Grow (dx, dy > 0) or shrink (< 0) a shape by an axis-aligned ellipse: vertical stems change
    by 2*dx, horizontal bars by 2*dy, independently."""
    if abs(dx) < 1e-3 and abs(dy) < 1e-3:
        return path
    ax, ay = abs(dx), abs(dy)
    # elliptical pen: a rectangle would over-thin diagonal and curved strokes at its corners
    pen = [(ax * math.cos(2 * math.pi * i / 24), ay * math.sin(2 * math.pi * i / 24)) for i in range(24)]
    band = None
    for c in _flatten(path):
        for i in range(len(c)):
            p, q = c[i], c[(i + 1) % len(c)]
            corners = [(p[0] + ex, p[1] + ey) for ex, ey in pen] + [(q[0] + ex, q[1] + ey) for ex, ey in pen]
            h = poly(_hull(corners))
            band = h if band is None else U(band, h)
    return U(path, band) if dx > 0 else D(path, band)


def reweight(path, box, s0, t0, s1, t1):
    """Change a drawn outline from stem/bar (s0, t0) to (s1, t1) and keep its bounding box."""
    x0, y0, x1, y1 = box
    w, h = x1 - x0, y1 - y0
    # after shrinking by d and stretching back to the box: s1 = (s0 - 2d) * w / (w - 2d)
    dx = (s0 - s1) / (2 * (1 - s1 / w))
    dy = (t0 - t1) / (2 * (1 - t1 / h))
    p = morph(path, -dx, -dy)
    sx, sy = w / (w - 2 * dx), h / (h - 2 * dy)
    return xf(p, sx, 0, 0, sy, x0 - (x0 + dx) * sx, y0 - (y0 + dy) * sy)

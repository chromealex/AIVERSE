"""Geometry primitives for the AIVERSE typeface: paths built from rectangles, rounded rectangles,
stroked diagonals and polygons, combined with boolean operations (skia-pathops)."""
import math
from pathops import Path, PathOp, op

K = 0.64  # cubic handle length as a fraction of the corner radius (0.552 = circle, higher = squarer)


def poly(pts):
    p = Path()
    pen = p.getPen()
    pen.moveTo(pts[0])
    for q in pts[1:]:
        pen.lineTo(q)
    pen.closePath()
    return p


def rect(x0, y0, x1, y1):
    return poly([(x0, y0), (x1, y0), (x1, y1), (x0, y1)])


def _r(v):
    if isinstance(v, (tuple, list)):
        return float(v[0]), float(v[1])
    return float(v), float(v)


def rrect(x0, y0, x1, y1, r, k=K):
    """Rounded rectangle. r: scalar, (rx, ry), or 4 corners (bl, br, tr, tl) each scalar or (rx, ry)."""
    if isinstance(r, (tuple, list)) and len(r) == 4:
        bl, br, tr, tl = (_r(c) for c in r)
    else:
        bl = br = tr = tl = _r(r)
    # corners never overlap: each radius fits in half of the box
    hw, hh = max(x1 - x0, 0) / 2, max(y1 - y0, 0) / 2
    bl, br, tr, tl = ((min(c[0], hw), min(c[1], hh)) for c in (bl, br, tr, tl))
    bl, br, tr, tl = ((c[0], c[1]) if c[0] > 0 and c[1] > 0 else (0.0, 0.0) for c in (bl, br, tr, tl))
    p = Path()
    pen = p.getPen()
    pen.moveTo((x0 + bl[0], y0))
    pen.lineTo((x1 - br[0], y0))
    if br[0] > 0:
        pen.curveTo((x1 - br[0] + br[0] * k, y0), (x1, y0 + br[1] - br[1] * k), (x1, y0 + br[1]))
    pen.lineTo((x1, y1 - tr[1]))
    if tr[0] > 0:
        pen.curveTo((x1, y1 - tr[1] + tr[1] * k), (x1 - tr[0] + tr[0] * k, y1), (x1 - tr[0], y1))
    pen.lineTo((x0 + tl[0], y1))
    if tl[0] > 0:
        pen.curveTo((x0 + tl[0] - tl[0] * k, y1), (x0, y1 - tl[1] + tl[1] * k), (x0, y1 - tl[1]))
    pen.lineTo((x0, y0 + bl[1]))
    if bl[0] > 0:
        pen.curveTo((x0, y0 + bl[1] - bl[1] * k), (x0 + bl[0] - bl[0] * k, y0), (x0 + bl[0], y0))
    pen.closePath()
    return p


def U(*paths):
    paths = [p for p in paths if p is not None]
    out = paths[0]
    for p in paths[1:]:
        out = op(out, p, PathOp.UNION)
    return out


def D(a, *bs):
    for b in bs:
        a = op(a, b, PathOp.DIFFERENCE)
    return a


def I(a, b):
    return op(a, b, PathOp.INTERSECTION)


def xf(path, a=1, b=0, c=0, d=1, e=0, f=0):
    return path.transform(a, b, c, d, e, f)


def mirror_x(path, width):
    return xf(path, -1, 0, 0, 1, width, 0)


def rot180(path, width, height):
    return xf(path, -1, 0, 0, -1, width, height)


def diag(xb, yb, xt, yt, th):
    """Stroke between two centre points with horizontal end cuts, perpendicular thickness th."""
    dx, dy = xt - xb, yt - yb
    hw = th * math.hypot(dx, dy) / abs(dy) / 2
    return poly([(xb - hw, yb), (xb + hw, yb), (xt + hw, yt), (xt - hw, yt)])


def diag_edges(x_left_b, x_left_t, yb, yt, th):
    """Diagonal whose LEFT edge runs from (x_left_b, yb) to (x_left_t, yt); width set for thickness th."""
    dx, dy = x_left_t - x_left_b, yt - yb
    hw = th * math.hypot(dx, dy) / abs(dy)
    return poly([(x_left_b, yb), (x_left_b + hw, yb), (x_left_t + hw, yt), (x_left_t, yt)])


def hwidth(dx, dy, th):
    return th * math.hypot(dx, dy) / abs(dy)


def diamond(cx, cy, s):
    """Rhombus from the logo mark: square turned 45 degrees, s = half diagonal."""
    return poly([(cx, cy - s), (cx + s, cy), (cx, cy + s), (cx - s, cy)])

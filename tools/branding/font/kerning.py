"""Automatic kerning from glyph outlines.

For each glyph the left and right edges of the ink are measured in horizontal bands. A pair is
tightened (or opened) so that its effective gap, a blend of the closest bands, matches the gap of
two straight stems (H H). Only letters and the punctuation that sits next to letters take part;
pairs of figures keep their tabular spacing."""
from core import rect, I

BAND = 5
Y0, Y1 = -30, 120
TARGET = 15.0        # the gap between two straight stems (side bearings 8 + 7)
MIN_GAP = 7.0        # never let ink come closer than this
THRESHOLD = 2.5      # ignore tiny corrections


def profile(path):
    left, right = [], []
    y = Y0
    while y < Y1:
        band = I(path, rect(-1000, y, 2000, y + BAND))
        b = band.bounds if band.area > 0.01 else None
        left.append(b[0] if b else None)
        right.append(b[2] if b else None)
        y += BAND
    return left, right


def kernable(name, GL):
    u = GL.GLYPHS[name][0]
    if u is None:
        return False
    ch = chr(u)
    return ch.isalpha() or ch in ".,:;-–—\"'’‘”“„«»‹›?!)]}/&"


def compute(drawn, GL):
    names = [n for n in drawn if kernable(n, GL)]
    prof = {n: profile(drawn[n][0]) for n in names}
    kern = {}
    nb = len(prof[names[0]][0])
    for ln in names:
        adv = drawn[ln][1]
        rgt = prof[ln][1]
        # spread each right edge to the neighbouring bands, so diagonals keep their distance
        rs = [max([rgt[j] for j in (i - 1, i, i + 1) if 0 <= j < nb and rgt[j] is not None], default=None) for i in range(nb)]
        for rn in names:
            lft = prof[rn][0]
            gaps = [adv - rs[i] + lft[i] for i in range(nb) if rs[i] is not None and lft[i] is not None]
            if not gaps:
                continue
            gaps.sort()
            low = gaps[:max(1, len(gaps) // 4)]
            eff = 0.55 * gaps[0] + 0.45 * sum(low) / len(low)
            k = TARGET - eff
            k = max(k, MIN_GAP - gaps[0])          # never closer than MIN_GAP
            k = min(k, 0.6 * TARGET)
            if abs(k) >= THRESHOLD:
                kern[(ln, rn)] = round(k, 1)
    return kern

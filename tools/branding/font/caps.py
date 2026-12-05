"""Capital letters (Latin, Cyrillic) and the structures shared with small-cap Cyrillic lowercase.

Builders take the letter height h and a width scale ws, read the current weight from core and return
(path, advance body width). A, V, E, R and S rebuild the wordmark so that Bold matches it."""
import core as C
from core import rect, rrect, poly, U, D, I, xf, mirror_x, ring, bar, leg, diamond, mid, inner

CAP = C.CAP
LOGO_S = ("M105 31H76Q74 17 51 17C37 17 30 21 30 27C30 43 107 23 107 68C107 92 87 104 54 104Q3 104 0 68H30"
          "Q32 83 55 83C70 83 78 79 78 72C78 55 1 76 1 31C1 9 21 -4 52 -4Q101 -4 105 31Z")
LOGO_E = "M0 0H102L91.44 22H10.56ZM18.72 39H84L73.44 61H18.72L24 50ZM10.56 78H102L91.44 100H0Z"


def k(h):
    return h / CAP


# ---------------------------------------------------------------- the wordmark letters

def a_legs(h=CAP):
    flat = C.DW + 1
    W = 2 * C.SL * h + flat
    left = poly([(0, 0), (C.DW, 0), (C.SL * h + C.DW, h), (C.SL * h, h)])
    return U(left, mirror_x(left, W)), W, flat


def A(h=CAP, ws=1.0):
    legs, W, _ = a_legs(h)
    b0 = 31 * k(h) - C.T / 2
    b1 = b0 + C.T
    g = 3 + 0.18 * C.DW
    barp = poly([(C.DW + C.SL * b0 + g, b0), (W - C.SL * b0, b0), (W - C.SL * b1, b1), (C.DW + C.SL * b1 + g, b1)])
    return U(legs, barp), W


def V(h=CAP, ws=1.0):
    legs, W, _ = a_legs(h)
    return xf(legs, 1, 0, 0, -1, 0, h), W


def E_logo(h=CAP, ws=1.0):
    """The wordmark E: three bars, the left edge forms a chevron, right ends cut."""
    W = 102 * ws
    t = C.T

    def chev(y):
        return C.SL * min(y, h - y)
    m0, m1 = mid(h)
    top = poly([(chev(h - t), h - t), (W - C.SL * t, h - t), (W, h), (0, h)])
    bot = poly([(0, 0), (W - C.SL * t, 0), (W, t), (chev(t), t)])
    wm = W - 18 * ws
    midb = poly([(chev(m0), m0), (wm - C.SL * t, m0), (wm, m1), (chev(m1), m1), (chev(h / 2), h / 2)])
    return U(top, bot, midb), W


def E(h=CAP, ws=1.0):
    W = 98 * ws
    m0, m1 = mid(h)
    return U(rect(0, 0, C.S, h), bar(0, h - C.T, W, h), bar(0, m0, W - 14 * ws, m1), bar(0, 0, W, C.T)), W


def I_(h=CAP, ws=1.0):
    return rect(0, 0, C.S, h), C.S


def R(h=CAP, ws=1.0):
    W = 106 * ws
    wb = 100 * ws
    yb = 37 * k(h)
    tb = C.T * 0.88
    r_top, r_bot = (38 * k(h), 32 * k(h)), (25 * k(h), 31 * k(h))
    bowl = rrect(0, yb, wb, h, (0, r_bot, r_top, 0))
    counter_r = inner((0, r_bot, r_top, 0))
    counter = rrect(C.S, yb + tb, wb - C.S, h - C.T, counter_r)
    lw = C.DW + 3
    lx0 = C.S + 0.26 * C.S
    slope = (lx0 - (W - lw)) / (yb + tb)  # left edge of the leg, from the counter to the baseline
    x_join = min(wb - 25 * k(h) * ws, W + slope * yb)   # where the leg leaves the bowl
    legp = poly([(W - lw, 0), (W, 0), (x_join, yb), (lx0, yb + tb)])
    shape = U(rect(0, 0, C.S, h), bowl, legp)
    return D(shape, counter), W


def S_(h=CAP, ws=1.0):
    p = C.parse_svg(LOGO_S)
    s0, t0 = 29.0, 21.0                     # the wordmark S: side strokes 29, horizontal strokes 21
    s1, t1 = C.S * 29 / 27, C.T * 21 / 22
    if (C.S, C.T) != (27.0, 22.0):
        p = C.reweight(p, (0, -4, 107, 104), s0, t0, s1, t1)
    # the wordmark S overshoots by 4; bring it to the same overshoot as the other rounds
    sy = (h + 2 * C.OV) / 108.0
    p = xf(p, ws, 0, 0, sy, 0, -C.OV + 4 * sy)
    return p, 107 * ws


# ---------------------------------------------------------------- rounds

def RO(h=CAP):
    return 38 * k(h)


def RB(h=CAP):
    return 28 * k(h)


def O(h=CAP, ws=1.0):
    W = 108 * ws
    return ring(0, -C.OV, W, h + C.OV, RO(h)), W


def Q(h=CAP, ws=1.0):
    W = 108 * ws
    tail = leg(W * 0.58, -16, 26, w=C.DW * 0.85, slope=-C.SL)
    return U(ring(0, -C.OV, W, h + C.OV, RO(h)), tail), W


def c_shape(W, h=CAP, lo=0.33, hi=0.68):
    return D(ring(0, -C.OV, W, h + C.OV, RO(h)), rect(W / 2, lo * h, W + 1, hi * h))


def C_(h=CAP, ws=1.0):
    W = 102 * ws
    return c_shape(W, h), W


def EE(h=CAP, ws=1.0):          # Э
    W = 102 * ws
    m0, m1 = mid(h)
    return U(mirror_x(c_shape(W, h), W), rect(W * 0.34, m0, W - C.S / 2, m1)), W


def YE_UKR(h=CAP, ws=1.0):      # Є
    W = 102 * ws
    m0, m1 = mid(h)
    return U(c_shape(W, h), bar(C.S / 2, m0, W * 0.66, m1)), W


def G(h=CAP, ws=1.0):
    W = 106 * ws
    o = D(ring(0, -C.OV, W, h + C.OV, RO(h)), rect(W / 2, 0.58 * h, W + 1, 0.68 * h))
    return U(o, rect(W * 0.53, 0.58 * h - C.T, W, 0.58 * h)), W


def Dl(h=CAP, ws=1.0):          # Latin D
    W = 104 * ws
    r = RO(h)
    return ring(0, 0, W, h, (0, r, r, 0)), W


def B(h=CAP, ws=1.0):
    W = 100 * ws
    m0, m1 = mid(h)
    r = RB(h)
    up = ring(0, m0, W - 6 * ws, h, (0, r, r, 0), ty=C.tb() * 0.96)
    lo = ring(0, 0, W, m1, (0, r, r, 0), ty=C.tb() * 0.96)
    return U(up, lo), W


def P(h=CAP, ws=1.0):
    W = 100 * ws
    r = 31 * k(h)
    return U(rect(0, 0, C.S, h), ring(0, 36 * k(h), W, h, (0, r, r, 0))), W


def RUB(h=CAP, ws=1.0):         # ₽
    p, W = P(h, ws)
    return U(p, rect(-10, 14, 70 * ws, 14 + C.T * 0.8)), W


def U_(h=CAP, ws=1.0):
    W = 100 * ws
    r = RO(h)
    return D(rrect(0, -C.OV, W, h, (r, r, 0, 0)), rrect(C.S, -C.OV + C.T, W - C.S, h + 10, inner((r, r, 0, 0)))), W


def J(h=CAP, ws=1.0):
    W = 92 * ws
    r = 32 * k(h)
    hook = D(ring(0, -C.OV, W, 0.7 * h, (r, r, 0, 0)), rect(-1, 0.30 * h, W - C.S, 0.7 * h + 1))
    return U(hook, rect(W - C.S, 0.4 * h, W, h)), W


def ze(W, h=CAP):
    """З and 3: two bowls open to the left; the middle bar ends in the chevron of the wordmark E."""
    m0, m1 = mid(h)
    r = RB(h) + 2 * k(h)
    cut = W * 0.5
    t = C.tb()
    top = D(ring(0, m0, W - 2, h + C.OV, r, ty=t), rect(-1, m0 - 1, cut, 0.70 * h))
    bot = D(ring(0, -C.OV, W, m1, r + 1, ty=t), rect(-1, 0.30 * h, cut, m1 + 1))
    x0 = W * 0.30
    p = C.SL * t / 2
    chevron = poly([(x0 + p, m0), (cut + 1, m0), (cut + 1, m1), (x0 + p, m1), (x0, h / 2)])
    return U(top, bot, chevron)


def ZE(h=CAP, ws=1.0):          # З
    W = 100 * ws
    return ze(W, h), W


# ---------------------------------------------------------------- stems and bars

def H(h=CAP, ws=1.0):
    W = 100 * ws
    m0, m1 = mid(h)
    return U(rect(0, 0, C.S, h), rect(W - C.S, 0, W, h), rect(0, m0, W, m1)), W


def F(h=CAP, ws=1.0):
    W = 98 * ws
    m0, m1 = mid(h)
    return U(rect(0, 0, C.S, h), bar(0, h - C.T, W, h), bar(0, m0, W - 14 * ws, m1)), W


def GE(h=CAP, ws=1.0):          # Г
    W = 92 * ws
    return U(rect(0, 0, C.S, h), bar(0, h - C.T, W, h)), W


def GHE_UP(h=CAP, ws=1.0):      # Ґ
    W = 92 * ws
    up = 22 * k(h)
    return U(rect(0, 0, C.S, h), bar(0, h - C.T, W - C.S, h, right=None), rect(W - C.S, h - C.T, W, h + up)), W


def L(h=CAP, ws=1.0):
    W = 90 * ws
    return U(rect(0, 0, C.S, h), bar(0, 0, W, C.T)), W


def T_(h=CAP, ws=1.0):
    W = 104 * ws
    s = C.T * C.SL
    top = poly([(s, h - C.T), (W - s, h - C.T), (W, h), (0, h)])
    return U(top, rect(W / 2 - C.S / 2, 0, W / 2 + C.S / 2, h)), W


def PE(h=CAP, ws=1.0):          # П
    W = 100 * ws
    return U(rect(0, 0, C.S, h), rect(W - C.S, 0, W, h), rect(0, h - C.T, W, h)), W


def sha(W, h):
    m = (W - C.S) / 2
    return U(rect(0, 0, C.S, h), rect(m, 0, m + C.S, h), rect(W - C.S, 0, W, h), rect(0, 0, W, C.T))


def SHA(h=CAP, ws=1.0):
    W = 140 * ws
    return sha(W, h), W


def tail_right(x1):
    return rect(x1 - max(C.S * 0.8, 6), C.CDSC, x1, C.T)


def SHCHA(h=CAP, ws=1.0):
    W = 140 * ws
    x1 = W + 12 * ws
    return U(sha(W, h), rect(W - C.S, 0, x1, C.T), tail_right(x1)), x1


def TSE(h=CAP, ws=1.0):
    W = 100 * ws
    x1 = W + 12 * ws
    return U(rect(0, 0, C.S, h), rect(W - C.S, 0, W, h), rect(0, 0, x1, C.T), tail_right(x1)), x1


def CHE(h=CAP, ws=1.0):
    W = 96 * ws
    y0 = 0.34 * h
    r = 32 * k(h)
    hook = D(rrect(0, y0, W, h, (r, 0, 0, 0)), rrect(C.S, y0 + C.T, W - C.S, h + 10, inner((r, 0, 0, 0))))
    return U(hook, rect(W - C.S, 0, W, h)), W


def soft_bowl(W, h=CAP):
    r = 30 * k(h)
    return ring(0, 0, W, 0.62 * h, (0, r, r, 0), ty=C.T * 0.96)


def SOFT(h=CAP, ws=1.0):        # Ь
    W = 96 * ws
    return U(rect(0, 0, C.S, h), soft_bowl(W, h)), W


def HARD(h=CAP, ws=1.0):        # Ъ
    sh = 26 * ws
    W = 96 * ws
    p = U(rect(0, 0, C.S, h), soft_bowl(W, h))
    return U(xf(p, e=sh), bar(0, h - C.T, sh + C.S, h, left="cut", right=None)), W + sh


def YERY(h=CAP, ws=1.0):        # Ы
    W1 = 92 * ws
    x = W1 + 14 * ws
    return U(rect(0, 0, C.S, h), soft_bowl(W1, h), rect(x, 0, x + C.S, h)), x + C.S


def BE(h=CAP, ws=1.0):          # Б
    W = 98 * ws
    return U(rect(0, 0, C.S, h), bar(0, h - C.T, 94 * ws, h), soft_bowl(W, h)), W


def YU(h=CAP, ws=1.0):          # Ю
    x0 = 40 * ws
    W = x0 + 104 * ws
    m0, m1 = mid(h)
    return U(rect(0, 0, C.S, h), rect(0, m0, x0 + 6, m1), ring(x0, -C.OV, W, h + C.OV, 36 * k(h))), W


def EF(h=CAP, ws=1.0):          # Ф
    W = 128 * ws
    return U(rect(W / 2 - C.S / 2, -8 * k(h), W / 2 + C.S / 2, h + 8 * k(h)), ring(0, 0.1 * h, W, 0.9 * h, 30 * k(h))), W


# ---------------------------------------------------------------- diagonals

def M(h=CAP, ws=1.0):
    v, W = V(h)
    return U(v, rect(0, 0, C.S, h), rect(W - C.S, 0, W, h)), W


def W_(h=CAP, ws=1.0):
    v, w = V(h)
    sh = max(w * 0.70, w - 1.15 * C.DW)    # heavy weights: keep the middle apex from filling in
    return U(v, xf(v, e=sh)), w + sh


def full_diag(W, h, w=None):
    w = C.DW + 2 if w is None else w
    return poly([(0, h), (w, h), (W, 0), (W - w, 0)])


def N(h=CAP, ws=1.0):
    W = 104 * ws
    return U(rect(0, 0, C.S, h), rect(W - C.S, 0, W, h), full_diag(W, h)), W


def I_CYR(h=CAP, ws=1.0):       # И
    p, W = N(h, ws)
    return mirror_x(p, W), W


def breve(cx, y, half=24):
    th = max(C.T * 0.55, 4)
    s = th * C.SL
    return poly([(cx - half + s, y), (cx + half - s, y), (cx + half, y + th), (cx - half, y + th)])


def I_SHORT(h=CAP, ws=1.0):     # Й
    p, W = I_CYR(h, ws)
    return U(p, breve(W / 2, h + 10)), W


def X(h=CAP, ws=1.0):
    W = 112 * ws
    d = full_diag(W, h, C.DW + 6)
    return U(d, mirror_x(d, W)), W


def Z(h=CAP, ws=1.0):
    W = 98 * ws
    w = C.DW + 8
    d = poly([(0, C.T), (w, C.T), (W, h - C.T), (W - w, h - C.T)])
    s = C.T * C.SL
    top = poly([(s, h - C.T), (W, h - C.T), (W, h), (0, h)])
    bot = poly([(0, 0), (W - s, 0), (W, C.T), (0, C.T)])
    return U(top, bot, d), W


def Y(h=CAP, ws=1.0):
    W = 120 * ws
    j = 0.42 * h
    left = poly([(0, h), (C.DW + 4, h), (W / 2 + C.S / 2, j), (W / 2 - C.S / 2, j)])
    return U(left, mirror_x(left, W), rect(W / 2 - C.S / 2, 0, W / 2 + C.S / 2, j + 1)), W


def U_CYR(h=CAP, ws=1.0, bottom=0):      # У (bottom < 0 gives the lowercase descender)
    W = 120 * ws
    span = h - bottom
    xb = W - C.DW - span * C.SL
    longp = poly([(xb, bottom), (xb + C.DW, bottom), (W, h), (W - C.DW, h)])
    j = 0.40 * h
    xl = xb + (j - bottom) * C.SL          # left edge of the long stroke at the junction
    arm = poly([(0, h), (C.DW, h), (xl + C.DW, j), (xl, j)])
    return U(longp, arm), W


def k_arms(x0, W, h=CAP):
    j, yl, w = 0.38 * h, 0.60 * h, C.DW + 4
    a0 = x0 - 4
    arm = poly([(a0, j), (a0 + w, j), (W, h), (W - w, h)])
    arm = I(arm, rect(x0 - 1, 0, W, h))
    xs = a0 + (W - w - a0) * (yl - j) / (h - j)
    lg = poly([(xs, yl), (xs + w, yl), (W, 0), (W - w, 0)])
    return U(arm, lg)


def K(h=CAP, ws=1.0):
    W = 102 * ws
    return U(rect(0, 0, C.S, h), k_arms(C.S, W, h)), W


def ZHE(h=CAP, ws=1.0):         # Ж
    half = 78 * ws
    W = 2 * half
    right = k_arms(half + C.S / 2, W, h)
    return U(rect(half - C.S / 2, 0, half + C.S / 2, h), right, mirror_x(right, W)), W


def EL(h=CAP, ws=1.0):          # Л
    W = 104 * ws
    lt = h * C.SL
    return U(leg(0, 0, h), rect(lt, h - C.T, W, h), rect(W - C.S, 0, W, h)), W


def DE(h=CAP, ws=1.0):          # Д
    W = 118 * ws
    x0 = 10 * ws
    lt = x0 + (h - C.T) * C.SL
    right = rect(W - 10 * ws - C.S, 0, W - 10 * ws, h)
    foot = max(C.S * 0.8, 6)
    return U(leg(x0, C.T - 1, h), rect(lt, h - C.T, W - 10 * ws, h), right, rect(0, 0, W, C.T),
             rect(0, C.CDSC, foot, C.T), rect(W - foot, C.CDSC, W, C.T)), W


def YA(h=CAP, ws=1.0):          # Я
    p, W = R(h, ws)
    return mirror_x(p, W), W


# letter -> (builder, lsb, rsb) in wordmark units
SB, SBR, SBD = 8, 6, 3
CAPS = {
    "A": (A, SBD, SBD), "B": (B, SB, SBR), "C": (C_, SBR, SBR - 2), "D": (Dl, SB, SBR), "E": (E, SB, SBD),
    "F": (F, SB, SBD), "G": (G, SBR, SB), "H": (H, SB, SB), "I": (I_, SB, SB), "J": (J, SBR, SB),
    "K": (K, SB, SBD), "L": (L, SB, SBD), "M": (M, SB, SB), "N": (N, SB, SB), "O": (O, SBR, SBR),
    "P": (P, SB, SBR), "Q": (Q, SBR, SBR - 2), "R": (R, SB, SBD), "S": (S_, SBR, SBR), "T": (T_, SBD, SBD),
    "U": (U_, SB, SB), "V": (V, SBD, SBD), "W": (W_, SBD, SBD), "X": (X, SBD, SBD), "Y": (Y, SBD, SBD),
    "Z": (Z, SBD + 2, SBD + 2),
    "А": (A, SBD, SBD), "Б": (BE, SB, SBR), "В": (B, SB, SBR), "Г": (GE, SB, SBD), "Д": (DE, SBD, SBD),
    "Е": (E, SB, SBD), "Ж": (ZHE, SBD, SBD), "З": (ZE, SBR, SBR), "И": (I_CYR, SB, SB),
    "Й": (I_SHORT, SB, SB), "К": (K, SB, SBD), "Л": (EL, SBD, SB), "М": (M, SB, SB), "Н": (H, SB, SB),
    "О": (O, SBR, SBR), "П": (PE, SB, SB), "Р": (P, SB, SBR), "С": (C_, SBR, SBR - 2), "Т": (T_, SBD, SBD),
    "У": (U_CYR, SBD, SBD), "Ф": (EF, SBR, SBR), "Х": (X, SBD, SBD), "Ц": (TSE, SB, SBD),
    "Ч": (CHE, SB, SB), "Ш": (SHA, SB, SB), "Щ": (SHCHA, SB, SBD), "Ъ": (HARD, SBD, SBR),
    "Ы": (YERY, SB, SB), "Ь": (SOFT, SB, SBR), "Э": (EE, SBR - 2, SBR), "Ю": (YU, SB, SBR),
    "Я": (YA, SBD, SB),
    "Є": (YE_UKR, SBR, SBR - 2), "І": (I_, SB, SB), "Ґ": (GHE_UP, SB, SBD),
    "E.logo": (E_logo, SBD + 1, SBD + 1),
}
# Cyrillic lowercase drawn as small capitals (x-height, narrower)
SMALLCAP = {
    "б": None, "в": B, "г": GE, "д": DE, "ж": ZHE, "з": ZE, "и": I_CYR, "й": I_SHORT, "к": K, "л": EL,
    "м": M, "н": H, "п": PE, "т": T_, "ц": TSE, "ч": CHE, "ш": SHA, "щ": SHCHA, "ъ": HARD, "ы": YERY,
    "ь": SOFT, "э": EE, "ю": YU, "я": YA, "є": YE_UKR, "ґ": GHE_UP,
}

"""AIVERSE Display Bold: glyph construction in logo units (cap height 100, y up).

The family follows the AIVERSE wordmark (site/brand/wordmark.svg): A, I, V, E, R and S are the
wordmark's own outlines; every other glyph is built from its rules:
  - one diagonal angle: 0.48 horizontal per 1 vertical (A, V, M, Л, Д, У, 7, bar ends);
  - stem 27, bar 22, diagonal 31 measured horizontally;
  - free bar ends are cut on the same diagonal, the top edge reaching further;
  - rounds are squarish (corner radius about a third of the height), terminals cut horizontally.
build.py scales by 7 (cap height 700 of 1000 units per em).
Each function returns (path, width); side bearings come from the decorator."""
from fontTools.svgLib.path import parse_path
from fontTools.pens.transformPen import TransformPen
from pathops import Path
from geom import rect, rrect, poly, U, D, I, mirror_x, rot180, xf, diamond

CAP = 100
OV = 3           # overshoot of rounds
S = 27           # stem
T = 22           # bar
SL = 0.48        # the wordmark's diagonal: dx per dy
DW = 31          # diagonal stroke, horizontal width
MID0, MID1 = 39, 61
RO, RI = 38, 14  # full-height rounds
RB, RBI = 27, 9  # half-height bowls
DESC = -22

# wordmark outlines (SVG, y down, cap 100)
LOGO = {
    "A": "M0 100 48 0H80L128 100H97L87.4 80H49L59.56 58H76.84L64 31.25 31 100Z",
    "I": "M0 0H27V100H0Z",
    "V": "M0 0H31L64 68.75 97 0H128L80 100H48Z",
    "E": "M0 0H102L91.44 22H10.56ZM18.72 39H84L73.44 61H18.72L24 50ZM10.56 78H102L91.44 100H0Z",
    "R": "M0 100V0H62C87 0 100 12 100 32Q100 57 75 63L106 100H72L34 44H59Q73 44 73 33Q73 22 59 22H27V100Z",
    "S": "M105 31H76Q74 17 51 17C37 17 30 21 30 27C30 43 107 23 107 68C107 92 87 104 54 104Q3 104 0 68H30Q32 83 55 83C70 83 78 79 78 72C78 55 1 76 1 31C1 9 21 -4 52 -4Q101 -4 105 31Z",
}


def logo(ch):
    p = Path()
    parse_path(LOGO[ch], TransformPen(p.getPen(), (1, 0, 0, -1, 0, CAP)))
    p.simplify()
    return p


def ring(x0, y0, x1, y1, ro, ri, sx=S, ty=T):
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


def leg(xb, yb, yt, w=DW, slope=SL):
    """Diagonal stroke: left edge from (xb, yb) rising with the given slope, horizontal width w."""
    xt = xb + (yt - yb) * slope
    return poly([(xb, yb), (xb + w, yb), (xt + w, yt), (xt, yt)])


G = {}
SB, SBR, SBD = 8, 6, 3


def glyph(*chars, lsb=SB, rsb=SB):
    def deco(fn):
        for c in chars:
            G[c] = (fn, lsb, rsb)
        return fn
    return deco


# ---------------------------------------------------------------- wordmark letters

@glyph("A", "А", lsb=SBD, rsb=SBD)
def g_A():
    return logo("A"), 128


@glyph("V", lsb=SBD, rsb=SBD)
def g_V():
    return logo("V"), 128


@glyph("I")
def g_I():
    return logo("I"), 27


def e_stem():
    return U(rect(0, 0, S, CAP), bar(0, CAP - T, 98, CAP), bar(0, MID0, 84, MID1), bar(0, 0, 98, T))


@glyph("E", "Е", rsb=SBD)
def g_E():
    return e_stem(), 98


@glyph("Ё", rsb=SBD)
def g_YO():
    return U(e_stem(), diamond(30, 120, 10), diamond(68, 120, 10)), 98


# wordmark E without a stem: stylistic set ss01 (see build.py ALTERNATES)
@glyph("E.logo", lsb=SBD + 1, rsb=SBD + 1)
def g_E_logo():
    return logo("E"), 102


@glyph("Yo.logo", lsb=SBD + 1, rsb=SBD + 1)
def g_YO_logo():
    return U(logo("E"), diamond(32, 120, 10), diamond(72, 120, 10)), 102


@glyph("R", lsb=SB, rsb=SBD)
def g_R():
    return logo("R"), 106


@glyph("Я", lsb=SBD, rsb=SB)
def g_YA():
    return mirror_x(logo("R"), 106), 106


@glyph("S", lsb=SBR, rsb=SBR)
def g_S():
    return logo("S"), 107


# ---------------------------------------------------------------- rounds

@glyph("O", "О", lsb=SBR, rsb=SBR)
def g_O():
    return ring(0, -OV, 108, CAP + OV, RO, RI), 108


@glyph("Q", lsb=SBR, rsb=SBR - 2)
def g_Q():
    tail = leg(62, -16, 26, w=26, slope=-SL)
    return U(ring(0, -OV, 108, CAP + OV, RO, RI), tail), 108


def c_shape(W):
    return D(ring(0, -OV, W, CAP + OV, RO, RI), rect(W / 2, 33, W + 1, 68))


@glyph("C", "С", lsb=SBR, rsb=SBR - 2)
def g_C():
    return c_shape(102), 102


@glyph("Э", lsb=SBR - 2, rsb=SBR)
def g_EE():
    W = 102
    return U(mirror_x(c_shape(W), W), bar(36, MID0, W - 6, MID1, right=None)), W


@glyph("G", lsb=SBR, rsb=SB)
def g_G():
    W = 106
    o = D(ring(0, -OV, W, CAP + OV, RO, RI), rect(W / 2, 58, W + 1, 68))
    return U(o, rect(56, 36, W, 58)), W


@glyph("D", lsb=SB, rsb=SBR)
def g_D():
    W = 104
    return ring(0, 0, W, CAP, (0, RO, RO, 0), (0, RI, RI, 0)), W


@glyph("B", "В", lsb=SB, rsb=SBR)
def g_B():
    W = 100
    up = ring(0, MID0, W - 6, CAP, (0, RB, RB, 0), (0, RBI, RBI, 0), ty=21)
    lo = ring(0, 0, W, MID1, (0, RB, RB, 0), (0, RBI, RBI, 0), ty=21)
    return U(up, lo), W


@glyph("P", "Р", lsb=SB, rsb=SBR)
def g_P():
    return U(rect(0, 0, S, CAP), ring(0, 36, 100, CAP, (0, 31, 31, 0), (0, 11, 11, 0))), 100


@glyph("U", lsb=SB, rsb=SB)
def g_U():
    W = 100
    return D(rrect(0, -OV, W, CAP, (RO, RO, 0, 0)), rrect(S, -OV + T, W - S, CAP + 10, (RI, RI, 0, 0))), W


@glyph("J", lsb=SBR, rsb=SB)
def g_J():
    W = 92
    hook = D(ring(0, -OV, W, 70, (32, 32, 0, 0), (12, 12, 0, 0)), rect(-1, 30, W - S, 71))
    return U(hook, rect(W - S, 40, W, CAP)), W


def ze(W):
    top = D(ring(0, MID0, W - 2, CAP + OV, RB + 3, RBI), rect(-1, MID0 - 1, W * 0.32, 72))
    bot = D(ring(0, -OV, W, MID1, RB + 4, RBI), rect(-1, 28, W * 0.32, MID1 + 1))
    return U(top, bot)


@glyph("З", lsb=SBR, rsb=SBR)
def g_ZE():
    return ze(100), 100


# ---------------------------------------------------------------- stems and bars

@glyph("H", "Н")
def g_H():
    W = 100
    return U(rect(0, 0, S, CAP), rect(W - S, 0, W, CAP), rect(0, MID0, W, MID1)), W


@glyph("F", rsb=SBD)
def g_F():
    return U(rect(0, 0, S, CAP), bar(0, CAP - T, 98, CAP), bar(0, MID0, 84, MID1)), 98


@glyph("Г", rsb=SBD)
def g_GE():
    return U(rect(0, 0, S, CAP), bar(0, CAP - T, 92, CAP)), 92


@glyph("L", rsb=SBD)
def g_L():
    return U(rect(0, 0, S, CAP), bar(0, 0, 90, T)), 90


@glyph("T", "Т", lsb=SBD, rsb=SBD)
def g_T():
    W = 104
    h = T * SL
    top = poly([(h, CAP - T), (W - h, CAP - T), (W, CAP), (0, CAP)])
    return U(top, rect(W / 2 - S / 2, 0, W / 2 + S / 2, CAP)), W


@glyph("П")
def g_PE():
    W = 100
    return U(rect(0, 0, S, CAP), rect(W - S, 0, W, CAP), rect(0, CAP - T, W, CAP)), W


def sha(W):
    m = (W - S) / 2
    return U(rect(0, 0, S, CAP), rect(m, 0, m + S, CAP), rect(W - S, 0, W, CAP), rect(0, 0, W, T))


@glyph("Ш")
def g_SHA():
    return sha(140), 140


@glyph("Щ", rsb=SBD)
def g_SHCHA():
    W, x1 = 140, 152
    return U(sha(W), rect(W - S, 0, x1, T), rect(x1 - 22, DESC, x1, T)), x1


@glyph("Ц", rsb=SBD)
def g_TSE():
    W, x1 = 100, 112
    return U(rect(0, 0, S, CAP), rect(W - S, 0, W, CAP), rect(0, 0, x1, T), rect(x1 - 22, DESC, x1, T)), x1


@glyph("Ч")
def g_CHE():
    W = 96
    hook = D(rrect(0, 34, W, CAP, (32, 0, 0, 0)), rrect(S, 34 + T, W - S, CAP + 10, (12, 0, 0, 0)))
    return U(hook, rect(W - S, 0, W, CAP)), W


def soft_bowl(W):
    return ring(0, 0, W, 62, (0, RB + 3, RB + 3, 0), (0, RBI, RBI, 0), ty=21)


@glyph("Ь", rsb=SBR)
def g_SOFT():
    return U(rect(0, 0, S, CAP), soft_bowl(96)), 96


@glyph("Ъ", lsb=SBD, rsb=SBR)
def g_HARD():
    sh = 26
    p = U(rect(0, 0, S, CAP), soft_bowl(96))
    return U(xf(p, e=sh), bar(0, CAP - T, sh + S, CAP, left="cut", right=None)), 96 + sh


@glyph("Ы")
def g_YERY():
    W1 = 92
    x = W1 + 14
    return U(rect(0, 0, S, CAP), soft_bowl(W1), rect(x, 0, x + S, CAP)), x + S


@glyph("Б", rsb=SBR)
def g_BE():
    return U(rect(0, 0, S, CAP), bar(0, CAP - T, 94, CAP), soft_bowl(98)), 98


@glyph("Ю", rsb=SBR)
def g_YU():
    x0 = 40
    W = x0 + 104
    return U(rect(0, 0, S, CAP), rect(0, MID0, x0 + 6, MID1), ring(x0, -OV, W, CAP + OV, 36, 13)), W


@glyph("Ф", lsb=SBR, rsb=SBR)
def g_EF():
    W = 128
    return U(rect(W / 2 - S / 2, -8, W / 2 + S / 2, CAP + 8), ring(0, 10, W, 90, 30, 10)), W


# ---------------------------------------------------------------- diagonals

@glyph("M", "М")
def g_M():
    W = 128
    return U(logo("V"), rect(0, 0, S, CAP), rect(W - S, 0, W, CAP)), W


@glyph("W", lsb=SBD, rsb=SBD)
def g_W():
    v = logo("V")
    sh = 90
    return U(v, xf(v, e=sh)), 128 + sh


def full_diag(W, w=DW + 2):
    """Stroke from the top-left corner to the bottom-right corner (N, И, X)."""
    return poly([(0, CAP), (w, CAP), (W, 0), (W - w, 0)])


def en():
    W = 104
    return U(rect(0, 0, S, CAP), rect(W - S, 0, W, CAP), full_diag(W)), W


@glyph("N")
def g_N():
    return en()


@glyph("И")
def g_I_cyr():
    p, W = en()
    return mirror_x(p, W), W


@glyph("Й")
def g_I_short():
    p, W = en()
    h = 12 * SL
    br = poly([(W / 2 - 24 + h, 110), (W / 2 + 24 - h, 110), (W / 2 + 24, 122), (W / 2 - 24, 122)])
    return U(mirror_x(p, W), br), W


@glyph("X", "Х", lsb=SBD, rsb=SBD)
def g_X():
    W = 112
    d = full_diag(W, DW + 6)
    return U(d, mirror_x(d, W)), W


@glyph("Z", lsb=SBD + 2, rsb=SBD + 2)
def g_Z():
    W = 98
    w = DW + 8
    d = poly([(0, T), (w, T), (W, CAP - T), (W - w, CAP - T)])
    h = T * SL
    top = poly([(h, CAP - T), (W, CAP - T), (W, CAP), (0, CAP)])
    bot = poly([(0, 0), (W - h, 0), (W, T), (0, T)])
    return U(top, bot, d), W


@glyph("Y", lsb=SBD, rsb=SBD)
def g_Y():
    W = 120
    j = 42
    left = poly([(0, CAP), (DW + 4, CAP), (W / 2 + S / 2, j), (W / 2 - S / 2, j)])
    return U(left, mirror_x(left, W), rect(W / 2 - S / 2, 0, W / 2 + S / 2, j + 1)), W


@glyph("У", lsb=SBD, rsb=SBD)
def g_U_cyr():
    W = 120
    xb = W - DW - CAP * SL
    long = leg(xb, 0, CAP)
    arm = poly([(0, CAP), (DW, CAP), (DW + 60 * SL, 40), (60 * SL, 40)])
    return U(long, arm), W


def k_arms(x0, W):
    j, yl, w = 38, 60, DW + 4
    a0 = x0 - 4
    arm = poly([(a0, j), (a0 + w, j), (W, CAP), (W - w, CAP)])
    arm = I(arm, rect(x0 - 1, 0, W, CAP))
    xs = a0 + (W - w - a0) * (yl - j) / (CAP - j)
    lg = poly([(xs, yl), (xs + w, yl), (W, 0), (W - w, 0)])
    return U(arm, lg)


@glyph("K", "К", rsb=SBD)
def g_K():
    W = 102
    return U(rect(0, 0, S, CAP), k_arms(S, W)), W


@glyph("Ж", lsb=SBD, rsb=SBD)
def g_ZHE():
    half = 78
    W = 2 * half
    right = k_arms(half + S / 2, W)
    return U(rect(half - S / 2, 0, half + S / 2, CAP), right, mirror_x(right, W)), W


@glyph("Л", lsb=SBD)
def g_EL():
    W = 104
    lt = CAP * SL
    return U(leg(0, 0, CAP), rect(lt, CAP - T, W, CAP), rect(W - S, 0, W, CAP)), W


@glyph("Д", lsb=SBD, rsb=SBD)
def g_DE():
    W = 118
    x0 = 10
    lt = x0 + (CAP - T) * SL
    right = rect(W - 10 - S, 0, W - 10, CAP)
    return U(leg(x0, T - 1, CAP), rect(lt, CAP - T, W - 10, CAP), right, rect(0, 0, W, T),
             rect(0, DESC, 22, T), rect(W - 22, DESC, W, T)), W


# ---------------------------------------------------------------- digits (tabular, body 88)

NW = 88


@glyph("0", lsb=7, rsb=7)
def g_0():
    return U(ring(0, -OV, NW, CAP + OV, 34, 12), diamond(NW / 2, CAP / 2, 9)), NW


@glyph("1", lsb=7, rsb=7)
def g_1():
    x = NW / 2 + 6
    s0 = x - S / 2
    flag = poly([(s0 - 30, 62), (s0, 62 + 30 * 0.6), (s0, CAP), (s0 - 30, 62 + T)])
    return U(rect(s0, 0, s0 + S, CAP), flag), NW


@glyph("2", lsb=7, rsb=7)
def g_2():
    top = D(ring(0, MID0, NW, CAP + OV, RB + 3, RBI), rect(-1, MID0 - 1, NW / 2, 70))
    x0 = NW / 2
    w = DW + 6
    d = poly([(0, T - 1), (w, T - 1), (x0 + w, MID1), (x0, MID1)])
    d = D(d, rrect(S, MID0 + T, NW - S, CAP + OV - T, RBI))
    return U(top, d, bar(0, 0, NW, T)), NW


@glyph("3", lsb=7, rsb=7)
def g_3():
    return ze(NW), NW


@glyph("4", lsb=7, rsb=7)
def g_4():
    xs = NW - S
    by = 20
    d = poly([(0, by + T), (DW + 4, by + T), (xs + S, CAP), (xs + S - DW - 4, CAP)])
    d = I(d, rect(0, 0, xs + S, CAP))
    return U(rect(xs, 0, xs + S, CAP), bar(0, by, NW, by + T), d), NW


@glyph("5", lsb=7, rsb=7)
def g_5():
    tb = 64
    r = RB + 3
    bowl = D(ring(0, -OV, NW, tb, (r, r, r, 0), (RBI, RBI, RBI, 0), ty=21), rect(-1, 26, S + 1, tb - 21))
    return U(bowl, rect(0, tb - 21, S, CAP), bar(0, CAP - T, NW, CAP)), NW


def six():
    tb = 64
    r = RB + 3
    bowl = ring(0, -OV, NW, tb, r, RBI)
    big = ring(0, -OV, NW, CAP + OV, (r, r, 34, 34), (RBI, RBI, 12, 12))
    big = D(big, rect(NW / 2, tb - T - 1, NW + 1, 72))
    return U(bowl, big)


@glyph("6", lsb=7, rsb=7)
def g_6():
    return six(), NW


@glyph("9", lsb=7, rsb=7)
def g_9():
    return rot180(six(), NW, CAP), NW


@glyph("7", lsb=7, rsb=7)
def g_7():
    xb = NW - DW - (CAP - T) * SL
    return U(bar(0, CAP - T, NW, CAP, right=None), leg(xb, 0, CAP - T + 1)), NW


@glyph("8", lsb=7, rsb=7)
def g_8():
    up = ring(4, MID0, NW - 4, CAP + OV, RB + 2, RBI, ty=21)
    lo = ring(0, -OV, NW, MID1, RB + 4, RBI, ty=21)
    return U(up, lo), NW


# ---------------------------------------------------------------- punctuation

@glyph(".", lsb=8, rsb=8)
def g_period():
    return bar(0, 0, S, T + 2), S


@glyph(",", lsb=8, rsb=8)
def g_comma():
    return U(bar(0, 0, S, T + 2), leg(-4, -18, 1, w=18)), S


@glyph(":", lsb=8, rsb=8)
def g_colon():
    return U(bar(0, 0, S, T + 2), bar(0, 52, S, 52 + T + 2)), S


@glyph("-", lsb=6, rsb=6)
def g_hyphen():
    return bar(0, MID0 + 2, 50, MID1 - 2), 50


@glyph("!", lsb=8, rsb=8)
def g_excl():
    return U(bar(0, 0, S, T + 2), rect(0, 34, S, CAP)), S

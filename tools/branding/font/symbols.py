"""Figures, punctuation, symbols, accents and the accented letters built from them."""
import math
import core as C
from core import rect, rrect, poly, U, D, I, xf, mirror_x, rot180, ring, bar, leg, diamond, inner, stroke_between
import caps
import lower

CAP, XH = C.CAP, C.XH
AXIS = 45        # height of the centre of + - = < > and arrows


# ---------------------------------------------------------------- figures (tabular, body 88)

NW = 88
RB = 30


def fig0():
    return U(ring(0, -C.OV, NW, CAP + C.OV, 34), diamond(NW / 2, CAP / 2, C.dot_size() * 0.9)), NW


def fig1():
    x = NW / 2 + 6
    s0 = x - C.S / 2
    fl = max(C.T, 6)
    flag = poly([(s0 - 30, 62), (s0, 62 + 18), (s0, CAP), (s0 - 30, 62 + fl)])
    return U(rect(s0, 0, s0 + C.S, CAP), flag), NW


def fig2():
    m0, m1 = C.mid()
    top = D(ring(0, m0, NW, CAP + C.OV, RB), rect(-1, m0 - 1, NW / 2, 70))
    x0 = NW / 2
    w = C.DW + 6
    d = poly([(0, C.T - 1), (w, C.T - 1), (x0 + w, m1), (x0, m1)])
    d = D(d, rrect(C.S, m0 + C.T, NW - C.S, CAP + C.OV - C.T, inner(RB)))
    return U(top, d, bar(0, 0, NW, C.T)), NW


def fig3():
    return caps.ze(NW), NW


def fig4():
    xs = NW - C.S
    by = 20
    d = poly([(0, by + C.T), (C.DW + 4, by + C.T), (xs + C.S, CAP), (xs + C.S - C.DW - 4, CAP)])
    d = I(d, rect(0, 0, xs + C.S, CAP))
    return U(rect(xs, 0, xs + C.S, CAP), bar(0, by, NW, by + C.T), d), NW


def fig5():
    tb = 64
    bowl = D(ring(0, -C.OV, NW, tb, (RB, RB, RB, 0)), rect(-1, 26, C.S + 1, tb - C.T))
    return U(bowl, rect(0, tb - C.T, C.S, CAP), bar(0, CAP - C.T, NW, CAP)), NW


def six():
    tb = 64
    bowl = ring(0, -C.OV, NW, tb, RB)
    big = ring(0, -C.OV, NW, CAP + C.OV, (RB, RB, 34, 34))
    big = D(big, rect(NW / 2, tb - C.T - 1, NW + 1, 72))
    return U(bowl, big)


def fig6():
    return six(), NW


def fig9():
    return rot180(six(), NW, CAP), NW


def fig7():
    xb = NW - C.DW - (CAP - C.T) * C.SL
    return U(bar(0, CAP - C.T, NW, CAP, right=None), leg(xb, 0, CAP - C.T + 1)), NW


def fig8():
    m0, m1 = C.mid()
    up = ring(4, m0, NW - 4, CAP + C.OV, RB - 1, ty=C.tb())
    lo = ring(0, -C.OV, NW, m1, RB + 1, ty=C.tb())
    return U(up, lo), NW


# ---------------------------------------------------------------- punctuation

def dot_wh():
    return C.S * 0.9 + 3, C.T * 0.9 + 4


def dot(x=0, y=0):
    w, h = dot_wh()
    return bar(x, y, x + w, y + h)


def period():
    return dot(), dot_wh()[0]


def comma_shape(x=0, y=0):
    """One piece: the dot continues into a tail that drops below the baseline on the wordmark diagonal."""
    w, h = dot_wh()
    drop = 18
    d = C.SL * (h + drop) * 0.7
    return poly([(x, y + h), (x + w, y + h), (x + w - d, y - drop), (x + w - d - w * 0.5, y - drop), (x, y + 0.2 * h)])


def comma():
    return comma_shape(), dot_wh()[0]


def colon():
    return U(dot(), dot(0, XH - dot_wh()[1])), dot_wh()[0]


def semicolon():
    return U(comma_shape(), dot(0, XH - dot_wh()[1])), dot_wh()[0]


def ellipsis():
    w = dot_wh()[0]
    g = w + 10
    return U(dot(), dot(g), dot(2 * g)), 2 * g + w


def excl():
    w, h = dot_wh()
    x = (w - C.S) / 2
    return U(dot(), rect(x, h + 10, x + C.S, CAP)), w


def question():
    W = 84
    w, h = dot_wh()
    cx = W / 2
    y0 = 34
    hook = ring(0, y0, W, CAP + C.OV, 30)
    hook = D(hook, rect(-1, y0 - 1, C.S + 1, 72), rect(-1, y0 - 1, cx - C.S / 2, y0 + C.T + 1))
    stem = rect(cx - C.S / 2, h + 10, cx + C.S / 2, y0 + C.T)
    return U(hook, stem, dot(cx - w / 2, 0)), W


def inverted(builder):
    def f():
        p, W = builder()
        return xf(rot180(p, W, CAP), e=0, f=-24), W
    return f


def dash(width):
    def f():
        m0, m1 = C.mid(XH)
        return bar(0, m0, width, m1), width
    return f


def underscore():
    return rect(0, -22, 90, -22 + C.T), 90


def bracket(round_=True):
    def f():
        W = 44
        y0, y1 = -18, 112
        r = 28 if round_ else 0
        outer = rrect(0, y0, W, y1, (r, 0, 0, r))
        inn = rrect(C.S, y0 + C.T, W + 1, y1 - C.T, (inner(r), 0, 0, inner(r)) if r else 0)
        return D(outer, inn), W
    return f


def brace():
    p, W = bracket(False)()
    p = xf(p, e=12)
    m0, m1 = C.mid(CAP)
    return U(p, rect(0, m0 + 4, 12 + C.S, m1 - 4)), W + 12


def closing(builder):
    def f():
        p, W = builder()
        return mirror_x(p, W), W
    return f


def slash():
    y0, y1 = -12, 112
    p = leg(0, y0, y1)
    return p, (y1 - y0) * C.SL + C.DW


def backslash():
    p, W = slash()
    return mirror_x(p, W), W


def vbar():
    return rect(0, -20, C.S, 112), C.S


def chevron(yc, hh, x=0):
    """'<' with a flat point on the left, arms on the wordmark diagonal."""
    up = stroke_between(x, yc, x + hh * C.SL * 1.6, yc + hh)
    dn = stroke_between(x, yc, x + hh * C.SL * 1.6, yc - hh)
    return U(up, dn), hh * C.SL * 1.6 + C.DW


def guillemet(n, right):
    def f():
        p, w = chevron(XH / 2, 18)
        if n == 2:
            p = U(p, xf(p, e=w - C.DW * 0.2 + 6))
            w = 2 * w - C.DW * 0.2 + 6
        return (mirror_x(p, w) if right else p), w
    return f


def less():
    return chevron(AXIS, 30)


def greater():
    p, w = chevron(AXIS, 30)
    return mirror_x(p, w), w


def quote_straight(n):
    def f():
        w = max(C.S * 0.8, 6)
        p = rect(0, CAP - 30, w, CAP)
        if n == 2:
            p = U(p, rect(w + 10, CAP - 30, 2 * w + 10, CAP))
            return p, 2 * w + 10
        return p, w
    return f


def quote_curly(n, kind):
    """kind: 'right' (’ ”), 'left' (‘ “), 'low' („)."""
    def f():
        w, h = dot_wh()
        one = comma_shape(4, 0)
        width = w + 4
        if n == 2:
            one = U(one, xf(one, e=width + 6))
            width = 2 * width + 6
        if kind == "right":
            return xf(one, e=0, f=CAP - h), width
        if kind == "left":
            return xf(rot180(one, width, h - 18), e=0, f=CAP - h), width
        return one, width
    return f


def hash_():
    W = 100
    sl = 0.2
    v1 = leg(22, 0, CAP, w=C.S, slope=sl)
    v2 = leg(56, 0, CAP, w=C.S, slope=sl)
    h1 = rect(4, 28, W, 28 + C.T)
    h2 = rect(10, 66, W + 4, 66 + C.T)
    return D(U(v1, v2, h1, h2), rect(-10, -10, 0, 200)), W


def percent():
    W = 128
    sl = leg(30, 0, CAP)
    return U(ring(0, 56, 46, CAP + C.OV, 15, sx=C.S * 0.8, ty=C.T * 0.8),
             ring(W - 46, -C.OV, W, 44, 15, sx=C.S * 0.8, ty=C.T * 0.8), sl), W


def ampersand():
    W = 110
    r = 24
    top = ring(8, 52, 68, CAP + C.OV, r, sx=C.S * 0.9)
    top = D(top, rect(40, 51, 69, 60))
    bot = D(ring(0, -C.OV, 84, 60, r + 4), rect(60, 30, 85, 61))
    diagp = stroke_between(22, 70, W - C.DW, -0.01, C.DW)
    diagp = poly([(20 - 0, 64), (20 + C.DW, 64), (W, 0), (W - C.DW, 0)])
    arm = bar(60, 30, W, 30 + C.T)
    return U(top, bot, diagp, arm), W


def at():
    W = 132
    outer = ring(0, -20, W, 100, 40)
    outer = D(outer, rect(W * 0.62, -21, W + 1, 18))
    a_ring = ring(34, 12, 92, 70, 20, sx=C.S * 0.9, ty=C.T * 0.9)
    stem = rect(92 - C.S * 0.9, 12, 92, 70)
    tail = rect(92 - C.S * 0.9, 12, W, 12 + C.T * 0.9)
    return U(outer, a_ring, stem, tail), W


def rot(path, ang, cx, cy):
    c, s = math.cos(ang), math.sin(ang)
    return xf(path, c, s, -s, c, cx - c * cx + s * cy, cy - s * cx - c * cy)


def asterisk():
    W = 64
    cx, cy = W / 2, 74
    arm = rect(cx - C.T / 2, cy - 26, cx + C.T / 2, cy + 26)
    return U(arm, rot(arm, math.radians(60), cx, cy), rot(arm, math.radians(-60), cx, cy)), W


def plus():
    W = 72
    return U(rect(0, AXIS - C.T / 2, W, AXIS + C.T / 2), rect(W / 2 - C.S / 2, AXIS - 34, W / 2 + C.S / 2, AXIS + 34)), W


def minus():
    W = 72
    return rect(0, AXIS - C.T / 2, W, AXIS + C.T / 2), W


def equal():
    W = 72
    g = max(6, C.T * 0.45)
    return U(rect(0, AXIS + g / 2, W, AXIS + g / 2 + C.T), rect(0, AXIS - g / 2 - C.T, W, AXIS - g / 2)), W


def times():
    W = 66
    d = poly([(0, AXIS + 33), (C.DW, AXIS + 33), (W, AXIS - 33), (W - C.DW, AXIS - 33)])
    return U(d, mirror_x(d, W)), W


def divide():
    p, W = minus()
    s = C.dot_size()
    return U(p, diamond(W / 2, AXIS + C.T / 2 + 6 + s, s), diamond(W / 2, AXIS - C.T / 2 - 6 - s, s)), W


def tilde():
    W = 80
    th = C.T
    h = 18
    y = AXIS - h / 2 - th / 2
    a = poly([(0, y), (C.DW * 0.7, y), (24 + C.DW * 0.7, y + h), (24, y + h)])
    b = poly([(24, y + h), (24 + C.DW * 0.7, y + h), (52 + C.DW * 0.7 - 24 + 24, y), (52 - 24 + 24, y)])
    c = poly([(52, y), (52 + C.DW * 0.7, y), (W, y + h), (W - C.DW * 0.7, y + h)])
    return U(a, b, c), W


def caret():
    legs, W, _ = caps.a_legs(40)
    return xf(legs, e=0, f=CAP - 40), W


def degree():
    return ring(0, 58, 42, CAP + C.OV, 16, sx=C.S * 0.8, ty=C.T * 0.8), 42


def numero():
    p, W = caps.N(CAP, 0.92)
    x0 = W + 8
    o = ring(x0, 40, x0 + 40, CAP, 15, sx=C.S * 0.8, ty=C.T * 0.8)
    return U(p, o, rect(x0, 18, x0 + 40, 18 + C.T * 0.8)), x0 + 40


def dollar():
    p, W = caps.S_()
    w = max(C.S * 0.8, 6)
    return U(p, rect(W / 2 - w / 2, -18, W / 2 + w / 2, 0), rect(W / 2 - w / 2, CAP, W / 2 + w / 2, CAP + 18)), W


def euro():
    p, W = caps.C_()
    t = C.T * 0.85
    return U(p, bar(-14, 56, 66, 56 + t), bar(-14, 30, 60, 30 + t)), W


def middot():
    w, h = dot_wh()
    return dot(0, XH / 2 - h / 2), w


def bullet():
    s = C.dot_size() * 1.3
    return diamond(s, XH / 2, s), 2 * s


def arrow(direction):
    def f():
        W = 108
        y = AXIS
        head, hw = chevron(y, 30)
        head = mirror_x(head, hw)
        shaft = rect(0, y - C.T / 2, W - hw * 0.5, y + C.T / 2)
        p = U(shaft, xf(head, e=W - hw))
        if direction == "left":
            p = mirror_x(p, W)
        elif direction in ("up", "down"):
            ang = math.radians(90 if direction == "up" else -90)
            p = rot(p, ang, W / 2, y)
            p = xf(p, e=(70 - W) / 2 + (W - 70) / 2 - (W / 2 - 35), f=0)
            bx = p.bounds
            p = xf(p, e=-bx[0])
            return p, bx[2] - bx[0]
        return p, W
    return f


# ---------------------------------------------------------------- accents

def m_acute(cx, y):
    w = max(C.DW * 0.7, 6)
    return poly([(cx - 10, y), (cx - 10 + w, y), (cx + 6 + w, y + 18), (cx + 6, y + 18)])


def m_grave(cx, y):
    return mirror_x(m_acute(cx, y), 2 * cx)


def m_circ(cx, y):
    w = max(C.DW * 0.65, 6)
    left = poly([(cx - 22, y), (cx - 22 + w, y), (cx + w / 2, y + 18), (cx - w / 2, y + 18)])
    return U(left, mirror_x(left, 2 * cx))


def m_tilde(cx, y):
    w = max(C.DW * 0.6, 5.5)
    h = 13
    a = poly([(cx - 26, y), (cx - 26 + w, y), (cx - 12 + w, y + h), (cx - 12, y + h)])
    b = poly([(cx - 12, y + h), (cx - 12 + w, y + h), (cx + 2 + w, y), (cx + 2, y)])
    c = poly([(cx + 2, y), (cx + 2 + w, y), (cx + 16 + w, y + h), (cx + 16, y + h)])
    return U(a, b, c)


def m_diaer(cx, y):
    s = C.dot_size()
    g = s + 5
    return U(diamond(cx - g, y + s, s), diamond(cx + g, y + s, s))


def m_ring(cx, y):
    return ring(cx - 15, y, cx + 15, y + 26, 11, sx=C.S * 0.7, ty=C.T * 0.7)


def m_cedilla(cx, y=0):
    w = max(C.DW * 0.6, 5)
    return poly([(cx - 10, -24), (cx - 10 + w, -24), (cx + w, 0.5), (cx, 0.5)])


MARKS = {"grave": m_grave, "acute": m_acute, "circ": m_circ, "tilde": m_tilde, "diaer": m_diaer, "ring": m_ring}


def accented(base, mark, lower_case, cx_shift=0):
    def f():
        p, W = base()
        cx = W / 2 + cx_shift
        if mark == "cedilla":
            return U(p, m_cedilla(cx)), W
        y = (XH if lower_case else CAP) + 8
        return U(p, MARKS[mark](cx, y)), W
    return f


def eszett():
    return caps.B(CAP, 0.84)


ACCENTS = {
    "À": ("A", "grave"), "Á": ("A", "acute"), "Â": ("A", "circ"), "Ã": ("A", "tilde"), "Ä": ("A", "diaer"),
    "Å": ("A", "ring"), "Ç": ("C", "cedilla"), "È": ("E", "grave"), "É": ("E", "acute"), "Ê": ("E", "circ"),
    "Ë": ("E", "diaer"), "Ì": ("I", "grave"), "Í": ("I", "acute"), "Î": ("I", "circ"), "Ï": ("I", "diaer"),
    "Ñ": ("N", "tilde"), "Ò": ("O", "grave"), "Ó": ("O", "acute"), "Ô": ("O", "circ"), "Õ": ("O", "tilde"),
    "Ö": ("O", "diaer"), "Ù": ("U", "grave"), "Ú": ("U", "acute"), "Û": ("U", "circ"), "Ü": ("U", "diaer"),
    "Ý": ("Y", "acute"), "Ÿ": ("Y", "diaer"), "Ё": ("E", "diaer"), "Ї": ("I", "diaer"), "Ў": ("У", "breve"),
    "à": ("a", "grave"), "á": ("a", "acute"), "â": ("a", "circ"), "ã": ("a", "tilde"), "ä": ("a", "diaer"),
    "å": ("a", "ring"), "ç": ("c", "cedilla"), "è": ("e", "grave"), "é": ("e", "acute"), "ê": ("e", "circ"),
    "ë": ("e", "diaer"), "ì": ("ı", "grave"), "í": ("ı", "acute"), "î": ("ı", "circ"), "ï": ("ı", "diaer"),
    "ñ": ("n", "tilde"), "ò": ("o", "grave"), "ó": ("o", "acute"), "ô": ("o", "circ"), "õ": ("o", "tilde"),
    "ö": ("o", "diaer"), "ù": ("u", "grave"), "ú": ("u", "acute"), "û": ("u", "circ"), "ü": ("u", "diaer"),
    "ý": ("y", "acute"), "ÿ": ("y", "diaer"),
}

SB = 6
SYMBOLS = {
    "0": (fig0, 7, 7), "1": (fig1, 7, 7), "2": (fig2, 7, 7), "3": (fig3, 7, 7), "4": (fig4, 7, 7),
    "5": (fig5, 7, 7), "6": (fig6, 7, 7), "7": (fig7, 7, 7), "8": (fig8, 7, 7), "9": (fig9, 7, 7),
    ".": (period, 8, 8), ",": (comma, 8, 8), ":": (colon, 8, 8), ";": (semicolon, 8, 8), "…": (ellipsis, 8, 8),
    "!": (excl, 8, 8), "?": (question, 5, 5), "¡": (inverted(excl), 8, 8), "¿": (inverted(question), 5, 5),
    "-": (dash(46), 6, 6), "–": (dash(76), 6, 6), "—": (dash(128), 4, 4), "_": (underscore, 2, 2),
    "(": (bracket(True), 10, 2), ")": (closing(bracket(True)), 2, 10),
    "[": (bracket(False), 10, 2), "]": (closing(bracket(False)), 2, 10),
    "{": (brace, 6, 2), "}": (closing(brace), 2, 6),
    "/": (slash, 2, 2), "\\": (backslash, 2, 2), "|": (vbar, 12, 12),
    "«": (guillemet(2, False), 5, 5), "»": (guillemet(2, True), 5, 5),
    "‹": (guillemet(1, False), 5, 5), "›": (guillemet(1, True), 5, 5),
    "<": (less, 8, 8), ">": (greater, 8, 8),
    "\"": (quote_straight(2), 8, 8), "'": (quote_straight(1), 8, 8),
    "’": (quote_curly(1, "right"), 6, 6), "‘": (quote_curly(1, "left"), 6, 6),
    "”": (quote_curly(2, "right"), 6, 6), "“": (quote_curly(2, "left"), 6, 6),
    "„": (quote_curly(2, "low"), 6, 6),
    "#": (hash_, 4, 4), "%": (percent, 6, 6), "&": (ampersand, 6, 4), "@": (at, 6, 6), "*": (asterisk, 6, 6),
    "+": (plus, 8, 8), "−": (minus, 8, 8), "=": (equal, 8, 8), "×": (times, 10, 10), "÷": (divide, 8, 8),
    "~": (tilde, 8, 8), "^": (caret, 6, 6), "°": (degree, 6, 6), "№": (numero, 8, 6),
    "$": (dollar, 6, 6), "€": (euro, 18, 4), "₽": (caps.RUB, 14, 6), "·": (middot, 8, 8), "•": (bullet, 8, 8),
    "←": (arrow("left"), 8, 8), "→": (arrow("right"), 8, 8), "↑": (arrow("up"), 8, 8), "↓": (arrow("down"), 8, 8),
}

"""Lowercase letters. Latin is drawn from the same parts as the capitals at the x-height; Cyrillic
lowercase is mostly small capitals (caps.SMALLCAP), the rest share the Latin forms (а е о р с у х)."""
import core as C
from core import rect, rrect, poly, U, D, I, xf, mirror_x, rot180, ring, bar, diamond, inner, cut_right
import caps

XH, ASC, DSC = C.XH, C.CAP, C.DSC
R_O = 30          # corner radius of lowercase rounds
WS = 0.86         # width of small capitals relative to the capitals


def o_ring(W, y0=-C.OV, y1=XH + C.OV):
    return ring(0, y0, W, y1, R_O)


def dots(cx_list, y=None):
    s = C.dot_size()
    y = XH + 6 + s if y is None else y
    return U(*[diamond(cx, y, s) for cx in cx_list])


# ---------------------------------------------------------------- Latin

def a():
    """Two-storey a: a hook at the x-height and a bowl whose top is the middle bar; square foot on the
    right, so it never reads as o."""
    W = 86
    t = C.tb()
    top_b = 0.60 * XH                      # top of the bowl (the middle bar)
    bowl = ring(0, -C.OV, W, top_b, (R_O * 0.8, 0, 0, R_O * 0.8), ty=t)
    hook = ring(0, top_b - t, W, XH + C.OV, (0, 0, R_O, 0), ty=t)
    hook = D(hook, rect(-1, top_b - t - 1, W - C.S, XH + C.OV - t))   # the hook is the top bar only
    return U(bowl, hook, rect(W - C.S, 0, W, top_b)), W


def b():
    W = 86
    return U(o_ring(W), rect(0, 0, C.S, ASC)), W


def c():
    W = 82
    return D(o_ring(W), rect(W / 2, 0.30 * XH, W + 1, 0.70 * XH)), W


def d():
    p, W = b()
    return mirror_x(p, W), W


def e():
    W = 86
    m0 = XH / 2 - C.T / 2 + 2
    p = U(o_ring(W), rect(0, m0, W, m0 + C.T))
    return D(p, rect(W * 0.45, C.T - C.OV, W + 1, m0)), W


def f():
    W, x0 = 62, 10
    r = 24
    hook = D(rrect(x0, 0, W, ASC, (0, 0, 0, r)), rrect(x0 + C.S, -1, W + 10, ASC - C.T, (0, 0, 0, inner(r))))
    hook = cut_right(hook, W, ASC - C.T, ASC)
    return U(hook, bar(0, XH - C.T, W - 6, XH)), W


def g():
    W = 86
    r = 26
    tail = D(ring(0, DSC - C.OV, W, 12, (r, r, 0, 0)), rect(-1, DSC - C.OV + C.T, W - C.S, 13))
    return U(o_ring(W), rect(W - C.S, 0, W, XH), tail), W


def n_arch(x0, x1, top=XH):
    r = 28
    return D(rrect(x0, 0, x1, top, (0, 0, r, 0)), rrect(x0 + C.S, -1, x1 - C.S, top - C.T, (0, 0, inner(r), 0)))


def h():
    W = 84
    return U(n_arch(0, W), rect(0, 0, C.S, ASC)), W


def n():
    W = 84
    return n_arch(0, W), W


def m():
    W = 140
    mid = (W - C.S) / 2
    return U(n_arch(0, mid + C.S), n_arch(mid, W)), W


def dotless_i():
    return rect(0, 0, C.S, XH), C.S


def i():
    return U(rect(0, 0, C.S, XH), dots([C.S / 2])), C.S


def j_shape(W=52):
    r = 24
    hook = D(ring(0, DSC - C.OV, W, 20, (r, r, 0, 0)), rect(-1, DSC - C.OV + C.T, W - C.S, 21))
    return U(hook, rect(W - C.S, 0, W, XH)), W


def j():
    p, W = j_shape()
    return U(p, dots([W - C.S / 2])), W


def k():
    W = 82
    return U(rect(0, 0, C.S, ASC), caps.k_arms(C.S, W, XH)), W


def l():
    W = C.S + 14
    return U(rect(0, 0, C.S, ASC), bar(0, 0, W, C.T)), W


def o():
    W = 88
    return o_ring(W), W


def p():
    W = 86
    return U(o_ring(W), rect(0, DSC, C.S, XH)), W


def q():
    pp, W = p()
    return mirror_x(pp, W), W


def r():
    W = 60
    rr = 26
    sh = D(rrect(0, XH - 44, W, XH, (0, 0, rr, 0)), rrect(C.S, -1, W + 10, XH - C.T, (0, 0, inner(rr), 0)))
    return U(rect(0, 0, C.S, XH), sh), W


def s():
    p, W = caps.S_(XH, 0.80)
    return p, W


def t():
    """A straight stem with a cross bar centred on it and a foot to the right, flush with the bar end;
    square ends, so t sits still in a word."""
    ov = 15
    W = 2 * ov + C.S
    foot = rect(ov, 0, W, C.T)
    return U(rect(ov, 0, ov + C.S, 92), rect(0, XH - C.T, W, XH), foot), W


def u():
    pp, W = n()
    return rot180(pp, W, XH), W


def v():
    pp, W = caps.V(XH)
    return pp, W


def w():
    pp, W = caps.W_(XH)
    return pp, W


def x():
    pp, W = caps.X(XH, 0.84)
    return pp, W


def y():
    return caps.U_CYR(XH, 0.84, bottom=DSC)


def z():
    return caps.Z(XH, 0.84)


# ---------------------------------------------------------------- Cyrillic specials

def be():                      # б
    W = 88
    return U(o_ring(W), rect(0, XH / 2, C.S, ASC - C.T), bar(0, ASC - C.T, W - 4, ASC)), W


def ef():                      # ф
    W = 122
    return U(rect(W / 2 - C.S / 2, DSC, W / 2 + C.S / 2, ASC), ring(0, -C.OV, W, XH + C.OV, R_O)), W


def io():                      # ё
    pp, W = e()
    return U(pp, dots([W * 0.3, W * 0.7])), W


def yi():                      # ї
    pp, W = dotless_i()
    s = C.dot_size()
    return U(pp, dots([C.S / 2 - s - 2, C.S / 2 + s + 2])), W


def short_u():                 # ў
    pp, W = y()
    return U(pp, caps.breve(W / 2 + 4, XH + 10, 20)), W


def smallcap(builder):
    def f():
        return builder(XH, WS)
    return f


SB, SBR, SBD = 7, 5, 3
LOWER = {
    "a": (a, SBR, SB), "b": (b, SB, SBR), "c": (c, SBR, SBR - 2), "d": (d, SBR, SB), "e": (e, SBR, SBR),
    "f": (f, SBD, SBD), "g": (g, SBR, SB), "h": (h, SB, SB), "i": (i, SB, SB), "j": (j, SBD, SB),
    "k": (k, SB, SBD), "l": (l, SB, SBD), "m": (m, SB, SB), "n": (n, SB, SB), "o": (o, SBR, SBR),
    "p": (p, SB, SBR), "q": (q, SBR, SB), "r": (r, SB, SBD), "s": (s, SBR, SBR), "t": (t, SBD + 1, SBD + 1),
    "u": (u, SB, SB), "v": (v, SBD, SBD), "w": (w, SBD, SBD), "x": (x, SBD, SBD), "y": (y, SBD, SBD),
    "z": (z, SBD + 2, SBD + 2), "ı": (dotless_i, SB, SB), "ȷ": (j_shape, SBD, SB),
    "а": (a, SBR, SB), "б": (be, SBR, SBR), "е": (e, SBR, SBR), "ё": (io, SBR, SBR), "о": (o, SBR, SBR),
    "р": (p, SB, SBR), "с": (c, SBR, SBR - 2), "у": (y, SBD, SBD), "ф": (ef, SBR, SBR), "х": (x, SBD, SBD),
    "і": (i, SB, SB), "ї": (yi, SB, SB), "ў": (short_u, SBD, SBD),
}
for ch, builder in caps.SMALLCAP.items():
    if builder is not None:
        cap = ch.upper()
        _, lsb, rsb = caps.CAPS[cap]
        LOWER[ch] = (smallcap(builder), lsb, rsb)

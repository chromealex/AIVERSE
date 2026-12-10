"""Registry of every glyph: name -> (unicode or None, builder, lsb, rsb, lowercase strokes)."""
import core as C
import caps
import lower
import symbols

GLYPHS = {}


def name_for(ch):
    return ch if len(ch) > 1 else f"uni{ord(ch):04X}"


def add(ch, builder, lsb, rsb, lc=False):
    GLYPHS[name_for(ch)] = (ord(ch) if len(ch) == 1 else None, builder, lsb, rsb, lc)


for ch, (b, l, r) in caps.CAPS.items():
    add(ch, (lambda b=b: b()), l, r)
for ch, (b, l, r) in lower.LOWER.items():
    add(ch, b, l, r, lc=True)
for ch, (b, l, r) in symbols.SYMBOLS.items():
    add(ch, b, l, r)

for ch, (base, mark) in symbols.ACCENTS.items():
    lc = ch.islower()
    if base in caps.CAPS:
        bb, l, r = caps.CAPS[base]
        builder = (lambda bb=bb: bb())
    else:
        bb, l, r = lower.LOWER[base]
        builder = bb
    if mark == "breve":
        def f(builder=builder):
            p, W = builder()
            return C.U(p, caps.breve(W / 2 + 4, C.CAP + 10)), W
        add(ch, f, l, r, lc)
    else:
        add(ch, symbols.accented(builder, mark, lc), l, r, lc)

add("ß", symbols.eszett, 8, 5, lc=True)

# Stylistic set 1: the wordmark E without a stem replaces E, Е and Ё.
ALTERNATES = {"uni0045": "E.logo", "uni0415": "E.logo", "uni0401": "Yo.logo"}


def yo_logo():
    p, W = caps.E_logo()
    return C.U(p, symbols.m_diaer(W / 2, C.CAP + 8)), W


add("Yo.logo", yo_logo, caps.SBD + 1, caps.SBD + 1)

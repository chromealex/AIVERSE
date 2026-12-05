#!/usr/bin/env python3
"""Build the AIVERSE Display font files.

    python3 tools/branding/font/build_font.py [outdir]      # default: site/brand/fonts

Needs fonttools, skia-pathops and brotli (pip install fonttools skia-pathops brotli).
Writes every subset in SUBSETS for every style (five weights, upright and italic) as TTF and WOFF2.
The build is reproducible: fixed timestamps, no randomness."""
import os
import sys
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.pens.cu2quPen import Cu2QuPen
from fontTools.pens.recordingPen import RecordingPen
from fontTools.pens.reverseContourPen import ReverseContourPen
from fontTools.pens.areaPen import AreaPen
from fontTools.pens.transformPen import TransformPen
from fontTools.ttLib import TTFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import core as C  # noqa: E402
import glyphs as GL  # noqa: E402
import kerning  # noqa: E402

FAMILY = "AIVERSE Display"
MONO_FAMILY = "AIVERSE Mono"
VERSION = "0.2"
COPYRIGHT = "Copyright 2026 AIVERSE. All rights reserved."
LICENSE = ("AIVERSE Font License: may be used and embedded only in projects built with the AIVERSE engine, "
           "on the AIVERSE site and in AIVERSE materials. Extraction and any other use are prohibited.")
FIXED_TIME = 3880137600  # 2026-12-05 in seconds since 1904: byte-identical rebuilds
SCALE = 7                # wordmark units (cap height 100) to font units (cap height 700 of 1000)
STYLES = [(w, it) for w in C.WEIGHTS for it in (False, True)]


def chars(*ranges):
    out = []
    for r in ranges:
        if isinstance(r, str):
            out += list(r)
        else:
            out += [chr(c) for c in range(r[0], r[1] + 1)]
    return out


BASIC_LAT = chars((0x41, 0x5A), (0x61, 0x7A))
BASIC_CYR = chars((0x410, 0x44F), "Ёё")
EXT_LAT = chars("ÀÁÂÃÄÅÇÈÉÊËÌÍÎÏÑÒÓÔÕÖÙÚÛÜÝŸàáâãäåçèéêëìíîïñòóôõöùúûüýÿßı")
EXT_CYR = chars("ЄєІіЇїҐґЎў")
FIGS = chars("0123456789")
PUNCT = chars(".,:;…!?¡¿-–—_()[]{}/\\|«»‹›\"'’‘”“„#%&@*+−=×÷~^°№$€₽·•")
ARROWS = chars("←→↑↓")
SUBSETS = {
    "aiverse_core": BASIC_LAT + BASIC_CYR + FIGS + PUNCT,
    "aiverse_lat": BASIC_LAT + EXT_LAT + FIGS + PUNCT + ARROWS,
    "aiverse_cyr": BASIC_CYR + EXT_CYR + FIGS + PUNCT + ARROWS,
    "aiverse_digits": FIGS + PUNCT + ARROWS,
    "aiverse_full": BASIC_LAT + EXT_LAT + BASIC_CYR + EXT_CYR + FIGS + PUNCT + ARROWS,
}
# Monospaced figures, symbols and arrows: every glyph on the width of a figure (counters, timers, tables).
MONO = {"aiverse_mono": FIGS + PUNCT + ARROWS}


def style_name(weight, italic):
    if weight == "Regular":
        return "Italic" if italic else "Regular"
    return weight + (" Italic" if italic else "")


def slug(weight, italic):
    return weight.lower() + ("-italic" if italic else "")


def draw_style(weight, italic):
    """name -> (positioned path in wordmark units, advance in wordmark units)."""
    C.set_weight(weight)
    f = C.widen()
    out = {}
    for name, (_, builder, lsb, rsb, lc) in GL.GLYPHS.items():
        with C.narrowed(f):
            if lc:
                with C.lowercase():
                    path, body = builder()
            else:
                path, body = builder()
        path = C.xf(path, f, 0, 0, 1, lsb * f, 0)
        body, lsb, rsb = body * f, lsb * f, rsb * f
        if italic:
            path = C.xf(path, 1, 0, C.ITALIC, 1, -C.ITALIC * C.CAP / 2, 0)
        path.simplify()
        out[name] = (path, lsb + body + rsb)
    return out


def to_tt(path):
    rec = RecordingPen()
    path.draw(TransformPen(rec, (SCALE, 0, 0, SCALE, 0, 0)))
    area = AreaPen()
    rec.replay(area)
    pen = TTGlyphPen(None)
    target = ReverseContourPen(pen) if area.value > 0 else pen
    rec.replay(Cu2QuPen(target, max_err=0.6, reverse_direction=False))
    return pen.glyph()


def monospace(drawn):
    """Every glyph on the advance of a figure: centred, and narrowed if it is wider than the cell."""
    zero_path, cell = drawn[GL.name_for("0")]
    zb = zero_path.bounds
    margin = min(zb[0], cell - zb[2])
    out = {}
    for n, (path, _) in drawn.items():
        b = path.bounds
        bw = b[2] - b[0]
        if bw <= 0:
            out[n] = (path, cell)
            continue
        s = min(1.0, (cell - 2 * margin) / bw)
        out[n] = (C.xf(path, s, 0, 0, 1, (cell - bw * s) / 2 - b[0] * s, 0), cell)
    return out


def build(drawn, kern, subset_chars, weight, italic, out_path, family=FAMILY, space=240):
    names = []
    for ch in dict.fromkeys(subset_chars):
        n = GL.name_for(ch)
        if n in drawn and n not in names:
            names.append(n)
    alts = sorted({a for s, a in GL.ALTERNATES.items() if s in names})
    names += alts
    order = [".notdef", "space"] + names
    glyf, adv, cmap = {}, {}, {0x20: "space"}
    nd = TTGlyphPen(None)
    for pts in ([(50, 0), (50, 700), (450, 700), (450, 0)], [(110, 60), (390, 60), (390, 640), (110, 640)]):
        nd.moveTo(pts[0])
        for p in pts[1:]:
            nd.lineTo(p)
        nd.closePath()
    glyf[".notdef"], adv[".notdef"] = nd.glyph(), (space if family == MONO_FAMILY else 500)
    glyf["space"], adv["space"] = TTGlyphPen(None).glyph(), space
    cmap[0xA0] = "space"
    for n in names:
        path, a = drawn[n]
        glyf[n], adv[n] = to_tt(path), round(a * SCALE)
        u = GL.GLYPHS[n][0]
        if u is not None:
            cmap[u] = n
    fb = FontBuilder(1000, isTTF=True)
    fb.setupGlyphOrder(order)
    fb.setupCharacterMap(cmap)
    fb.setupGlyf(glyf)
    gt = fb.font["glyf"]
    fb.setupHorizontalMetrics({n: (adv[n], gt[n].xMin if gt[n].numberOfContours else 0) for n in order})
    fb.setupHorizontalHeader(ascent=950, descent=-250)
    sname = style_name(weight, italic)
    ribbi = weight in ("Regular", "Bold")
    fam1 = family if ribbi else f"{family} {weight}"
    sub1 = sname if ribbi else ("Italic" if italic else "Regular")
    ps = family.replace(" ", "") + "-" + sname.replace(" ", "")
    names_table = {
        "copyright": COPYRIGHT, "familyName": fam1, "styleName": sub1,
        "uniqueFontIdentifier": f"{ps};{VERSION}", "fullName": f"{family} {sname}",
        "version": f"Version {VERSION}", "psName": ps, "licenseDescription": LICENSE,
        "manufacturer": "AIVERSE", "trademark": "AIVERSE is a trademark of the AIVERSE project.",
        "typographicFamily": family, "typographicSubfamily": sname,
    }
    fb.setupNameTable(names_table)
    sel = (0x01 if italic else 0) | (0x20 if weight == "Bold" else 0)
    if not sel:
        sel = 0x40
    fb.setupOS2(version=4, sTypoAscender=950, sTypoDescender=-250, sTypoLineGap=0, usWinAscent=1000, usWinDescent=300,
                sxHeight=C.XH * SCALE, sCapHeight=C.CAP * SCALE, usWeightClass=C.WEIGHTS[weight]["wght"],
                fsType=0x0004, achVendID="AIVR", fsSelection=sel | 0x80)
    fea = ["languagesystem DFLT dflt;", "languagesystem latn dflt;", "languagesystem cyrl dflt;"]
    subs = [(s, a) for s, a in GL.ALTERNATES.items() if s in names and a in names]
    if subs:
        fea.append("feature ss01 { " + " ".join(f"sub {s} by {a};" for s, a in subs) + " } ss01;")
    pairs = [(l, r, v) for (l, r), v in kern.items() if l in names and r in names]
    if pairs:
        fea.append("feature kern { " + " ".join(f"pos {l} {r} {round(v * SCALE)};" for l, r, v in pairs) + " } kern;")
    fb.addOpenTypeFeatures("\n".join(fea))
    fb.setupPost(italicAngle=-10.0 if italic else 0.0, isFixedPitch=1 if family == MONO_FAMILY else 0)
    fb.setupHead(fontRevision=float(VERSION), created=FIXED_TIME, modified=FIXED_TIME)
    fb.font["head"].macStyle = (1 if weight == "Bold" else 0) | (2 if italic else 0)
    fb.font.recalcTimestamp = False
    fb.save(out_path)
    font = TTFont(out_path, recalcTimestamp=False)
    font.flavor = "woff2"
    font.save(out_path[:-4] + ".woff2")
    return out_path


def build_all(out, styles=STYLES):
    os.makedirs(out, exist_ok=True)
    files = []
    for weight, italic in styles:
        drawn = draw_style(weight, italic)
        kern = kerning.compute(drawn, GL)
        mono = monospace(drawn)
        for name, chs in MONO.items():
            cell = mono[GL.name_for("0")][1]
            p = build(mono, {}, chs, weight, italic, os.path.join(out, f"{name}-{slug(weight, italic)}.ttf"),
                      family=MONO_FAMILY, space=round(cell * SCALE))
            files += [p, p[:-4] + ".woff2"]
        for name, chs in SUBSETS.items():
            p = build(drawn, kern, chs, weight, italic, os.path.join(out, f"{name}-{slug(weight, italic)}.ttf"))
            files += [p, p[:-4] + ".woff2"]
        print(f"{style_name(weight, italic)}: {len(drawn)} glyphs, {len(kern)} kerning pairs", flush=True)
    return files


if __name__ == "__main__":
    root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, "site", "brand", "fonts")
    only = sys.argv[2:] or None
    styles = [s for s in STYLES if not only or slug(*s) in only]
    for f in build_all(out, styles):
        pass

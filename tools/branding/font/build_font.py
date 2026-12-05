#!/usr/bin/env python3
"""Build the AIVERSE Display font files from glyphs.py.

    python3 tools/branding/font/build_font.py [outdir]     # default: site/brand/fonts

Needs fonttools, skia-pathops and brotli (pip install fonttools skia-pathops brotli).
Writes one TTF and one WOFF2 per subset in SUBSETS; the build is reproducible (fixed timestamps).
Lowercase code points map to the capital glyphs until lowercase letters are drawn."""
import os
import sys
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.pens.cu2quPen import Cu2QuPen
from fontTools.pens.recordingPen import RecordingPen
from fontTools.pens.reverseContourPen import ReverseContourPen
from fontTools.pens.areaPen import AreaPen
from fontTools.pens.transformPen import TransformPen
import glyphs as GL

FIXED_TIME = 3880137600  # 2026-12-05 in seconds since 1904, keeps the files byte-identical between builds
SCALE = 7  # glyphs are drawn in wordmark units (cap height 100)

FAMILY = "AIVERSE Display"
STYLE = "Bold"
VERSION = "0.1"
COPYRIGHT = "Copyright 2026 AIVERSE. All rights reserved."
LICENSE = ("AIVERSE Font License: may be used and embedded only in projects built with the AIVERSE engine, "
           "on the AIVERSE site and in AIVERSE materials. Extraction and any other use are prohibited.")

LAT = [chr(c) for c in range(ord("A"), ord("Z") + 1)]
CYR = [chr(c) for c in range(ord("А"), ord("Я") + 1)] + ["Ё"]
DIG = [str(i) for i in range(10)]
PUN = [".", ",", ":", "-", "!"]
SUBSETS = {
    "aiverse_lat": LAT + DIG + PUN,
    "aiverse_cyr": CYR + DIG + PUN,
    "aiverse_core": LAT + CYR + DIG + PUN,
    "aiverse_digits": DIG + PUN,
    "aiverse_full": LAT + CYR + DIG + PUN,
}


ALTERNATES = {"E": "E.logo", "Е": "E.logo", "Ё": "Yo.logo"}  # ss01: the wordmark E without a stem


def gname(ch):
    if len(ch) > 1:
        return ch
    return "space" if ch == " " else f"uni{ord(ch):04X}"


def build_glyph(ch):
    fn, lsb, rsb = GL.G[ch]
    path, body = fn()
    path.simplify()
    rec = RecordingPen()
    path.draw(TransformPen(rec, (SCALE, 0, 0, SCALE, lsb * SCALE, 0)))
    area = AreaPen()
    rec.replay(area)
    pen = TTGlyphPen(None)
    # TrueType wants clockwise outer contours (negative area in fontTools' convention)
    target = ReverseContourPen(pen) if area.value > 0 else pen
    rec.replay(Cu2QuPen(target, max_err=0.6, reverse_direction=False))
    return pen.glyph(), round((lsb + body + rsb) * SCALE)


def build(chars, out_path, family=FAMILY):
    chars = list(dict.fromkeys(chars))
    alts = sorted({a for c, a in ALTERNATES.items() if c in chars})
    chars += alts
    order = [".notdef", "space"] + [gname(c) for c in chars]
    glyf, adv, cmap = {}, {}, {}
    nd = TTGlyphPen(None)
    for pts in ([(50, 0), (50, 700), (450, 700), (450, 0)], [(110, 60), (390, 60), (390, 640), (110, 640)]):
        nd.moveTo(pts[0])
        for p in pts[1:]:
            nd.lineTo(p)
        nd.closePath()
    glyf[".notdef"], adv[".notdef"] = nd.glyph(), 500
    glyf["space"], adv["space"] = TTGlyphPen(None).glyph(), 260
    cmap[0x20] = "space"
    for c in chars:
        n = gname(c)
        glyf[n], adv[n] = build_glyph(c)
        if len(c) > 1:
            continue
        cmap[ord(c)] = n
        low = c.lower()
        if low != c:
            cmap[ord(low)] = n
    fb = FontBuilder(1000, isTTF=True)
    fb.setupGlyphOrder(order)
    fb.setupCharacterMap(cmap)
    fb.setupGlyf(glyf)
    gt = fb.font["glyf"]
    fb.setupHorizontalMetrics({n: (adv[n], gt[n].xMin if hasattr(gt[n], "xMin") and gt[n].numberOfContours else 0) for n in order})
    fb.setupHorizontalHeader(ascent=950, descent=-250)
    ps = family.replace(" ", "") + "-" + STYLE
    fb.setupNameTable({
        "copyright": COPYRIGHT, "familyName": family, "styleName": STYLE,
        "uniqueFontIdentifier": f"{ps};{VERSION}", "fullName": f"{family} {STYLE}",
        "version": f"Version {VERSION}", "psName": ps, "licenseDescription": LICENSE,
        "manufacturer": "AIVERSE", "trademark": "AIVERSE is a trademark of the AIVERSE project.",
    })
    fb.setupOS2(sTypoAscender=950, sTypoDescender=-250, sTypoLineGap=0, usWinAscent=1000, usWinDescent=300,
                sxHeight=700, sCapHeight=700, usWeightClass=700, fsType=0x0004, achVendID="AIVR",
                fsSelection=0x20)
    subs = [(gname(c), gname(a)) for c, a in ALTERNATES.items() if c in chars]
    if subs:
        rules = " ".join(f"sub {s} by {d};" for s, d in subs)
        fb.addOpenTypeFeatures(f"languagesystem DFLT dflt; languagesystem latn dflt; languagesystem cyrl dflt;\n"
                               f"feature ss01 {{ {rules} }} ss01;")
    fb.setupPost()
    fb.setupHead(fontRevision=float(VERSION), created=FIXED_TIME, modified=FIXED_TIME)
    fb.font["head"].macStyle = 1
    fb.font.recalcTimestamp = False
    fb.save(out_path)
    return out_path


def build_all(out):
    from fontTools.ttLib import TTFont
    os.makedirs(out, exist_ok=True)
    files = []
    for name, chars in SUBSETS.items():
        ttf = build(chars, os.path.join(out, f"{name}-display-bold.ttf"))
        font = TTFont(ttf, recalcTimestamp=False)
        font.flavor = "woff2"
        woff = ttf[:-4] + ".woff2"
        font.save(woff)
        files += [ttf, woff]
    return files


if __name__ == "__main__":
    root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, "site", "brand", "fonts")
    for f in build_all(out):
        print(os.path.relpath(f, root), os.path.getsize(f))

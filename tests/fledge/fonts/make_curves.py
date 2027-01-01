#!/usr/bin/env python3
"""Makes curves.otf, the font of tests/fledge/font.cpp with outlines of the kind OTTO: shapes that use every operator of
their small programs, subroutines, and pairs of letters that move together. Needs `pip install fonttools`.

    python3 tests/fledge/fonts/make_curves.py tests/fledge/fonts/curves.otf
"""
import sys

from fontTools.feaLib.builder import addOpenTypeFeaturesFromString
from fontTools.fontBuilder import FontBuilder
from fontTools.misc.psCharStrings import T2CharString

PROGRAMS = {
    ".notdef": "600 50 0 rmoveto 500 700 -500 hlineto endchar",
    "space": "300 endchar",
    # lines, then a hole; hints with a mask
    "A": "620 0 80 620 80 hstemhm 40 90 380 90 hintmask 11110000 20 hmoveto 560 780 -560 vlineto 100 -680 rmoveto "
         "580 360 -580 hlineto endchar",
    # all kinds of curves
    "B": "640 60 hmoveto 260 90 70 180 hvcurveto 120 -60 90 -130 40 vhcurveto 10 20 30 40 50 60 70 -10 rcurveline "
         "-30 60 -80 50 -90 10 rrcurveto endchar",
    "C": "580 300 -20 rmoveto -100 20 -60 90 150 vhcurveto 30 40 50 60 70 vvcurveto 20 -10 30 40 50 hhcurveto "
         "-40 -50 10 20 -90 30 -60 40 rlinecurve endchar",
    # flat bends, with a subroutine
    "D": "600 50 100 rmoveto 100 20 100 30 90 20 80 hflex -107 callsubr 50 60 10 70 -10 80 40 90 -30 60 20 flex1 endchar",
    "E": "560 40 700 rmoveto 60 5 70 -5 80 60 70 -5 80 hflex1 -107 callsubr "
         "-60 -5 -70 5 -80 0 -60 0 -70 -5 -80 5 50 flex endchar",
}
CODES = {32: "space", 65: "A", 66: "B", 67: "C", 68: "D", 69: "E", 0x416: "B", 0x1F600: "C"}
PAIRS = """
feature kern {
    pos A B -40;
    pos A C 25;
    pos [B C] [D E] -15;
} kern;
"""


def main(path):
    order = list(PROGRAMS)
    b = FontBuilder(1000, isTTF=False)
    b.setupGlyphOrder(order)
    b.setupCharacterMap(CODES)
    private = {"defaultWidthX": 0, "nominalWidthX": 0}
    b.setupCFF("NemiCurves", {"FullName": "Nemi Curves"}, {n: T2CharString(program=words(p)) for n, p in PROGRAMS.items()}, private)
    top = b.font["CFF "].cff.topDictIndex[0]
    from fontTools.cffLib import SubrsIndex
    top.Private.Subrs = SubrsIndex()
    top.Private.Subrs.append(T2CharString(program=words("-20 -110 rlineto return"), private=top.Private))
    b.setupHorizontalMetrics({n: (int(p.split()[0]), 20 * i) for i, (n, p) in enumerate(PROGRAMS.items())})
    b.setupHorizontalHeader(ascent=900, descent=-250, lineGap=40)
    b.setupNameTable({"familyName": "Nemi Curves \u042f", "styleName": "Regular"})
    b.setupOS2(sTypoAscender=800, sTypoDescender=-200, sTypoLineGap=90)
    b.setupPost()
    b.updateHead(created=0, modified=0)
    b.font.recalcTimestamp = False
    addOpenTypeFeaturesFromString(b.font, PAIRS)
    b.save(path)


def words(program):
    out, list_ = [], program.split()
    for i, w in enumerate(list_):
        if i and list_[i - 1] == "hintmask":
            out.append(bytes([int(w, 2)]))
        else:
            out.append(int(w) if w.lstrip("-").isdigit() else w)
    return out


main(sys.argv[1])

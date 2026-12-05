#!/usr/bin/env python3
"""Large glyph grid with baseline/cap guides: python3 grid.py font.ttf out.png CHARS"""
import sys
from PIL import Image, ImageDraw, ImageFont

font, out, chars = sys.argv[1], sys.argv[2], sys.argv[3]
size, cols = 220, 8
cw, ch = 300, 330
rows = (len(chars) + cols - 1) // cols
img = Image.new("RGB", (cols * cw, rows * ch), "white")
d = ImageDraw.Draw(img)
f = ImageFont.truetype(font, size)
asc = f.getmetrics()[0]
for i, c in enumerate(chars):
    x, y = (i % cols) * cw, (i // cols) * ch
    base = y + 40 + asc
    cap = base - 0.7 * size
    d.line((x, base, x + cw, base), fill=(235, 200, 190))
    d.line((x, cap, x + cw, cap), fill=(235, 200, 190))
    d.text((x + 20, y + 40), c, font=f, fill=(20, 18, 16))
img.save(out)

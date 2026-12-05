#!/usr/bin/env python3
"""Render proof sheets: python3 proof.py font.ttf out.png [ref_lat.ttf ref_cyr.ttf]"""
import sys
from PIL import Image, ImageDraw, ImageFont

font = sys.argv[1]
out = sys.argv[2]
refs = sys.argv[3:5]
lines = [
    (120, "AIVERSE"),
    (64, "ABCDEFGHIJKLM"),
    (64, "NOPQRSTUVWXYZ"),
    (64, "АБВГДЕЁЖЗИЙКЛМН"),
    (64, "ОПРСТУФХЦЧШЩЪЫЬЭЮЯ"),
    (64, "0123456789 .,:-!"),
    (44, "ЖЕЛЕЗО И ЗОЛОТО: КАЗАРМА ПОСТРОЕНА!"),
    (44, "GOLD 1250 / 3000, WAVE 7"),
]
W = 1800
H = sum(int(s * 1.45) for s, _ in lines) + 60
if refs:
    H += 120 * 2 + 80 + 64 * 2
img = Image.new("RGB", (W, H), "white")
d = ImageDraw.Draw(img)
y = 30
for size, text in lines:
    f = ImageFont.truetype(font, size)
    d.text((40, y), text, font=f, fill=(20, 18, 16))
    y += int(size * 1.45)
if refs:
    d.line((40, y, W - 40, y), fill=(200, 200, 200), width=2)
    y += 20
    ref = ImageFont.truetype(refs[0], 100)
    d.text((40, y), "AIVERSE", font=ref, fill=(150, 150, 150))
    d.text((900, y + 70), "Unbounded Bold (референс)", font=ImageFont.truetype(font, 30), fill=(150, 150, 150))
    y += 150
    d.text((40, y), "ЖЕЛЕЗО И ЗОЛОТО", font=ImageFont.truetype(refs[1], 64), fill=(150, 150, 150))
img.save(out)

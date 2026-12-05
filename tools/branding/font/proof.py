#!/usr/bin/env python3
"""Proof sheet of one or more font files: python3 proof.py out.png font.ttf [font2.ttf ...]"""
import sys
from PIL import Image, ImageDraw, ImageFont

out, fonts = sys.argv[1], sys.argv[2:]
LINES = [
    (110, "AIVERSE Железо"),
    (54, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"),
    (54, "abcdefghijklmnopqrstuvwxyz"),
    (54, "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"),
    (54, "абвгдеёжзийклмнопрстуфхцчшщъыьэюя"),
    (54, "0123456789 .,:;…!?¡¿-–—_()[]{}/\\|"),
    (54, "«»‹›\"'‘’“”„#%&@*+−=×÷~^°№$€₽·•←→↑↓"),
    (54, "ÀÁÂÃÄÅÇÈÉÊËÑÒÓÔÕÖÙÚÛÜßàáâãäåçèéêëñõöüÿ ЄєІіЇїҐґЎў"),
    (40, "Казарма построена! Золото: 1 250 / 3 000 (+15%)"),
    (40, "ГДЕ ТАК? Г.Д., «Тьма» — VAVATAR LT AY Wave 7"),
    (28, "Съешь же ещё этих мягких французских булок, да выпей чаю. The quick brown fox jumps over the lazy dog."),
]
W = 2300
H = sum(int(s * 1.35) for s, _ in LINES) * len(fonts) + 40 * len(fonts) + 20
img = Image.new("RGB", (W, H), (243, 239, 232))
d = ImageDraw.Draw(img)
y = 20
for fp in fonts:
    for size, text in LINES:
        d.text((30, y), text, font=ImageFont.truetype(fp, size), fill=(20, 18, 16))
        y += int(size * 1.35)
    d.line((30, y + 10, W - 30, y + 10), fill=(200, 190, 180), width=2)
    y += 40
img.save(out)

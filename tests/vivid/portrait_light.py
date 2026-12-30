"""Compare home-view exposure on fixed face patches. Requires Pillow.

Inputs are Nobody docs/ages.jpg, the unshadowed Chrome capture directory
and a fresh portrait_bench.cjs capture directory at the same viewport.
An optional fourth directory supplies identical ribbons with plain PBR.
This measures mean display brightness only, not overall resemblance.
"""
from pathlib import Path
import sys
from PIL import Image, ImageStat, ImageChops

# Approximate pupil midpoint and spacing in each framing, measured once.
SOURCE = {8: (166, 314, 116), 24: (548, 309, 129),
          58: (955, 308, 135), 90: (1340, 315, 132)}
# Positions in eye spacings from the pupil midpoint, positive Y down.
PATCHES = {"brow": (0, -.6), "left cheek": (-.64, .48),
           "right cheek": (.7, .48), "nose": (-.15, .55),
           "upper lip": (0, .90), "chin": (0, 1.49), "neck": (.18, 2.05)}


def sample(frame, anchor, patches=PATCHES):
    x, y, spacing = anchor
    values = {}
    for region, (u, v) in patches.items():
        cx, cy = x + u * spacing, y + v * spacing
        radius = .11 * spacing
        box = (round(cx-radius), round(cy-radius), round(cx+radius), round(cy+radius))
        values[region] = round(ImageStat.Stat(frame.crop(box)).mean[0], 1)
    return values


def compare_strands(plain, current):
    # Fixed 1x captures. Check the effect of replacing only the hair shader.
    regions = {"crown": (280, 82, 387, 115), "brow": (317, 217, 398, 240),
               "nose": (263, 298, 305, 330), "shirt": (300, 604, 359, 621),
               "chin": (259, 395, 362, 437)}
    brows = []
    for frame in ("age-8", "age-24", "age-58", "age-90", "key-active", "key-left-active"):
        old, new = (Image.open(folder / f"{frame}.png").convert("L")
                    for folder in (plain, current))
        assert old.size == new.size == (631, 631)
        diff = ImageChops.difference(old, new)
        changes = {key: ImageStat.Stat(diff.crop(box)).mean[0] for key, box in regions.items()}
        print(frame, "strand difference", {k: round(v, 2) for k, v in changes.items()})
        assert changes["nose"] == changes["shirt"] == 0
        assert changes["crown"] > 0 and changes["brow"] > 0
        if frame == "age-8":
            assert changes["chin"] == 0
        if frame == "age-58":
            assert changes["chin"] > 0
        if frame.startswith("key-"):
            brows.append(changes["brow"])
    assert abs(brows[0] - brows[1]) > 1, "brow response did not follow key rotation"


def compare(reference, baseline, current, plain=None):
    if plain is not None:
        compare_strands(plain, current)
    source = Image.open(reference).convert('L')
    assert source.size == (1600, 840)
    error = [0., 0.]
    for age, origin in SOURCE.items():
        target = sample(source, origin)
        frames = [Image.open(folder / f'age-{age}.png').convert('L')
                  for folder in (baseline, current)]
        assert all(im.size == (631, 631) for im in frames)
        anchor = (301, 262, 96 if age == 8 else 108)
        old, new = (sample(im, anchor) for im in frames)
        previous = sum(abs(old[r] - target[r]) for r in PATCHES)
        updated = sum(abs(new[r] - target[r]) for r in PATCHES)
        assert updated < previous, f'Exposure regressed at {age}'
        for region in PATCHES:
            print(age, region, 'source / previous / current', target[region], old[region], new[region])
            for i, actual in enumerate((old, new)):
                error[i] += abs(target[region] - actual[region])
    print('Mean absolute patch error', *(round(e / (len(SOURCE)*len(PATCHES)), 2) for e in error))
    for direction, sign in [('key-left-active', 1), ('key-active', -1)]:
        frame = Image.open(current / f'{direction}.png').convert('L')
        tone = sample(frame, (301, 262, 108))
        delta = tone['left cheek'] - tone['right cheek']
        print(direction, 'cheek difference', round(delta, 1))
        assert delta * sign > 0, 'Cheek lighting did not follow key direction'


if __name__ == '__main__':
    compare(*(Path(p) for p in sys.argv[1:]))

"""Compare identical home poses before and after the measured light change.

Use the reference ages.jpg and two sets of 1x portrait_bench captures.
The grid and the seven landmark patches were used for light calibration.
These luminance checks are not a perceptual match or identity score.
"""
from pathlib import Path
import sys
from PIL import Image, ImageStat
from portrait_light import SOURCE, PATCHES, sample


# Separate landmarks chosen after freezing the rig. Report all four ages,
# including any regressions. Use the same physical patch radius.
CHECKS = {"left eye": (-.5, 0), "right eye": (.5, 0), "jaw": (.55, 1.35),
          "lip": (-.11, 1.12), "temple": (1., -.3), "ear": (1.48, .21),
          "bridge": (-.05, .17), "hair": (.12, -1.43)}


def grid(frame, anchor):
    x, y, d = anchor
    result = []
    for row in range(18):
        v = -1.06 + row * .16
        for col in range(13):
            u = -.76 + col * .16
            # Keep a face ellipse, excluding the existing landmark centres.
            if ((u - .18) / .99) ** 2 + ((v - .17) / 1.82) ** 2 >= 1:
                continue
            if min((u-a)**2 + (v-b)**2 for a, b in PATCHES.values()) <= .045:
                continue
            rect = (round(x+d*(u-.067)), round(y+d*(v-.067)),
                    round(x+d*(u+.067)), round(y+d*(v+.067)))
            result.append(ImageStat.Stat(frame.crop(rect)).mean[0])
    return result


def compare(reference, previous, current):
    source = Image.open(reference).convert('L')
    assert source.size == (1600, 840)
    for label, probe in [('landmarks', lambda im, at: list(sample(im, at).values())),
                         ('grid', grid),
                         ('checks', lambda im, at: list(sample(im, at, CHECKS).values()))]:
        total = [0., 0.]
        for age, source_anchor in SOURCE.items():
            expected = probe(source, source_anchor)
            errors = []
            for folder in (previous, current):
                frame = Image.open(folder / f'age-{age}.png').convert('L')
                assert frame.size == (631, 631)
                actual = probe(frame, (301, 262, 96 if age == 8 else 108))
                assert len(actual) == len(expected)
                errors.append(sum(abs(a-b) for a, b in zip(expected, actual))/len(expected))
            print(label, len(expected), age, *(round(x, 3) for x in errors))
            if label != 'checks':
                assert errors[1] < errors[0], f'{label} exposure regressed at {age}'
            total = [t+e for t, e in zip(total, errors)]
        assert total[1] < total[0], f'{label} average regressed'
        print(label, 'mean error', *(round(t/len(SOURCE), 2) for t in total))


if __name__ == '__main__':
    compare(*(Path(p) for p in sys.argv[1:]))

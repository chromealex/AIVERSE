"""Compare groom changes on matched poses with and without source age rows."""
from pathlib import Path
import sys
from PIL import Image, ImageChops, ImageStat
from portrait_light import SOURCE


def box(anchor, u, v, r):
    x, y, d = anchor
    return tuple(round(t) for t in (x+d*(u-r), y+d*(v-r), x+d*(u+r), y+d*(v+r)))


def compare(previous, current, reference):
    source = Image.open(reference).convert('L') if reference else None
    errors = [0., 0.]
    for age in (8, 24, 58, 90):
        name = f'age-{age}.png' if source else f'{age}.ppm'
        a, b = [Image.open(folder/name).convert('RGB') for folder in (previous, current)]
        assert a.size == b.size
        if source:
            assert a.size in [(631, 631), (1262, 1262)]
            scale = a.width // 631
            anchor = (301*scale, 262*scale, (96 if age == 8 else 108)*scale)
        else:
            assert a.size == (1500, 920)
            anchor = (750, 425, 130 if age == 8 else 144)
        delta = ImageChops.difference(a, b)
        if source and age in (8, 24):
            # A second band of shadow below the active fringe creates a
            # luminance dip between two brighter areas of the forehead.
            start = 138 if age == 8 else 126
            rows = [ImageStat.Stat(b.crop(tuple(i*scale for i in
                    (272, y, 326, y+3))).convert('L')).mean[0]
                    for y in range(start, start+42, 3)]
            dip = max(min(max(rows[:i]), max(rows[i+1:])) - rows[i]
                      for i in range(1, len(rows)-1))
            print(name, 'secondary fringe dip', round(dip, 2))
            assert dip < 15, 'detached shadow below hairline'

        # Eye spacing fixes the sample scale as head size changes.
        if source:
            assert not delta.crop((0, 0, a.width//5, a.height//2)).getbbox()
        else:
            # Creator reports changing mesh statistics in its left pane.
            # Keep all differences in the viewport within the portrait.
            left, top, right, bottom = delta.crop((390, 0, a.width, a.height)).getbbox()
            assert 135 < left < right < 565 and 140 < top < bottom < 815
        for region, u, v, radius in [
                ('temple', 1.21 if source else .95, -.68, .14), ('left brow', -.5, -.33, .115),
                ('right brow', .5, -.33, .115), ('front', 0, -1.32, .16)]:
            rect = box(anchor, u, v, radius)
            change = ImageStat.Stat(delta.crop(rect)).rms[0]
            if region != 'front' or age < 58:
                assert change > 0, (name, region)
            values = [ImageStat.Stat(im.crop(rect).convert('L')).mean[0] for im in (a, b)]
            if source:
                target = ImageStat.Stat(source.crop(box(SOURCE[age], u, v, radius))).mean[0]
                for i, value in enumerate(values):
                    errors[i] += abs(value-target)
                values.append(target)
            print(name, region, 'delta', round(change, 2), 'luma', *(round(v, 2) for v in values))
    if source:
        print('Mean groom patch brightness error', *(round(e/16, 3) for e in errors))


if __name__ == '__main__':
    compare(Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3] if len(sys.argv)>3 else None)

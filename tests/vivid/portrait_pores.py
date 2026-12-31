"""Check skin changes on fixed home poses. Use two Chrome or Creator runs."""
from pathlib import Path
import sys
from PIL import Image, ImageChops, ImageStat, ImageFilter


def detail(frame):
    # Residual after removing low spatial frequencies. Report separately
    # from exposure so a simple shift in brightness cannot pass as relief.
    gray = frame.convert('L')
    blur = gray.filter(ImageFilter.GaussianBlur(1.25))
    return ImageStat.Stat(ImageChops.difference(gray, blur)).rms[0]


def reference_detail(reference, previous, current):
    # Compare like-sized patches at the same eye spacing. This includes
    # JPEG grain, shadows and creases. It is not a pore or identity score.
    from portrait_light import SOURCE
    source = Image.open(reference).convert('L')
    assert source.size == (1600, 840)
    errors = [0., 0.]
    for age, source_anchor in SOURCE.items():
        web = [Image.open(folder / f'age-{age}.png').convert('L') for folder in (previous, current)]
        assert all(im.size == (631, 631) for im in web)
        anchor = (301, 262, 96 if age == 8 else 108)
        for u, v in [(0, -.62), (.69, .47), (-.12, .48)]:
            def patch(im, at):
                x, y, d = at
                box = (x+d*(u-.135), y+d*(v-.135), x+d*(u+.135), y+d*(v+.135))
                return detail(im.crop(box).resize((29, 29), Image.Resampling.BICUBIC))
            expected = patch(source, source_anchor)
            actual = [patch(im, anchor) for im in web]
            for i, value in enumerate(actual):
                errors[i] += abs(value-expected)
            print('Source and web detail', age, u, v, *(round(x, 2) for x in [expected]+actual))
    print('Mean absolute detail difference', *(round(e/12, 3) for e in errors))
    assert errors[1] < errors[0]


def compare(previous, current, native=False):
    for age in (8, 24, 58, 90):
        name = f'{age}.ppm' if native else f'age-{age}.png'
        a, b = [Image.open(folder / name).convert('RGB') for folder in (previous, current)]
        assert a.size == b.size
        if native:
            assert a.size == (1500, 920)
            x, y, d = 750, 430, 130 if age == 8 else 144
        else:
            assert a.width in (631, 1262) and a.height == a.width
            scale = a.width // 631
            x, y, d = 301*scale, 262*scale, (96 if age == 8 else 108)*scale
        delta = ImageChops.difference(a, b)
        assert not delta.crop((0, 0, a.width//5, a.height//2)).getbbox()
        for region, u, v in [('forehead', 0, -.62), ('cheek', .69, .47), ('nose', -.12, .48)]:
            cx, cy = round(x+d*u), round(y+d*v)
            r = round(.135*d)
            box = (cx-r, cy-r, cx+r, cy+r)
            change = ImageStat.Stat(delta.crop(box)).rms[0]
            assert change > 0, (name, region)
            print(name, region, 'delta', round(change, 3), 'detail',
                  *(round(detail(im.crop(box)), 3) for im in (a, b)))


if __name__ == '__main__':
    if '--reference' in sys.argv:
        reference_detail(*(Path(p) for p in sys.argv[1:4]))
    else:
        compare(Path(sys.argv[1]), Path(sys.argv[2]), '--native' in sys.argv)

"""Compare measured eye changes on otherwise identical Chrome captures."""
from pathlib import Path
import sys
from PIL import Image, ImageChops


def creator(previous, current):
    # Creator --portrait --camera-distance .52 on the same Mac.
    for age in (8, 24, 58, 90):
        a, b = [Image.open(folder / f'{age}.ppm').convert('RGB')
                for folder in (previous, current)]
        assert a.size == b.size == (1500, 920)
        delta = ImageChops.difference(a, b)
        left, top, right, bottom = delta.getbbox()
        assert 630 <= left < 735 and 765 < right <= 870
        assert 395 <= top < bottom <= 455
        assert not delta.crop((735, top, 765, bottom)).getbbox()
        for start in (630, 765):
            core = delta.crop((start, top, start+105, bottom)).convert('L')
            assert core.getextrema()[1] > 80
        print('Creator cornea', age, left, top, right, bottom)


def compare(previous, current, old_native=None, new_native=None):
    if old_native is not None:
        creator(old_native, new_native)

    def pair(name):
        a, b = [Image.open(folder / (name + '.png')).convert('RGB')
                for folder in (previous, current)]
        assert a.size == b.size and a.width == a.height and a.width in (631, 1262)
        return a, b

    for age in (8, 24, 34, 58, 90):
        assert ImageChops.difference(*pair(f'blink-{age}')).getbbox() is None, age

    peaks = {}
    for name in ('age-8', 'age-24', 'age-34', 'age-58', 'age-90',
                 'gaze-left-active', 'gaze-active', 'key-left-active', 'key-active',
                 'blink-partial'):
        a, b = pair(name)
        scale = a.width // 631
        diff = ImageChops.difference(a, b)
        left, top, right, bottom = diff.getbbox()
        assert 220*scale <= left < right <= 380*scale, name
        assert 244*scale <= top < bottom <= 280*scale, name
        assert diff.crop((275*scale, top, 319*scale, bottom)).getbbox() is None, name
        peaks[name] = []
        for x in (221, 316):
            box = (x*scale, top, (x+64)*scale, bottom)
            gain = ImageChops.subtract(b.crop(box).convert('L'), a.crop(box).convert('L'))
            # Track the bright core independently of diffuse scleral changes.
            core = [(i % gain.width, v) for i, v in enumerate(gain.tobytes()) if v > 80]
            if name == 'blink-partial':
                assert not core, 'window visible through upper lid'
                continue
            assert core, (name, x)
            centre = sum(i*v for i, v in core)/sum(v for i, v in core)
            peaks[name].append(round(x + centre/scale, 2))
        print(scale, name, 'corneal highlights', peaks[name])
    for side in (0, 1):
        for control in ('key', 'gaze'):
            move = peaks[control+'-active'][side] - peaks[control+'-left-active'][side]
            assert move > 1, (control, side, move)
    print('Five closed-eye frames identical. Light and gaze move both highlights.')


if __name__ == '__main__':
    compare(*(Path(p) for p in sys.argv[1:]))

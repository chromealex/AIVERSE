"""Check three measured portrait sculpts in Creator or the HTML5 benchmark."""
from pathlib import Path
import sys
from PIL import Image, ImageChops, ImageStat


def compare(folder, native=False):
    for age in (8, 24, 58, 90):
        images = []
        for name in ('age', 'roman', 'miron'):
            if native:
                base = 'hairflow-native-frames' if name == 'age' else 'sculpt-native-'+name
                path = folder / base / f'{age}.ppm'
            else:
                path = folder / f'{name}-{age}.png'
            images.append(Image.open(path).convert('RGB'))
        original, roman, miron = images
        assert original.size == roman.size == miron.size
        if native:
            assert original.size == (1500, 920)
            x, y, d = 750, 425, 130 if age == 8 else 144
        else:
            assert original.size in [(631, 631), (1262, 1262)]
            scale = original.width//631
            x, y, d = 301*scale, 262*scale, (96 if age == 8 else 108)*scale

        def patch(delta, u, v, r):
            rect = tuple(round(i) for i in
                         (x+d*(u-r), y+d*(v-r), x+d*(u+r), y+d*(v+r)))
            return ImageStat.Stat(delta.crop(rect)).rms[0]

        for a, b in [(original, roman), (original, miron), (roman, miron)]:
            delta = ImageChops.difference(a, b)
            # Exclude Creator controls. Jaw shadows can move on the
            # shirt, but the hair above the brows must stay fixed.
            start = 390 if native else 0
            bounds = delta.crop((start, 0, a.width, a.height)).getbbox()
            assert bounds and bounds[1] > y-.95*d, (age, bounds)
            nose = patch(delta, 0 if native else -.15, .55, .16)
            cheek = patch(delta, .68, .68, .19)
            chin = patch(delta, 0 if native else -.13, 1.48, .27)
            assert min(nose, cheek, chin) > 1, (age, nose, cheek, chin)
            print('Sculpt comparison', age, 'nose cheek chin',
                  *(round(value, 2) for value in (nose, cheek, chin)))


if __name__ == '__main__':
    compare(Path(sys.argv[1]), '--native' in sys.argv)

"""Compare the same Studio viewport before and after fine-hair sampling."""
from pathlib import Path
import sys
from PIL import Image, ImageChops, ImageFilter, ImageStat

# Native linked Studio test at 1280x800. Coordinates are in the viewport.
regions = {'studio': (99, 119, 211, 136), 'iris': (109, 127, 205, 146),
           'omar': (112, 132, 203, 150)}


def frame(root, name):
    image = Image.open(Path(root) / name / 'first.png')
    assert image.size == (1280, 800)
    return image.crop((272, 160, 614, 522)).convert('L')


def residual(image, box):
    # Dark subpixel hits stand out from their local median. Keep the
    # positive tail to avoid counting the bright surrounds twice.
    median = image.filter(ImageFilter.MedianFilter(3))
    return ImageStat.Stat(ImageChops.subtract(median, image).crop(box)).rms[0]


def check(before, after, name):
    a, b = frame(before, name), frame(after, name)
    boxes = {'brows': regions[name]}
    if name == 'studio':
        boxes['beard'] = (115, 222, 187, 246)
    for label, box in boxes.items():
        old, new = residual(a, box), residual(b, box)
        print(f'{name} {label} dark residual RMS {old:.2f} -> {new:.2f}', flush=True)
        assert old > 1 and new < old * .85, f'{name} {label} isolated hits not reduced'
    for label, box in [('forehead', (140, 89, 180, 112)), ('cheek', (180, 166, 207, 190))]:
        old, new = [ImageStat.Stat(im.crop(box)).mean[0] for im in (a, b)]
        assert old > 50 and abs(new - old) < 16, f'{name} {label} changed exposure'
        print(f'{name} {label} mean {old:.2f} -> {new:.2f}', flush=True)


if __name__ == '__main__':
    for actor in sys.argv[3:] or regions:
        check(sys.argv[1], sys.argv[2], actor)

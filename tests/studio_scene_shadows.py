"""Compare a horizontal lit-to-shadow transect in two aligned Scene captures."""
import argparse
from statistics import mean

from PIL import Image


def profile(path, x, y, width):
    with Image.open(path) as image:
        if not (0 <= x and x + width <= image.width and 0 <= y < image.height):
            raise ValueError("Probe outside the frame")
        row = image.crop((x, y, x + width, y + 1)).convert("L")
        return image.size, [row.getpixel((i, 0)) for i in range(width)]


def compare(off, on, x, y, width):
    if width < 24:
        raise ValueError("Include lit and shaded controls on either side of the edge")
    size, a = profile(off, x, y, width)
    other, b = profile(on, x, y, width)
    if size != other:
        raise ValueError("Capture dimensions differ")
    delta = [u - v for u, v in zip(a, b)]
    n = width // 5
    lit, shade = mean(delta[:n]), mean(delta[-n:])
    if abs(lit) > 5 or shade < 25:
        raise AssertionError(f"Expected unchanged light and a cast shadow, got {lit=}, {shade=}")
    edge = [i for i, v in enumerate(delta) if .1 * shade < v < .9 * shade]
    if len(edge) < 4 or max(edge) - min(edge) > width * .75:
        raise AssertionError(f"Missing or dispersed penumbra: {edge}")
    print(f"lit delta {lit:.1f}, shaded delta {shade:.1f}, intermediate pixels {len(edge)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("off")
    parser.add_argument("on")
    for key in ("x", "y", "width"):
        parser.add_argument(key, type=int)
    compare(**vars(parser.parse_args()))

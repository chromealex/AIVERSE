"""Compare colour on fixed DPR2 face probes against the four Nobody portraits.

The seven landmarks, eight check points and calibration grid share
portrait_light and portrait_balance coordinates. This is a display RGB
error. Identity, movement and perceived similarity need visual review.
"""
from pathlib import Path
import sys
import numpy as np
from PIL import Image
from portrait_balance import CHECKS, grid
from portrait_light import PATCHES, SOURCE, sample


def measure(image, anchor):
    def probes(channel):
        return [list(sample(channel, anchor, locations).values())
                for locations in (PATCHES, CHECKS)] + [grid(channel, anchor)]

    channels = [probes(c) for c in image.convert('RGB').split()]
    return [np.asarray(p).T for p in zip(*channels)]


def compare(reference, before, after):
    scores = []
    with Image.open(reference) as source:
        assert source.size == (1600, 840)
        for age, at in SOURCE.items():
            ref = measure(source, at)
            values = []
            for folder in (before, after):
                with Image.open(folder / f'age-{age}.png') as frame:
                    assert frame.size == (1262, 1262)
                    rgb = measure(frame, (602, 524, 192 if age == 8 else 216))
                    values.append([np.abs(a-b).mean() for a, b in zip(rgb, ref)])
            scores.append(values)
            print(age, 'RGB mean absolute error, landmarks / checks / grid',
                  np.round(values, 2).tolist())
    means = np.mean(scores, axis=0)
    print('Four-age mean', np.round(means, 2).tolist())
    assert np.all(means[1] < means[0])


if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))

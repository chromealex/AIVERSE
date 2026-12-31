"""Measure frontal skin and upper-lid changes at the fixed portrait framing."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image


def verify(actor, baseline, current):
    eye = .38 if actor == 'nobody' else .406
    for age in (8, 24, 34, 58, 90):
        a, b = [np.asarray(Image.open(folder/f'age-{age}.png').convert('RGB'), dtype=float)
                for folder in (baseline, current)]
        h, w, _ = a.shape
        def region(x, y, rx=.02, ry=.012):
            return np.s_[int(h*(y-ry)):int(h*(y+ry)), int(w*(x-rx)):int(w*(x+rx))]
        # Screen-space luma, in 8-bit levels. Keep the two eye patches
        # separate so a single bright specular highlight cannot hide a dark lid.
        luma = np.array([.2126, .7152, .0722])
        delta = (b-a)@luma
        brows = [delta[region(x, eye)].mean() for x in (.384, .548)]
        forehead = delta[region(.43, .285, .065, .044)].mean()
        print(age, 'upper lids', np.round(brows, 2), 'forehead', round(float(forehead), 2))
        assert np.array_equal(a[:h//8, :w//8], b[:h//8, :w//8])
        assert min(brows) > 1 and max(brows) < 30
        assert abs(forehead) < 12
        assert np.mean(np.max(b, axis=2) >= 254) < .001
    print('PASS portrait key', actor)


if __name__ == '__main__':
    verify(sys.argv[1], *map(Path, sys.argv[2:]))

"""Bound the change to both eye openings and follow them through a blink."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

old, new = map(Path, sys.argv[1:])


def delta(name):
    def read(folder):
        with Image.open(folder/(name+'.png')) as im:
            return np.asarray(im.convert('RGB'), dtype=np.int16)
    d = read(new)-read(old)
    h, w = d.shape[:2]
    region = np.max(abs(d), axis=2) > 1
    y, x = np.where(region)
    assert np.all((y > h*.36) & (y < h*.49)), name
    left = (x > w*.315) & (x < w*.465)
    right = (x > w*.485) & (x < w*.65)
    assert np.all(left | right), name
    print(name, 'changed pixels', left.sum(), right.sum(),
          'mean shift', round(float(d[region].mean()), 2) if len(y) else 0)
    return np.array([left.sum(), right.sum()])


for age in (8, 24, 34, 58, 90):
    opened = delta('age-'+str(age))
    assert np.all(opened > 80)
    closed = delta('blink-'+str(age))
    assert np.all(closed < .10*opened)
    if age == 34:
        partial = delta('blink-partial')
        assert np.all(partial > closed) and np.all(partial < opened)
for name in ('key-left-active', 'key-active', 'gaze-left-active', 'gaze-active'):
    assert np.all(delta(name) > 50)
print('PASS eye aperture and isolation')

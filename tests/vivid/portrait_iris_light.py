"""Compare Renderer3D portraits with and without iris transmission."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image


def compare(root, actor, pose):
    def read(stage):
        path = root/f'{actor}-{stage}-check'/f'{pose}.png'
        with Image.open(path) as frame:
            return np.array(frame.convert('RGB'), dtype=np.int16)

    old, new = read('fibreaa'), read('irislight')
    diff = new-old
    mask = np.max(np.abs(diff), axis=2) > 0
    h, w = mask.shape
    y, x = np.where(mask)
    closed = pose.startswith('blink-') and pose != 'blink-partial'
    if closed:
        print(actor, pose, 'changed behind lids', len(x))
        assert not len(x), 'iris visible through closed lids'
        return
    assert len(x) > 0, 'no iris response'
    shift = diff[mask].mean(axis=0)
    print(actor, pose, 'pixels', len(x), 'bounds', np.round(
          [x.min()/w, x.max()/w, y.min()/h, y.max()/h], 3),
          'mean RGB change', shift.round(2))
    assert .30 < x.min()/w < .50 < x.max()/w < .70
    assert .32 < y.min()/h and y.max()/h < .53
    assert len(x) < .01*w*h
    if pose == 'age-24':
        assert (shift < 0).all(), 'missing young-adult attenuation'


if __name__ == '__main__':
    root = Path(sys.argv[1])
    for actor in sys.argv[2:]:
        for age in (8, 24, 34, 58, 90):
            for state in ('age', 'blink'):
                compare(root, actor, f'{state}-{age}')
        compare(root, actor, 'blink-partial')
        print('PASS iris transmission', actor)

"""Compare static portrait fixation to the previous camera-tracking frames."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image


def compare(root, actor, pose):
    def read(stage):
        path = root/f'{actor}-{stage}-check'/f'{pose}.png'
        with Image.open(path) as frame:
            return np.array(frame.convert('RGB'), dtype=np.int16)

    old, new = read('irislight'), read('fixation')
    diff = new-old
    y, x = np.where(np.max(np.abs(diff), axis=2) > 0)
    h, w = diff.shape[:2]
    if pose.startswith('blink-') and pose != 'blink-partial':
        # Moving the underlying globe also changes the shadow geometry.
        # Report raw changes and allow one 8-bit step near the sockets.
        peak = int(np.abs(diff).max())
        print(actor, pose, 'closed pixels', len(x), 'peak', peak)
        assert peak <= 1, 'visible eye movement through closed lids'
        if len(x):
            assert .30 < x.min()/w and x.max()/w < .70
            assert .30 < y.min()/h and y.max()/h < .55
        return
    assert len(x) and .30 < x.min()/w < .50 < x.max()/w < .70
    assert .32 < y.min()/h and y.max()/h < .53
    assert len(x) < .02*w*h
    # Match the moving texture in each socket. Exclude the static skin
    # by scoring only pixels that changed significantly in this pair.
    shifts = []
    for side in (-1, 1):
        region = ((x-w*.5)*side > 0) & (np.max(np.abs(diff[y, x]), axis=1) > 12)
        i, j = y[region], x[region]
        assert len(i) > 10
        span = int(.018*w)
        distances = range(-span, span+1)
        scores = [np.mean(np.abs(old[i, j]-new[i, j+d])) for d in distances]
        shifts.append(distances[int(np.argmin(scores))])
    print(actor, pose, 'pixels', len(x), 'horizontal displacement', shifts, 'width', w)
    if pose.startswith('age-'):
        assert max(shifts) < 0, 'expected both eyes to move away from the camera'


if __name__ == '__main__':
    root = Path(sys.argv[1])
    for actor in sys.argv[2:]:
        for age in (8, 24, 34, 58, 90):
            for state in ('age', 'blink'):
                compare(root, actor, f'{state}-{age}')
        compare(root, actor, 'blink-partial')
        print('PASS portrait fixation', actor)

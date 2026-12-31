"""Compare live portrait lighting with the previous RGB render, plus a rig isolation run."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

previous, current = map(Path, sys.argv[1:3])
isolated = Path(sys.argv[3]) if len(sys.argv) == 4 else None


def read(folder, name):
    with Image.open(folder/(name+'.png')) as im:
        return np.asarray(im.convert('L'), dtype=np.float32)


def patch(image, top, bottom, left, right):
    h, w = image.shape
    return image[round(h*top):round(h*bottom), round(w*left):round(w*right)]


def forehead(x):
    return patch(x, .245, .315, .412, .56)


def lids(x):
    return patch(x, .358, .438, .36, .59)


for age in (8, 24, 58, 90):
    name = 'age-'+str(age)
    a, b = read(previous, name), read(current, name)
    assert a.shape == b.shape
    assert np.array_equal(a[:30], b[:30])
    peak, new_peak = forehead(a).max(), forehead(b).max()
    eye_delta = (lids(b)-lids(a)).mean()
    cheek_delta = patch(b-a, .456, .50, .56, .655).mean()
    print(age, 'forehead peaks', peak, new_peak, 'lid and cheek mean shifts',
          round(float(eye_delta), 2), round(float(cheek_delta), 2))
    assert abs(eye_delta) < 15 and abs(cheek_delta) < 20
    assert np.count_nonzero(abs(b-a) > 3) > .02*a.size
    if isolated:
        # Same lighting and camera as the previous build. Only the
        # material differs. Check peaks separately from exposure.
        oil = read(isolated, name)
        print(age, 'material alone', forehead(oil).max())
        assert forehead(oil).max() < peak and new_peak < peak
        assert abs(forehead(oil-a).mean()) < 2
        assert abs(lids(oil-a).mean()) < 2
        assert np.array_equal(a[-20:], oil[-20:])

for name in ('key-left-active', 'key-active', 'orbit--40', 'orbit-40'):
    a, b = read(previous, name), read(current, name)
    assert np.count_nonzero(abs(a-b) > 2) > .01*a.size
    assert np.array_equal(a[:30], b[:30])
print('PASS skin reflection and studio orbit')

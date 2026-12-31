"""Check that scalp transmission affects direct light without changing geometry."""
from pathlib import Path
import filecmp
import sys

import numpy as np
from PIL import Image

before, after, baseline, current = map(Path, sys.argv[1:])
atlas, = [f for f in before.rglob('*pigment.png')]
files = {p.relative_to(before) for p in before.rglob('*') if p.is_file()}
assert files == {p.relative_to(after) for p in after.rglob('*') if p.is_file()}
for name in files:
    if before/name != atlas:
        assert filecmp.cmp(before/name, after/name, shallow=False), name
old = np.asarray(Image.open(atlas))
new = np.asarray(Image.open(after/atlas.relative_to(before)))
assert np.array_equal(old, new[:, :, :3])
alpha = new[:, :, 3]
tiles = alpha.reshape(2, len(alpha)//2, 2, -1).transpose(0, 2, 1, 3)
coverage = (tiles < 255).mean(axis=(2, 3))
print('root coverage', coverage.flatten())
assert np.all((coverage > .01) & (coverage < .5))
assert coverage[0, 1] > coverage[1, 1]


def delta(name):
    def rgb(folder):
        return np.asarray(Image.open(folder/(name+'.png')).convert('RGB'), dtype=np.int16)
    change = rgb(baseline)-rgb(current)
    h, w = change.shape[:2]
    top = change[:int(.35*h)]
    # The temple continues down the sideburn in the measured head.
    # Check the whole jaw and neck, plus the centre through both eyes.
    low = np.concatenate((change[int(.65*h):].ravel(),
                          change[int(.4*h):int(.65*h), int(.39*w):int(.61*w)].ravel()))
    print(name, 'changed', np.count_nonzero(top > 1), 'peak', top.max(),
          'lighter', np.count_nonzero(top < -1), 'lower face', np.count_nonzero(abs(low) > 1))
    assert top.max() >= 2 and np.count_nonzero(top > 1) > 30, name
    assert np.count_nonzero(top < -1) < 10, name
    assert np.count_nonzero(abs(low) > 1) == 0, name
    return top


for age in (8, 24, 58, 90):
    delta('age-'+str(age))
a, b = map(delta, ('key-active', 'key-left-active'))
assert np.count_nonzero(abs(a-b) > 1) > 50
print('PASS scalp response', np.count_nonzero(abs(a-b) > 1))

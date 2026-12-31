"""Compare expression aperture against the same poses before AU5/6/7 coupling."""
import sys
from pathlib import Path
import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter


def shift(before, after, x, y):
    # Align the vertical gradient across the upper rim. Smooth along the
    # rim to suppress stationary skin detail. Exclude most of the iris.
    def strip(image, offset):
        crop = image[y-29+offset:y+offset, x-36:x+36]
        return np.diff(gaussian_filter(crop,(1,4)),axis=0)
    ref = strip(before, 0)
    def score(i):
        current = strip(after, i)
        return (ref*current).sum()/np.sqrt((ref**2).sum()*(current**2).sum())
    return max(range(-11, 12), key=score)


def check(root, actor, age):
    def load(variant, expression):
        with Image.open(root/actor/variant/f'{age}-{expression}.png') as im:
            assert im.size == (1262,1262)
            return np.asarray(im.convert('L'),dtype=float)
    rest = load('motion','rest')
    assert np.array_equal(rest, load('squint','rest'))
    assert np.array_equal(rest, load('squint','reset'))
    centers = []
    for x in (414,610):
        region = rest[480:595,x:x+154]
        dy, dx = np.unravel_index(region.argmin(), region.shape)
        centers.append((int(x+dx),int(480+dy)))
    for pose in ('smile','anger','surprise'):
        before, after = load('motion',pose), load('squint',pose)
        offsets = [shift(before,after,x,y) for x,y in centers]
        direction = -1 if pose=='surprise' else 1
        assert all(1 <= direction*i <= 8 for i in offsets), (actor,age,pose,offsets)
        assert abs(offsets[0]-offsets[1]) <= 3, (actor,age,pose,offsets)
        # Tiny cheek lighting differences are visible below the eye socket.
        change = abs(before[665:]-after[665:])
        assert change.max() <= 2 and np.count_nonzero(change) < .001*change.size, 'lower face shading changed'
        assert np.array_equal(before[690:900,450:705], after[690:900,450:705]), 'mouth changed'
        print('PASS bilateral lid travel',actor,age,pose,offsets,flush=True)
    if age==34:
        for pose in ('rest','smile','surprise'):
            filename = 'closed-'+pose+'.png'
            assert (root/actor/'motion'/filename).read_bytes() == (root/actor/'squint'/filename).read_bytes()
        print('PASS full closure unchanged',actor,flush=True)


for character in sys.argv[2:]:
    for years in (8,34,90):
        check(Path(sys.argv[1]),character,years)

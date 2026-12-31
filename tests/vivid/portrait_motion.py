"""Track brows and lip and chin detail on the fixed 1262px portrait camera."""
import sys
from pathlib import Path
from PIL import Image
import numpy as np
from scipy.ndimage import gaussian_filter
from scipy.signal import correlate


def displacement(ref, image, x, y, w=75, h=46):
    # Local zero-mean normalized correlation, allowing a 30px pull.
    a = ref[y:y+h, x:x+w].copy()
    a -= a.mean()
    b = image[y-30:y+h+30, x-30:x+w+30]
    ones = np.ones_like(a)
    energy = correlate(b*b, ones, mode='valid') - correlate(b, ones, mode='valid')**2/a.size
    corr = correlate(b, a, mode='valid') / np.sqrt(np.maximum(energy, 1e-8)*(a*a).sum())
    row, col = np.unravel_index(corr.argmax(), corr.shape)
    return int(col)-30, int(row)-30, round(float(corr[row, col]), 2)


def compare(root, actor, age):
    def load(pose):
        with Image.open(root / actor / 'motion' / f'{age}-{pose}.png') as frame:
            assert frame.size == (1262, 1262)
            return np.array(frame.convert('L'), dtype=float)
    raw = load('rest')
    assert np.array_equal(raw,load('reset'))
    def details(x):
        return gaussian_filter(x,1)-gaussian_filter(x,5)
    neutral = details(raw)
    # Search for the dark lip seam on a narrow column below the nose.
    column = raw[666:822,554:588].mean(axis=1)
    mouth = 666 + int(np.argmin(gaussian_filter(column,2)-gaussian_filter(column,14)))
    for pose in ['smile','anger','surprise']:
        current = details(load(pose))
        left, right = [displacement(neutral,current,x,425) for x in (455,660)]
        if pose == 'smile':
            a, b = [displacement(neutral,current,x,mouth-20) for x in (462,616)]
            assert a[0] < -1 and b[0] > 1 and max(a[1],b[1]) < -3, (actor,age,a,b)
            assert min(a[2],b[2]) > .30, (actor,age,a,b)
            print(actor, age, 'lip corners', a, b)
        elif pose == 'anger':
            assert min(left[1],right[1]) > 1, (actor,age,left,right)
            print(actor, age, 'lowered brows', left, right)
        else:
            chin = displacement(neutral,current,545,775)
            assert max(left[1],right[1]) < -2, (actor,age,left,right)
            assert chin[1] > 5 and chin[2] > .65, (actor,age,chin)
            print(actor, age, 'raised brows and lower face', left, right, chin)
    print('PASS measured expression motion',actor,age)


if __name__ == '__main__':
    for actor in sys.argv[2:]:
        for age in [8,34,90]:
            compare(Path(sys.argv[1]),actor,age)

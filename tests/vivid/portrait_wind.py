"""Compare stable dry renders under opposite signed crosswinds."""
from pathlib import Path
import sys
import numpy as np
from PIL import Image


def verify(root, actor, age):
    def load(name):
        with Image.open(root / actor / 'wind' / f'{age}-{name}.png') as image:
            return np.array(image.convert('RGB'), dtype=np.int16)

    still, left, right, reset = map(load, ('still', 'left', 'right', 'reset'))
    assert np.array_equal(still, reset), (actor, age, 'reset')
    height, width = still.shape[:2]
    scalp = np.s_[height // 16:height * 26 // 100, width * 29 // 100:width * 75 // 100]
    counts = []
    for a, b in ((still, left), (still, right), (left, right)):
        diff = np.abs(a[scalp] - b[scalp]).max(axis=2)
        counts.append(int((diff >= 4).sum()))
    assert min(counts) > 100, (actor, age, counts)
    print('PASS scalp wind', actor, age, 'still-left still-right left-right', *counts)


if __name__ == '__main__':
    for character in sys.argv[2:] or ['nobody', 'iris', 'omar']:
        for years in (34, 8, 90):
            verify(Path(sys.argv[1]), character, years)

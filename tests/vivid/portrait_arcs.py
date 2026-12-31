"""Check facial crease locations in full-size home-camera renders."""
from pathlib import Path
import sys
import numpy as np
from PIL import Image


def verify(root, actor, age, stage):
    def read(name):
        with Image.open(root / actor / stage / f'{age}-{name}.png') as frame:
            return np.array(frame.convert('RGB'), dtype=np.int16)

    still = read('rest')
    assert np.array_equal(still, read('reset')), (actor, age, 'reset')
    height, width = still.shape[:2]
    for pose, expected in [('smile', (False, True, True)),
                           ('anger', (True, True, True)),
                           ('surprise', (True, False, False))]:
        delta = np.abs(read(pose) - still).max(axis=2)
        y, x = np.where(delta >= 2)
        assert len(y) > 100, (actor, age, pose, 'missing crease')
        assert x.min() > .27 * width and x.max() < .68 * width, (actor, age, pose, 'side')
        assert y.min() > .16 * height and y.max() < .68 * height, (actor, age, pose, 'vertical')
        bands = np.histogram(y / height, bins=[0, .35, .50, 1])[0]
        print(actor, age, pose, 'brow lid mouth', *bands)
        for count, active in zip(bands, expected):
            assert (count > 50 if active else count == 0), (actor, age, pose, bands)
    print('PASS facial crease regions', actor, age)


if __name__ == '__main__':
    root = Path(sys.argv[1])
    for actor in sys.argv[2:]:
        for age in (8, 34, 90):
            verify(root, actor, age, 'arcs')

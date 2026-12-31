"""Compare the studio-lit age atlas, upper lid response and reflected window."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image


def read(folder, age):
    with Image.open(folder/f'age-{age}.png') as image:
        return np.asarray(image.convert('RGB'), dtype=np.int16)


def verify(baseline, contact, current):
    for age in (8, 24, 58, 90):
        before, lid, after = [read(folder, age) for folder in (baseline, contact, current)]
        h, w, _ = before.shape
        y, x = np.where(np.max(np.abs(lid-before), axis=2)>1)
        assert np.all((x>.34*w) & (x<.62*w) & (y>.38*h) & (y<.46*h))
        dy, dx = np.where(np.max(np.abs(after-lid), axis=2)>1)
        # Compare only the extra pane modulation with the contact pass.
        # Nobody's neutral 58 profile has zero pane modulation.
        if age == 58:
            assert not len(dx)
        else:
            assert np.all((dy>.39*h) & (dy<.43*h))
            assert np.all(((dx>.37*w) & (dx<.42*w)) | ((dx>.53*w) & (dx<.58*w)))
        for left in (True, False):
            eye = (x < .465*w) == left
            assert eye.sum() > .0003*w*h
            rows = y[eye]
            high = rows < .5*(rows.max()+rows.min())
            shift = (lid-before)[rows, x[eye]]
            upper, lower = shift[high].mean(), shift[~high].mean()
            assert upper < lower-1 and lower < 0
            assert shift[:,2].mean() < shift[:,0].mean()
            count = 0
            if age != 58:
                changed = (dx < .465*w) == left
                count = changed.sum()
                assert count > 10
                old = lid[dy[changed],dx[changed]]
                new = after[dy[changed],dx[changed]]
                assert new.mean() < old.mean()-1 and new.max()>60
            print(age, 'left' if left else 'right', 'upper/lower RGB shift',
                  round(upper,2), round(lower,2), 'pane pixels', count)
    print('PASS coloured lid falloff and filtered corneal reflection')


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

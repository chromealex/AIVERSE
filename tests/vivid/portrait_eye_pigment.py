"""Compare the neutral Nobody eye export at fixed studio light and camera."""
from pathlib import Path
import re
import sys

import numpy as np
from PIL import Image


def packaged(folder):
    script = (folder/'portrait.js').read_text()
    data = memoryview((folder/'portrait.data').read_bytes())
    return {name: data[int(start):int(end)] for name, start, end in
            re.findall(r'filename:"/([^"]+)",start:(\d+),end:(\d+)', script)}


def verify(baseline, candidate, live, frames):
    a, b = packaged(baseline), packaged(candidate)
    eyes = {'LeftEye.png', 'RightEye.png'}
    assert a.keys() == b.keys() and 'head.bin' in b
    assert {k for k in b if a[k] != b[k]} == eyes
    assert b['LeftEye.png'] != b['RightEye.png']
    for name in eyes:
        assert b[name] == (live/name).read_bytes()
    print('PASS two distinct exported eye maps, all other packaged assets unchanged')
    for age in (8, 24, 58, 90):
        before, after = [np.asarray(Image.open(p/f'age-{age}.png').convert('RGB'), dtype=np.int16)
                         for p in (baseline, frames)]
        h, w, _ = before.shape
        delta = after-before
        y, x = np.where(np.max(np.abs(delta), axis=2) > 1)
        assert len(x) and np.all((x > .34*w) & (x < .62*w) & (y > .38*h) & (y < .46*h))
        for eye, mask in [('left', x < .465*w), ('right', x >= .465*w)]:
            assert mask.sum() > .0004*w*h
            luma = delta[y[mask], x[mask]] @ [.2126, .7152, .0722]
            print(age, eye, 'pixels', mask.sum(), 'mean luminance change', round(luma.mean(), 2))
            assert -45 < luma.mean() < -2
    print('PASS bilateral shading changes confined to the eyes at four ages')


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

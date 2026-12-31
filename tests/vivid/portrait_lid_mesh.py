"""Check the measured lid export and the DPR2 portrait benchmark."""
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image


def verify(asset, before, after):
    doc = json.loads((asset / 'head.gltf').read_bytes())
    head, groom = doc['meshes']
    assert doc['nodes'][0]['children'] == [1]
    assert groom['extras']['targetNames'] == head['extras']['targetNames'][:3]
    assert [doc['materials'][p['material']]['name'] for p in groom['primitives']] == [
        'VIVID_AGE_Chestnut', 'VIVID_AGE_Ash']
    texels = 0
    for mesh in (head, groom):
        for part in mesh['primitives']:
            count = doc['accessors'][part['attributes']['POSITION']]['count']
            assert len(part['targets']) == len(mesh['extras']['targetNames'])
            for target in part['targets']:
                assert all(doc['accessors'][a]['count'] == count for a in target.values())
                texels += count * 2
    assert texels <= 2**24
    skin = head['primitives'][0]
    assert doc['accessors'][skin['attributes']['POSITION']]['count'] == 165855 + 167427
    for target in skin['targets'][3:]:
        assert doc['accessors'][target['POSITION']]['sparse']['count'] > 167427
    print('PASS lid topology and age-only groom, morph texels', texels)

    def image(folder, name):
        with Image.open(folder / (name + '.png')) as frame:
            return np.asarray(frame.convert('L'), dtype=float)

    def ridge(a):
        h, w = a.shape
        band = a[round(.373*h):round(.411*h), round(.524*w):round(.591*w)]
        return np.abs(np.diff(band, axis=0)).max(axis=0).mean()

    for age in (8, 24, 34, 58, 90):
        name = f'age-{age}'
        a, b = image(before, name), image(after, name)
        assert np.mean(np.abs(a-b)) < .1
        assert np.mean(np.abs(b-image(after, f'blink-{age}'))) > .01
    for name in ('blink-partial', 'blink-34'):
        a, b = image(before, name), image(after, name)
        assert a.shape == b.shape == (1262, 1262)
        assert np.mean(np.abs(a-b)) < .1 and ridge(b) < .9*ridge(a)
        print('PASS upper lid gradient', name, round(ridge(a), 2), round(ridge(b), 2))


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

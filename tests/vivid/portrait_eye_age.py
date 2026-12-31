"""Check the tagged eye layout, catalog transfer and rendered age response."""
from io import BytesIO
import json
from pathlib import Path
import sys
import tempfile

import numpy as np
from PIL import Image

from portrait_eye_pigment import packaged

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_eyes import bake


def check_maps(doc):
    images = {item['uri']: item.get('name') for item in doc['images']}
    for side in ('LeftEye', 'RightEye'):
        name = side+'.png'
        assert images[name] == 'VIVID_AGE_'+side


def transfer(live, pack):
    with tempfile.TemporaryDirectory(dir='build') as root:
        dest = Path(root)/'out'
        bake(live, pack, dest)
        path, = dest.glob('VividHeads/*/*-short.gltf')
        check_maps(json.loads(path.read_bytes()))
        for name in ('LeftEye.png', 'RightEye.png'):
            assert (path.parent/name).read_bytes() == (live/name).read_bytes()
        actor = path.stem.split('-')[0]
        before, after = [json.loads((d/'looks'/(actor+'.json')).read_bytes())['values']
                         for d in (pack, dest)]
        tint = [before['eyes.iris'+k] for k in 'RGB']
        assert tint == [after['eyes.iris'+k] for k in 'RGB']
        print('PASS eye atlas and iris tint transfer', actor)
        return tint


def verify(live, baseline, current, frames, iris, omar):
    assert transfer(live, iris) != transfer(live, omar)
    a, b = packaged(baseline), packaged(current)
    assert a.keys() == b.keys()
    assert {k for k in a if a[k] != b[k]} == {'portrait.gltf', 'LeftEye.png', 'RightEye.png'}
    doc = json.loads(bytes(b['portrait.gltf']))
    check_maps(doc)
    for image in doc['images']:
        if image['uri'] in ('LeftEye.png', 'RightEye.png'):
            del image['name']
    assert doc == json.loads(bytes(a['portrait.gltf']))
    for name in ('LeftEye.png', 'RightEye.png'):
        assert b[name] == (live/name).read_bytes()
        atlas = np.asarray(Image.open(live/name))
        assert atlas.shape == (1024, 1024, 3)
        assert np.array_equal(atlas[512:, :512], np.asarray(Image.open(BytesIO(a[name]))))
    for age in (8, 24, 58, 90):
        before, after = [np.asarray(Image.open(p/f'age-{age}.png').convert('RGB'), dtype=np.int16)
                         for p in (baseline, frames)]
        h, w, _ = before.shape
        y, x = np.where(np.max(np.abs(after-before), axis=2)>1)
        if age == 58:
            assert not len(x)
            print('PASS neutral frame within one byte level')
            continue
        assert np.all((x>.34*w) & (x<.62*w) & (y>.38*h) & (y<.46*h))
        assert min((x<.465*w).sum(), (x>=.465*w).sum()) > .0004*w*h
        print('PASS two age-dependent eyes', age, 'changed pixels', len(x))


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

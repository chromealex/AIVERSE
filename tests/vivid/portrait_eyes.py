"""Verify fitted corneas, identity pigment and rendered binocular response."""
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def parts(mesh):
    return {mesh.doc['materials'][p['material']]['name']: p for p in mesh.mesh['primitives']}


def verify(live, original, pack, captures):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h = Mesh(path)
    old = Mesh(original/path.relative_to(pack))
    src = Mesh(live/'head.gltf')
    before, after = parts(old), parts(h)
    pair = before.pop('Eyes')
    assert old.names == h.names and old.buffers == h.buffers[:-1]
    profile = Path('looks')/(actor+'.json')
    look = json.loads((pack/profile).read_text())
    previous = json.loads((original/profile).read_text())
    assert look['values']['eyes.bakedIris'] == 1
    for component in 'RGB':
        key = 'eyes.iris'+component
        assert look['values'][key] == previous['values'][key]
    sockets = old.channel(pair, None)+old.channel(pair, 'VIVID_ID_'+actor)
    for name, sign in [('LeftEye', 1), ('RightEye', -1)]:
        eye = after.pop(name)
        ref = parts(src)[name]
        assert look['materials'][name] == 'eyes'
        assert (path.parent/(name+'.png')).read_bytes() == (live/(name+'.png')).read_bytes()
        np.testing.assert_array_equal(src.read(ref['indices']), h.read(eye['indices']))
        np.testing.assert_array_equal(src.channel(ref, None, 'NORMAL'), h.channel(eye, None, 'NORMAL'))
        points = h.channel(eye, None)
        assert np.all(points[:, 0]*sign > 0)
        side = sockets[:, 0]*sign > 0
        target = sockets[side]
        np.testing.assert_allclose(np.ptp(points[:, 0]), np.ptp(target[:, 0]), atol=1e-7)
        np.testing.assert_allclose(points[:, 2].max(), target[:, 2].max(), atol=1e-6)
        uv = h.channel(eye, None, 'TEXCOORD_0')
        assert uv.min() > 0 and uv.max() < 1
        radius = np.linalg.norm(uv-.5, axis=1)
        inner = radius < .26
        globe = src.channel(ref, None)
        np.testing.assert_allclose(radius[inner]*np.ptp(globe[:, 0]),
                                   np.linalg.norm(points[inner, :2]-points[points[:, 2].argmax(), :2], axis=1),
                                   atol=1e-5)
        for age in (8, 58, 90):
            key = 'VIVID_TRANSFER_'+str(age)
            delta = h.channel(eye, key)
            assert np.ptp(delta, axis=0).max() < 1e-8
            np.testing.assert_allclose(delta[0], old.channel(pair, key)[side].mean(0), atol=1e-7)
    assert before == after

    def frame(name):
        with Image.open(captures/(name+'.png')) as im:
            return np.asarray(im.convert('RGB'), dtype=int)

    base = frame('age-34')
    for edit in ('gaze-active', 'gaze-left-active', 'light-active'):
        change = np.max(abs(frame(edit)-base), axis=2)
        counts = [int((change[253:287, x:x+55] > 8).sum()) for x in (222, 321)]
        # Light changes the pupil, gaze moves the entire iris.
        minimum = 5**2 if edit == 'light-active' else 12**2
        assert min(counts) >= minimum, (edit, counts)
        print(actor, edit, counts)
    print('PASS fitted corneas and gaze', actor)


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

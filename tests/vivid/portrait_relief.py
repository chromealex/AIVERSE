"""Check the signed age curve, surface orientation and rendered relief."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def areas(points, faces):
    a, b, c = points[faces].transpose(1, 0, 2)
    return np.cross(b-a, c-a)


def verify(original, pack, baseline, captures):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h, old = Mesh(path), Mesh(original/path.relative_to(pack))
    assert h.buffers[:-1] == old.buffers and h.names == old.names
    p, *other = h.mesh['primitives']
    q, *previous = old.mesh['primitives']
    assert other == previous and p['attributes'] == q['attributes'] and p['indices'] == q['indices']
    ids = [i for i, name in enumerate(h.names) if not name.startswith('VIVID_TRANSFER_')]
    assert all(p['targets'][i] == q['targets'][i] for i in ids)
    faces = h.read(p['indices']).reshape(-1, 3)
    base = h.channel(p, None)+h.channel(p, 'VIVID_ID_'+actor)
    u, v = h.channel(p, None, 'TEXCOORD_0').T
    side = abs(.51684-v)
    protected = (u < .759) | (u > .962) | (side > .084)
    protected |= np.hypot((u-.834)/.010, (side-.036)/.022) < 1
    protected |= np.hypot((u-.91)/.014, side/.033) < 1
    anchors = (8, 24, 58, 90)

    def channels(mesh, part, key):
        data = np.array([mesh.channel(part, 'VIVID_TRANSFER_'+str(age), key) if age != 24
                         else np.zeros_like(base) for age in anchors])
        return data-.2458963009071944*data[2]

    shape, prior = channels(h, p, 'POSITION'), channels(old, q, 'POSITION')
    normal = channels(h, p, 'NORMAL')-channels(old, q, 'NORMAL')
    shift = shape-prior
    assert np.max(abs(shift[:, protected])) < 1e-8 and np.max(abs(normal[:, protected])) < 1e-8
    assert np.max(np.linalg.norm(shift, axis=2)) < .0019
    assert np.max(np.linalg.norm(normal, axis=2)) < .65
    # Avoid inverted adult creases on the child anchor.
    assert np.max(np.linalg.norm(normal[0], axis=1)) < .18
    assert np.max(np.linalg.norm(shift[0], axis=1)) < .0008
    for region in [(u > .78) & (u < .81), (u > .846) & (u < .868) & (side > .024),
                   (u > .875) & (u < .91) & (side > .025)]:
        assert (np.linalg.norm(normal[3, region], axis=1) > .025).sum() > 15
        assert (np.linalg.norm(shift[3, region], axis=1) > .00004).sum() > 15
    worst = 1.
    for i in range(3):
        for t in np.linspace(0, 1, 11):
            a, b = [areas(base+(1-t)*x[i]+t*x[i+1], faces) for x in (shape, prior)]
            norm = np.linalg.norm(a, axis=1)*np.linalg.norm(b, axis=1)
            valid = np.linalg.norm(b, axis=1) > 1e-12
            assert np.all(norm[valid] > 0)
            worst = min(worst, (np.sum(a*b, axis=1)[valid]/norm[valid]).min())
    assert worst > .5, worst
    print(actor, 'minimum triangle cosine', round(worst, 4))
    for age in (8, 24, 34, 58, 90):
        name = f'age-{age}.png'
        with Image.open(captures/name) as a, Image.open(baseline/name) as b:
            diff = np.abs(np.asarray(a, dtype=int)-np.asarray(b, dtype=int)).max(axis=2)
        if age == 34:
            assert not diff.any()
        else:
            assert (diff > 2).sum() > 100
        print(actor, age, 'changed pixels', int((diff > 2).sum()))
    print('PASS catalog relief', actor)


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

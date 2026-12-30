"""Verify matching geometry at the catalog neck and Nobody jersey boundary."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def boundary(points, faces):
    _, remap = np.unique(points.round(6), axis=0, return_inverse=True)
    t = remap[faces]
    edges = np.stack((t, np.roll(t, -1, axis=1)), 2).reshape(-1, 2)
    pairs, counts = np.unique(np.sort(edges, 1), axis=0, return_counts=True)
    assert counts.max() == 2 and np.all(pairs[:, 0] != pairs[:, 1])
    return len(pairs[counts == 1])


def verify(original, pack, captures):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h = Mesh(path)
    old = Mesh(original / path.relative_to(pack))
    assert h.buffers[:-1] == old.buffers
    assert h.mesh['primitives'][1:-2] == old.mesh['primitives'][1:]
    before = old.mesh['primitives'][0]
    skin = h.mesh['primitives'][0]
    assert dict(skin, targets=before['targets']) == before
    face = old.channel(before, None)+old.channel(before, 'VIVID_ID_'+actor)
    protected = (face[:, 1] >= -.100) | (face[:, 2] >= -.018)
    for name in h.names:
        for key in ('POSITION', 'NORMAL'):
            assert np.array_equal(old.channel(before, name, key)[protected], h.channel(skin, name, key)[protected])
    seam, shirt = h.mesh['primitives'][-2:]
    assert seam['material'] == skin['material']
    assert h.doc['materials'][shirt['material']]['name'] == 'Jersey'
    parts = (skin, seam, shirt)
    faces = [h.read(p['indices']).reshape(-1, 3) for p in parts]
    assert len(faces[1]) == 27*46+160
    assert len(faces[2]) == 2*(19520-7*160)
    combined = np.vstack([faces[0], faces[1]+14501, faces[2]+14501+14*46+160])
    # Matching coefficients imply coincident boundary vertices throughout
    # every interpolation, including signed offsets about the adult bind.
    for name in [None]+h.names:
        head, edge, cloth = [h.channel(p, name) for p in parts]
        if name is None:
            lookup = {tuple(x): i for i, x in enumerate(head)}
            loop = [lookup[tuple(x)] for x in edge[:46]]
            lookup = {tuple(x): i for i, x in enumerate(cloth[:160])}
            collar = [lookup[tuple(x)] for x in edge[-160:]]
            assert len(set(loop)) == 46 and len(set(collar)) == 160
        assert np.array_equal(head[loop], edge[:46])
        assert np.array_equal(cloth[collar], edge[-160:])
        assert np.array_equal(h.channel(skin, name, 'NORMAL')[loop], h.channel(seam, name, 'NORMAL')[:46])

    def sample(age):
        for p in parts:
            x = h.channel(p, None)+h.channel(p, 'VIVID_ID_'+actor)
            if age != 34:
                x -= (1-.7541036990928056)*h.channel(p, 'VIVID_TRANSFER_58')
                if age != 24:
                    x += h.channel(p, 'VIVID_TRANSFER_'+str(age))
            yield x

    data = [list(sample(age)) for age in (8, 24, 34, 58, 90)]
    for points in data:
        # Only the bottom hem of the bust remains open.
        assert boundary(np.vstack(points), combined) == 160
    for start, end in zip(data, data[1:]):
        for t in np.linspace(0, 1, 9):
            edge, cloth = [a*(1-t)+b*t for a, b in zip(start[1:], end[1:])]
            a, b, c = edge[faces[1]].transpose(1, 0, 2)
            radial = (a+b+c)/3-edge[:46].mean(0)
            radial[:, 1] = 0
            assert np.min(np.sum(np.cross(b-a, c-a)*radial, axis=1)) > 0
            a, b, c = cloth[faces[2]].transpose(1, 0, 2)
            assert np.min(np.linalg.norm(np.cross(b-a, c-a), axis=1)) > 1e-10
    print(actor, 'sealed neck and collar, 36 interpolated samples')
    for age in (8, 24, 34, 58, 90):
        frame = np.array(Image.open(captures/f'age-{age}.png').convert('RGB')).astype(int)
        background = frame[0, 0]
        bottom = frame[-8:, frame.shape[1]//4:3*frame.shape[1]//4]
        # The dark jersey is within a few levels of the clear colour.
        # Check actual holes against the exact opaque clear pixels.
        coverage = np.any(bottom != background, axis=2).mean()
        print(actor, age, 'lower frame coverage', round(float(coverage), 3))
        assert coverage > .995


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

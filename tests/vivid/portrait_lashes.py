"""Check the seeded lash geometry, its attachment, and paired engine frames."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.spatial import cKDTree

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_lashes import AGES, Mesh, part, pose, sparse, curves


def read(folder):
    if (folder/'head.gltf').exists():
        return Mesh(folder/'head.gltf'), None
    path, = folder.glob('VividHeads/*/*-short.gltf')
    return Mesh(path), path.stem.split('-')[0]


def verify(checkout, previous, current):
    old, actor = read(previous)
    h, name = read(current)
    assert name == actor and h.names == old.names and h.buffers[:-1] == old.buffers
    lash = part(h, 'Lashes')
    for p, q in zip(h.mesh['primitives'], old.mesh['primitives'], strict=True):
        if p is not lash:
            assert p == q
    assert h.mesh['weights'] == old.mesh['weights']
    texels = sum(2*len(p['targets'])*h.doc['accessors'][p['attributes']['POSITION']]['count']
                 for p in h.mesh['primitives'])
    print(actor or 'nobody', 'morph texels', texels)
    assert texels <= 1 << 24
    triangles = h.read(lash['indices']).reshape(-1, 3)
    assert triangles.shape == (331*10*6, 3) and np.all(triangles//33 == triangles[:, :1]//33)
    assert triangles.min() == 0 and triangles.max() == 331*33-1
    rows = curves(checkout, old, actor)
    for i, age in enumerate(AGES):
        def at(p):
            if actor:
                return pose(h, p, actor, age)
            x = h.channel(p, None)
            return x if age == 58 else x+h.channel(p, 'VIVID_AGE_'+str(age))

        margin = part(h, 'LidMargin') if actor else h.mesh['primitives'][0]
        ring = at(margin)
        opened = at(lash)
        delta = h.channel(lash, 'VIVID_BLINK_'+str(age))
        for closed in (0, 1):
            row = rows[2*i+closed]
            assert len(row) == 331 and sum(s['upper'] for s in row) == 248
            coords = (opened+closed*delta).reshape(-1, 11, 3, 3)
            centres = coords.mean(2)
            a, b, c = np.array([s['control'] for s in row]).transpose(1, 0, 2)
            t = np.linspace(0, 1, 11)[None, :, None]
            reference = (1-t)**2*a[:, None]+2*(1-t)*t*b[:, None]+t**2*c[:, None]
            assert np.max(abs(centres-reference)) < 1e-7
            radius = np.linalg.norm(coords-centres[:, :, None], axis=-1)
            expected = np.array([s['radius'] for s in row])
            assert np.max(abs(radius-expected[:, :, None])) < 1e-7
            assert np.all(np.diff(radius, axis=1) < 0)
            assert np.max(abs(radius[:, -1]-.08*radius[:, 0])) < 1e-7
            surface = ring+closed*sparse(h, margin, age)
            if actor:
                # The catalog margin has only 28 stations. Bound distance to the
                # continuous surface by sampling edges of its actual triangles.
                faces = h.read(margin['indices']).reshape(-1, 3)
                edges = surface[faces]
                step = np.roll(edges, 1, axis=1)-edges
                surface = np.concatenate([edges+step*j/12 for j in range(12)]).reshape(-1, 3)
            d = cKDTree(surface).query(centres[:, 0])[0]*1000
            assert d.max() < .75
            print(age, 'closed' if closed else 'open', 'distance mm', np.percentile(d, [50, 95, 100]).round(3))
        travel = delta.reshape(-1, 11, 3, 3)[:, 0, :, 1].mean(1)
        upper = np.array([s['upper'] for s in row])
        assert np.median(travel[upper]) < -.004
        assert np.median(travel[~upper]) > -.0005
        print(age, 'upper and lower median travel mm', np.median(travel[upper])*1000, np.median(travel[~upper])*1000)
    print('PASS lash geometry', actor or 'nobody')


def frames(before, current):
    names = [f'{pose}-{age}' for pose in ('age', 'blink') for age in (8, 24, 34, 58, 90)]
    names += ['blink-partial', 'gaze-active', 'gaze-left-active', 'key-active', 'key-left-active']
    counts = []
    for name in names:
        a, b = [np.asarray(Image.open(folder/(name+'.png')).convert('RGB'), dtype=np.int16)
                for folder in (before, current)]
        y, x = np.where(np.max(abs(a-b), axis=2) > 3)
        h, w = a.shape[:2]
        assert len(y) > 20, name
        assert .29*w < x.min() and x.max() < .68*w, name
        assert .31*h < y.min() and y.max() < .52*h, name
        counts.append(len(y))
    print('PASS lash frames', len(names), 'changed pixels', min(counts), max(counts))


if __name__ == '__main__':
    checkout, previous, current, baseline, captured = map(Path, sys.argv[1:])
    verify(checkout, previous, current)
    frames(baseline, captured)

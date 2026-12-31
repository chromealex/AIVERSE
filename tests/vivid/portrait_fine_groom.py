"""Verify paired sampling of actual scalp follicles and matched Chrome frames."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh, MATURE

AGES = (8, 24, 58, 90)


def read(folder):
    if (folder/'head.gltf').exists():
        return Mesh(folder/'head.gltf'), 'nobody'
    path, = folder.glob('VividHeads/*/*-short.gltf')
    return Mesh(path), path.stem.split('-')[0]


def pose(model, part, age, actor):
    p = model.channel(part, None)
    if actor == 'nobody':
        return p if age == 58 else p+model.channel(part, 'VIVID_AGE_'+str(age))
    p -= MATURE*model.channel(part, 'VIVID_TRANSFER_58')
    return p if age == 24 else p+model.channel(part, 'VIVID_TRANSFER_'+str(age))


def roots(model, part):
    uv = model.channel(part, None, 'TEXCOORD_0')
    first = np.flatnonzero(uv[::2, 0] == 0)*2
    length = np.diff(np.r_[first, len(uv)])
    # Three segments denote ordinary scalp fibres. Elder curls are
    # already sampled at full density. Brows and stubble are separate.
    return first[length == 8], first[length != 8]


def verify(previous, current):
    old, actor = read(previous)
    new, name = read(current)
    assert actor == name and old.names == new.names
    # Renderer3D uses one position and one normal texel per morph
    # vertex even for sparse glTF input. Preserve the float-exact cap.
    texels = sum(2*len(p['targets'])*new.doc['accessors'][p['attributes']['POSITION']]['count']
                 for p in new.mesh['primitives'])
    print(actor, 'morph texels', texels)
    assert 0 < texels <= 1 << 24
    totals = np.zeros(2, dtype=int)
    narrowed = set()
    area = np.zeros((4, 2))
    assert len(old.mesh['primitives']) == len(new.mesh['primitives'])
    for a, b in zip(old.mesh['primitives'], new.mesh['primitives']):
        label = old.doc['materials'][a['material']]['name']
        assert label == new.doc['materials'][b['material']]['name']
        if label not in ('VIVID_AGE_Chestnut', 'VIVID_AGE_Ash'):
            for key in a['attributes']:
                assert np.array_equal(old.channel(a, None, key), new.channel(b, None, key))
            continue
        i, original = roots(old, a)
        j, unchanged = roots(new, b)
        assert np.array_equal(old.channel(a, None)[original], new.channel(b, None)[unchanged])
        if not len(i):
            assert not len(j)
            continue
        totals += [len(i), len(j)]
        # Reconstruct the stable seed from the ribbon edge coordinates.
        # Extra samples use disjoint residues, preserving the original order.
        seed = (new.channel(b, None, 'TEXCOORD_0')[j, 1]*65536).astype(int)
        # One residue may belong to another stride. Match the retained
        # subsequence by seed and independent 58-year root position.
        prior = (old.channel(a, None, 'TEXCOORD_0')[i, 1]*65536).astype(int)
        x, y = pose(old, a, 58, actor), pose(new, b, 58, actor)
        centers = (y[j]+y[j+1])*.5
        keep = []
        n = 0
        for key, point in zip(prior, (x[i]+x[i+1])*.5):
            while n < len(j) and (seed[n] != key or np.max(abs(centers[n]-point)) > 1e-6):
                n += 1
            assert n < len(j), 'missing original scalp root'
            keep.append(n)
            n += 1
        extra = np.delete(seed, keep)
        assert np.all((extra % 5 == 2) | (extra % 12 == 6))
        left = (i[:, None]+np.arange(8)).ravel()
        right = (j[keep, None]+np.arange(8)).ravel()
        for model, p in ((old, a), (new, b)):
            color = model.channel(p, None, 'COLOR_0')
            assert np.isfinite(color).all() and color.min() >= 0 and color.max() <= 1
        assert np.array_equal(old.channel(a, None, 'COLOR_0')[left], new.channel(b, None, 'COLOR_0')[right])
        for row, age in enumerate(AGES):
            x, y = pose(old, a, age, actor), pose(new, b, age, actor)
            for column, (p, ids) in enumerate(((x, i), (y, j))):
                width = np.linalg.norm(p[ids]-p[ids+1], axis=1)
                length = np.linalg.norm(p[ids]-p[ids+6], axis=1)
                area[row, column] += width@length
            l, r = x[left], y[right]
            assert np.max(abs((l[::2]+l[1::2])-(r[::2]+r[1::2]))) < 2e-6
            old_width, new_width = l[::2]-l[1::2], r[::2]-r[1::2]
            # Posterior fibres retain their width. The sampled region
            # halves widths for each entire fibre across its four edges.
            def error(scale):
                return np.max(abs(old_width*scale-new_width).reshape(-1, 12), axis=1)
            assert np.all(np.minimum(error(.5), error(1)) < 1e-6)
            if actor == 'nobody' and age == 58:
                z = ((l[::8]+l[1::8])*.5)[:, 2]
                assert np.all(error(1)[z < -.142] < 1e-6)
                assert np.all(error(.5)[z > -.138] < 1e-6)
                assert np.all(np.delete(centers[:, 2], keep) >= -.142)
            for root in i[error(1) > 1e-6]:
                narrowed.add((label, root))
    print(actor, 'scalp roots', *totals)
    assert 1.7 < totals[1]/totals[0] < 2
    assert .9 < (totals[1]-totals[0])/len(narrowed) < 1.1
    print(actor, 'width times chord ratios', np.round(area[:, 1]/area[:, 0], 4))
    assert np.all(abs(area[:, 1]/area[:, 0]-1) < .1)
    return actor


def check_frames(actor, previous, current):
    for age in AGES:
        a, b = [np.asarray(Image.open(folder/f'age-{age}.png').convert('L'), dtype=float)
                for folder in (previous, current)]
        assert a.shape == b.shape
        scale = 2 if actor == 'nobody' else 1
        assert a.shape == (631*scale, 631*scale)
        delta = abs(a-b)
        assert np.count_nonzero(delta[:220*scale] > 4) > 100*scale
        assert not delta[490*scale:].any()
        print(actor, age, 'hairline changed', (delta[:220*scale] > 4).sum())
        if actor == 'nobody':
            for key, x, y in [('temple', 437, 193), ('crown', 307, 100)]:
                samples = [v[(y-16)*scale:(y+16)*scale, (x-12)*scale:(x+12)*scale] for v in (a, b)]
                contrast = [(v-gaussian_filter(v, 1.5)).std() for v in samples]
                print(age, key, 'local contrast', *(round(v, 2) for v in contrast))
                if key == 'temple' and age >= 58:
                    # Fewer isolated glints without erasing fine structure.
                    assert .65*contrast[0] < contrast[1] < contrast[0]
    print('PASS fine groom', actor)


if __name__ == '__main__':
    previous, current, baseline, frames = map(Path, sys.argv[1:])
    check_frames(verify(previous, current), baseline, frames)

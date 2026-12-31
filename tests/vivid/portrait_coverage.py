"""Check visible widths and centrelines before and after the portrait pass."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_lids import AGES, Mesh, pose


def read(folder):
    if (folder/'head.gltf').exists():
        return Mesh(folder/'head.gltf'), None
    path, = folder.glob('VividHeads/*/*-short.gltf')
    return Mesh(path), path.stem.split('-')[0]


def verify(before, after, table):
    old, actor = read(before)
    new, name = read(after)
    assert actor == name and old.names == new.names
    assert new.mesh['extras']['vividPortraitFibres']
    assert not old.mesh['extras'].get('vividPortraitFibres')
    counts = np.zeros(4, int)
    narrowed = 0
    radii = {age: [] for age in AGES}
    for a, b in zip(old.mesh['primitives'], new.mesh['primitives'], strict=True):
        label = old.doc['materials'][a['material']]['name']
        assert label == new.doc['materials'][b['material']]['name']
        for field in a['attributes']:
            if actor and field in ('NORMAL', 'TANGENT') and label.startswith('VIVID_AGE_'):
                # Transport uses the rounded midpoint of two float32 edges.
                assert np.max(abs(old.channel(a, None, field)-new.channel(b, None, field))) < 5e-7
            elif field != 'POSITION':
                assert np.array_equal(old.channel(a, None, field), new.channel(b, None, field))
        if label not in ('VIVID_AGE_Chestnut', 'VIVID_AGE_Ash'):
            assert np.array_equal(old.channel(a, None), new.channel(b, None))
            continue
        uv = old.channel(a, None, 'TEXCOORD_0')
        first = np.flatnonzero(uv[::2, 0] == 0)*2
        n = np.diff(np.r_[first, len(uv)])
        ids = np.repeat(n, n//2)
        brows = np.isin(ids, (10, 14))
        scalp = np.isin(ids, (8, 12))
        for index, age in enumerate(AGES):
            def points(h, p):
                if actor:
                    return pose(h, p, actor, age)
                x = h.channel(p, None)
                return x if age == 58 else x+h.channel(p, 'VIVID_AGE_'+str(age))
            left, right = points(old, a), points(new, b)
            assert np.max(abs((left[::2]+left[1::2])-(right[::2]+right[1::2]))) < 1e-7
            assert np.array_equal(left.reshape(-1, 2, 3)[scalp], right.reshape(-1, 2, 3)[scalp])
            delta = lambda x: x[1::2]-x[::2]
            prev, curr = delta(left), delta(right)
            if np.any(brows):
                factor = np.where(ids == 14, 1.65, 2.4 if age == 58 else 1.35)
                if actor and age == 8:
                    factor *= .48
                error = curr[brows]*factor[brows, None]-prev[brows]
                assert np.max(abs(error)) < 1e-7
                roots = first[np.isin(n, (10, 14))]
                active = new.channel(b, None, 'COLOR_0')[roots, index] > 0
                radii[age].extend(5e5*np.linalg.norm(curr[roots[active]//2], axis=1))
                counts[index] += (np.linalg.norm(curr[first[n == 10]//2], axis=1) > 1e-6).sum()
            beard = np.isin(n, (4, 6, 16))
            roots = first[beard]//2
            change = np.linalg.norm(prev[roots], axis=1)-np.linalg.norm(curr[roots], axis=1)
            if age == 8 and not actor:
                assert change.min() > -1e-7
                narrowed += (change > 1e-7).sum()
            else:
                assert np.max(abs(change), initial=0) < 1e-7
    assert counts.min() > 900
    if actor:
        assert narrowed == 0
    else:
        assert narrowed > 15000
    if table:
        limit = np.fromfile(table/'8.uniform', '<u4')[5]
        for age in AGES:
            filename = 'roots.bin' if age == 58 else f'{age}.bin'
            raw = np.fromfile(table/filename, '<u4').reshape(-1, 12)
            if age == 58:
                raw = raw[:limit]
            packed = raw.view('<f2')
            use = ((raw[:, 7] & 255) == 2) & (packed[:, 8] > 0) & (packed[:, 9] > 0)
            expected = np.sort(packed[use, 9].astype(float))
            assert len(radii[age]) == len(expected)
            err = np.max(abs(np.sort(radii[age])-expected))
            print(age, 'brow radii', len(expected), 'max distribution error um', round(err, 5))
            assert err < .02
    print('PASS portrait coverage', actor or 'nobody', 'ordinary brow roots', counts, 'vellus narrowed', narrowed)


def frames(previous, current):
    for name in ['age-8', 'age-24', 'age-34', 'age-58', 'age-90',
                 'key-active', 'key-left-active', 'blink-34', 'zoom-200']:
        a, b = [np.asarray(Image.open(folder/(name+'.png')).convert('RGB'), dtype=np.int16)
                for folder in (previous, current)]
        h, w = a.shape[:2]
        diff = np.max(abs(a-b), axis=2)
        y, x = np.where(diff > 3)
        print(name, len(y), 'extent', np.round([min(x)/w, max(x)/w, min(y)/h, max(y)/h], 3))
        assert len(y) > 30
        if name.startswith('age-'):
            assert np.count_nonzero(diff[int(.29*h):int(.44*h)] > 3) > 30
            if name != 'age-8':
                assert max(y) < .53*h
    print('PASS portrait coverage frames')


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('before', type=Path)
    parser.add_argument('after', type=Path)
    parser.add_argument('--table', type=Path)
    parser.add_argument('--frames', type=Path, nargs=2)
    args = parser.parse_args()
    verify(args.before, args.after, args.table)
    if args.frames:
        frames(*args.frames)

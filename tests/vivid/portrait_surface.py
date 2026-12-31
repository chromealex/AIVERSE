"""Check fitted microrelief, oil and Chrome frames on the same actor."""
import filecmp
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, map_coordinates

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_surface import registration, reorient, slopes


def image(path, mode='RGB'):
    with Image.open(path) as src:
        return np.array(src.convert(mode))


def textures(live, previous, current):
    path, = previous.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    normal, rough = [path.parent.relative_to(previous)/f'{actor}-skin-{kind}.png'
                     for kind in ('normal', 'roughness')]
    files = lambda root: {p.relative_to(root) for p in root.rglob('*') if p.is_file()}
    assert files(previous) == files(current)
    for name in files(previous)-{normal, rough}:
        assert filecmp.cmp(previous/name, current/name, shallow=False), name

    # A pure chart swap must move a positive horizontal slope to -V.
    v, u = np.mgrid[:4, :4]
    x, y = reorient(1., 0., np.array([-u, -v]))
    assert np.all(x == 0) and np.all(y == -1)
    for name, size in [(normal, 4096), (rough, 2048)]:
        before, after = [image(folder/name) for folder in (previous, current)]
        assert before.shape == after.shape == (size, size, 3)
        (l, t, r, b), coords, mask = registration(size)
        different = np.any(before != after, axis=2)
        assert not different[:t].any() and not different[b:].any()
        assert not different[:, :l].any() and not different[:, r:].any()
        assert not different[t:b, l:r][mask == 0].any()
        a, z = [data[t:b, l:r] for data in (before, after)]
        inside = mask > .99
        if name == normal:
            lengths = np.linalg.norm((z.astype(float)-127.5)/127.5, axis=2)
            assert np.max(abs(lengths[inside]-1)) < .018
            change = np.subtract(slopes(z), slopes(a))
            raw = slopes(image(live/'pores.png'))
            field = [map_coordinates(c, coords*2048-.5, order=1, mode='nearest') for c in raw]
            # Central axes are reversed. Check agreement independently of
            # the fitted shear, away from seam blending and the oily mask.
            scores = [np.corrcoef(c[inside], -f[inside])[0, 1]
                      for c, f in zip(change, reversed(field))]
            print(actor, 'slope correlations', *(round(v, 3) for v in scores))
            assert min(scores) > .90
        else:
            assert np.array_equal(a[:, :, ::2], z[:, :, ::2])
            oil = image(live/'oil.png')[:, :, 1].astype(float)
            source = map_coordinates(oil, coords*256-.5, order=1, mode='nearest')
            # Squared widths must stay between the two finishes.
            old, new = a[:, :, 1], z[:, :, 1]
            assert np.all(new >= np.minimum(old, source)-.51)
            assert np.all(new <= np.maximum(old, source)+.51)
            region = inside & (old == 255)
            score = np.corrcoef(source[region], new[region])[0, 1]
            print(actor, 'oil correlation', round(score, 3))
            assert score > .98
    return actor


def rendered(actor, previous, current):
    def pair(name):
        return [image(folder/(name+'.png'), 'L').astype(float) for folder in (previous, current)]
    for age in [8, 24, 58, 90]:
        a, b = pair(f'age-{age}')
        assert a.shape == b.shape == (631, 631)
        delta = abs(a-b)
        assert not delta[480:].any() and not delta[:100].any()
        assert (delta > 2).sum() > 2000
    before, after = pair('zoom-200')
    assert all(np.array_equal(before[216:231, x:x+30], after[216:231, x:x+30])
               for x in (210, 415))
    for label, x, y in [('forehead', 220, 50), ('near cheek', 235, 286),
                        ('far cheek', 370, 278), ('nose', 295, 285)]:
        patches = [a[y:y+44, x:x+44] for a in (before, after)]
        detail = [(p-gaussian_filter(p, 1.3)).std() for p in patches]
        drift = abs(patches[0].mean()-patches[1].mean())
        print(actor, label, 'detail', *(round(d, 3) for d in detail), 'exposure', round(drift, 2))
        assert detail[0] < detail[1] < 2.5*detail[0]
        assert drift < 8 and patches[1].max() < 255
    print('PASS measured surface', actor)


if __name__ == '__main__':
    live, pack, output, old_frames, new_frames = map(Path, sys.argv[1:])
    rendered(textures(live, pack, output), old_frames, new_frames)

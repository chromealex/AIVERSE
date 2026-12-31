"""Check the neck deformation against the original broad catalog warp."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def unit(a):
    length = np.linalg.norm(a, axis=1, keepdims=True)
    assert length.min() > 1e-12
    return a/length


def direction(x, f):
    a, b, c = x[f].transpose(1, 0, 2)
    return unit(np.cross(b-a, c-a))


def verify(previous, pack, baseline=None, frames=None):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    old = Mesh(previous/path.relative_to(pack))
    new = Mesh(path)
    skin = new.mesh['primitives'][0]
    faces = new.read(skin['indices']).reshape(-1, 3)

    def poses(mesh, part, key):
        base = mesh.channel(part, None, key)+mesh.channel(part, 'VIVID_ID_'+actor, key)
        bind = .2458963009071944*mesh.channel(part, 'VIVID_TRANSFER_58', key)
        return np.array([base-bind+(mesh.channel(part, 'VIVID_TRANSFER_'+str(age), key) if age != 24 else 0)
                         for age in (8, 24, 58, 90)])

    before = poses(old, old.mesh['primitives'][0], 'POSITION')
    after = poses(new, skin, 'POSITION')
    normals = poses(new, skin, 'NORMAL')
    changed = np.any(after != before, axis=(0, 2))
    assert changed.sum() > 100
    face = before[1, :, 1] > -.09
    assert np.array_equal(normals[:, face], poses(old, old.mesh['primitives'][0], 'NORMAL')[:, face])
    assert before[1, changed, 1].max() < -.095
    f = faces[changed[faces].any(axis=1)]
    orientation = shading = 1.
    for i in range(3):
        for t in np.linspace(0, 1, 13):
            a, b, n = [(1-t)*x[i]+t*x[i+1] for x in (before, after, normals)]
            face = direction(b, f)
            orientation = min(orientation, np.sum(direction(a, f)*face, axis=1).min())
            shading = min(shading, np.sum(unit(n)[f].mean(1)*face, axis=1).min())
    print(actor, 'neck orientation', round(orientation, 3), 'normal agreement', round(shading, 3))
    assert orientation > .65 and shading > .45
    if frames is None:
        return
    peaks = []
    for age in (8, 24, 34, 58, 90):
        name = f'age-{age}.png'
        with Image.open(frames/name) as a, Image.open(baseline/name) as b:
            current, prior = [np.asarray(im.convert('RGB'), dtype=float) for im in (a, b)]
        delta = np.max(abs(current-prior), axis=2)
        assert np.mean(delta[160:355, 230:395]) < 1
        assert np.count_nonzero(delta[455:535, 260:430] > 4) > 400
        # Central front strip, below the jaw and above the jersey.
        # Record horizontal banding without counting silhouette edges.
        def banding(image):
            # At age eight the garment already begins near row 500.
            region = image[430:486, 309:370] if age == 8 else image[458:519, 309:370]
            assert region.min() > 25
            strip = region.mean(axis=(1, 2))
            return round(np.abs(np.diff(strip, n=2)).max(), 2)
        peaks.append((banding(prior), banding(current)))
        print(actor, age, 'peak neck second difference', *peaks[-1])
    old_peak, new_peak = np.mean(peaks, axis=0)
    assert new_peak < old_peak, (old_peak, new_peak)
    print('PASS measured neck', actor)


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

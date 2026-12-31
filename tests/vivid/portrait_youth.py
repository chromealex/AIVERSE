"""Measure child cheek shape independently of the radial fitter."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter

from portrait_strands import verify as check_roots

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def cheeks(x):
    # Sample anterior depth in twelve small Cartesian windows.
    depths = []
    for y in range(25, 65, 10):
        for a in range(25, 50, 10):
            inside = (abs(x[:, 1]+y*.001) < .006) & (abs(abs(x[:, 0])-a*.001) < .005)
            depths.append(np.quantile(x[inside, 2], .96))
    return np.array(depths)


def verify(live, previous, child, pack, baseline, frames):
    check_roots(pack, child, brows=True)
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h = Mesh(path)
    old = Mesh(previous/path.relative_to(pack))
    ref = Mesh(live/'head.gltf')
    source = ref.mesh['primitives'][0]
    target = cheeks(ref.channel(source, None)+ref.channel(source, 'VIVID_AGE_8'))
    assert h.names == old.names
    p, q = h.mesh['primitives'][0], old.mesh['primitives'][0]
    assert p['attributes'] == q['attributes']
    for name in h.names:
        if name != 'VIVID_TRANSFER_8':
            for key in ('POSITION', 'NORMAL'):
                np.testing.assert_array_equal(h.channel(p, name, key), old.channel(q, name, key))

    def pose(mesh, part, age):
        x = mesh.channel(part, None)+mesh.channel(part, 'VIVID_ID_'+actor)
        x -= .2458963009071944*mesh.channel(part, 'VIVID_TRANSFER_58')
        return x+mesh.channel(part, 'VIVID_TRANSFER_8') if age == 8 else x

    before, after = pose(old, q, 8), pose(h, p, 8)
    adult = pose(h, p, 24)
    fixed = (before[:, 1] > -.012) | (before[:, 1] < -.113) | (before[:, 2] < -.05)
    np.testing.assert_array_equal(before[fixed], after[fixed])
    errors = [abs(cheeks(x)-target).mean()*1000 for x in (before, after)]
    print(actor, 'mean cheek depth error mm', *np.round(errors, 3))
    assert errors[1] < errors[0]*.6
    f = h.read(p['indices']).reshape(-1, 3)
    # Check the outer cheek near the corners of the mouth. The inner
    # oral chart and the lip seam have intentionally opposing normals.
    uv = h.channel(p, None, 'TEXCOORD_0')
    zone = (abs(after[:, 1]+.057) < .019) & (abs(abs(after[:, 0])-.031) < .012)
    side = abs(uv[:, 1]-.51684)
    patch = f[(zone & (after[:, 2] > 0) & (side > .025) & (side < .085))[f].all(1)]
    n = (h.channel(p, None, 'NORMAL')+h.channel(p, 'VIVID_ID_'+actor, 'NORMAL')
         +h.channel(p, 'VIVID_TRANSFER_8', 'NORMAL')-.2458963009071944*h.channel(p, 'VIVID_TRANSFER_58', 'NORMAL'))
    n /= np.linalg.norm(n, axis=1, keepdims=True)
    jumps = np.linalg.norm(n[patch]-n[np.roll(patch, 1, axis=1)], axis=2)
    assert len(patch) > 300 and jumps.max() < .35
    print(actor, 'peak outer cheek normal change', round(jumps.max(), 3))
    f = f[np.any(before != after, axis=1)[f].any(1)]

    def normal(points):
        a, b, c = points[f].transpose(1, 0, 2)
        n = np.cross(b-a, c-a)
        size = np.linalg.norm(n, axis=1, keepdims=True)
        assert size.min() > 1e-12
        return n/size

    worst = 1.
    for t in np.linspace(0, 1, 21):
        a, b = [normal((1-t)*x+t*adult) for x in (before, after)]
        worst = min(worst, (a*b).sum(1).min())
    assert worst > .6
    print(actor, 'minimum triangle cosine', round(worst, 3))
    for a, b in zip(old.mesh['primitives'][-2:], h.mesh['primitives'][-2:]):
        x, y = pose(old, a, 8), pose(h, b, 8)
        np.testing.assert_allclose(x[::2]+x[1::2], y[::2]+y[1::2], atol=4e-8)
        np.testing.assert_allclose(.48*(x[::2]-x[1::2]), y[::2]-y[1::2], atol=4e-8)
    with Image.open(path.parent/'age-pigment.png') as a, Image.open(
            previous/path.parent.relative_to(pack)/'age-pigment.png') as b:
        diff = np.any(np.asarray(a) != np.asarray(b), axis=2)
        assert not diff[2048:].any() and not diff[:, 2048:].any()
        assert diff[870:1230, 1560:1970].sum() > 25000
        # Both cheeks and forehead should retain detail at a lower
        # contrast without changing the recipient's underlying tone.
        for region in [(1595, 965, 1645, 1140), (1755, 938, 1815, 998), (1755, 1120, 1815, 1180)]:
            now, prior = [np.asarray(im.crop(region), dtype=float)[:, :, 1] for im in (a, b)]
            detail = lambda x: (x-gaussian_filter(x, 2)).std()
            assert .2 < detail(now)/detail(prior) < .8
            assert abs(now.mean()-prior.mean()) < 15
    for age in (8, 24, 34, 58, 80, 90):
        name = f'age-{age}.png'
        with Image.open(frames/name) as a, Image.open(baseline/name) as b:
            delta = np.max(abs(np.asarray(a, dtype=int)-np.asarray(b, dtype=int)), axis=2)
            if age == 8:
                assert (delta[260:410, 220:400] > 6).sum() > 5000
            else:
                assert not delta.any(), (actor, age, delta.max())
    print('PASS child fit and unchanged adult frames', actor)


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

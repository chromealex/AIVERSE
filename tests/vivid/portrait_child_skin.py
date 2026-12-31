"""Check the fitted youth complexion separately from the volume correction."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh, MATURE


def child(mesh, actor, field):
    p = mesh.mesh['primitives'][0]
    x = mesh.channel(p, None, field)
    if actor == 'nobody':
        return x+mesh.channel(p, 'VIVID_AGE_8', field)
    return (x+mesh.channel(p, 'VIVID_ID_'+actor, field)
            +mesh.channel(p, 'VIVID_TRANSFER_8', field)
            -MATURE*mesh.channel(p, 'VIVID_TRANSFER_58', field))


def sections(points, normals):
    x, y, z = points.T*1000
    cheek = (abs(abs(x)-38) < 8) & (z > 0) & (normals[:, 2] > .2)
    return np.array([np.median(normals[cheek & (abs(y-h) < 3), 1])
                     for h in range(-25, -70, -5)])


def geometry(root, actor, ref):
    old, = (root/f'childvol-{actor}').glob('VividHeads/*/*-short.gltf')
    new, = (root/f'childskin-{actor}').glob('VividHeads/*/*-short.gltf')
    a, b = [Mesh(p, portrait=True) for p in (old, new)]
    xyz = child(a, actor, 'POSITION')
    assert np.array_equal(xyz, child(b, actor, 'POSITION'))
    for i, buf in enumerate(a.doc['buffers']):
        if buf['uri'] != 'youth.bin':
            assert a.buffers[i] == b.buffers[i]
    n, m = [child(h, actor, 'NORMAL') for h in (a, b)]
    changed = np.any(n != m, axis=1)
    assert changed.sum() > 100 and (xyz[changed, 1] < -.025).all()
    assert np.allclose(np.linalg.norm(m[changed], axis=1), 1, atol=1e-5)
    errors = [abs(sections(xyz, v)-ref).mean() for v in (n, m)]
    print(actor, 'cheek vertical normal error', *np.round(errors, 4))
    assert errors[1] < errors[0]
    with Image.open(old.parent/'age-pigment.png') as before, Image.open(new.parent/'age-pigment.png') as after:
        assert before.size == after.size == (4096, 4096)
        for y in range(0, 4096, 256):
            area = (0, y, 4096, y+256)
            p, q = [np.asarray(im.crop(area)) for im in (before, after)]
            assert np.array_equal(p[..., 3], q[..., 3])
            rows, cols = np.where(np.any(p != q, axis=2))
            if len(cols):
                assert cols.min() > 1660 and cols.max() < 1750
                assert (rows+y).min() > 910 and (rows+y).max() < 1200
        for v in (.481, .553):
            j = int(2048*v)
            p, q = [np.asarray(im.crop((1700, j-20, 1728, j+20)), float)[..., 1]
                    for im in (before, after)]
            forehead = np.asarray(after.crop((1608, 1000, 1650, 1115)), float)[..., 1]
            print(actor, 'orbital green', round(p.mean(), 1), round(q.mean(), 1))
            assert p.mean() < q.mean() < forehead.mean()
            def detail(x):
                log = np.log(np.maximum(x, 1))
                return np.std(log-gaussian_filter(log, 1.2))
            assert .8 < detail(q)/detail(p) < 1.2
    print('PASS child skin', actor)


def frames(root, actor):
    for frame in ('age-8', 'blink-8', 'age-24', 'age-34', 'age-58', 'age-80', 'age-90'):
        def image(stage):
            with Image.open(root/f'{actor}-{stage}-check'/f'{frame}.png') as im:
                return np.array(im.convert('RGB'), dtype=np.int16)
        delta = image('childskin')-image('childvol')
        if frame.endswith('-8'):
            h, w, _ = delta.shape
            y, x = np.where(np.max(abs(delta), axis=2) > 2)
            print(actor, frame, 'changed', len(x), 'bounds', np.round(
                [x.min()/w, x.max()/w, y.min()/h, y.max()/h], 3))
            assert len(x) > 500 and x.min()/w < .5 < x.max()/w
            for side in (-1, 1):
                region = (y/h < .47) & ((x/w-.5)*side > 0)
                assert delta[y[region], x[region], 1].mean() > 0
        else:
            assert not delta.any(), (actor, frame)
    print('PASS adult frames unchanged', actor)


if __name__ == '__main__':
    root = Path(sys.argv[1])
    head = Mesh(root/'fibreaa-nobody/head.gltf', portrait=True)
    ref = sections(child(head, 'nobody', 'POSITION'), child(head, 'nobody', 'NORMAL'))
    for actor in ('iris', 'omar'):
        geometry(root, actor, ref)
        if len(sys.argv) > 2:
            frames(Path(sys.argv[2]), actor)

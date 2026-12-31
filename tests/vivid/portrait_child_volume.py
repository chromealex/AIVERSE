"""Independent Cartesian sections and rendered checks for the child volume fit."""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh, MATURE


def profile(points):
    x, y, z = points.T
    height = -y[(abs(x) < .016) & (z > -.008)].min()
    breadth, depth = [], []
    for fraction in np.arange(.35, .91, .05):
        distance = abs(y+fraction*height)
        for plane in (-.025, -.012, 0, .006):
            breadth.append(abs(x[(distance < .003) & (z > plane)]).max())
        if fraction < .81:
            for plane in (.020, .030, .040):
                depth.append(z[(distance < .004) & (abs(abs(x)-plane) < .005)].max())
    return np.array(breadth)*1000, np.array(depth)*1000


def geometry(live, old, new):
    ref = Mesh(live/'head.gltf', portrait=True)
    part = ref.mesh['primitives'][0]
    target = profile(ref.channel(part, None)+ref.channel(part, 'VIVID_AGE_8'))
    path, = old.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    before = Mesh(path, portrait=True)
    after = Mesh(new/path.relative_to(old), portrait=True)
    assert after.mesh['extras'].pop('vividChildVolume') == 1
    assert before.names == after.names
    p = before.mesh['primitives'][0]
    slots = p['targets'][before.names.index('VIVID_TRANSFER_8')]
    for index in (slots['POSITION'], slots['NORMAL']):
        for key in ('min', 'max'):
            for h in (before, after):
                h.doc['accessors'][index].pop(key)
    assert before.doc == after.doc
    for i, buf in enumerate(before.doc['buffers']):
        if buf['uri'] != 'youth.bin':
            assert before.buffers[i] == after.buffers[i]
    for img in before.doc.get('images', []):
        if 'uri' in img:
            file = path.parent/img['uri']
            assert file.read_bytes() == (new/file.relative_to(old)).read_bytes()

    def pose(h, age, field='POSITION'):
        adult = (h.channel(p, None, field)+h.channel(p, 'VIVID_ID_'+actor, field)
                 -MATURE*h.channel(p, 'VIVID_TRANSFER_58', field))
        return adult if age == 24 else adult+h.channel(p, 'VIVID_TRANSFER_8', field)

    a, b = [pose(h, 8) for h in (before, after)]
    fixed = (a[:, 1] >= -.025) | (a[:, 1] <= -.100) | (a[:, 2] <= -.049)
    assert np.array_equal(a[fixed], b[fixed])
    assert np.array_equal(pose(before, 8, 'NORMAL')[fixed], pose(after, 8, 'NORMAL')[fixed])
    assert np.linalg.norm(a-b, axis=1).max() < .008
    assert np.array_equal(a[:, 1], b[:, 1])
    for name, goal, prior, now in zip(('half-width', 'depth'), target, profile(a), profile(b)):
        errors = [np.mean(abs(s-goal)) for s in (prior, now)]
        print(actor, name, 'mean absolute error mm', *np.round(errors, 3))
        assert errors[1] < errors[0]

    tri = before.read(p['indices']).reshape(-1, 3)
    tri = tri[np.any(a != b, axis=1)[tri].any(1)]

    def normals(x):
        u, v, w = x[tri].transpose(1, 0, 2)
        n = np.cross(v-u, w-u)
        length = np.linalg.norm(n, axis=1, keepdims=True)
        assert length.min() > 1e-12
        return n/length

    adult = pose(before, 24)
    worst = 1.
    for t in np.linspace(0, 1, 21):
        u, v = [normals((1-t)*x+t*adult) for x in (a, b)]
        worst = min(worst, (u*v).sum(1).min())
    print(actor, 'minimum triangle cosine', round(worst, 4))
    assert worst > .90
    print('PASS child volume', actor)


def frames(root, actor):
    for frame in ('age-8', 'blink-8', 'age-24', 'age-34', 'age-58', 'age-80', 'age-90'):
        def image(stage):
            with Image.open(root/f'{actor}-{stage}-check'/f'{frame}.png') as im:
                return np.array(im.convert('RGB'), dtype=np.int16)
        delta = np.max(abs(image('fixation')-image('childvol')), axis=2)
        if frame.endswith('-8'):
            y, x = np.where(delta > 3)
            h, w = delta.shape
            print(actor, frame, 'changed', len(x), 'bounds', np.round(
                [x.min()/w, x.max()/w, y.min()/h, y.max()/h], 3))
            assert len(x) > 500 and x.min()/w < .5 < x.max()/w
        else:
            assert not delta.any(), (actor, frame, delta.max())
    print('PASS adult frames unchanged', actor)


if __name__ == '__main__':
    root = Path(sys.argv[1])
    for actor in ('iris', 'omar'):
        geometry(root/'fibreaa-nobody', root/f'fibreaa-{actor}', root/f'childvol-{actor}')
        if len(sys.argv) > 2:
            frames(Path(sys.argv[2]), actor)

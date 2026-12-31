"""Check both blink margins, paired lashes and rendered closure."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_lids import AGES, Mesh, pose, sparse


def verify(live, previous, pack, baseline, frames):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h = Mesh(path)
    old = Mesh(previous/path.relative_to(pack))
    ref = Mesh(live/'head.gltf')
    assert h.buffers[:-1] == old.buffers
    assert h.names == old.names+['VIVID_BLINK_'+str(a) for a in AGES]
    assert h.mesh['weights'] == old.mesh['weights']+[0]*4
    parts = h.mesh['primitives']
    names = [h.doc['materials'][p['material']]['name'] for p in parts]
    for part, prior in zip(parts, old.mesh['primitives'], strict=True):
        assert dict(part, targets=part['targets'][:-4]) == prior
    lid = parts[names.index('LidMargin')]
    lash = parts[names.index('Lashes')]
    globe = parts[names.index('LeftEye')]
    head = ref.mesh['primitives'][0]
    for age in AGES:
        movement = sparse(ref, head, age)
        opened = pose(h, lid, actor, age)
        shift = sparse(h, lid, age)
        closed = opened+shift
        assert np.allclose(sparse(h, globe, age), [0, 0, -.0007], atol=1e-7)
        assert np.allclose(sparse(h, parts[names.index('RightEye')], age), sparse(h, globe, age))
        assert np.min(sparse(h, lash, age)[:, 1]) < -.004
        assert np.max(sparse(h, lash, age)[:, 1]) > .0005
        for sign in (-1, 1):
            dy = movement[ref.channel(head, None)[:, 0]*sign > 0, 1]
            fraction = -dy.min()/np.ptp(dy)
            before, after = [x[opened[:, 0]*sign > 0].reshape(28, 6, 3).mean(1)
                             for x in (opened, closed)]
            middle = abs(before[:, 0]-before[:, 0].mean()) < .005
            start = before[middle, 1]
            stop = after[middle, 1]
            assert np.ptp(start) > .006 and np.ptp(stop) < .0005
            assert abs((start.max()-stop.mean())/np.ptp(start)-fraction) < .06
        print(actor, age, 'measured lid motion passed')

    def frame(folder, name):
        with Image.open(folder/(name+'.png')) as im:
            return np.asarray(im.convert('RGB'), dtype=int)

    for age in (*AGES, 34):
        rest = frame(frames, f'age-{age}')
        prior = frame(baseline, f'age-{age}')
        closed = frame(frames, f'blink-{age}')
        assert np.max(abs(rest-prior)) <= 1
        delta = np.max(abs(rest-closed), axis=2)
        # Bound indirect shadow changes below the eyes, including the jersey.
        assert delta[350:].max() <= 4 and np.count_nonzero(delta[350:]) <= 64
        if actor == 'iris':
            patch = closed[261:280, 220:385]
            assert not (patch[:, :, 2] > patch[:, :, 0]).any()
        counts = [int((delta[250:300, x:x+70] > 8).sum()) for x in (212, 312)]
        print(actor, age, 'blink pixels', counts)
        assert min(counts) > 160
    partial = frame(frames, 'blink-partial')
    assert not np.array_equal(partial, closed) and not np.array_equal(partial, rest)
    print('PASS catalog blink', actor)


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

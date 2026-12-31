"""Verify the moisture-only morph channels and matched DPR2 portraits."""
import sys
from pathlib import Path
import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_lashes import AGES, Mesh, curves, geometry


def verify(checkout, pack):
    path = pack/'head.gltf'
    actor = None
    if not path.exists():
        path, = pack.glob('VividHeads/*/*-short.gltf')
        actor = path.stem.split('-')[0]
    h = Mesh(path, portrait=True)
    doc = h.doc
    node, = [n for n in doc['nodes'] if n['name'] == 'Lashes']
    assert doc['nodes'].index(node) in doc['nodes'][0]['children']
    mesh = doc['meshes'][node['mesh']]
    lash, = mesh['primitives']
    names = mesh['extras']['targetNames']
    assert names[:-8] == h.names and len(lash['targets']) == len(names)
    assert doc['materials'][lash['material']]['name'] == 'Lashes'
    texels = sum(2*len(p['targets'])*doc['accessors'][p['attributes']['POSITION']]['count']
                 for m in doc['meshes'] for p in m['primitives'])
    assert texels <= 2**24
    dry, wet = [curves(checkout, h, actor, wet=state) for state in (False, True)]
    for index, (a, b) in enumerate(zip(dry, wet, strict=True)):
        age = AGES[index//2]
        name = ('VIVID_WET_CLOSED_' if index % 2 else 'VIVID_WET_OPEN_')+str(age)
        target = lash['targets'][names.index(name)]
        for field, initial, changed in zip(('POSITION', 'NORMAL'), geometry(a), geometry(b), strict=True):
            diff = h.read(target[field])
            assert len(diff) == 331*11*3
            assert np.max(np.abs(initial+diff-changed)) < 1e-7
            if field == 'POSITION':
                shift = np.linalg.norm(diff.reshape(331, 11, 3, 3).mean(2), axis=-1)
                assert shift[:, 0].max() < 1e-8
                assert np.median(shift[:, -1]) > .0001
    print('PASS wet lash roots and tips', actor or 'nobody', 'morph texels', texels)


def frames(root, actor):
    def read(stage, img):
        with Image.open(root/actor/stage/(img+'.png')) as frame:
            return np.asarray(frame.convert('RGB'), dtype=np.int16)
    for name in ['dry', 'reset', '34-50']+[f'{a}-{b}' for a in (*AGES, 34) for b in (0, 100)]:
        a, b = [read(stage, name) for stage in ('tone7', 'wetlash')]
        assert a.shape == b.shape == (1262, 1262, 3)
        delta = np.max(np.abs(a-b), axis=2)
        h, w = delta.shape
        y, x = np.where(delta > 2)
        if name in ('dry', 'reset'):
            assert not len(y)
            continue
        band = (y>.33*h) & (y<.49*h) & (x>.30*w) & (x<.68*w)
        left = np.sum(band & (x < .48*w))
        right = np.sum(band & (x >= .48*w))
        print(actor, name, 'eye pixels', left, right, 'outside', np.sum(~band))
        # Independently advancing jaw drops below the eyes can differ
        # between browser sessions. Require a bilateral ocular change.
        assert min(left, right) > 5
        assert np.all(band | (y >= .49*h))
    print('PASS paired wet eye frames', actor)


if __name__ == '__main__':
    if sys.argv[1] == 'frames':
        for actor in sys.argv[3:]:
            frames(Path(sys.argv[2]), actor)
    else:
        for folder in sys.argv[2:]:
            verify(Path(sys.argv[1]).resolve(), Path(folder))

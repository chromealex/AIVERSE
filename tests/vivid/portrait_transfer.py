"""Check the two baked catalog packs against the distributed CC0 heads."""
import json
from pathlib import Path
import sys
from zipfile import ZipFile

import numpy as np


def verify(archive, root, identity):
    path, = list(root.glob('VividHeads/*/*-short.gltf'))
    original = json.loads(archive.read(path.relative_to(root).as_posix()))
    doc = json.loads(path.read_text())
    folder = path.parent
    data = [(folder / b['uri']).read_bytes() for b in doc['buffers']]
    assert data[0] == archive.read((path.relative_to(root).parent / 'heads.bin').as_posix())
    assert b'MIT License' in (folder / 'Nobody-LICENSE').read_bytes()
    mesh, = doc['meshes']
    names = mesh['extras']['targetNames']
    before = original['meshes'][0]
    assert names[:-3] == before['extras']['targetNames']
    assert names[-3:] == ['VIVID_TRANSFER_8', 'VIVID_TRANSFER_58', 'VIVID_TRANSFER_90']
    assert mesh['weights'] == before['weights'] + [0]*3
    channel = names.index('VIVID_ID_' + identity)

    def read(index):
        a = doc['accessors'][index]
        view = doc['bufferViews'][a['bufferView']]
        return np.frombuffer(data[view['buffer']], '<f4', a['count']*3,
                             view.get('byteOffset', 0)+a.get('byteOffset', 0)).reshape(-1, 3)

    seen = set()
    for part, old in zip(mesh['primitives'], before['primitives'], strict=True):
        assert dict(part, targets=part['targets'][:-3]) == old
        key = doc['materials'][part['material']]['name']
        seen.add(key)
        x = read(part['attributes']['POSITION']) + read(part['targets'][channel]['POSITION'])
        for age, target in zip((8, 58, 90), part['targets'][-3:]):
            d = read(target['POSITION'])
            assert d.shape == x.shape and np.isfinite(d).all()
            assert np.linalg.norm(d, axis=1).max() < .08
            assert np.linalg.norm(read(target['NORMAL']), axis=1).max() < 1
            if key == 'Eyes':
                for side in (-1, 1):
                    assert np.abs(np.ptp(d[x[:, 0]*side > 0], axis=0)).max() < .001
            if key == 'Skin':
                nose = x[:, 2].argmax()
                if age == 8:
                    assert d[nose, 2] < -.003
                    assert np.ptp((x+d)[:, 1]) < np.ptp(x[:, 1])
                if age == 90:
                    assert d[nose, 1] < -.001
                print(identity, age, 'nose delta mm', (d[nose]*1000).round(2).tolist())
    assert seen == {'Skin', 'Eyes', 'Brows', 'LidMargin', 'Lashes', 'Hair'}
    print(identity, 'six surfaces verified')


with ZipFile(sys.argv[1]) as catalog:
    for actor, pack in zip(('iris', 'omar'), sys.argv[2:], strict=True):
        verify(catalog, Path(pack), actor)

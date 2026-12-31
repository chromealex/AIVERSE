"""Check tube geometry and paired Renderer3D captures at three distances."""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def tubes(root, actor, variant):
    pack = root/f'{variant}-{actor}'
    path = pack/'head.gltf'
    if not path.exists():
        path, = pack.glob('VividHeads/*/*-short.gltf')
    mesh = Mesh(path, portrait=True)
    doc = mesh.doc
    node, = [n for n in doc['nodes'] if n['name'] == 'Lashes']
    primitive, = doc['meshes'][node['mesh']]['primitives']
    return mesh, primitive


def geometry(root, actor):
    old, source = tubes(root, actor, 'wetlash')
    new, target = tubes(root, actor, 'fibreaa')
    uv = new.read(target['attributes'].pop('TEXCOORD_0')).reshape(-1, 11, 3, 2)
    assert source == target
    assert old.doc['accessors'] == new.doc['accessors'][:-1]
    assert old.doc['bufferViews'] == new.doc['bufferViews'][:-1]
    for i, buf in enumerate(old.doc['buffers']):
        extra = uv.size*4 if buf['uri'] == 'fibres.bin' else 0
        assert len(new.buffers[i]) == len(old.buffers[i])+extra
        assert new.buffers[i].startswith(old.buffers[i])
    mat = new.doc['materials'][target['material']]
    assert mat['alphaMode'] == 'BLEND' and not mat['doubleSided']
    assert mat['extras']['aiverseFibreRadius'] == dict(version=1, minPixels=.72)
    p = old.read(source['attributes']['POSITION']).reshape(-1, 11, 3, 3)
    r = np.linalg.norm(p-p.mean(axis=2, keepdims=True), axis=3).mean(axis=2)
    assert np.allclose(uv[..., 0], r[..., None]*1000)
    assert np.allclose(uv[..., 1], np.linspace(0, 1, 11)[None, :, None])
    assert (np.diff(r, axis=1) < 0).all()
    print('PASS unchanged geometry and taper', actor, len(r))


def compare(folder, zoom, blink):
    def read(stage):
        with Image.open(folder/stage/f'{zoom}-{blink}.png') as image:
            return np.asarray(image.convert('L'), dtype=np.float32)

    before, after = read('wetlash'), read('fibreaa')
    mask = np.abs(after-before) > 2
    y, x = np.where(mask)
    h, w = mask.shape
    x, y = (x/w-.5)*100/zoom, (y/h-.5)*100/zoom

    def residual(im):
        mean = sum(np.roll(im, i, j) for i in (-1, 1) for j in (0, 1))/4
        return np.abs(mean-im)[mask].mean()

    a, b = residual(before), residual(after)
    print(folder.name, zoom, blink, len(x), *(round(float(v), 3) for v in
          (x.min(), x.max(), y.min(), y.max(), a, b, (after-before)[mask].mean())))
    assert len(x) > 100 and -.19 < x.min() < 0 < x.max() < .19
    assert -.16 < y.min() and y.max() < .025
    assert .1 < b < a


if __name__ == '__main__':
    frames, packs = map(Path, sys.argv[1:])
    print('actor zoom blink pixels x0 x1 y0 y1 residualBefore residualAfter meanShift')
    for actor in ('nobody', 'iris', 'omar'):
        geometry(packs, actor)
        for zoom in (100, 200, 300):
            for blink in (0, 50, 100):
                compare(frames/actor, zoom, blink)
    print('PASS 27 paired lash captures')

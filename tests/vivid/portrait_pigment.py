"""Verify transferred pigment, UV landmark protection and unchanged other maps."""
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, map_coordinates


def verify(atlas, original, output):
    path, = output.glob('VividHeads/*/*-short.gltf')
    identity = path.stem.split('-')[0]
    doc = json.loads(path.read_text())
    old = json.loads((original / path.relative_to(output)).read_text())
    look = json.loads((output / 'looks' / (identity+'.json')).read_text())
    assert look['materials']['VIVID_TRANSFER_Skin'] == 'skin'
    assert 'Skin' not in look['materials']
    for group in ('meshes', 'buffers', 'textures', 'accessors', 'nodes'):
        assert doc[group] == old[group]
    skin, = (m for m in doc['materials'] if m['name'] == 'VIVID_TRANSFER_Skin')
    index = skin['pbrMetallicRoughness']['baseColorTexture']['index']
    image = doc['textures'][index]['source']
    assert doc['images'][image]['uri'] == 'age-pigment.png'
    for ref in doc['images'] + doc['buffers']:
        if ref['uri'] == 'age-pigment.png':
            continue
        p = path.parent / ref['uri']
        assert p.read_bytes() == (original / p.relative_to(output)).read_bytes()
    source = path.parent / old['images'][image]['uri']
    base = np.asarray(Image.open(source).convert('RGB'))
    pixels = np.asarray(Image.open(path.parent / 'age-pigment.png'))
    assert pixels.shape == (4096, 4096, 3)
    # Independent check on the forehead between the hairline and brows.
    y, x = np.mgrid[1000:1116, 1599:1646]
    u = (x+.5)/2048
    v = (y+.5)/2048
    fx = .5+(.51684-v)*(2.16+.48*(u-.78)/.054)
    fy = .836-.154*(u-.78)/.054
    correlations = []
    for i, age in enumerate((8, 24, 58, 90)):
        row, col = divmod(i, 2)
        tile = pixels[row*2048:(row+1)*2048, col*2048:(col+1)*2048]
        diff = tile.astype(np.int16)-base
        assert not diff[:, :1520].any() and not diff[:850].any() and not diff[1260:].any()
        for a, b in ((.906, .51684), (.824, .48084), (.824, .55284)):
            j, k = int(b*2048), int(a*2048)
            assert not diff[j-6:j+6, k-6:k+6].any()
        src = atlas[row*1024:(row+1)*1024, col*1024:(col+1)*1024, 1].astype(float)
        direct = map_coordinates(src, (fy*1024-.5, fx*1024-.5), order=1)
        def detail(t):
            return (t-gaussian_filter(t, 3)).ravel()
        actual = detail(diff[y, x, 1].astype(float))
        score = np.corrcoef(actual, detail(direct))[0, 1]
        assert score > .8
        assert np.max(abs(diff[970:1130, 1598:1646].mean((0, 1)))) < 10
        correlations.append(round(float(score), 3))
    print(identity, 'forehead correlations for 8, 24, 58, 90', correlations)


if __name__ == '__main__':
    atlas = np.asarray(Image.open(Path(sys.argv[1]) / 'pigment.png'))
    for i in (2, 4):
        verify(atlas, Path(sys.argv[i]), Path(sys.argv[i+1]))

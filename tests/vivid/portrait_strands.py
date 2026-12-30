"""Verify scalp and brow attachments independently of the offline projection."""
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image
from scipy.spatial import cKDTree

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def verify(pack, original, brows=False):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h = Mesh(path)
    old = Mesh(original / path.relative_to(pack))
    parts = h.mesh['primitives']
    names = [h.doc['materials'][p['material']]['name'] for p in parts]
    profile = json.loads((pack/'looks'/(actor+'.json')).read_text())
    assert 'Hair' not in names and 'Hair' not in profile['materials']
    assert names[-2:] == ['VIVID_AGE_Chestnut', 'VIVID_AGE_Ash']
    assert all(profile['materials'][n] == 'hair' for n in names[-2:])
    assert h.buffers[:-1] == old.buffers
    replaced = 'Brows' if brows else 'Hair'
    assert replaced not in names and replaced not in profile['materials']
    assert parts[:-2] == [p for p in old.mesh['primitives'] if old.doc['materials'][p['material']]['name'] != replaced]
    if brows:
        assert names[-4:-2] == names[-2:] and h.doc['materials'] == old.doc['materials']
    skin = parts[0]
    faces = h.read(skin['indices']).reshape(-1, 3)
    with Image.open(path.parent/'age-pigment.png') as img:
        atlas = np.asarray(img)
    with Image.open(original/path.parent.relative_to(pack)/'age-pigment.png') as img:
        base = np.asarray(img)
    assert np.all(atlas <= base)
    coverage = {}
    for tile, age in enumerate((8, 24, 58, 90, 34)):
        def resolve(part, key):
            x = h.channel(part, None, key)+h.channel(part, 'VIVID_ID_'+actor, key)
            if age != 34:
                x -= (1-.7541036990928056)*h.channel(part, 'VIVID_TRANSFER_58', key)
                if age != 24:
                    x += h.channel(part, 'VIVID_TRANSFER_'+str(age), key)
            return x
        points = resolve(skin, 'POSITION')
        tree = cKDTree(points[faces].mean(1))
        active = 0
        all_roots = 0
        max_error = 0
        for p in parts[-2:]:
            x = resolve(p, 'POSITION')
            normal = resolve(p, 'NORMAL')
            assert np.isfinite(x).all() and np.linalg.norm(normal, axis=1).min() > .001
            if age == 34:
                t = h.channel(p, None, 'TANGENT')
                assert np.max(abs(np.linalg.norm(normal, axis=1)-1)) < 1e-6
                assert np.max(abs(np.linalg.norm(t[:, :3], axis=1)-1)) < 1e-6
                assert np.max(abs((normal*t[:, :3]).sum(1))) < 1e-6
            uv = h.channel(p, None, 'TEXCOORD_0')
            color = h.channel(p, None, 'COLOR_0')
            assert np.all((color >= 0) & (color <= 1))
            j = np.flatnonzero(uv[::2, 0] == 0)*2
            end = np.r_[j[1:], len(x)]-2
            assert np.isin(end-j, [8, 12] if brows else [6, 10]).all()
            active += (np.linalg.norm(x[j]-x[end], axis=1) > .0001).sum()
            roots = (x[j]+x[j+1])*.5
            if brows:
                assert np.all(abs(roots[:, 0]) > .006)
                assert np.all(abs(roots[:, 0]) < .07)
                assert np.all(abs(roots[:, 1]) < .035)
                assert np.all(roots[:, 2] > -.025)
                assert np.any(roots[:, 0] > 0) and np.any(roots[:, 0] < 0)
            all_roots += len(j)
            # Project back to candidate triangles. The rebased root
            # midpoint must be on the actual skin plane, inside the face.
            for start in range(0, len(roots), 512):
                q = roots[start:start+512]
                _, ids = tree.query(q, k=64)
                a, b, c = points[faces[ids]].transpose(2, 0, 1, 3)
                e, f, d = b-a, c-a, q[:, None]-a
                n = np.cross(e, f)
                magnitude = np.maximum(1e-20, (n*n).sum(2))
                u = (np.cross(d, f)*n).sum(2)/magnitude
                v = (np.cross(e, d)*n).sum(2)/magnitude
                error = abs((d*n).sum(2))/np.sqrt(magnitude)
                error[(u < -.0001) | (v < -.0001) | (u+v > 1.0001) | (magnitude < 1e-19)] = np.inf
                max_error = max(max_error, error.min(1).max())
        coverage[age] = active
        print(actor, age, 'roots', all_roots, 'active', active, 'max error microns', round(max_error*1e6, 4))
        assert max_error < 1e-6
        if brows:
            assert all_roots == 5255
        else:
            assert all_roots > 30000
        if age != 34:
            r, c = divmod(tile, 2)
            bounds = np.s_[r*2048:(r+1)*2048, c*2048:(c+1)*2048]
            delta = base[bounds]-atlas[bounds]
            if brows:
                assert (delta[:, :, 0] > 4).sum() > 500
                y, x = np.where(np.any(delta, axis=2))
                assert x.min() >= 1640 and x.max() < 1730 and y.min() > 900 and y.max() < 1220
            else:
                assert (delta[:, :, 0] > 4).sum() > 20000
                assert not delta[990:1100, 1710:1920].any()
    if brows:
        assert len(set(coverage.values())) >= 4
    else:
        assert coverage[24] > coverage[58] > coverage[90] > 6000


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))

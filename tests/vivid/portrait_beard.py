"""Compare live beard geometry with the pinned Nobody GPU rows and rest mesh."""
from pathlib import Path
import sys

import numpy as np
from scipy.spatial import cKDTree

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from transfer_bust import Mesh


def verify(table, export, live):
    head = Mesh(live/'head.gltf')
    parts = head.mesh['primitives']
    texels = sum(2*len(p['targets'])*head.doc['accessors'][p['attributes']['POSITION']]['count']
                 for p in parts)
    print('Morph texels', texels)
    assert texels <= 1 << 24
    groups = []
    for p in parts:
        if head.doc['materials'][p['material']]['name'] not in ('VIVID_AGE_Chestnut', 'VIVID_AGE_Ash'):
            continue
        uv = head.channel(p, None, 'TEXCOORD_0')
        first = np.flatnonzero(uv[::2, 0] == 0)*2
        n = np.diff(np.r_[first, len(uv)])
        beard = np.isin(n, [4, 6, 16])
        root = first[beard]
        shade = head.channel(p, None, 'COLOR_0')
        assert np.array_equal(shade[root], shade[root+n[beard]-1])
        seed = np.floor(65536*uv[root, 1])
        groups.append((p, root, shade[root], seed, root+n[beard]-2))
    base = np.fromfile(table/'roots.bin', '<u4').reshape(-1, 12)
    adult = np.fromfile(table/'8.uniform', '<u4')[5]
    faces = np.fromfile(table/'triangles.bin', '<u4').reshape(-1, 3)
    vertices = head.doc['accessors'][parts[0]['attributes']['POSITION']]['count']
    union = np.zeros(len(base), bool)
    for k, age in enumerate((8, 24, 58, 90)):
        rows = base if age == 58 else np.fromfile(table/f'{age}.bin', '<u4').reshape(-1, 12)
        h = rows.view('<f2').astype(float)
        active = ((base[:, 7] & 255) == 1) & (h[:, 8] > 0) & (h[:, 9] > 0)
        if age == 58:
            active[adult:] = False
        union |= active
        samples = h[active]
        assert len(samples) == {8: 34193, 24: 60666, 58: 46300, 90: 24497}[age]
        u, v = base[active, 1].copy().view('<u2').reshape(-1, 2).T/65535.
        weights = np.stack((1-u-v, u, v), axis=1)
        tri = faces[base[active, 0]]
        pos, normal = np.fromfile(export/str(age)/'head.bin', '<f4', 6*vertices).reshape(2, vertices, 3)
        def blend(values):
            return np.einsum('ij,ijk->ik', weights, values[tri])
        axis = blend(normal)
        axis /= np.linalg.norm(axis, axis=1, keepdims=True)
        origin = blend(pos)+axis*samples[:, 7:8]*.001
        actual = []
        for p, root, shade, seed, tip in groups:
            points = head.channel(p, None)
            if age != 58:
                points += head.channel(p, 'VIVID_AGE_'+str(age))
            left, right = points[root], points[root+1]
            radius = np.linalg.norm(left-right, axis=1)/2
            assert np.max(radius[shade[:, k] == 0]) < 2e-7
            actual.append(np.column_stack(((left+right)/2, seed, radius, shade[:, k],
                                           (points[tip]+points[tip+1])/2)))
        data = np.concatenate(actual)
        data = data[data[:, 5] > 0]
        assert len(data) == len(samples)
        # Match by both packed seed and surface position. Seed alone collides.
        error, hit = cKDTree(data[:, :4]).query(np.column_stack((origin, base[active, 7] >> 16)))
        assert error.max() < 1e-7 and len(np.unique(hit)) == len(data)
        radius = samples[:, 9]*1e-6
        if head.mesh['extras'].get('vividPortraitFibres'):
            lifted = (samples[:, 19] <= 0) & (samples[:, 7] > 0)
            b8 = samples[lifted, 7]/.002
            radius[lifted] /= (1+2.3*b8)*(1+.8*b8)
        assert np.max(abs(data[hit, 4]-radius)) < 3e-8
        # Reconstruct the end of the circular arc from the local triangle
        # frame and the two curvature components, independent of tessellation.
        ab = pos[tri[:, 1]]-pos[tri[:, 0]]
        ac = pos[tri[:, 2]]-pos[tri[:, 0]]
        xy = rows.view('<i2')[active, 4:6].astype(float)
        tangent = xy[:, :1]*ab+xy[:, 1:]*ac
        tangent -= axis*(axis*tangent).sum(1, keepdims=True)
        tangent /= np.linalg.norm(tangent, axis=1, keepdims=True)
        area = 1000*np.sqrt(np.linalg.norm(np.cross(ab, ac), axis=1))
        rest = samples[:, 18]
        strain = np.where(rest > 0, 1-area/np.maximum(rest, 1e-10), 0)
        tilt = samples[:, 6:7]+.436*np.clip(strain, -.3, .5)[:, None]
        initial = tangent*np.cos(tilt)+axis*np.sin(tilt)
        up = axis*np.cos(tilt)-tangent*np.sin(tilt)
        curvature = up*samples[:, 10:11]+np.cross(axis, tangent)*samples[:, 11:12]
        rate = np.maximum(.001, np.linalg.norm(curvature, axis=1, keepdims=True))
        angle = samples[:, 8:9]*.001*rate
        tip = origin+initial*np.sin(angle)/rate+curvature*(1-np.cos(angle))/rate**2
        tip_error = np.linalg.norm(data[hit, 6:]-tip, axis=1)
        print(age, 'max tip error um', round(tip_error.max()*1e6, 4))
        assert tip_error.max() < 1e-7
        red = samples[:, 13]
        extinction = .697*samples[:, 12]+np.maximum(.4*red, -1.04*red)
        light = np.exp(-3.6*np.maximum(0, extinction))
        assert np.max(abs(data[hit, 5]-light)) < 1e-7
        print(age, 'live', len(hit), 'max root error um', round(error.max()*1e6, 4),
              'mean transmission', round(light.mean(), 4))
    assert union.sum() == sum(len(g[1]) for g in groups)
    print('PASS beard union', union.sum())


def frames(previous, current):
    from PIL import Image
    for name in ['age-8', 'age-24', 'age-34', 'age-58', 'age-90',
                 'key-active', 'key-left-active', 'orbit--40', 'orbit-40',
                 'pressure-34-100', 'zoom-200']:
        a, b = [np.asarray(Image.open(folder/(name+'.png')).convert('RGB'), dtype=np.int16)
                for folder in (previous, current)]
        h, w = a.shape[:2]
        diff = np.max(abs(a-b), axis=2)
        y, x = np.where(diff > 3)
        print(name, 'changed', len(y), 'extent', np.round([min(x)/w, max(x)/w, min(y)/h, max(y)/h], 3))
        assert len(y) > 25
        if name.startswith('age-'):
            # The young rows include fine vellus hair above the brows.
            # Adult and elder terminal hairs start at the sideburns.
            top = .36 if name in ('age-58', 'age-90') else .2
            assert min(y) > top*h and max(y) > .6*h
            assert min(x) > .27*w and max(x) < .76*w
            assert np.count_nonzero(diff[int(.55*h):int(.82*h)] > 3) > 25
    print('PASS beard frames')


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:4]))
    if len(sys.argv) > 4:
        frames(*map(Path, sys.argv[4:]))

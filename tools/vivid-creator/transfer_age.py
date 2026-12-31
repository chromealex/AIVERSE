"""Bake Nobody age motion into a fresh VIVID Heads portrait pack (NumPy, SciPy)."""
import argparse
import json
from pathlib import Path
import re
from zipfile import ZipFile

import numpy as np
from scipy.ndimage import gaussian_filter, map_coordinates
from scipy.spatial import cKDTree


def vector(model, data, index):
    a = model['accessors'][index]
    view = model['bufferViews'][a['bufferView']]
    if (a['type'] != 'VEC3' or a['componentType'] != 5126 or 'sparse' in a
            or view.get('byteStride', 12) != 12 or view['buffer'] != 0):
        raise ValueError('Expected tightly packed VEC3 in the primary buffer')
    offset = view.get('byteOffset', 0) + a.get('byteOffset', 0)
    x = np.frombuffer(data, '<f4', a['count'] * 3, offset).reshape(-1, 3)
    if not np.isfinite(x).all():
        raise ValueError('Invalid vertex')
    return x.astype(float)


def read_anchor(source, age):
    folder = source / str(age)
    model = json.loads((folder / 'head.gltf').read_text())
    part = model['meshes'][0]['primitives'][0]
    data = (folder / 'head.bin').read_bytes()
    a = model['accessors'][part['indices']]
    view = model['bufferViews'][a['bufferView']]
    start = view.get('byteOffset', 0) + a.get('byteOffset', 0)
    return vector(model, data, part['attributes']['POSITION']), data[start:start + view['byteLength']]


def bake(source, archive, identity, output):
    folder = 'VividHeads/' + ('Female' if identity == 'iris' else 'Male')
    name = identity + '-short.gltf'
    model = json.loads(archive.read(folder + '/' + name))
    mesh, = model['meshes']
    buffer, = model['buffers']
    data = archive.read(folder + '/heads.bin')
    if buffer['uri'] != 'heads.bin' or mesh['name'] != 'VividHead':
        raise ValueError('Unsupported catalog')
    channel = mesh['extras']['targetNames'].index('VIVID_ID_' + identity)

    def geometry(part, key):
        return (vector(model, data, part['attributes'][key])
                + vector(model, data, part['targets'][channel][key]))

    parts = mesh['primitives']
    skin, eyes = [geometry(next(p for p in parts if
                           model['materials'][p['material']]['name'] == key), 'POSITION')
                  for key in ('Skin', 'Eyes')]
    base, topology = read_anchor(source, 24)
    eye = eyes[eyes[:, 0] > 0].mean(axis=0)
    eye[2] = 0
    origin = np.array([0, eye[1], 0])
    scale = np.array([eye[0] / .032, (skin[:, 1].max()-eye[1])/base[:, 1].max(),
                      skin[:, 2].max()/base[:, 2].max()])
    # Sample the nearest surface on a regular 5 mm lattice. Smooth in
    # volume so disconnected brows, lashes and hair share the skin field.
    step = .005
    lower = np.array([-.15, -.24, -.26])
    grid = np.mgrid[0:61, 0:81, 0:69].reshape(3, -1).T * step + lower
    nearest = cKDTree(base).query(grid)[1].reshape(61, 81, 69)
    extra = bytearray()

    def append(x):
        a = x.astype('<f4')
        model['bufferViews'].append(dict(buffer=1, byteOffset=len(extra), byteLength=a.nbytes))
        extra.extend(a.tobytes())
        model['accessors'].append(dict(bufferView=len(model['bufferViews'])-1, type='VEC3',
                                       componentType=5126, count=len(a),
                                       min=a.min(0).tolist(), max=a.max(0).tolist()))
        return len(model['accessors'])-1

    for age in (8, 58, 90):
        anchor, indices = read_anchor(source, age)
        if topology != indices or anchor.shape != base.shape:
            raise ValueError('Unpaired Nobody anchors')
        field = [gaussian_filter(axis[nearest], 2.4) for axis in ((anchor-base)*scale).T]

        def sample(x):
            uvw = ((x-origin)/scale-lower).T / step
            return np.stack([map_coordinates(c, uvw, order=1, mode='nearest') for c in field], 1)

        centers = eye * [[-1, 1, 1], [1, 1, 1]]
        sockets = sample(centers)

        def warp(x):
            # Blend both sockets continuously over the nasal bridge.
            radius = np.linalg.norm(x[:, None, :]-centers, axis=2)
            t = np.clip((radius-.020)/.023, 0, 1)
            w = (1-t)**2 * (1+2*t)
            total = w.sum(axis=1, keepdims=True)
            return (w @ sockets + sample(x)*np.maximum(0, 1-total))/np.maximum(1, total)

        for part in parts:
            points = geometry(part, 'POSITION')
            normal = geometry(part, 'NORMAL')
            normal /= np.linalg.norm(normal, axis=1, keepdims=True)
            # Inverse transpose of the local deformation gradient.
            jac = np.eye(3) + np.stack([(warp(points+d)-warp(points-d))/.001
                                        for d in np.eye(3)*.0005], axis=2)
            if np.linalg.det(jac).min() <= 0:
                raise ValueError('Fold in deformation field')
            moved = (np.linalg.inv(jac).transpose(0, 2, 1) @ normal[..., None])[..., 0]
            moved /= np.linalg.norm(moved, axis=1, keepdims=True)
            part['targets'].append(dict(POSITION=append(warp(points)), NORMAL=append(moved-normal)))
        mesh['extras']['targetNames'].append(f'VIVID_TRANSFER_{age}')
        mesh['weights'].append(0)
        for node in model['nodes']:
            if node.get('mesh') == 0 and 'weights' in node:
                node['weights'].append(0)

    root = output / folder
    output.mkdir(exist_ok=False)
    root.mkdir(parents=True)
    for image in model['images']:
        uri = image['uri']
        if not re.fullmatch(r'[\w-]+\.png', uri):
            raise ValueError('Invalid catalog image name')
        (root / uri).write_bytes(archive.read(folder + '/' + uri))
    (output / 'looks').mkdir()
    look = 'looks/' + identity + '.json'
    (output / look).write_bytes(archive.read(look))
    (root / 'heads.bin').write_bytes(data)
    (root / 'Nobody-LICENSE').write_bytes((source / 'live/LICENSE').read_bytes())
    (root / 'ages.bin').write_bytes(extra)
    model['buffers'].append(dict(uri='ages.bin', byteLength=len(extra)))
    (root / name).write_text(json.dumps(model, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('catalog')
    parser.add_argument('identity', choices=['iris', 'omar'])
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    with ZipFile(args.catalog) as catalog:
        bake(args.source, catalog, args.identity, args.output)

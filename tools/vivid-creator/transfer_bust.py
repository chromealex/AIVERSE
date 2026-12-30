"""Fit the Nobody Jersey mesh and close the open neck of a VIVID Heads portrait."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np

# Adult bind from the vivid_age_weight(24,34) regression in vivid_face.fdg.
MATURE = 1-.7541036990928056


class Mesh:
    def __init__(self, path):
        self.doc = json.loads(path.read_text())
        self.mesh, = self.doc['meshes']
        self.names = self.mesh['extras']['targetNames']
        self.buffers = []
        for b in self.doc['buffers']:
            name = b['uri']
            if Path(name).name != name or (path.parent/name).is_symlink():
                raise ValueError('Expected a local geometry buffer')
            self.buffers.append((path.parent/name).read_bytes())

    def read(self, index):
        a = self.doc['accessors'][index]
        view = self.doc['bufferViews'][a['bufferView']]
        n = {'VEC4': 4, 'VEC3': 3, 'VEC2': 2, 'SCALAR': 1}[a['type']]
        dtype = np.dtype({5126: '<f4', 5125: '<u4', 5123: '<u2'}[a['componentType']])
        if 'sparse' in a or view.get('byteStride', n*dtype.itemsize) != n*dtype.itemsize:
            raise ValueError('Expected a dense portrait accessor')
        offset = view.get('byteOffset', 0)+a.get('byteOffset', 0)
        data = np.frombuffer(self.buffers[view['buffer']], dtype, n*a['count'], offset)
        return data.reshape(-1, n).astype(float if n > 1 else int)

    def channel(self, part, name, key='POSITION'):
        layer = part['attributes'] if not name else part['targets'][self.names.index(name)]
        return self.read(layer[key])


def angles(x, center):
    return np.mod(np.arctan2(x[:, 2]-center[2], x[:, 0]-center[0])+np.pi/2, 2*np.pi)


def neck_loop(base, triangles, actor):
    # Split UV islands duplicate the back vertex. Weld for incidence only.
    _, ids, weld = np.unique(base.round(6), axis=0, return_index=True, return_inverse=True)
    t = weld[triangles]
    edges = np.stack((t, np.roll(t, -1, axis=1)), 2).reshape(-1, 2)
    pairs, count = np.unique(np.sort(edges, 1), axis=0, return_counts=True)
    boundary = ids[pairs[count == 1]]
    loop = np.unique(boundary)
    if len(loop) != 46 or len(boundary) != len(loop):
        raise ValueError('Expected the open VIVID Heads neck')
    points = actor[loop]
    center = (points.min(0)+points.max(0))/2
    loop = loop[np.argsort(angles(points, center))]
    for a, b in zip(loop, np.roll(loop, 1)):
        if not np.any((np.sort(boundary, 1) == sorted((a, b))).all(1)):
            raise ValueError('Non-radial neckline')
    return loop, angles(actor[loop], center)


def normals(points, triangles):
    a, b, c = points[triangles].transpose(1, 0, 2)
    faces = np.cross(b-a, c-a)
    result = np.zeros_like(points)
    for indices in triangles.T:
        np.add.at(result, indices, faces)
    length = np.linalg.norm(result, axis=1, keepdims=True)
    if length.min() < 1e-12:
        raise ValueError('Degenerate collar')
    return result/length


def fit(points, ring, n):
    # Place the inside hem below the neck edge even at the nape. Retain
    # the drape, thickness, folds and shoulder slope of the source.
    center = (ring.max(0)+ring.min(0))/2
    collar = points[:n]
    pivot = (collar.max(0)+collar.min(0))/2
    span = np.ptp(ring, axis=0)
    scale = (span+np.array([.055, 0, .057]))/np.ptp(collar, axis=0)
    scale[1] = .46
    local = points-pivot
    fade = np.clip((local[:, 1]+.14)/.10, 0, 1)
    fade = (fade*fade*(3-2*fade))[:, None]
    result = local*(1+fade*(scale-1))
    result[:, 1] += ring[:, 1].min()-.012-result[:n, 1].max()
    result[:, 0] += center[0]
    result[:, 2] += center[2]
    return result


def bridge(neck, collar):
    # Merge the two angular orders, advancing exactly one edge per face.
    n, m = len(neck), len(collar)
    events = np.argsort(np.r_[neck, collar])
    faces = []
    for row in range(5):
        for j in range(n):
            a, b = row*n+j, row*n+(j+1)%n
            faces.extend(((a, b, a+n), (b, b+n, a+n)))
    a, b = 6*n-1, 6*n+m-1
    for k in events:
        faces.append((a, 5*n+k, b))
        if k < n:
            a = 5*n+k
        else:
            b = 5*n+k
    return np.array(faces)


def loft(upper, lower, theta, phi, normal=False):
    # The shoulder flares outward as the neck descends. Follow that
    # curve in every delta stream to prevent cracks during interpolation.
    end = np.stack([np.interp(theta, phi, c, period=2*np.pi) for c in lower.T], 1)
    rows = [upper]
    for i in range(1, 6):
        t = i/6
        weight = t*t*(3-2*t) if normal else np.array([t*t, t, t*t])
        rows.append(upper+(end-upper)*weight)
    return np.vstack((*rows, lower))

def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar') or output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Expected a catalog head and a fresh output directory')
    head = Mesh(path)
    body = Mesh(live/'head.gltf')
    doc = head.doc
    skin = head.mesh['primitives'][0]
    if doc['materials'][skin['material']]['name'] != 'VIVID_TRANSFER_Skin':
        raise ValueError('Bake catalog pigmentation before fitting the bust')
    jersey, = (p for p in body.mesh['primitives'] if
               body.doc['materials'][p['material']]['name'] == 'Jersey')
    faces = body.read(jersey['indices']).reshape(-1, 3)
    n = int(faces[0, 2])
    if n != 160 or len(faces) != 2*(19520-n):
        raise ValueError('Unexpected Nobody jersey topology')
    data = bytearray()

    def append(values, indices=False):
        a = values.astype('<u4' if indices else '<f4')
        if not np.isfinite(a).all():
            raise ValueError('Invalid bust geometry')
        doc['bufferViews'].append(dict(buffer=len(head.buffers), byteOffset=len(data), byteLength=a.nbytes))
        data.extend(a.tobytes())
        doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, count=len(a),
                                     componentType=5125 if indices else 5126,
                                     type='SCALAR' if indices else f'VEC{a.shape[1]}',
                                     min=a.min(0).tolist(), max=a.max(0).tolist()))
        return len(doc['accessors'])-1

    identity = 'VIVID_ID_'+actor
    base = head.channel(skin, None)
    model = base+head.channel(skin, identity)
    ring, theta = neck_loop(base, head.read(skin['indices']).reshape(-1, 3), model)
    # Six rows turn back under the collar on the measured body. Trim
    # the concealed return and stitch directly to the inner lip. Keep
    # its rounded normals from the full garment before cutting.
    cut = 6*n
    # Some catalog necks extend into the shoulders. Fit only the
    # lower neck of the selected identity. Preserve all face vertices,
    # including the chin and all other catalog identity coefficients.
    adjusted = {}
    excess = max(0., -model[ring, 1].mean()-.149)
    depth = np.clip((-model[:, 1]-.100)/.030, 0, 1)
    back = np.clip((-model[:, 2]-.018)/.022, 0, 1)
    cutback = back*back*(3-2*back)
    slope = min(.55, excess/(-model[ring, 1].mean()-.115))
    # Integral of smoothstep gives a continuous vertical tangent.
    amount = .030*(depth**3-.5*depth**4)+np.maximum(-model[:, 1]-.130, 0)
    offset = slope*amount*cutback
    dy = 1-slope*depth**2*(3-2*depth)*cutback
    dz = -slope*amount*6*back*(1-back)/.022
    original_normal = head.channel(skin, None, 'NORMAL')
    bind_normal = original_normal+head.channel(skin, identity, 'NORMAL')

    def transform_normal(x):
        result = x.copy()
        result[:, 1] /= dy
        result[:, 2] -= result[:, 1]*dz
        result /= np.linalg.norm(result, axis=1, keepdims=True)
        result[offset == 0] = x[offset == 0]
        return result

    new_normal = transform_normal(bind_normal)
    for name in (identity, 'VIVID_TRANSFER_8', 'VIVID_TRANSFER_58', 'VIVID_TRANSFER_90'):
        position = head.channel(skin, name)
        normal = head.channel(skin, name, 'NORMAL')
        if name == identity:
            position[:, 1] += offset
            moved = new_normal-original_normal
        else:
            position[:, 1] = position[:, 1]*dy+position[:, 2]*dz
            moved = transform_normal(bind_normal+normal)-new_normal
        normal[offset > 0] = moved[offset > 0]
        adjusted[name] = position, normal
    model[:, 1] += offset
    samples = {}
    source = body.channel(jersey, None)
    for age in (8, 24, 58, 90):
        neck = model[ring].copy()
        if age != 24:
            neck += adjusted[f'VIVID_TRANSFER_{age}'][0][ring]
        cloth = source if age == 58 else source+body.channel(jersey, f'VIVID_AGE_{age}')
        fitted = fit(cloth, neck, n)
        samples[age] = fitted[cut:], normals(fitted, faces)[cut:]
    faces = faces[2*cut:]-cut
    # Use the same signed offsets as the skin. Neutral 34 remains implicit.
    shirt = {None: samples[24]}
    for age in (8, 58, 90):
        shirt[f'VIVID_TRANSFER_{age}'] = tuple(v-b for v, b in zip(samples[age], samples[24]))
    cuff = samples[24][0][:n]
    phi = angles(cuff, (cuff.min(0)+cuff.max(0))/2)
    order = phi.argsort()
    if not np.all((order-np.roll(order, 1)) % n == 1):
        raise ValueError('Folded jersey boundary')
    phi = phi[order]
    seam = bridge(theta, phi)
    uv = head.channel(skin, None, 'TEXCOORD_0')[ring]
    end_uv = np.stack([np.interp(phi, theta, c, period=2*np.pi) for c in uv.T], 1)
    # Continue V in the same direction and at the same scale as the
    # source neck. Keep individual fibres from stretching down the seam.
    distance = np.clip((samples[24][0][order, 1]-model[ring, 1].mean())*-.95, .012, .048)
    end_uv[:, 1] += distance
    run = np.interp(theta, phi, distance, period=2*np.pi)
    seam_uv = np.vstack([uv+np.stack((np.zeros_like(run), run*i/6), 1)
                         for i in range(6)]+[end_uv])
    fabric = dict(indices=append(faces.reshape(-1, 1), True), material=len(doc['materials']), targets=[])
    doc['materials'].append(body.doc['materials'][jersey['material']])
    collar = dict(indices=append(seam.reshape(-1, 1), True), material=skin['material'], targets=[])
    empty = np.zeros_like(samples[24][0])
    zero = append(empty)
    for name in [None]+head.names:
        position, normal = shirt.get(name, (empty, empty))
        layer = dict(POSITION=append(position), NORMAL=append(normal)) if name in shirt else dict(POSITION=zero, NORMAL=zero)
        lower = position[order]
        if name in adjusted:
            positions, directions = adjusted[name]
            skin['targets'][head.names.index(name)] = dict(POSITION=append(positions), NORMAL=append(directions))
        else:
            positions = head.channel(skin, name)
            directions = head.channel(skin, name, 'NORMAL')
        upper = positions[ring]
        # Render the neck with the recipient's material and matching edge
        # normals. The lower edge meets the inner lip of the shirt band.
        outward = np.zeros_like(lower)
        if name is None:
            outward[:, 0] = np.sin(phi)*.8
            outward[:, 1] = .6
            outward[:, 2] = -np.cos(phi)*.8
        edge = dict(POSITION=append(loft(upper, lower, theta, phi)),
                    NORMAL=append(loft(directions[ring], outward, theta, phi, True)))
        if name is None:
            edge['TEXCOORD_0'] = append(seam_uv)
            collar['attributes'], fabric['attributes'] = edge, layer
        else:
            collar['targets'].append(edge)
            fabric['targets'].append(layer)
    head.mesh['primitives'].extend((collar, fabric))
    doc['buffers'].append(dict(uri='bust.bin', byteLength=len(data)))
    shutil.copytree(pack, output)
    target = output/path.relative_to(pack)
    (target.parent/'bust.bin').write_bytes(data)
    target.write_text(json.dumps(doc, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

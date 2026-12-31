"""Recover age-dependent facial detail after the broad catalog warp."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np
from scipy.spatial import cKDTree

from transfer_bust import MATURE, Mesh
from transfer_pigment import face_chart, smooth


def unit(x):
    return x / np.maximum(np.linalg.norm(x, axis=1, keepdims=True), 1e-10)


def chart(uv):
    u, v = uv.T
    across, down, side, width = face_chart(u, v)
    # Match the pigment projection. Keep the inner eyelids, nostrils,
    # lip seam and brow attachments on the original smooth field.
    weight = smooth((width-abs(side))/.018)*smooth((u-.759)/.024)*smooth((.962-u)/.022)
    for center, offset, length, radius in [
            (.834, .036, .010, .022), (.88, .006, .014, .014), (.91, 0, .014, .033)]:
        r = np.hypot((u-center)/length, (abs(side)-offset)/radius)
        weight *= smooth((r-1)/.52)
    return np.column_stack((across, down)), weight[:, None]


def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar') or output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Expected a catalog portrait and separate output')
    head = Mesh(path)
    body = Mesh(live/'head.gltf')
    skin = head.mesh['primitives'][0]
    ref = body.mesh['primitives'][0]
    if head.doc['materials'][skin['material']]['name'] != 'VIVID_TRANSFER_Skin':
        raise ValueError('Expected the transferred catalog skin')
    uv, mask = chart(head.channel(skin, None, 'TEXCOORD_0'))
    active = mask[:, 0] > 0
    # In the Nobody chart one unit spans about 400 mm. Sample the
    # change relative to 24 years at two scales to remove the broad
    # motion already applied to the skull by transfer_age.
    tree = cKDTree(body.channel(ref, None, 'TEXCOORD_0'))
    distance, index = tree.query(uv[active], k=192)

    def kernel(sigma):
        w = np.exp(-.5*((distance-distance[:, :1])*(distance+distance[:, :1]))/sigma**2)
        return w/w.sum(axis=1, keepdims=True)

    broad = kernel(.018)
    fine = kernel(.003)-broad
    youth = kernel(.009)-broad

    def signal(age, channel):
        target = None if age == 58 else 'VIVID_AGE_'+str(age)
        delta = -body.channel(ref, 'VIVID_AGE_24', channel)
        if target:
            delta += body.channel(ref, target, channel)
        band = youth if age == 8 else fine
        result = np.zeros((len(mask), 3))
        result[active] = np.einsum('ij,ijk->ik', band, delta[index])
        return result

    data = bytearray()

    def append(a):
        values = a.astype('<f4')
        if not np.isfinite(values).all():
            raise ValueError('Invalid relief channel')
        doc = head.doc
        doc['bufferViews'].append(dict(buffer=len(head.buffers), byteOffset=len(data), byteLength=values.nbytes))
        data.extend(values.tobytes())
        doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, type='VEC3',
                                     componentType=5126, count=len(values),
                                     min=values.min(0).tolist(), max=values.max(0).tolist()))
        return len(doc['accessors'])-1

    identity = 'VIVID_ID_'+actor
    base = unit(head.channel(skin, None, 'NORMAL')+head.channel(skin, identity, 'NORMAL'))
    for age in (58, 8, 90):
        name = 'VIVID_TRANSFER_'+str(age)
        pos = head.channel(skin, name)
        normal = head.channel(skin, name, 'NORMAL')
        n = unit(base+normal)
        # Keep displacement normal to the recipient surface, and
        # transport only the tangential change of the shading normal.
        height = np.sum(signal(age, 'POSITION')*n, axis=1, keepdims=True)
        detail = signal(age, 'NORMAL')
        tangent = detail-n*np.sum(detail*n, axis=1, keepdims=True)
        slope = tangent/np.sqrt(1+np.sum(tangent*tangent, axis=1, keepdims=True)/.36)
        shift = .0015*np.tanh(height/.0015)*mask
        tilt = unit(n+mask*slope)-n
        offset = n*shift
        if age == 58:
            bind_offset, bind_tilt = MATURE*offset, MATURE*tilt
        if age == 8:
            # The signed adult bind would otherwise invert mature folds
            # on a child. Keep only the wider changes in cheek volume.
            offset = bind_offset+offset
            tilt = bind_tilt+tilt
        skin['targets'][head.names.index(name)] = dict(POSITION=append(pos+offset), NORMAL=append(normal+tilt))
    head.doc['buffers'].append(dict(uri='relief.bin', byteLength=len(data)))
    shutil.copytree(pack, output)
    target = output/path.relative_to(pack)
    (target.parent/'relief.bin').write_bytes(data)
    target.write_text(json.dumps(head.doc, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

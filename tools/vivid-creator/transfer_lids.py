"""Fit measured eyelid closure to catalog margins, lashes and globes."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np
from scipy.interpolate import PchipInterpolator

from transfer_bust import Mesh, MATURE
from transfer_strands import unit
from transfer_pigment import smooth

AGES = (8, 24, 58, 90)


def sparse(mesh, part, age, key='POSITION'):
    target = part['targets'][mesh.names.index('VIVID_BLINK_'+str(age))]
    a = mesh.doc['accessors'][target[key]]
    result = np.zeros((a['count'], 3))
    if 'sparse' not in a:
        return result
    entry = a['sparse']

    def values(field, dtype, n):
        item = entry[field]
        view = mesh.doc['bufferViews'][item['bufferView']]
        return np.frombuffer(mesh.buffers[view['buffer']], dtype, n*entry['count'],
                             view.get('byteOffset', 0)+item.get('byteOffset', 0))

    if entry['indices']['componentType'] != 5125:
        raise ValueError('Expected Nobody uint32 motion indices')
    result[values('indices', '<u4', 1)] = values('values', '<f4', 3).reshape(-1, 3)
    return result


def pose(head, part, actor, age, key='POSITION'):
    x = head.channel(part, None, key)+head.channel(part, 'VIVID_ID_'+actor, key)
    x -= MATURE*head.channel(part, 'VIVID_TRANSFER_58', key)
    if age != 24:
        x += head.channel(part, 'VIVID_TRANSFER_'+str(age), key)
    return x


def blink(points, margin, sign, ratio, lashes=False):
    # The catalog margin is a closed tube with six points per section.
    # Split the arch at the two canthi and parameterize by lateral reach.
    loop = margin[margin[:, 0]*sign > 0].reshape(28, 6, 3).mean(1)
    loop[:, 0] *= sign
    loop = np.roll(loop, -loop[:, 0].argmin(), axis=0)
    end = loop[:, 0].argmax()
    arcs = [loop[:end+1], np.vstack((loop[0], loop[end:][::-1]))]
    arcs.sort(key=lambda arc: arc[:, 1].mean())
    x, y, z = points.T
    t = sign*x
    at = np.clip(t, loop[0, 0], loop[end, 0])
    def curve(arc):
        arc = arc[arc[:, 0].argsort()]
        return PchipInterpolator(arc[:, 0], arc[:, 1:], axis=0)(at).T

    (lower, back), (upper, front) = map(curve, arcs)
    gap = np.maximum(upper-lower, 0)
    top = y > (upper+lower)*.5
    fraction = np.where(top, -ratio, 1-ratio)
    edge = np.where(top, upper, lower)
    offset = np.where(top, y-edge, edge-y)
    weight = smooth((.015-offset)/.014)*smooth((z-np.minimum(front, back)+.009)/.006)
    weight *= smooth((.003-abs(at-t))/.003)
    if lashes:
        weight = smooth((.007-abs(at-t))/.007)
    result = points.copy()
    result[:, 1] += weight*gap*fraction
    # Carry the lower rim forward to meet the upper lid over the cornea.
    depth = np.where(top, front, back)
    contact = np.maximum(front, back)+gap*.12
    result[:, 2] += weight*(contact-depth)
    return result


def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar') or output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Expected a separate output pack')
    h, ref = Mesh(path), Mesh(live/'head.gltf')
    doc = h.doc
    parts = h.mesh['primitives']
    names = [doc['materials'][p['material']]['name'] for p in parts]
    if 'VIVID_BLINK_8' in h.names or names[0] != 'VIVID_TRANSFER_Skin':
        raise ValueError('Expected an open catalog face')
    lid = parts[names.index('LidMargin')]
    source = ref.mesh['primitives'][0]
    globe, = (p for p in ref.mesh['primitives'] if ref.doc['materials'][p['material']]['name'] == 'LeftEye')
    data = bytearray()

    def store(values):
        doc['bufferViews'].append(dict(buffer=len(h.buffers), byteOffset=len(data), byteLength=values.nbytes))
        data.extend(values.tobytes())
        return len(doc['bufferViews'])-1

    def append(count, delta=None):
        a = dict(componentType=5126, count=count, type='VEC3', min=[0]*3, max=[0]*3)
        if delta is not None:
            if not np.isfinite(delta).all():
                raise ValueError('Non-finite lid')
            ids = np.flatnonzero(np.any(delta != 0, axis=1))
            if len(ids):
                d = delta[ids].astype('<f4')
                a.update(min=d.min(0, initial=0).tolist(), max=d.max(0, initial=0).tolist(),
                         sparse=dict(count=len(ids), indices=dict(bufferView=store(ids.astype('<u4')), componentType=5125),
                                     values=dict(bufferView=store(d))))
        doc['accessors'].append(a)
        return len(doc['accessors'])-1

    for age in AGES:
        movement = sparse(ref, source, age)
        retreat = sparse(ref, globe, age)[0]
        if retreat[2] >= 0:
            raise ValueError('Expected corneal retraction')
        margin = pose(h, lid, actor, age)
        h.mesh['weights'].append(0)
        h.names.append('VIVID_BLINK_'+str(age))
        shifts = {}
        for sign in (-1, 1):
            dy = movement[ref.channel(source, None)[:, 0]*sign > 0, 1]
            shifts[sign] = -dy.min()/np.ptp(dy)
        print(actor, age, 'upper lid fraction', np.round(list(shifts.values()), 3).tolist())
        for j, (name, p) in enumerate(zip(names, parts)):
            count = doc['accessors'][p['attributes']['POSITION']]['count']
            delta = normal = None
            if j == 0 or name in ('LidMargin', 'Lashes'):
                x = pose(h, p, actor, age)
                closed = x.copy()
                for sign, ratio in shifts.items():
                    mask = (x[:, 0]*sign > .006) & (x[:, 0]*sign < .060) & (abs(x[:, 1]) < .033)
                    closed[mask] = blink(x[mask], margin, sign, ratio, name == 'Lashes')
                delta = closed-x
                f = h.read(p['indices']).reshape(-1, 3)
                def directions(points):
                    a, b, c = points[f].transpose(1, 0, 2)
                    v = np.cross(b-a, c-a)
                    accum = np.zeros_like(points)
                    for slot in f.T:
                        np.add.at(accum, slot, v)
                    return unit(accum)
                n = unit(pose(h, p, actor, age, 'NORMAL'))
                normal = unit(n+directions(closed)-directions(x))-n
                normal[np.linalg.norm(normal, axis=1) < 1e-7] = 0
            elif name in ('LeftEye', 'RightEye'):
                delta = np.broadcast_to(retreat, (count, 3))
            target = dict(POSITION=append(count, delta))
            if normal is not None:
                target['NORMAL'] = append(count, normal)
            p['targets'].append(target)
    doc['buffers'].append(dict(uri='lids.bin', byteLength=len(data)))
    shutil.copytree(pack, output)
    dest = output/path.relative_to(pack)
    (dest.parent/'lids.bin').write_bytes(data)
    dest.write_text(json.dumps(doc, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

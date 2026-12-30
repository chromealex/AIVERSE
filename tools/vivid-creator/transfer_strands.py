"""Bind the measured Nobody scalp ribbons to an age-fitted VIVID Heads bust."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from scipy.spatial import cKDTree

from transfer_bust import Mesh

AGES = (8, 24, 58, 90)
# Adult bind from the vivid_age_weight(24,34) regression in vivid_face.fdg.
MATURE = 1-.7541036990928056


def unit(x):
    return x/np.maximum(np.linalg.norm(x, axis=-1, keepdims=True), 1e-12)


def attach(points, scalp, triangles):
    # Cast from the skull centre. Pick the closest radial surface so
    # a ray passing through an ear does not put hair on the outer rim.
    center = np.array([0, .026, -.078])
    scale = np.array([np.ptp(scalp[scalp[:, 1] > .035, 0])/.155,
                      (scalp[:, 1].max()-.026)/.09, (-scalp[:, 2].min()-.078)/.092])
    rays = unit((points-center)*scale)
    xyz = scalp[triangles]-center
    tree = cKDTree(unit(xyz.mean(1)))
    indices, weights, valid = [], [], []
    for start in range(0, len(rays), 1024):
        direction = rays[start:start+1024]
        candidates = tree.query(direction, k=48)[1]
        a, b, c = xyz[candidates].transpose(2, 0, 1, 3)
        e, f = b-a, c-a
        p = np.cross(direction[:, None, :], f)
        q = np.cross(-a, e)
        dot = lambda u, v: np.sum(u*v, axis=-1)
        with np.errstate(divide='ignore', invalid='ignore'):
            denom = dot(e, p)
            u = dot(-a, p)/denom
            v = dot(direction[:, None, :], q)/denom
            distance = dot(f, q)/denom
            ok = (u >= 0) & (v >= 0) & (u+v <= 1) & (distance > .045) & (distance < .175)
        distance[~ok] = np.inf
        pick = np.arange(len(direction)), distance.argmin(1)
        keep = np.isfinite(distance[pick])
        valid.extend(keep)
        indices.append(triangles[candidates[pick][keep]])
        s, t = u[pick][keep], v[pick][keep]
        weights.append(np.stack((1-s-t, s, t), axis=1))
    return np.array(valid), np.vstack(indices), np.vstack(weights)


def turn(x, before, after):
    # Shortest rotation between the two skin normals at each root.
    axis = np.cross(before, after)
    first = np.cross(axis, x)
    return x+first+np.cross(axis, first)/np.maximum(.01, 1+np.sum(before*after, axis=1, keepdims=True))


def bind_group(source, part, skin, faces, catalog, uv, shadow):
    coords = source.channel(part, None, 'TEXCOORD_0')
    base = source.channel(part, None)
    pairs = np.flatnonzero(coords[::2, 0] == 0)*2
    count = np.diff(np.r_[pairs, len(base)])
    # Three segments for ordinary scalp fibres and five for elder curls.
    # The five-segment group also contains moustache records.
    root = (base[pairs]+base[pairs+1])*.5
    use = np.isin(count, [8, 12]) & ((root[:, 1] > .002) | (root[:, 2] < -.025))
    use &= (root[:, 1] > -.075) & ((root[:, 2] < -.006) | (root[:, 1] > .035))
    valid, tri, w = attach(root[use], skin, faces)
    lengths = count[use][valid]
    starts = pairs[use][valid]
    if len(starts) < .96*use.sum():
        raise ValueError('Scalp projection lost too many roots')
    first = np.cumsum(lengths)-lengths
    lane = np.repeat(np.arange(len(lengths)), lengths)
    ids = np.arange(len(lane))+np.repeat(starts-first, lengths)
    left = np.flatnonzero((coords[ids, 0] < 1) & (np.arange(len(ids)) % 2 == 0))
    indices = (left[:, None]+[0, 1, 2, 1, 3, 2]).reshape(-1, 1)
    pigment = source.channel(part, None, 'COLOR_0')[ids]
    sample = lambda x: np.sum(x[tri]*w[..., None], axis=1)
    texel = np.clip((sample(uv)*2048).astype(int), 0, 2047)
    samples = {}
    scalp = source.mesh['primitives'][0]
    for age in AGES:
        key = None if age == 58 else 'VIVID_AGE_'+str(age)

        def measured(p, field):
            data = source.channel(p, None, field)
            if key:
                data += source.channel(p, key, field)
            return data

        pos = measured(part, 'POSITION')[ids]
        normal = measured(part, 'NORMAL')[ids]
        roots = (pos[first]+pos[first+1])*.5
        nearest = cKDTree(measured(scalp, 'POSITION')).query(roots)[1]
        old = unit(measured(scalp, 'NORMAL')[nearest])
        points, directions = catalog[age]
        new = unit(sample(directions))
        shift = sample(points)
        delta = turn(pos-roots[lane], old[lane], new[lane])
        moved = shift[lane]+delta
        samples[age] = moved, unit(turn(normal, old[lane], new[lane]))
        width = np.linalg.norm(delta[first]-delta[first+1], axis=1)
        span = np.linalg.norm(delta[first+lengths-2]-delta[first], axis=1)
        np.add.at(shadow[age], (texel[:, 1], texel[:, 0]), np.minimum(2., width*span*5e5))
        print(age, 'active fibres', int((span > .0001).sum()), 'of', len(starts))

    neutral = tuple((1-MATURE)*a+MATURE*b for a, b in zip(samples[24], samples[58]))
    # glTF requires unit bind normals. Rescale every offset by the
    # same per-vertex factor so post-blend normalization preserves
    # the exact direction throughout each age interval.
    magnitude = np.linalg.norm(neutral[1], axis=1, keepdims=True)
    neutral = neutral[0], neutral[1]/magnitude
    samples = {age: (pos, normal/magnitude) for age, (pos, normal) in samples.items()}
    tangent = unit(np.cross(neutral[1][::2], neutral[1][1::2]))
    tangents = np.column_stack((np.repeat(tangent, 2, axis=0), source.channel(part, None, 'TANGENT')[ids, 3]))
    return coords[ids], pigment, tangents, neutral, samples, indices


def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar') or output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Expected a fitted catalog portrait and a fresh output directory')
    head = Mesh(path)
    source = Mesh(live/'head.gltf')
    doc = head.doc
    look_path = Path('looks')/(actor+'.json')
    look = json.loads((pack/look_path).read_text())
    parts = head.mesh['primitives']
    skin = parts[0]
    if 'VIVID_TRANSFER_Skin' not in look['materials'] or not (path.parent/'bust.bin').exists():
        raise ValueError('Expected a fitted bust')
    hair, = (p for p in parts if doc['materials'][p['material']]['name'] == 'Hair')
    parts.remove(hair)
    del look['materials']['Hair']
    look['values'].update({'hair.shine': .36, 'hair.shineWidth': .53, 'hair.roughness': .59})
    faces = head.read(skin['indices']).reshape(-1, 3)
    uv = head.channel(skin, None, 'TEXCOORD_0')
    catalog = {}
    for age in AGES:
        def resolve(field):
            v = head.channel(skin, None, field)+head.channel(skin, 'VIVID_ID_'+actor, field)
            v -= MATURE*head.channel(skin, 'VIVID_TRANSFER_58', field)
            if age != 24:
                v += head.channel(skin, 'VIVID_TRANSFER_'+str(age), field)
            return v
        catalog[age] = resolve('POSITION'), unit(resolve('NORMAL'))
    shadow = {a: np.zeros((2048, 2048), np.float32) for a in AGES}
    extra = bytearray()

    def append(value, indices=False):
        a = value.astype('<u4' if indices else '<f4')
        if not np.isfinite(a).all():
            raise ValueError('Invalid strand attribute')
        doc['bufferViews'].append(dict(buffer=len(head.buffers), byteOffset=len(extra), byteLength=a.nbytes))
        extra.extend(a.tobytes())
        doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, count=len(a),
                                     componentType=5125 if indices else 5126,
                                     type='SCALAR' if indices else f'VEC{a.shape[1]}',
                                     min=a.min(0).tolist(), max=a.max(0).tolist()))
        return len(doc['accessors'])-1

    for name in ('VIVID_AGE_Chestnut', 'VIVID_AGE_Ash'):
        part, = (p for p in source.mesh['primitives'] if source.doc['materials'][p['material']]['name'] == name)
        coords, pigment, tangent, bind, samples, indices = bind_group(
            source, part, catalog[58][0], faces, catalog, uv, shadow)
        attributes = dict(POSITION=append(bind[0]), NORMAL=append(bind[1]), TEXCOORD_0=append(coords),
                          TANGENT=append(tangent), COLOR_0=append(pigment))
        zero = append(np.zeros_like(bind[0]))
        targets = []
        for channel in head.names:
            if channel.startswith('VIVID_TRANSFER_'):
                age = int(channel.split('_')[-1])
                targets.append(dict(POSITION=append(samples[age][0]-samples[24][0]),
                                    NORMAL=append(samples[age][1]-samples[24][1])))
            else:
                targets.append(dict(POSITION=zero, NORMAL=zero))
        parts.append(dict(attributes=attributes, indices=append(indices, True),
                          material=len(doc['materials']), targets=targets))
        doc['materials'].append(source.doc['materials'][part['material']])
        look['materials'][name] = 'hair'
    doc['buffers'].append(dict(uri='strands.bin', byteLength=len(extra)))
    with Image.open(path.parent/'age-pigment.png') as image:
        atlas = np.array(image)
    for j, age in enumerate(AGES):
        row, col = divmod(j, 2)
        tile = atlas[row*2048:(row+1)*2048, col*2048:(col+1)*2048]
        density = gaussian_filter(shadow[age], 6)
        tile[:] = np.rint(tile*np.exp(-np.minimum(1.6, density*19))[..., None])
    shutil.copytree(pack, output)
    target = output/path.relative_to(pack)
    Image.fromarray(atlas).save(target.parent/'age-pigment.png', compress_level=2)
    (target.parent/'strands.bin').write_bytes(extra)
    target.write_text(json.dumps(doc, separators=(',', ':')))
    (output/look_path).write_text(json.dumps(look, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

"""Fit Nobody lash fibres to four age poses and their matching blink shapes."""
import argparse
import base64
import json
from pathlib import Path
import shutil
import subprocess

import numpy as np
from scipy.interpolate import PchipInterpolator

from transfer_lids import AGES, MATURE, Mesh, pose, sparse
from transfer_strands import unit


def part(h, name):
    item, = (p for p in h.mesh['primitives'] if h.doc['materials'][p['material']]['name'] == name)
    return item


def catalog_arcs(margin, closed, eye, sign):
    # The catalog margin has 28 tube sections, with six points apiece.
    # Split the open loop at the canthi and retain that correspondence
    # during closure. Parameterise each branch by resting arc length.
    ids = margin[:, 0]*sign > 0
    rest, shut = [p[ids].reshape(28, 6, 3) for p in (margin, closed)]
    axis = rest.mean(1)[:, 0]*sign
    order = np.roll(np.arange(len(axis)), -axis.argmin())
    end = axis[order].argmax()
    branches = [order[:end+1], np.r_[order[0], order[end:][::-1]]]
    branches.sort(key=lambda idx: -rest[idx, :, 1].mean())
    centre = .5*(eye.min(0)+eye.max(0))
    frames = []
    for closure, loop in enumerate((rest, shut)):
        pivot = centre-[0, 0, closure*.0007]
        curve = {}
        for label, idx in zip(('ust', 'alt'), branches, strict=True):
            ds = np.linalg.norm(np.diff(rest[idx].mean(1), axis=0), axis=1)
            u = np.r_[0, np.cumsum(ds)]
            v = np.linspace(0, u[-1], 96)
            # Use the actual front and rear of each tube in socket mm.
            for suffix, pick in [('On', np.argmax), ('Arka', np.argmin)]:
                edge = loop[idx, pick(rest[idx, :, 2], axis=1)]
                curve[label+suffix] = (1000*(PchipInterpolator(u, edge)(v)-pivot)).tolist()
        frames.append(dict(centre=(1000*pivot).tolist(), curve=curve))
    return frames


def curves(checkout, h, actor, wet=False):
    frames = []
    for age in AGES:
        if actor is None:
            skin = h.mesh['primitives'][0]
            points = h.channel(skin, None)
            if age != 58:
                points += h.channel(skin, 'VIVID_AGE_'+str(age))
            for closed in (False, True):
                p = points+sparse(h, skin, age) if closed else points
                # The dense eyelid bake appends PN vertices after the original cage.
                if len(p) == 165855 + 167427:
                    p = p[:165855]
                data = base64.b64encode(p.astype('<f4').tobytes()).decode('ascii')
                frames.append(dict(age=age, closed=closed, head=data))
        else:
            lid = part(h, 'LidMargin')
            margin = pose(h, lid, actor, age)
            closed = margin+sparse(h, lid, age)
            eyes = []
            for name, sign in [('LeftEye', 1), ('RightEye', -1)]:
                globe = part(h, name)
                p = h.channel(globe, None)-MATURE*h.channel(globe, 'VIVID_TRANSFER_58')
                if age != 24:
                    p += h.channel(globe, 'VIVID_TRANSFER_'+str(age))
                eyes.append(catalog_arcs(margin, closed, p, sign))
            frames.extend(dict(sides=pair) for pair in zip(*eyes, strict=True))
    for frame in frames:
        frame["wet"] = wet
    script = Path(__file__).with_name('lashes.mjs').resolve()
    cmd = ['node', '--no-opt', '--js-float16array', '--experimental-transform-types',
           '--disable-warning=ExperimentalWarning', '--permission',
           '--allow-fs-read='+str(script), '--allow-fs-read='+str(checkout), str(script), str(checkout)]
    out = subprocess.run(cmd, input=json.dumps(frames), stdout=subprocess.PIPE, text=True, check=True)
    records = json.loads(out.stdout)
    signature = lambda row: [(s['side'], s['upper'], s['radius']) for s in row]
    if len(records) != 8 or not records[0] or any(signature(r) != signature(records[0]) for r in records):
        raise ValueError('Lash topology changed between poses')
    return records


def geometry(row):
    # Three-sided tubes remain visible in profile. Use the same angle
    # origin in every pose, otherwise a blink can twist a fibre flat.
    a, b, c = np.array([s['control'] for s in row]).transpose(1, 0, 2)[:, :, None, :]
    t = np.linspace(0, 1, 11)[None, :, None]
    point = a*(1-t)**2+2*b*t*(1-t)+c*t**2
    tangent = unit((b-a)*(1-t)+(c-b)*t)
    y = unit(np.cross(tangent, [1., 0, 0]))
    x = np.cross(y, tangent)
    theta = np.arange(3)[None, None, :, None]*(2*np.pi/3)
    normal = np.cos(theta)*x[:, :, None, :]+np.sin(theta)*y[:, :, None, :]
    radius = np.array([s['radius'] for s in row])[:, :, None, None]
    vertices = point[:, :, None, :]+radius*normal
    return vertices.reshape(-1, 3), normal.reshape(-1, 3)


def bake(checkout, pack, output):
    if output.exists() or pack in output.parents or any(p.is_symlink() for p in pack.rglob('*')):
        raise ValueError('Use a local pack and a separate new destination')
    path = pack/'head.gltf'
    actor = None
    if not path.exists():
        path, = pack.glob('VividHeads/*/*-short.gltf')
        actor = path.stem.split('-')[0]
    h = Mesh(path)
    doc = h.doc
    old = part(h, 'Lashes')
    if (path.parent/'fibres.bin').exists() or not all('VIVID_BLINK_'+str(a) in h.names for a in AGES):
        raise ValueError('Expected an unconverted blink pack')
    samples = curves(checkout, h, actor)
    poses = list(map(geometry, samples))
    count = len(poses[0][0])
    data = bytearray()

    def append(value, indices=False):
        a = value.astype('<u4' if indices else '<f4')
        if not np.isfinite(a).all():
            raise ValueError('Invalid lash geometry')
        doc['bufferViews'].append(dict(buffer=len(h.buffers), byteOffset=len(data), byteLength=a.nbytes))
        data.extend(a.tobytes())
        doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, count=len(a),
                                     componentType=5125 if indices else 5126,
                                     type='SCALAR' if indices else 'VEC3',
                                     min=a.min(0).tolist(), max=a.max(0).tolist()))
        return len(doc['accessors'])-1

    rings = np.arange(count).reshape(-1, 11, 3)
    i = rings[:, :-1]
    j = np.roll(i, -1, axis=2)
    triangles = np.stack((i, j, i+3, j, j+3, i+3), axis=-1).reshape(-1, 1)
    attrs = {}
    targets = [{} for _ in h.names]
    zero = append(np.zeros((count, 3)))
    for field, frames in zip(('POSITION', 'NORMAL'), zip(*poses, strict=True), strict=True):
        opened = dict(zip(AGES, frames[::2], strict=True))
        closed = dict(zip(AGES, frames[1::2], strict=True))
        rest = opened[24 if actor else 58]
        base = rest+MATURE*(opened[58]-rest) if actor else rest
        if field == 'NORMAL':
            base = unit(base)
        attrs[field] = append(base)
        for channel, target in zip(h.names, targets, strict=True):
            if channel.startswith('VIVID_ID_'):
                target[field] = zero
                continue
            age = int(channel.rsplit('_', 1)[1])
            delta = closed[age]-opened[age] if channel.startswith('VIVID_BLINK_') else opened[age]-rest
            target[field] = append(delta)

    # Keep one material and draw, replacing the catalog's alpha card.
    doc['materials'][old['material']] = dict(name='Lashes', doubleSided=True,
        pbrMetallicRoughness=dict(baseColorFactor=[.018, .012, .009, 1], metallicFactor=0, roughnessFactor=.68))
    old.update(attributes=attrs, indices=append(triangles, True), targets=targets)
    texels = sum(2*len(p['targets'])*doc['accessors'][p['attributes']['POSITION']]['count']
                 for p in h.mesh['primitives'])
    if texels > 1 << 24:
        raise ValueError('Morph texture capacity exceeded')
    doc['buffers'].append(dict(uri='fibres.bin', byteLength=len(data)))
    shutil.copytree(pack, output)
    dest = output/path.relative_to(pack)
    (dest.parent/'fibres.bin').write_bytes(data)
    dest.write_text(json.dumps(doc, separators=(',', ':')))
    print(actor or 'nobody', len(samples[0]), 'fibres', count, 'vertices', texels, 'morph texels')


def wet_pack(checkout, pack, output):
    """Add wet-open and wet-shut corrections to an existing dry pack."""
    if output.exists() or pack in output.parents or any(p.is_symlink() for p in pack.rglob('*')):
        raise ValueError('Expected a local pack and a new destination')
    path = pack/'head.gltf'
    actor = None
    if not path.exists():
        path, = pack.glob('VividHeads/*/*-short.gltf')
        actor = path.stem.split('-')[0]
    h = Mesh(path, portrait=True)
    doc = h.doc
    lash = part(h, 'Lashes')
    source, = [i for i, b in enumerate(doc['buffers']) if b['uri'] == 'fibres.bin']
    data = bytearray(h.buffers[source])
    if len(data) != doc['buffers'][source]['byteLength'] or len(data) % 4:
        raise ValueError('Invalid dry fibre buffer')
    dry = curves(checkout, h, actor)
    wet = curves(checkout, h, actor, wet=True)
    extra = []
    names = []
    for index, (a, b) in enumerate(zip(dry, wet, strict=True)):
        if any(x['control'][0] != y['control'][0] or x['radius'] != y['radius']
               for x, y in zip(a, b, strict=True)):
            raise ValueError('Wet lash root or radius changed')
        age = AGES[index//2]
        names.append(('VIVID_WET_CLOSED_' if index % 2 else 'VIVID_WET_OPEN_')+str(age))
        target = {}
        for field, initial, changed in zip(('POSITION', 'NORMAL'), geometry(a), geometry(b), strict=True):
            if field == 'POSITION':
                stored = (pose(h, lash, actor, age) if actor else h.channel(lash, None))
                if not actor and age != 58:
                    stored += h.channel(lash, 'VIVID_AGE_'+str(age))
                if index % 2:
                    stored += h.channel(lash, 'VIVID_BLINK_'+str(age))
                if not np.allclose(stored, initial, rtol=0, atol=1e-7):
                    raise ValueError('Pack uses different dry lash curves')
            delta = (changed-initial).astype('<f4')
            if not np.isfinite(delta).all():
                raise ValueError('Nonfinite wet fibre')
            doc['bufferViews'].append(dict(buffer=source, byteOffset=len(data), byteLength=delta.nbytes))
            data.extend(delta.tobytes())
            target[field] = len(doc['accessors'])
            doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, count=len(delta),
                componentType=5126, type='VEC3', min=delta.min(0).tolist(), max=delta.max(0).tolist()))
        extra.append(target)
    doc['buffers'][source]['byteLength'] = len(data)
    h.mesh['primitives'].remove(lash)
    lash['targets'].extend(extra)
    node = doc['nodes'][0]
    if node['mesh'] != 0 or node['name'] != 'Head' or len(doc['nodes']) != len(doc['meshes']):
        raise ValueError('Expected a standalone portrait')
    node.setdefault('children', []).append(len(doc['nodes']))
    doc['nodes'].append(dict(name='Lashes', mesh=len(doc['meshes'])))
    doc['meshes'].append(dict(name='VividHead', primitives=[lash],
        weights=h.mesh['weights']+[0]*len(names), extras=dict(targetNames=h.names+names)))
    texels = sum(2*len(p['targets'])*doc['accessors'][p['attributes']['POSITION']]['count']
                 for mesh in doc['meshes'] for p in mesh['primitives'])
    if texels > 1 << 24:
        raise ValueError('Morph texture capacity exceeded')
    shutil.copytree(pack, output)
    dest = output/path.relative_to(pack)
    (dest.parent/'fibres.bin').write_bytes(data)
    dest.write_text(json.dumps(doc, separators=(',', ':')))
    print(actor or 'nobody', 'wet channels', len(names), 'morph texels', texels)


def coverage_pack(pack, output):
    """Retain physical tubes. Supply their radii in mm to the raster pass."""
    if output.exists() or pack in output.parents or any(p.is_symlink() for p in pack.rglob('*')):
        raise ValueError('Expected a local pack and a new destination')
    path = pack/'head.gltf'
    if not path.exists():
        path, = pack.glob('VividHeads/*/*-short.gltf')
    h = Mesh(path, portrait=True)
    doc = h.doc
    node, = [n for n in doc['nodes'] if n['name'] == 'Lashes']
    lash, = doc['meshes'][node['mesh']]['primitives']
    attrs = lash['attributes']
    if 'TEXCOORD_0' in attrs:
        raise ValueError('Expected unfiltered wet tubes')
    points = h.read(attrs['POSITION']).reshape(-1, 11, 3, 3)
    radii = np.linalg.norm(points-points.mean(axis=2, keepdims=True), axis=3).mean(axis=2)
    if not (np.isfinite(radii).all() and (radii > 0).all() and
            (radii < .00025).all() and (np.diff(radii, axis=1) < 0).all()):
        raise ValueError('Invalid tube radius')
    uv = np.empty((*radii.shape, 3, 2), dtype='<f4')
    uv[..., 0] = radii[..., None]*1000
    uv[..., 1] = np.linspace(0, 1, 11)[None, :, None]
    source, = [i for i, b in enumerate(doc['buffers']) if b['uri'] == 'fibres.bin']
    buf = h.buffers[source]
    doc['bufferViews'].append(dict(buffer=source, byteOffset=len(buf), byteLength=uv.nbytes))
    attrs['TEXCOORD_0'] = len(doc['accessors'])
    doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, count=uv.size//2,
                                 componentType=5126, type='VEC2'))
    doc['buffers'][source]['byteLength'] = len(buf)+uv.nbytes
    material = doc['materials'][lash['material']]
    material.update(alphaMode='BLEND', doubleSided=False)
    material.setdefault('extras', {})['aiverseFibreRadius'] = dict(version=1, minPixels=.72)
    shutil.copytree(pack, output)
    dest = output/path.relative_to(pack)
    (dest.parent/'fibres.bin').write_bytes(buf+uv.tobytes())
    dest.write_text(json.dumps(doc, separators=(',', ':')))
    print(path.name, 'fibre diameters in microns', np.percentile(radii*2e6, [0, 50, 100]).round(2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('checkout', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--coverage', action='store_true', help='Supply tube radii on a fitted wet pack')
    modes.add_argument('--wet', action='store_true', help='Add moisture channels to an existing dry pack')
    args = parser.parse_args()
    if args.coverage:
        coverage_pack(args.pack.resolve(), args.output.resolve())
    else:
        (wet_pack if args.wet else bake)(args.checkout.resolve(), args.pack.resolve(), args.output.resolve())

"""Fit the two measured Nobody corneas to a VIVID Heads portrait."""
import argparse
import copy
import json
from pathlib import Path
import shutil

import numpy as np

from transfer_bust import Mesh


def socket(head, part, actor, sign):
    # The catalog has an outer corneal patch over a truncated globe.
    # Measure the equator and the front pole separately after identity.
    points = head.channel(part, None)+head.channel(part, 'VIVID_ID_'+actor)
    side = points[:, 0]*sign > 0
    patch = np.all(head.channel(part, None, 'TEXCOORD_0') > .9, axis=1)
    if not (patch & side).any():
        raise ValueError('Missing catalog cornea')
    cap = points[patch & side]
    apex = cap[cap[:, 2].argmax()]
    radius = np.ptp(points[side, 0])*.5
    if not .012 < radius < .019:
        raise ValueError('Expected a catalog eye in metres')
    return side, apex, radius


def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar') or output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Expected a catalog pack and a separate output directory')
    head = Mesh(path)
    body = Mesh(live/'head.gltf')
    doc = head.doc
    profile = Path('looks')/(actor+'.json')
    look = json.loads((pack/profile).read_text())
    reference = json.loads((live/'appearance.json').read_text())
    if look['materials'].get('VIVID_TRANSFER_Skin') != 'skin':
        raise ValueError('Bake the catalog skin first')
    parts = head.mesh['primitives']
    eye, = (p for p in parts if doc['materials'][p['material']]['name'] == 'Eyes')
    where = parts.index(eye)
    parts.remove(eye)
    del look['materials']['Eyes']
    for key, value in reference['values'].items():
        if key.startswith('eyes.') and key not in ('eyes.irisR', 'eyes.irisG', 'eyes.irisB'):
            look['values'][key] = value
    look['values']['eyes.tearFilm'] = .7
    look['values']['eyes.depth'] = .012
    data = bytearray()

    def append(value, indices=False):
        a = value.astype('<u4' if indices else '<f4')
        if not np.isfinite(a).all():
            raise ValueError('Invalid eye geometry')
        doc['bufferViews'].append(dict(buffer=len(head.buffers), byteOffset=len(data), byteLength=a.nbytes))
        data.extend(a.tobytes())
        doc['accessors'].append(dict(bufferView=len(doc['bufferViews'])-1, count=len(a),
                                     componentType=5125 if indices else 5126,
                                     type='SCALAR' if indices else f'VEC{a.shape[1]}',
                                     min=a.min(0).tolist(), max=a.max(0).tolist()))
        return len(doc['accessors'])-1

    for j, name in enumerate(('LeftEye', 'RightEye')):
        source, = (p for p in body.mesh['primitives'] if
                   body.doc['materials'][p['material']]['name'] == name)
        side, apex, radius = socket(head, eye, actor, 1 if j == 0 else -1)
        globe = body.channel(source, None)
        pole = globe[globe[:, 2].argmax()]
        scale = radius/(.5*np.ptp(globe[:, 0]))
        # Keep the measured iris diameter as the recipient globe changes
        # size. Clamp the white periphery inside the atlas to avoid wrap.
        offset = (body.channel(source, None, 'TEXCOORD_0')-.5)*scale
        uv = .5+offset/np.maximum(1, np.linalg.norm(offset, axis=1, keepdims=True)/.49)
        points = apex+(globe-pole)*scale
        attrs = dict(POSITION=append(points), NORMAL=append(body.channel(source, None, 'NORMAL')),
                     TEXCOORD_0=append(uv))
        zero = append(np.zeros_like(points))
        targets = []
        for channel in head.names:
            pos = zero
            if channel.startswith('VIVID_TRANSFER_'):
                # The age tool makes a rigid region around each socket.
                # Preserve it through every signed age interpolation.
                delta = head.channel(eye, channel)[side]
                shift = delta.mean(0)
                if np.max(abs(delta-shift)) > .0005:
                    raise ValueError('Catalog socket motion is not rigid')
                pos = append(np.broadcast_to(shift, points.shape))
            targets.append(dict(POSITION=pos, NORMAL=zero))
        material = copy.deepcopy(body.doc['materials'][source['material']])
        material['pbrMetallicRoughness']['baseColorTexture']['index'] = len(doc['textures'])
        doc['textures'].append(dict(source=len(doc['images'])))
        image = dict(uri=name+'.png')
        texture = body.doc['materials'][source['material']]['pbrMetallicRoughness']['baseColorTexture']['index']
        src_image = body.doc['images'][body.doc['textures'][texture]['source']]
        if src_image.get('name') == 'VIVID_AGE_'+name:
            image['name'] = src_image['name']
        doc['images'].append(image)
        parts.insert(where+j, dict(attributes=attrs, material=len(doc['materials']),
                                   indices=append(body.read(source['indices']), True), targets=targets))
        doc['materials'].append(material)
        look['materials'][name] = 'eyes'
    doc['buffers'].append(dict(uri='globes.bin', byteLength=len(data)))
    shutil.copytree(pack, output)
    target = output/path.relative_to(pack)
    for name in ('LeftEye.png', 'RightEye.png'):
        shutil.copyfile(live/name, target.parent/name)
    (target.parent/'globes.bin').write_bytes(data)
    target.write_text(json.dumps(doc, separators=(',', ':')))
    (output/profile).write_text(json.dumps(look, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

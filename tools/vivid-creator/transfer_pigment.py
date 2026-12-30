"""Reproject the Nobody pigment atlas onto an age-transfer pack."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter, map_coordinates


def smooth(x):
    t = np.clip(x, 0, 1)
    return t*t*(3-2*t)


def face_chart(u, v):
    side = .51684-v
    down = np.interp(u, [.73, .78, .834, .88, .906, .95, .99],
                     [.95, .836, .682, .567, .487, .39, .30])
    across = .5+side*np.interp(u, [.78, .834, .88, .906, .95], [2.16, 2.64, 2.52, 2.19, 2.05])
    width = np.interp(u, [.74, .82, .88, .945, .975], [.064, .084, .081, .06, .04])
    return across, down, side, width


def project(base, atlas):
    # The catalog face is a rotated island. Match the forehead, eyes,
    # nose tip, vermilion and chin in both UV charts. Fade before seams.
    size = 2048
    if base.size != (size, size) or atlas.size != (size, size):
        raise ValueError('Expected the 2K catalog and measured atlas')
    region = (int(.73*size), int(.39*size), int(.99*size), int(.65*size))
    x0, y0, x1, y1 = region
    v, u = (np.mgrid[y0:y1, x0:x1]+.5)/size
    across, down, side, width = face_chart(u, v)
    coords = np.array([down, across])*1024-.5
    mask = smooth((width-abs(side))/.022)*smooth((u-.75)/.025)*smooth((.973-u)/.021)
    # Exclude source brows, lids, nostrils, lips and beard shadow.
    for center, offset, length, radius in [
            (.831, .036, .020, .027), (.881, .011, .008, .012), (.91, 0, .017, .032)]:
        r = np.hypot((u-center)/length, (abs(side)-offset)/radius)
        mask *= smooth((r-.7)/.5)
    catalog = np.asarray(base.crop(region), dtype=np.float32)
    result = Image.new('RGB', (2*size, 2*size))
    for index in range(4):
        col, row = index % 2, index // 2
        tile = atlas.crop((col*1024, row*1024, (col+1)*1024, (row+1)*1024))
        rgb = np.asarray(tile, dtype=np.float32)
        # Transfer local contrast in log space. Suppress source-specific
        # broad colour and keep a small amount of age-dependent perfusion.
        signal = np.log(np.maximum(rgb, 32))
        broad = gaussian_filter(signal, (15, 15, 0))
        detail = signal-broad
        regional = broad-np.median(broad[745:820, 425:599], axis=(0, 1))
        sampled = np.stack([map_coordinates(c, coords, order=1, mode='nearest')
                            for c in (detail*1.12+regional*.32).transpose(2, 0, 1)], axis=2)
        # Eyelid creases and beard stubble sit at different depths
        # on catalog heads. Fade their transfer before the jaw.
        gain = np.clip(sampled, -.29, .21)
        gain *= (.84-.48*smooth((u-.868)/.035))[..., None]
        # Dark facial hair is not part of the recipient's complexion.
        gain = np.maximum(gain, -.29+.205*smooth((u-.875)/.035)[..., None])
        patch = catalog*np.exp(gain*mask[..., None])
        face = base.copy()
        face.paste(Image.fromarray(np.clip(np.rint(patch), 0, 255).astype('uint8')), region)
        result.paste(face, (col*size, row*size))
    return result


def bake(live, pack, output):
    path, = pack.glob('VividHeads/*/*-short.gltf')
    identity = path.stem.split('-')[0]
    if identity not in ('iris', 'omar'):
        raise ValueError('Expected Iris or Omar')
    model = json.loads(path.read_text())
    mesh, = model['meshes']
    if 'VIVID_TRANSFER_58' not in mesh['extras']['targetNames']:
        raise ValueError('Bake age transfer first')
    skin, = (m for m in model['materials'] if m['name'] == 'Skin')
    texture = skin['pbrMetallicRoughness']['baseColorTexture']['index']
    image = model['images'][model['textures'][texture]['source']]
    if image['uri'] != identity+'-skin-colour.png':
        raise ValueError('Unsupported catalog skin')
    look_path = Path('looks') / (identity+'.json')
    look = json.loads((pack / look_path).read_text())
    with Image.open(live/'pigment.png') as atlas, Image.open(path.parent/image['uri']) as base:
        pigment = project(base.convert('RGB'), atlas.convert('RGB'))
    image['uri'] = 'age-pigment.png'
    skin['name'] = 'VIVID_TRANSFER_Skin'
    look['materials'][skin['name']] = look['materials'].pop('Skin')
    # Match the studio key while preserving the relative exposure of
    # the catalog looks. Keep grey fibres below the skin highlight.
    values = look['values']
    values['skin.exposure'] = max(-2, values.get('skin.exposure', 0)-.55)
    values['hair.grayLightness'] = .555
    if output.resolve().is_relative_to(pack.resolve()):
        raise ValueError('Choose a separate output pack')
    shutil.copytree(pack, output, symlinks=False)
    target = output / path.relative_to(pack)
    pigment.save(target.parent / image['uri'], compress_level=2)
    target.write_text(json.dumps(model, separators=(',', ':')))
    (output / look_path).write_text(json.dumps(look, separators=(',', ':')))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('live', type=Path)
    parser.add_argument('pack', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

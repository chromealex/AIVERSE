"""Fit measured skin microrelief and sebum to a VIVID Heads portrait."""
import argparse
import json
from pathlib import Path
import shutil

import numpy as np
from PIL import Image
from scipy.ndimage import map_coordinates

from transfer_pigment import face_chart, smooth


def registration(size):
    box = tuple(int(t*size) for t in (.73, .39, .99, .65))
    x0, y0, x1, y1 = box
    v, u = (np.mgrid[y0:y1, x0:x1]+.5)/size
    across, down, side, width = face_chart(u, v)
    mask = smooth((width-abs(side))/.018)*smooth((u-.75)/.022)*smooth((.973-u)/.022)
    # Stay off the eye margins, nostril cavities and lip surface.
    for center, offset, length, radius in [
            (.834, .036, .015, .024), (.882, .011, .006, .009), (.91, 0, .015, .029)]:
        r = np.hypot((u-center)/length, (abs(side)-offset)/radius)
        mask *= smooth((r-.78)/.48)
    return box, np.array([down, across]), mask


def slopes(rgb):
    x, y, z = np.asarray(rgb, dtype=np.float32).transpose(2, 0, 1)
    if z.min() <= 128:
        raise ValueError('Expected forward-facing tangent normals')
    return (x-128)/(z-127.5), (y-128)/(z-127.5)


def reorient(x, y, coords):
    # Orthogonal polar factor of the UV Jacobian. Both charts share
    # glTF tangent conventions. The rotated catalog island also changes
    # handedness, so exchanging the two channels alone is insufficient.
    dv_y, du_y = np.gradient(coords[0])
    dv_x, du_x = np.gradient(coords[1])
    if np.any(du_x*dv_y-dv_x*du_y >= 0):
        raise ValueError('Invalid face registration')
    a, b = du_x-dv_y, du_y+dv_x
    length = np.hypot(a, b)
    return (a*x+b*y)/length, (b*x-a*y)/length


def project(source, target, normal):
    box, coords, mask = registration(target.width)
    def sample(field):
        return map_coordinates(field, coords*source.width-.5, order=1, mode='nearest')

    original = target.crop(box)
    if normal:
        sx, sy = slopes(source)
        dx, dy = reorient(sample(sx), sample(sy), coords)
        x, y = slopes(original)
        # Add slopes to preserve recipient folds. Offset the loss of
        # amplitude from bilinear sampling of the measured field.
        x = x + 1.12*mask*dx
        y = y + 1.12*mask*dy
        scale = 127.5/np.sqrt(1+x*x+y*y)
        pixels = np.stack((128+scale*x, 128+scale*y, 127.5+scale), axis=-1)
        pixels = np.clip(np.rint(pixels), 0, 255).astype('uint8')
        pixels[mask == 0] = np.asarray(original)[mask == 0]
    else:
        pixels = np.array(original)
        # Mix squared GGX widths (alpha = perceptual roughness squared)
        # across the two finishes. Multiplication counts sebum twice.
        # Keep recipient occlusion and metallic channels untouched.
        film = sample(np.asarray(source, dtype=np.float32)[:, :, 1])/255
        base = pixels[:, :, 1].astype(np.float32)/255
        width2 = base**4 + .55*mask*(film**4-base**4)
        pixels[:, :, 1] = np.rint(255*width2**.25).astype('uint8')
    target.paste(Image.fromarray(pixels), box)


def bake(live, pack, output):
    if output.resolve().is_relative_to(pack.resolve()) or output.exists():
        raise ValueError('Choose a new, separate pack')
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    if actor not in ('iris', 'omar'):
        raise ValueError('Expected an Iris or Omar portrait')
    model = json.loads(path.read_text())
    skin, = (m for m in model['materials'] if m['name'] == 'VIVID_TRANSFER_Skin')
    maps = {}
    for normal, slot, suffix, filename, size in [
        (True, skin['normalTexture'], 'normal', 'pores.png', 2048),
        (False, skin['pbrMetallicRoughness']['metallicRoughnessTexture'], 'roughness', 'oil.png', 256)
    ]:
        name = model['images'][model['textures'][slot['index']]['source']]['uri']
        if name != f'{actor}-skin-{suffix}.png':
            raise ValueError('Unknown recipient surface map')
        with Image.open(live/filename) as src, Image.open(path.parent/name) as dst:
            dim = 4096 if normal else 2048
            if src.size != (size, size) or dst.size != (dim, dim):
                raise ValueError('Unexpected surface resolution')
            result = dst.convert('RGB')
            project(src.convert('RGB'), result, normal)
            maps[name] = result
    shutil.copytree(pack, output, symlinks=False)
    for name, result in maps.items():
        result.save(output/path.parent.relative_to(pack)/name, compress_level=3)
    print(actor, 'fitted pores and roughness')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('live', 'pack', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    bake(args.live, args.pack, args.output)

"""Store normal-incidence scalp transmission in the opaque age atlas."""
import argparse
from pathlib import Path
import shutil

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from scipy.spatial import cKDTree

from transfer_bust import Mesh, MATURE


def export(pack, output):
    if output.exists() or pack in output.parents or any(f.is_symlink() for f in pack.rglob('*')):
        raise ValueError('Provide a local pack and a separate new destination')
    path = pack/'head.gltf'
    measured = path.exists()
    if not measured:
        path, = pack.glob('VividHeads/*/*-short.gltf')
    h = Mesh(path)
    skin = h.mesh['primitives'][0]
    atlas = path.parent/('pigment.png' if measured else 'age-pigment.png')
    image = Image.open(atlas)
    size = image.width//2
    if image.mode != 'RGB' or image.size != (2*size, 2*size):
        raise ValueError('Expected a two by two RGB pigment atlas')
    alpha = np.full((2*size, 2*size), 255, np.uint8)
    uv = h.channel(skin, None, 'TEXCOORD_0')
    groups = []
    for part in h.mesh['primitives']:
        if h.doc['materials'][part['material']]['name'] not in ('VIVID_AGE_Chestnut', 'VIVID_AGE_Ash'):
            continue
        coords = h.channel(part, None, 'TEXCOORD_0')
        first = np.flatnonzero(coords[::2, 0] == 0)*2
        n = np.diff(np.r_[first, len(coords)])
        keep = np.isin(n, [8, 12])
        if measured:
            # Exclude moustache records sharing the elder curl segment count.
            p = h.channel(part, None)
            root = (p[first]+p[first+1])*.5
            keep &= ((root[:, 1] > .002) | (root[:, 2] < -.025))
            keep &= (root[:, 1] > -.075) & ((root[:, 2] < -.006) | (root[:, 1] > .035))
        if keep.any():
            groups.append((part, first[keep], n[keep], h.channel(part, None, 'COLOR_0')[first[keep]]))
    if not groups:
        raise ValueError('Scalp ribbons required')
    for j, age in enumerate((8, 24, 58, 90)):
        def pose(part):
            p = h.channel(part, None)
            if measured:
                return p if age == 58 else p+h.channel(part, 'VIVID_AGE_'+str(age))
            if part is skin:
                p += h.channel(part, 'VIVID_ID_'+path.stem.split('-')[0])
            p -= MATURE*h.channel(part, 'VIVID_TRANSFER_58')
            return p if age == 24 else p+h.channel(part, 'VIVID_TRANSFER_'+str(age))

        tree = cKDTree(pose(skin))
        coverage = np.zeros((size, size), np.float32)
        for part, first, n, pigment in groups:
            p = pose(part)
            root = .5*(p[first]+p[first+1])
            width = np.linalg.norm(p[first]-p[first+1], axis=1)
            length = np.zeros(len(first))
            prev = root
            for offset in range(2, n.max(), 2):
                k = first+np.minimum(offset, n-2)
                center = .5*(p[k]+p[k+1])
                length += np.linalg.norm(center-prev, axis=1)
                prev = center
            # Density estimate from projected area in mm². The two UV
            # layouts have different texel scales and seam locations.
            xy = np.clip((uv[tree.query(root)[1]]*size).astype(int), 0, size-1)
            scale = size/(400 if measured else 700)
            area = width*length*1e6*scale**2
            np.add.at(coverage, (xy[:, 1], xy[:, 0]), area*(1-.75*pigment[:, j]))
        density = gaussian_filter(coverage, 1.6*scale)
        tile = np.rint(255*np.exp(-1.5*np.clip(density, 0, .6))).astype(np.uint8)
        row, col = divmod(j, 2)
        alpha[row*size:(row+1)*size, col*size:(col+1)*size] = tile
        print(age, 'covered', int((tile < 255).sum()), 'minimum', tile.min())
    image.putalpha(Image.fromarray(alpha))
    shutil.copytree(pack, output)
    image.save(output/atlas.relative_to(pack))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('pack', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    export(args.pack.resolve(), args.output.resolve())

"""Verify Nobody brow optics, topology and both rendered brow regions."""
from pathlib import Path
import sys

import numpy as np
from PIL import Image

from portrait_strands import Mesh, verify


def check(live, previous, pack, baseline, frames):
    verify(pack, previous, brows=True)
    path, = pack.glob('VividHeads/*/*-short.gltf')
    actor = path.stem.split('-')[0]
    h = Mesh(path)
    source = Mesh(live/'head.gltf')
    for p in h.mesh['primitives'][-2:]:
        name = h.doc['materials'][p['material']]['name']
        src, = (q for q in source.mesh['primitives']
                if source.doc['materials'][q['material']]['name'] == name)
        uv = source.channel(src, None, 'TEXCOORD_0')
        first = np.flatnonzero(uv[::2, 0] == 0)*2
        sizes = np.diff(np.r_[first, len(uv)])
        selected = np.repeat(np.isin(sizes, [10, 14]), sizes)
        for key in ('TEXCOORD_0', 'COLOR_0'):
            np.testing.assert_array_equal(h.channel(p, None, key), source.channel(src, None, key)[selected])
        # Rotation onto the catalog skin must preserve fibre length,
        # including the measured dormant and greying records.
        for age in (8, 24, 58, 90):
            a = source.channel(src, None)
            if age != 58:
                a += source.channel(src, 'VIVID_AGE_'+str(age))
            b = h.channel(p, None)-.2458963009071944*h.channel(p, 'VIVID_TRANSFER_58')
            if age != 24:
                b += h.channel(p, 'VIVID_TRANSFER_'+str(age))

            def segments(points):
                centers = .5*(points[::2]+points[1::2])
                inside = uv[selected][2::2, 0] != 0
                return np.linalg.norm(np.diff(centers, axis=0)[inside], axis=1)

            np.testing.assert_allclose(segments(a[selected]), segments(b), atol=3e-8)
    highlights = {}
    for age in (8, 24, 34, 58, 90):
        name = f'age-{age}.png'
        with Image.open(frames/name) as a, Image.open(baseline/name) as b:
            current, previous_image = [np.asarray(im.convert('RGB'), dtype=int) for im in (a, b)]
        delta = np.max(abs(current-previous_image), axis=2)
        assert delta[315:410].mean() < 1
        counts = [int((delta[221:263, x:x+80] > 6).sum()) for x in (205, 305)]
        print(actor, age, 'changed brow pixels', counts)
        assert min(counts) > 80
        # Light elder fibres should brighten both arches over the old
        # card. Duplicating the material slot made all ages look black.
        lift = current[:, :, 2]-previous_image[:, :, 2]
        highlights[age] = np.array([(lift[233:259, x:x+80] > 10).sum() for x in (205, 305)])
    assert np.all(highlights[90] > highlights[24]+100), highlights
    print('PASS measured brows', actor)


if __name__ == '__main__':
    check(*map(Path, sys.argv[1:]))

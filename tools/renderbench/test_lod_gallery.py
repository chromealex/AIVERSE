"""LOD gallery content module (museum_rooms/lod_gallery.py): closed, consistently oriented meshes
(meshoptimizer and STRATA seam checks need welded closed surfaces), distance planning, and the
offline autoLOD step with the real worker when AUTOLOD_WORKER points at aiverse_lod_simplify."""
import collections
import importlib.util
import json
import os
from pathlib import Path
import tempfile
import unittest

import numpy as np

spec = importlib.util.spec_from_file_location('lod_gallery', Path(__file__).with_name('museum_rooms') / 'lod_gallery.py')
lg = importlib.util.module_from_spec(spec); spec.loader.exec_module(lg)


def edge_stats(f):
    e = np.concatenate([f[:, [0, 1]], f[:, [1, 2]], f[:, [2, 0]]])
    c = collections.Counter(map(tuple, e.tolist()))
    return sum(1 for n in c.values() if n > 1), sum(1 for (a, b) in c if (b, a) not in c)


def volume(v, f):
    return np.einsum('ij,ij->i', v[f[:, 0]], np.cross(v[f[:, 1]], v[f[:, 2]])).sum() / 6


class LodGalleryTests(unittest.TestCase):
    def test_meshes_closed_outward_and_high_poly(self):
        (bv, bf), (wv, wf) = lg.vehicle()
        for name, v, f in (('statue', *lg.statue()), ('body', bv, bf), ('wheels', wv, wf),
                           ('foliage', *lg.foliage()), ('ornament', *lg.ornament())):
            dup, unpaired = edge_stats(f)
            self.assertEqual((dup, unpaired), (0, 0), name)
            self.assertGreater(volume(v, f), 0, name)
            self.assertTrue(np.isfinite(v).all(), name)
            self.assertGreaterEqual(f.min(), 0); self.assertLess(f.max(), len(v))
        self.assertGreater(len(lg.statue()[1]), 100000)

    def test_distances_fit_the_hall(self):
        self.assertEqual(lg.plan_distances(60.0), [2.0, 5.0, 10.0, 20.0, 35.0])
        d = lg.plan_distances(38.0)
        self.assertEqual(d[:4], [2.0, 5.0, 10.0, 20.0])
        self.assertLessEqual(lg.OBSERVATION_U + d[-1], 38.0 - 1.0 + 1e-9)
        self.assertEqual(lg.plan_distances(20.0), [2.0, 5.0, 9.8])

    @unittest.skipUnless(os.environ.get('AUTOLOD_WORKER'), 'AUTOLOD_WORKER not set')
    def test_offline_autolod_step(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            counts = lg.write_assets(root)
            self.assertTrue((root / 'lod/statue_nolod.gltf.batching.json').exists())
            models = [{'id': 'lod-statue', 'path': 'lod/statue.gltf', 'lodGallery': {'source': 'lod/statue.gltf', 'kind': 'autolod'}},
                      {'id': 'lod-statue_nolod', 'path': 'lod/statue_nolod.gltf', 'lodGallery': {'source': 'lod/statue_nolod.gltf', 'kind': 'none'}}]
            (root / 'scene.json').write_text(json.dumps({'models': models, 'museum': {'halls': [{'id': 'lod_gallery', 'data': {'lodExhibit': {'objects': []}}}]}}))
            self.assertEqual(lg.autolod(root, os.environ['AUTOLOD_WORKER']), 0)
            scene = json.loads((root / 'scene.json').read_text())
            self.assertEqual(lg.find_exhibit(scene)['lodSource'], 'offline')
            self.assertEqual(scene['models'][0]['path'], 'lod/statue.lod.gltf')
            self.assertEqual(scene['models'][1]['path'], 'lod/statue_nolod.gltf')
            self.assertTrue(json.loads((root / 'lod/statue.lod.gltf.batching.json').read_text())['independentShadowLod'])
            self.assertFalse(json.loads((root / 'lod/statue_nolod.gltf.batching.json').read_text())['autoLod'])
            lods = json.loads((root / 'lod/statue.lod.gltf').read_text())['meshes'][0]['extras']['rtsLods']
            self.assertGreaterEqual(len(lods), 2)
            self.assertGreater(counts['statue'], 100000)


if __name__ == '__main__':
    unittest.main()

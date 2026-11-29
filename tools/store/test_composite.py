#!/usr/bin/env python3
"""Unit tests for tools/store/composite.py (needs Pillow and NumPy; skipped without them)."""
import importlib.util
import io
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

try:
    import numpy as np
    from PIL import Image, ImageDraw
except ImportError:  # pragma: no cover
    np = None

if np is not None:
    spec = importlib.util.spec_from_file_location('composite', Path(__file__).with_name('composite.py'))
    comp = importlib.util.module_from_spec(spec); spec.loader.exec_module(comp)


@unittest.skipIf(np is None, 'Pillow and NumPy are required')
class CompositeTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.d = Path(self.tmp.name)
        cap = Image.new('RGB', (320, 180), (0, 200, 0))
        cap.save(self.d / 'capture.png')

    def tearDown(self):
        self.tmp.cleanup()

    def poster(self, name, screens, arm=False, size=(960, 540)):
        img = Image.new('RGB', size, (40, 60, 120))
        draw = ImageDraw.Draw(img)
        for box in screens:
            draw.rectangle(box, fill=(255, 0, 255))
        if arm:
            draw.rectangle((400, 250, 470, 300), fill=(230, 180, 140))  # art drawn over the screen
        path = self.d / name
        img.save(path)
        return path

    def run_main(self, *args):
        out = io.StringIO()
        with redirect_stdout(out):
            code = comp.main([str(a) for a in args])
        return code, out.getvalue()

    def test_replaces_only_the_screen_and_keeps_art(self):
        poster = self.poster('p.png', [(200, 100, 760, 440)], arm=True)
        code, log = self.run_main(poster, self.d / 'capture.png', self.d / 'out.png', '--size', '1920x1080')
        self.assertEqual(code, 0, log)
        out = Image.open(self.d / 'out.png')
        self.assertEqual((out.size, out.mode), ((1920, 1080), 'RGB'))
        rgb = np.asarray(out).astype(int)
        self.assertFalse(((rgb[..., 0] > 170) & (rgb[..., 1] < 110) & (rgb[..., 2] > 170)).any())
        self.assertTrue((rgb[540, 960] == (0, 200, 0)).all() or rgb[540, 960][1] > 150)  # the game is in
        self.assertGreater(rgb[550, 870][0], 200)  # the arm (scaled x2) stays on top
        self.assertIn('no magenta left', log)

    def test_refuses_two_screens(self):
        poster = self.poster('two.png', [(50, 50, 300, 300), (600, 50, 900, 300)])
        code, log = self.run_main(poster, self.d / 'capture.png', self.d / 'o.png', '--size', '960x540')
        self.assertEqual(code, 1)
        self.assertIn('FAIL', log)

    def test_refuses_no_screen(self):
        poster = self.poster('none.png', [])
        code, log = self.run_main(poster, self.d / 'capture.png', self.d / 'o.png')
        self.assertEqual(code, 1)
        self.assertIn('no magenta', log)

    def test_refuses_crop_into_screen(self):
        poster = self.poster('tall.png', [(100, 20, 860, 900)], size=(960, 1000))
        code, log = self.run_main(poster, self.d / 'capture.png', self.d / 'o.png', '--size', '1920x1080')
        self.assertEqual(code, 1)
        self.assertIn('crop cuts into the screen', log)


if __name__ == '__main__':
    unittest.main()

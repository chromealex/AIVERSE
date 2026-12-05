"""Synthetic transposed W3E/WPM coverage for native world installation."""
import base64
import json
import tempfile
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools/importers/warcraft3'))
from native_world import attach_world


def fixture(width=6, height=4):
    scene = dict(size=[width, height], terrain={'seed': 123}, warcraft3={})
    terrain = dict(format='warcraft3.w3e', width=height+1, height=width+1,
                   verticesRowMajorBottomLeft=[[0, 128, 64] for _ in range((width+1)*(height+1))])
    return scene, terrain


class NativeWorld(unittest.TestCase):
    def test_install_with_bound_native_vegetation(self):
        from test_warcraft3_stage3 import make_project
        from install_scene import plan, install
        with tempfile.TemporaryDirectory() as tmp:
            project, extracted = make_project(Path(tmp), with_model=False)
            terrain_file = extracted / 'terrain.json'
            terrain = json.loads(terrain_file.read_text())
            for vertex in terrain['verticesRowMajorBottomLeft']:
                vertex[1] = 512
                vertex[2] |= 64
            terrain_file.write_text(json.dumps(terrain))
            names = {'doodad:ATtr': 'existing', 'unit:hfoo': 'existing', 'unit:uDNR': 'existing'}
            payloads, copies, report = plan(project, extracted, native_world=True,
                                            type_map=names, strict=True)
            self.assertEqual(report['boundCount'], 3)
            install(project, payloads, copies)
            game = json.loads((project / 'game.json').read_text())
            registered, = game['maps']
            scene = json.loads((project / registered['file']).read_text())
            self.assertEqual(scene['size'], [4, 5])
            self.assertEqual(scene['terrain']['rows'], ['~~~~'] * 5)
            self.assertEqual(scene['terrainWaterSource'], 'nereidWater')
            lake, = scene['nereidWater']['surfaces']
            self.assertEqual(lake['surfaceY'], 4)
            self.assertEqual([e['type'] for e in scene['entities']], ['existing'] * 3)

    def test_rectangular_shallows(self):
        scene, terrain = fixture()
        flags = bytearray(6*4*16)
        flags[16*(4*5+3)+4*2+3] = 2
        flags[16*4+4*3] = 64
        path = dict(format='warcraft3.wpm', width=16, height=24,
                    flagsBase64=base64.b64encode(flags).decode())
        attach_world(scene, terrain, path)
        self.assertEqual(scene['terrain']['rows'], ['======', '======', '=====~', '=,===='])
        self.assertEqual(scene['terrain']['seed'], 123)
        self.assertEqual(scene['terrainWaterSource'], 'nereidWater')
        box, = scene['nereidWater']['surfaces']
        self.assertEqual(box['center'], [3, 0, 2])
        self.assertEqual(box['halfExtents'], [3, 2])
        self.assertEqual((box['surfaceY'], box['bottomY']), (1, 0))

    def test_missing_path_and_raised_land(self):
        scene, terrain = fixture()
        for vertex in terrain['verticesRowMajorBottomLeft']:
            vertex[0] = 256
        attach_world(scene, terrain, None)
        self.assertEqual(scene['terrain']['rows'], ['......'] * 4)
        self.assertNotIn('nereidWater', scene)
        self.assertFalse(scene['warcraft3']['nativeWorld']['pathing'])

    def test_reject_malformed_before_install(self):
        scene, terrain = fixture()
        with self.assertRaises(ValueError):
            attach_world(scene, terrain, dict(format='warcraft3.wpm', width=16, height=24,
                                              flagsBase64='AA=='))
        terrain['verticesRowMajorBottomLeft'][3][1] = float('nan')
        with self.assertRaises(ValueError):
            attach_world(scene, terrain, None)
        self.assertEqual(scene['terrain'], {'seed': 123})

    def test_surface_limit_preserves_scene(self):
        scene, terrain = fixture(66, 4)
        for i, vertex in enumerate(terrain['verticesRowMajorBottomLeft']):
            vertex[1] += i // 5
        with self.assertRaisesRegex(ValueError, '64 NEREID'):
            attach_world(scene, terrain, None)
        self.assertNotIn('nereidWater', scene)
        self.assertNotIn('rows', scene['terrain'])

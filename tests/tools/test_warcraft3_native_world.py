"""Synthetic transposed W3E/WPM coverage for native world installation.

Run as a script with --make-project DIR to write the rectangular binary
fixture project used by the native map load check (aiverse_headless).
"""
import base64
import json
import os
import struct
import subprocess
import tempfile
from pathlib import Path
import sys
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools/importers/warcraft3'))
from native_world import attach_world

IMPORT = Path(__file__).resolve().parents[2] / 'tools/importers/warcraft3'
WATER = 0x2200     # raw W3E water word: (0x200 / 4) - 89.6 = 38.4 WC3 units = 0.3 cells
GROUND = 0x2000    # raw W3E ground word at cliff layer 2: elevation 0


def w3e_binary(width, height, wet):
    """Version 11 W3E with width x height tilepoints; water flag 0x40 on the
    tilepoints (WC3 X, WC3 Y) for which wet(x, y) is true."""
    header = (b'W3E!' + struct.pack('<I', 11) + b'L' + struct.pack('<II', 0, 1) +
              b'Ldrt' + struct.pack('<I', 1) + b'CLdi' +
              struct.pack('<IIff', width, height, 0.0, 0.0))
    tiles = []
    for y in range(height):
        for x in range(width):
            flags = 0x40 if wet(x, y) else 0
            tiles.append(struct.pack('<HHBBB', GROUND, WATER, flags, 0, 0x02))
    return header + b''.join(tiles)


def wpm_binary(cells_x, cells_y, marks):
    """WPM with 4x4 samples per WC3 cell. marks maps (WC3 X cell, WC3 Y cell)
    to the flag set on one sample of that cell."""
    width, height = 4 * cells_x, 4 * cells_y
    flags = bytearray(width * height)
    for (cx, cy), bit in marks.items():
        flags[(4 * cy + 1) * width + 4 * cx + 2] |= bit
    return b'MP3W' + struct.pack('<III', 0, width, height) + bytes(flags)


def doo_at(x, y):
    """One ATtr doodad at WC3 world position (x, y)."""
    from test_warcraft3_stage2 import doo
    data = bytearray(doo())
    struct.pack_into('<ff', data, 24, x, y)
    return bytes(data)


def rectangular_project(root):
    """Project with a 6 x 4 cell WC3 map (MapDoc 4 columns x 6 rows), water
    along WC3 X 0..1, a no-walk sample in water cell (0, 0) and in land cell
    (4, 1), a no-build sample in (5, 3) and a tree in cell (4, 1)."""
    game = root / 'game'
    game.mkdir()
    (game / 'game.json').write_text(json.dumps({'name': 'WC3 rectangular', 'module': 'game',
                                               'rules': 'rules.json', 'maps': []}))
    (game / 'rules.json').write_text(json.dumps({'terrain': {'model': 'heightfield'},
                                                'types': {'existing': {'name': 'existing',
                                                                       'health': {'max': 10}}}}))
    source = root / 'Rect.w3x'
    source.mkdir()
    (source / 'war3map.w3e').write_bytes(w3e_binary(7, 5, lambda x, y: x <= 1))
    (source / 'war3map.wpm').write_bytes(wpm_binary(6, 4, {(0, 0): 2, (4, 1): 2, (5, 3): 8}))
    (source / 'war3map.doo').write_bytes(doo_at(4.5 * 128, 1.5 * 128))
    process = subprocess.run([sys.executable, str(IMPORT / 'import.py'),
                              '--source', str(source), '--out', str(game)],
                             text=True, capture_output=True)
    if process.returncode != 0:
        raise AssertionError(process.stdout + process.stderr)
    return game, game / 'content/Warcraft3/Rect'


def snapshot(root):
    return {str(p.relative_to(root)): (p.read_bytes() if p.is_file() else None)
            for p in sorted(root.rglob('*'))}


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

    def test_binary_rectangular_w3e_wpm_and_objects(self):
        from install_scene import plan, install
        with tempfile.TemporaryDirectory() as tmp:
            project, extracted = rectangular_project(Path(tmp))
            payloads, copies, report = plan(project, extracted, native_world=True,
                                            type_map={'doodad:ATtr': 'existing'}, strict=True)
            self.assertEqual(report['nativeWorld'], {'waterSurfaces': 1, 'pathing': True})
            install(project, payloads, copies)
            scene = json.loads((project / 'maps/warcraft3_Rect.json').read_text())
            # WC3 Y -> MapDoc X (4 columns), WC3 X -> MapDoc Z (6 rows).
            self.assertEqual(scene['size'], [4, 6])
            self.assertEqual(scene['terrain']['rows'],
                             ['~===', '====', '....', '....', '.#..', '...,'])
            self.assertEqual(len(scene['terrain']['corners']), 5 * 7)
            lake, = scene['nereidWater']['surfaces']
            self.assertEqual(lake['center'], [2, 0, 1])
            self.assertEqual(lake['halfExtents'], [2, 1])
            self.assertAlmostEqual(lake['surfaceY'], 0.3)
            self.assertEqual(lake['bottomY'], 0)
            tree, = scene['entities']
            self.assertEqual((tree['type'], tree['pos']), ('existing', [1.5, 4.5]))
            column, row = (int(v) for v in tree['pos'])
            self.assertEqual(scene['terrain']['rows'][row][column], '#')
            self.assertEqual(scene['warcraft3']['requires'], [])

    def test_overflow_leaves_project_unchanged(self):
        from install_scene import plan
        with tempfile.TemporaryDirectory() as tmp:
            # Diagonal wet tilepoints: each MapDoc row holds separate water
            # runs shifted from the previous row, so no two rows merge and
            # the map needs far more than 64 boxes.
            root = Path(tmp)
            game = root / 'game'
            game.mkdir()
            (game / 'game.json').write_text(json.dumps({'name': 'big', 'module': 'game',
                                                       'rules': 'rules.json', 'maps': []}))
            (game / 'rules.json').write_text(json.dumps({'types': {}}))
            source = root / 'Big.w3x'
            source.mkdir()
            (source / 'war3map.w3e').write_bytes(
                w3e_binary(9, 140, lambda x, y: (x + y) % 4 == 0))
            subprocess.run([sys.executable, str(IMPORT / 'import.py'), '--source', str(source),
                            '--out', str(game)], check=True, capture_output=True)
            before = snapshot(game)
            with self.assertRaisesRegex(ValueError, '64 NEREID'):
                plan(game, game / 'content/Warcraft3/Big', native_world=True)
            cli = subprocess.run([sys.executable, str(IMPORT / 'install_scene.py'),
                                  '--project', str(game), '--imported',
                                  str(game / 'content/Warcraft3/Big'), '--native-world'],
                                 text=True, capture_output=True)
            self.assertEqual(cli.returncode, 2)
            self.assertIn('64 NEREID', json.loads(cli.stdout)['error'])
            self.assertEqual(snapshot(game), before)
            visual = subprocess.run([sys.executable, str(IMPORT / 'install_scene.py'),
                                     '--project', str(game), '--imported',
                                     str(game / 'content/Warcraft3/Big')],
                                    text=True, capture_output=True)
            self.assertEqual(visual.returncode, 0, visual.stdout)

    def test_failed_install_restores_files_and_directories(self):
        import install_scene
        with tempfile.TemporaryDirectory() as tmp:
            project, extracted = rectangular_project(Path(tmp))
            payloads, copies, _ = install_scene.plan(project, extracted, native_world=True,
                                                     type_map={'doodad:ATtr': 'existing'})
            before = snapshot(project)
            real_replace = os.replace

            def fail_on_manifest(src, dst):
                if Path(dst).name == 'game.json':
                    raise OSError('simulated failure while replacing game.json')
                return real_replace(src, dst)
            with mock.patch.object(install_scene.os, 'replace', side_effect=fail_on_manifest):
                with self.assertRaisesRegex(OSError, 'simulated'):
                    install_scene.install(project, payloads, copies)
            self.assertEqual(snapshot(project), before)
            self.assertFalse((project / 'maps').exists())


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--make-project':
        from install_scene import plan, install
        out = Path(sys.argv[2])
        out.mkdir(parents=True)
        project, extracted = rectangular_project(out)
        install(project, *plan(project, extracted, native_world=True,
                               type_map={'doodad:ATtr': 'existing'}, strict=True)[:2])
        print(json.dumps({'project': 'game', 'map': 'maps/warcraft3_Rect.json'}))
    else:
        unittest.main()

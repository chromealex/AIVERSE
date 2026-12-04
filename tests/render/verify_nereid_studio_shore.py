"""Capture and compare the same terraced shore in two native macOS Studio scenes."""
import json
import math
import os
from pathlib import Path
import statistics
import subprocess
import sys
import tempfile

from verify_nereid_ocean_lod import ppm


def capture(studio, root, wet):
    project = root / ('rings' if wet else 'dry')
    project.mkdir()
    levels = [''.join(str(max(0, min(7, round((x-22+4*math.sin(z/6))/3))))
                      for x in range(64)) for z in range(48)]
    scene = dict(name='Terraced coast', size=[64, 48], terrain=dict(rows=['.'*64]*48, levels=levels),
                 players=[dict(name='Blue', team=1), dict(name='Red', team=2)], entities=[])
    if wet:
        scene['nereidWater'] = dict(surfaces=[dict(
            id=1, kind='ocean', shape='infinite', surfaceY=2, bottomY=-200, oceanLod='rings',
            oceanPatchRadius=6000, oceanInnerCell=4, oceanInnerCells=16, lod='medium', rippleTileGrid=4,
            style=dict(deepColor=[.02, .16, .24], absorption=.35, depthTint=.8, opacity=.9))])
    files = {'Ocean.aiverse': dict(format=1, name='Ocean', engine='3.2.0', manifest='game.json'),
             'game.json': dict(name='Ocean', id='com.aiverse.oceanqa', module='rts', rules='rules.json',
                               maps=[dict(file='map.json', title='Coast')]),
             'rules.json': dict(levelHeight=1.5, types={"unit": {}}), 'map.json': scene}
    for name, data in files.items():
        (project/name).write_text(json.dumps(data))
    shots = project/'shots'
    shots.mkdir()
    env = dict(os.environ, AIVERSE_STUDIO_WIND_SHOTS=str(shots), AIVERSE_STUDIO_SHOTS_EXIT='1',
               AIVERSE_STUDIO_SHOT_CAMERA='27 2 24 34 0 0.65')
    with (project/'studio.log').open('w') as log:
        subprocess.run([studio, '--project', project], env=env, stdout=log, stderr=subprocess.STDOUT,
                       timeout=180, check=True)
    return ppm(shots/'0-calm.ppm')


def compare(wet, dry):
    w, h, a = wet
    assert dry[:2] == (w, h) and w >= 640 and h >= 400
    b = dry[2]
    edges, land, sea = [], [], []
    for y in range(h//4, h*9//10):
        start = 3*y*w
        row = [max(abs(a[i+j]-b[i+j]) for j in range(3)) for i in range(start, start+3*w, 3)]
        edge = max((i for i, v in enumerate(row[:w*2//3]) if v > 15), default=-1)
        assert edge >= w//4, ('missing ocean', y)
        assert min(row[:edge-4]) >= 5, ('gap in water coverage', y)
        edges.append(edge)
        land.extend(row[3*w//4:])
        sea.extend(row[:w//4])
    assert max(land) <= 2 and statistics.mean(sea) > 20, 'dry land changed or ocean missing'
    assert max(edges)-min(edges) > w//12, 'shoreline did not follow terrain'
    print('PASS Studio shoreline', w, h, 'rows', len(edges), 'edge range', min(edges), max(edges),
          'max land delta', max(land), 'mean sea delta', round(statistics.mean(sea), 2))


if __name__ == '__main__':
    binary, output = (Path(arg).resolve() for arg in sys.argv[1:])
    output.mkdir(parents=True, exist_ok=True)
    run = Path(tempfile.mkdtemp(prefix='shore-', dir=output))
    compare(capture(binary, run, True), capture(binary, run, False))

"""Generate a mixed glTF and verify a clean Studio Scene capture (Pillow).

Run with a new directory, open Test.aiverse and maps/test.json, then capture
view_screenshot window=scene x=8 y=1.5 z=8 distance=7 pitch=10 yaw=0
width=960 height=600. Run again with the resulting PNG. See the stage handoff.
"""
import json
from pathlib import Path
import struct
import sys


def fixture(root):
    (root/'content').mkdir(parents=True)
    (root/'maps').mkdir()

    def write(path, data):
        (root/path).write_text(json.dumps(data, indent=2)+'\n')

    # One continuous red backing, a half-alpha green pane and opaque green control.
    # All three primitives share one asset. Dropping the pane or the entire model
    # must fail, as must promoting the translucent section to an opaque draw.
    blob = bytearray()
    primitives, views, accessors, materials = [], [], [], []

    def emit(values, kind, fmt, component):
        views.append(dict(buffer=0, byteOffset=len(blob), byteLength=len(values)*struct.calcsize(fmt)))
        for v in values:
            blob.extend(struct.pack(fmt, *v))
        a = dict(bufferView=len(views)-1, componentType=component, count=len(values), type=kind)
        if kind == 'VEC3':
            a.update(min=list(map(min, zip(*values))), max=list(map(max, zip(*values))))
        accessors.append(a)
        return len(accessors)-1

    for left, right, z, color, alpha in [
            (-3, 3, 0, [1, .01, .01], 1), (-1, 1, .04, [.01, 1, .01], .5),
            (1, 3, .04, [.01, 1, .01], 1)]:
        pos = emit([(left, .25, z), (right, .25, z), (right, 2.75, z), (left, 2.75, z)], 'VEC3', '<3f', 5126)
        normal = emit([(0, 0, 1)]*4, 'VEC3', '<3f', 5126)
        indices = emit([(i,) for i in (0, 1, 2, 0, 2, 3)], 'SCALAR', '<H', 5123)
        primitives.append(dict(material=len(materials), indices=indices, attributes=dict(POSITION=pos, NORMAL=normal)))
        materials.append(dict(doubleSided=True, alphaMode='BLEND' if alpha < 1 else 'OPAQUE',
                              pbrMetallicRoughness=dict(baseColorFactor=color+[alpha], metallicFactor=0,
                                                        roughnessFactor=.9)))
    (root/'content/test.bin').write_bytes(blob)
    asset = 'content/test.gltf'
    write(asset, dict(asset=dict(version='2.0'), scene=0, scenes=[dict(nodes=[0])], nodes=[dict(mesh=0)],
                      meshes=[dict(primitives=primitives)], materials=materials, accessors=accessors,
                      bufferViews=views, buffers=[dict(byteLength=len(blob), uri='test.bin')]))
    write('Test.aiverse', dict(format=1, name='Transparency', manifest='game.json'))
    write('game.json', dict(name='Transparency', id='org.aiverse.transparency', module='game', version='1.0.0',
                            rules='rules.json', maps=[dict(file='maps/test.json', title='Test')]))
    write('rules.json', dict(victory='noEntities', types=dict(panel=dict(
        name='Panel', view=dict(model=asset, scale=1, forward='-z', center=False, fit=False, team='none'), sight=10))))
    write('maps/test.json', dict(name='Test', size=[16, 16], players=[dict(name='A', team=1), dict(name='B', team=2)],
          terrain=dict(rows=['.'*16]*16), entities=[dict(type='panel', owner=1, pos=[8, 8],
          components=dict(Transform=dict(y=0, scale=1), StaticModel=dict(asset=asset)))]))


def verify(path):
    from PIL import Image, ImageStat
    im = Image.open(path).convert('RGB')
    assert im.size == (960, 600), im.size
    left, middle, right = [ImageStat.Stat(im.crop((x-12, 288, x+12, 312))).median for x in (300, 480, 660)]
    print('Red, mixed, green RGB', left, middle, right)
    assert left[0] > left[1]+50 and right[1] > right[0]+50, 'Missing opaque controls'
    assert right[0]+15 < middle[0] < left[0]-8 and left[1]+15 < middle[1] < right[1]-8, 'Missing blend'
    assert middle[2]+25 < min(middle[:2]), 'Unexpected proxy or background'


if __name__ == '__main__':
    path = Path(sys.argv[1])
    if path.suffix.lower() == '.png':
        verify(path)
    else:
        fixture(path)

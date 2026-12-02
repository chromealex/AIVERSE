"""Extract the native review cone, attached woody shoot and needles from a Terra larch gallery glTF."""
import argparse
import json
from pathlib import Path
import numpy as np
from PIL import Image

def build(source, out):
    out.mkdir(exist_ok=True, parents=True)
    scene = json.loads((source / 'scene.gltf').read_text())
    review = json.loads((source / 'scene-cone-review.json').read_text())['cameras'][0]
    target = np.array(review['target'])
    binary = (source / scene['buffers'][0]['uri']).read_bytes()
    def accessor(index):
        a = scene['accessors'][index]
        view = scene['bufferViews'][a['bufferView']]
        n = {'VEC3':3,'VEC2':2,'SCALAR':1}[a['type']]
        typ = {5126:'<f4',5125:'<u4',5123:'<u2'}[a['componentType']]
        return np.frombuffer(binary,typ,a['count']*n,view.get('byteOffset',0)+a.get('byteOffset',0)).reshape(-1,n)
    groups = []
    data = bytearray()
    for mesh in scene['meshes']:
        if not mesh.get('name','').startswith('Terra_') or 'LOD' in mesh['name'] or 'silhouette' in mesh['name']:
            continue
        for primitive in mesh['primitives']:
            material = scene['materials'][primitive['material']]
            attr = primitive['attributes']
            pos = accessor(attr['POSITION'])-target
            faces = accessor(primitive['indices']).reshape(-1,3)
            faces = faces[(np.linalg.norm(pos[faces],axis=2)<.085).any(axis=1)]
            if not len(faces): continue
            ids, indexed = np.unique(faces,return_inverse=True)
            points = np.column_stack((pos[ids]*1000,accessor(attr['NORMAL'])[ids],accessor(attr['TEXCOORD_0'])[ids]))
            offset = len(data);data.extend(points.astype('<f4').tobytes())
            start = len(data);data.extend(indexed.astype('<u4').tobytes())
            tex = material['pbrMetallicRoughness']['baseColorTexture']['index']
            src = source / scene['images'][scene['textures'][tex]['source']]['uri']
            name='map-'+str(tex)+'.jpg'
            if not (out/name).exists():
                with Image.open(src) as image:
                    image.thumbnail((512,512));image.convert('RGB').save(out/name,quality=91)
            groups.append(dict(name=material['name'], vertices=len(ids),offset=offset,start=start,indices=int(indexed.size),texture=name))
    assert any('seed_cone' in g['name'] for g in groups) and any('bark' in g['name'] for g in groups)
    (out/'shoot.bin').write_bytes(data)
    initial=np.asarray(review['eye'])-target
    (out/'shoot.json').write_text(json.dumps(dict(groups=groups,eye=initial.tolist()))+'\n')
    for name in ['index.html','viewer.js']:
        (out/name).write_bytes((Path(__file__).parent/name).read_bytes())

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source',type=Path);parser.add_argument('output',type=Path)
    args=parser.parse_args();build(args.source,args.output)

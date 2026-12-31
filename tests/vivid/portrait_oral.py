"""Validate the exported oral surfaces and compare old/new Renderer3D captures."""
import json
from pathlib import Path
import sys
import numpy as np
from PIL import Image


def verify_pack(pack):
    model, = Path(pack).rglob('*.gltf')
    doc = json.loads(model.read_bytes())
    head = doc['meshes'][0]
    names = head['extras']['targetNames']

    def read(index):
        a = doc['accessors'][index]
        view = doc['bufferViews'][a['bufferView']]
        cols = {'VEC3':3,'VEC2':2,'SCALAR':1}[a['type']]
        dtype = {5126:'<f4',5125:'<u4',5123:'<u2'}[a['componentType']]
        data = np.fromfile(model.parent/doc['buffers'][view['buffer']]['uri'],dtype,
                           a['count']*cols,offset=view.get('byteOffset',0)+a.get('byteOffset',0))
        assert np.isfinite(data).all()
        return data.reshape(a['count'],cols)

    skin = head['primitives'][0]
    uv = read(skin['attributes']['TEXCOORD_0'])
    faces = read(skin['indices']).reshape(-1,3)
    measured = 'VIVID_AGE_8' in names
    old = next(i for i,a in enumerate(doc['accessors']) if a['type']=='SCALAR' and
               a['count']==faces.size+3*(36352 if measured else 3000))
    original = read(old).reshape(-1,3)
    low, high = ([.349,.003],[.651,.078]) if measured else ([.75,.86],[.93,.99])
    inside = ((uv>low)&(uv<high)).all(1)
    assert np.array_equal(faces,original[~inside[original].any(1)])
    assert not inside[faces].any()
    parts = {doc['materials'][p['material']]['name']:p for p in head['primitives'][-4:]}
    assert set(parts)=={'Teeth','VIVID_Gums','Tongue','VIVID_OralCavity'}
    for name,p in parts.items():
        attr = p['attributes']
        v = read(attr['POSITION'])
        weights = read(attr['TEXCOORD_0'])[:,0]
        assert len(p['targets'])==len(names)
        assert np.all((weights>=0)&(weights<=1))
        assert np.allclose(np.linalg.norm(read(attr['NORMAL']),axis=1),1,atol=.001)
        light = read(attr['COLOR_0'])[:,0]
        assert np.all((light>0)&(light<=1))
        if name=='Teeth':
            assert np.mean(light[abs(v[:,0])>.02]) < np.mean(light[abs(v[:,0])<.006])*.5
        tris = read(p['indices']).reshape(-1,3)
        assert tris.max()<len(v)
        if name=='Teeth':
            assert np.all(np.ptp(weights[tris],axis=1)==0)
            assert np.array_equal(np.unique(weights),[0,1])
            from scipy.sparse import coo_matrix
            from scipy.sparse.csgraph import connected_components
            graph = coo_matrix((np.ones(tris.size),(tris.ravel(),np.roll(tris,1,1).ravel())),
                               shape=(len(v),len(v)))
            assert connected_components(graph,directed=False,return_labels=False)==28
        if name=='Tongue':
            assert np.any((weights>0)&(weights<1))
        for key,target in zip(names,p['targets'],strict=True):
            delta = read(target['POSITION'])
            assert delta.shape==v.shape
            if 'BLINK' in key:
                assert not delta.any()
            elif 'AGE_' in key or 'TRANSFER_' in key:
                assert np.max(abs(delta))>.0001
    print('PASS 28 crowns, tongue weights, age targets and external skin indices',model.name)


def verify_images(root, actor):
    def load(variant, age, pose):
        with Image.open(root/actor/variant/f'{age}-{pose}.png') as im:
            assert im.size==(1262,1262)
            return np.asarray(im.convert('RGB'),dtype=np.int16)
    for age in (8,34,90):
        for pose in ('rest','smile','anger','surprise'):
            before, after = [load(v,age,pose) for v in ('squint','oral')]
            delta = np.max(abs(before-after),axis=2)
            y,x = np.where(delta>12)
            if pose=='rest':
                if actor=='nobody':
                    assert np.array_equal(before,after)
                elif len(x):
                    assert y.max()-y.min()<15 and x.min()>500 and x.max()<690
                    assert after[y,x,1].mean()<75, 'bright teeth in resting seam'
            if pose=='surprise':
                assert len(x)>150,(actor,age,len(x))
            if len(x):
                assert min(x)>425 and max(x)<755 and min(y)>630 and max(y)<870,(actor,age,pose,len(x))
        partial, opened = [load('oral',age,p) for p in ('partial','open')]
        changed = np.max(abs(partial-opened),axis=2)>12
        assert changed[665:865,465:725].sum()>1000
        assert np.array_equal(load('oral',age,'rest'),load('oral',age,'reset'))
        # Cover the far mouth corner. In a side view the outer edge of
        # the strip can cross the silhouette, so require face pixels on
        # both sides of any suspected leak along the same scanline.
        row = 735 if age==8 else {'nobody':782,'iris':768,'omar':801}[actor]
        for view, col in [('side-25',706),('side25',552),('open',585)]:
            image = load('oral',age,view)
            sky = (image[row-30:row+31]==image[0,0]).all(2)
            left = np.maximum.accumulate(~sky,axis=1)
            right = np.maximum.accumulate(~sky[:,::-1],axis=1)[:,::-1]
            background = (sky & left & right)[:,col-84:col+84]
            assert not background.any(),(actor,age,view,'background pixels',background.sum())
        print('PASS oral visibility and jaw travel',actor,age,len(x))


if __name__=='__main__':
    for folder in sys.argv[2:]:
        verify_pack(folder)
        verify_images(Path(sys.argv[1]),Path(folder).name.split('-')[-1])

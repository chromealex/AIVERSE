"""Attach Nobody's sparse oral meshes to a new, full VIVID portrait pack."""
import argparse
import base64
import json
from pathlib import Path
import shutil
import numpy as np


LINING_ROWS, LINING_COLS = 9, 33


def line_cheeks(v, triangles):
    # The source curtain starts behind the molars. Seal the gap to the
    # cheek on heads whose inner lip wall ends in front of this curtain.
    # Work in the same mm coordinates, with a continuous jaw influence.
    rows, cols = LINING_ROWS, LINING_COLS
    y,x = np.meshgrid(np.linspace(-1,1,rows),np.linspace(-1,1,cols),indexing='ij')
    wall = np.zeros((rows,cols,16))
    wall[:,:,0] = 36*x
    wall[:,:,1] = -54+10*y
    wall[:,:,2] = 78-49*np.exp(-((x/.40)**4))-10*x*x-7*x**4-3*y*y
    wall[:,:,3] = np.clip(.5-.8*y,0,1)
    wall[:,:,6] = 1
    wall[:,:,7] = 5
    i = np.arange(rows*cols).reshape(rows,cols)[:-1,:-1].ravel()+len(v)
    faces = np.vstack((np.column_stack((i,i+1,i+cols)),
                       np.column_stack((i+1,i+1+cols,i+cols))))
    return np.vstack((v,wall.reshape(-1,16))),np.vstack((triangles,faces))


def surfaces(raw):
    for vertices, indices in raw['surfaces']:
        v = np.frombuffer(base64.b64decode(vertices, validate=True), '<f4').reshape(-1, 16)
        tri = np.frombuffer(base64.b64decode(indices, validate=True), '<u4').reshape(-1, 3)
        if not np.isfinite(v).all() or tri.max() >= len(v) or not np.all(v[tri,7]==v[tri[:, :1],7]):
            raise ValueError('Invalid oral grid')
        for name, kinds, color in [('Teeth',[0],[.65,.53,.42]), ('VIVID_Gums',[1],[.19,.042,.034]),
                                   ('Tongue',[3],[.30,.068,.063]), ('VIVID_OralCavity',[2,4,5],[.043,.006,.007])]:
            faces = tri[np.isin(v[tri[:,0],7],kinds)]
            if len(faces):
                ids, inverse = np.unique(faces.ravel(), return_inverse=True)
                points, triangles = v[ids].astype(float), inverse.reshape(-1,3)
                if name=='VIVID_OralCavity':
                    points, triangles = line_cheeks(points,triangles)
                yield name, color, points, triangles


def age_shape(v, age, params):
    # Nobody agiz/yas.wgsl yasYer. Width, axial wear, tilt and gingival
    # recession follow agizYas. Microchips and dynamic speech are omitted.
    q = v[:,:3].copy()
    w = v[:,3]
    tooth = v[:,7]==0
    gum = v[:,7]==1
    if tooth.any():
        ids = v[tooth,10].astype(int)
        if ids.min()<0 or ids.max()>=28 or len(set(ids))!=28:
            raise ValueError('Incomplete arch')
        tooth_data = params[4:228].reshape(28,8)[ids]
        center, width = tooth_data[:,:3], tooth_data[:,3:4]
        axis, wear = tooth_data[:,4:7], tooth_data[:,7:8]
        delta = q[tooth]-center
        h = (axis*delta).sum(1,keepdims=True)
        tilt = params[236+ids,None]*v[tooth,8:9]
        tip = np.clip(1-h/np.maximum(v[tooth,13:14],.01),0,1)
        crown = center+(delta-axis*h)*width+axis*(h+(wear+tilt)*tip)
        q[tooth] = np.where(width<.05,center+axis*9,crown)
    t = np.clip((v[gum,9]-2)/7,0,1)
    q[gum,1] += (1-2*w[gum])*params[2]*(1-t*t*(3-2*t))
    if age==8:
        q[~tooth,1] -= .4*w[~tooth]*np.minimum(0,q[~tooth,1]+60)
    q[:,1] += (1-w)*params[0]+w*params[1]
    # Centre at the upper central incisor. Keep its edge slightly below
    # the lip seam, with room for the inner lip wall ahead of the enamel.
    q -= [0,params[232],params[234]]
    q *= {8:.83,24:1,58:1,90:.98}[age]
    q -= [0,params[231],9]
    return q*.001


def attach(root, model_path, raw):
    doc = json.loads(model_path.read_bytes())
    mesh = doc['meshes'][0]
    names = mesh['extras']['targetNames']
    catalog = 'VIVID_TRANSFER_8' in names
    skin = mesh['primitives'][0]
    material = doc['materials'][skin['material']]['name']
    if (mesh['name']!='VividHead' or material!=('VIVID_TRANSFER_Skin' if catalog else 'VIVID_AGE_Skin')
            or any('VIVID_BLINK_'+a not in names for a in raw['ages'])):
        raise ValueError('Expected full VIVID head with blink')
    def read(index, cols):
        a = doc['accessors'][index]
        view = doc['bufferViews'][a['bufferView']]
        uri = doc['buffers'][view['buffer']]['uri']
        if (Path(uri).name!=uri or a['componentType']!=5126 or 'sparse' in a
                or view.get('byteStride',cols*4)!=cols*4):
            raise ValueError('Expected packed local float stream')
        return np.fromfile(model_path.parent/uri, '<f4', a['count']*cols,
                           offset=view.get('byteOffset',0)+a.get('byteOffset',0)).reshape(a['count'],cols)
    uv = read(skin['attributes']['TEXCOORD_0'],2)
    u, side = (uv[:,0],uv[:,1]-.51684) if catalog else (1.0199-.27*uv[:,1],.195-.39*uv[:,0])
    distance = np.hypot(u-(.90502 if catalog else .8876),side)
    lip = np.argmin(distance)
    if distance[lip]>.001:
        raise ValueError('Missing upper lip landmark')
    anchor = read(skin['attributes']['POSITION'],3)[lip]
    offsets = {key:read(target['POSITION'],3)[lip] for key,target in zip(names,skin['targets'],strict=True)
               if not key.startswith('VIVID_BLINK_')}
    data = bytearray()
    def stream(array, indices=False):
        a = np.ascontiguousarray(array, dtype='<u4' if indices else '<f4')
        if not np.isfinite(a).all():
            raise ValueError('Invalid oral geometry')
        spec = dict(componentType=5125 if indices else 5126, count=len(a),
                    type='SCALAR' if indices else 'VEC'+str(a.shape[1]),
                    bufferView=len(doc['bufferViews']), min=np.atleast_1d(a.min(0)).tolist(),
                    max=np.atleast_1d(a.max(0)).tolist())
        doc['bufferViews'].append(dict(buffer=len(doc['buffers']),byteLength=a.nbytes,byteOffset=len(data)))
        doc['accessors'].append(spec)
        data.extend(a.tobytes())
        return len(doc['accessors'])-1
    # Both source heads have a sealed proxy mouth on a separate UV
    # island. It would occlude the tongue and incisors after opening.
    # Preserve vertex numbering and every external skin triangle.
    low, high, count = (([.75,.86],[.93,.99],3000) if catalog
                        else ([.349,.003],[.651,.078],36352))
    inside = ((uv>low)&(uv<high)).all(1)
    spec = doc['accessors'][skin['indices']]
    view = doc['bufferViews'][spec['bufferView']]
    uri = doc['buffers'][view['buffer']]['uri']
    if (Path(uri).name!=uri or 'byteStride' in view or 'sparse' in spec
            or spec['componentType'] not in (5123,5125)):
        raise ValueError('Expected local packed skin indices')
    dtype = '<u4' if spec['componentType']==5125 else '<u2'
    tri = np.fromfile(model_path.parent/uri,dtype,spec['count'],
                      offset=view.get('byteOffset',0)+spec.get('byteOffset',0)).reshape(-1,3)
    omit = inside[tri].all(1)
    if omit.sum()!=count or not np.array_equal(omit,inside[tri].any(1)):
        raise ValueError('Unrecognized interior island')
    skin['indices'] = stream(tri[~omit].ravel(),True)
    roles = {}
    for name,color,v,faces in surfaces(raw):
        if any(m.get('name')==name for m in doc['materials']):
            raise ValueError('Mouth already present')
        roles[name] = 'teeth' if name=='Teeth' else 'oral'
        shapes = {int(a):age_shape(v,int(a),np.asarray(y)) for a,y in raw['ages'].items()}
        if name=='VIVID_OralCavity':
            # Tall heads have a wider commissure. Their corner is still
            # exposed in profile when the child arch scales down.
            extra = np.clip((-anchor[1]*1000-71)/6,0,1)
            for age,q in shapes.items():
                q[-LINING_ROWS*LINING_COLS:,0] *= 1+extra*(.32 if age==8 else .18)
        base = shapes[24] if catalog else shapes[58]
        current = base + raw['mature']*(shapes[58]-base) if catalog else base
        n = v[:,4:7].copy()
        n[np.linalg.norm(n,axis=1)<.01] = [0,0,1]
        n /= np.linalg.norm(n,axis=1,keepdims=True)
        # The same studio fill hits the face and the inside of the
        # mouth. Approximate visibility of the lip opening in linear
        # vertex colour. Attenuate recessed surfaces and molars first.
        recess = np.maximum(0,-current[:,2]*1000-6)
        lateral = np.maximum(0,np.abs(current[:,0])*1000-9)
        depth = .060*recess+.085*lateral
        light = .025+.975*np.exp(-depth)
        if name=='VIVID_OralCavity':
            # Indirect warm bounce from the inner lip falls away toward
            # the pharynx. Keep the recess dark without a black silhouette.
            color = [.14,.034,.029]
            distance = np.maximum(0,-current[:,2]*1000-16)
            height = current[:,1]*1000+3
            light = .055+.32*np.exp(-distance/16-(height/9)**2)
        if name=='Teeth':
            light *= .76+.24*np.maximum(0,n[:,2])
        attr = dict(POSITION=stream(anchor+current),NORMAL=stream(n),
                    COLOR_0=stream(np.repeat(light[:,None],3,axis=1)),
                    TEXCOORD_0=stream(np.column_stack((v[:,3],np.zeros(len(v))))))
        zero = stream(np.zeros_like(n))
        targets = []
        for key in names:
            if key.startswith('VIVID_BLINK_'):
                targets.append(dict(POSITION=zero,NORMAL=zero))
                continue
            delta = np.broadcast_to(offsets[key],base.shape)
            if not key.startswith('VIVID_ID_'):
                delta = delta + shapes[int(key.rsplit('_',1)[1])]-base
            targets.append(dict(POSITION=stream(delta),NORMAL=zero))
        mesh['primitives'].append(dict(attributes=attr,indices=stream(faces.ravel(),True),
                                       material=len(doc['materials']),targets=targets,mode=4))
        doc['materials'].append(dict(name=name,doubleSided=True,pbrMetallicRoughness=dict(
            baseColorFactor=color+[1],metallicFactor=0,roughnessFactor=.48)))
        print(name,len(v),len(faces))
        if name=='VIVID_OralCavity':
            # The rear curtain is always in the shadow of the lips.
            # Exclude direct studio highlights from this deep lining.
            doc['materials'][-1]['extensions']={'KHR_materials_unlit':{}}
            used = doc.setdefault('extensionsUsed',[])
            if 'KHR_materials_unlit' not in used:
                used.append('KHR_materials_unlit')
    if len(roles)!=4:
        raise ValueError('Missing oral surface')
    del roles['VIVID_OralCavity']
    with (model_path.parent/'oral.bin').open('xb') as f:
        f.write(data)
    doc['buffers'].append(dict(uri='oral.bin',byteLength=len(data)))
    model_path.write_text(json.dumps(doc,separators=(',',':')))
    for profile in (root/'looks' if catalog else root).glob('*.json'):
        look = json.loads(profile.read_bytes())
        if 'materials' in look:
            look['materials'].update(roles)
            profile.write_text(json.dumps(look,separators=(',',':')))


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('geometry',type=Path)
    parser.add_argument('source',type=Path)
    parser.add_argument('destination',type=Path)
    args = parser.parse_args()
    raw = json.loads(args.geometry.read_bytes())
    if raw['version']!=1 or set(raw['ages'])!={'8','24','58','90'}:
        raise ValueError('Expected four oral anchors')
    src, dst = args.source.resolve(), args.destination.resolve()
    if dst.exists() or src in dst.parents or any(p.is_symlink() for p in src.rglob('*')):
        raise ValueError('Use a new sibling output and a self-contained source')
    models = list(src.rglob('*.gltf'))
    if len(models)!=1 or not (src/'LICENSE').is_file() and not (models[0].parent/'Nobody-LICENSE').is_file():
        raise ValueError('Expected one portrait with the Nobody license')
    shutil.copytree(src,dst)
    attach(dst,dst/models[0].relative_to(src),raw)

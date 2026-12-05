"""Bake BodyParts3D reference surfaces. See NOTICE.md for sources, versions and units."""
from collections import defaultdict
from pathlib import Path
import argparse
import hashlib
import json
import re
import struct
import zipfile
import fast_simplification
import numpy as np

parser = argparse.ArgumentParser()
parser.add_argument('source', type=Path)
parser.add_argument('output', type=Path)
args = parser.parse_args()
source = args.source
current = zipfile.ZipFile(source / 'isa.zip')
earlier = zipfile.ZipFile(source / 'hi.zip')
index = defaultdict(set)
for stem in ('isa', 'partof'):
    for line in (source / (stem + '_element_parts.txt')).read_text().splitlines()[1:]:
        _, name, element = line.split('\t')
        index[name].add(element)
used = {}
cache = {}


def read(key):
    if key in cache:
        return cache[key]
    if key.startswith('FMA'):
        raw = earlier.read(next(i for i in earlier.infolist() if i.filename.endswith(key + '.obj')))
    else:
        raw = current.read('isa_BP3D_4.0_obj_99/' + key + '.obj')
    used[key] = hashlib.sha256(raw).hexdigest()
    pts = np.fromstring(b' '.join(re.findall(rb'^v (.+)$', raw, re.M)), sep=' ').reshape(-1, 3)
    faces = np.fromstring(re.sub(rb'//[0-9]+', b'', b' '.join(re.findall(rb'^f (.+)$', raw, re.M))),
                          sep=' ', dtype=np.int32).reshape(-1, 3) - 1
    if faces.min() < 0 or faces.max() >= len(pts) or not np.isfinite(pts).all():
        raise ValueError(key)
    # DBCLS: X left, Y posterior, Z superior. Keep orientation and apply one
    # global registration to metres. No independent scaling of organ bounds.
    pts = (pts[:, [0, 2, 1]] * [1, 1, -1] + [0, 78.1112, -91]) / 1000
    cache[key] = pts, faces
    return pts, faces


def combine(keys):
    vertices, triangles, count = [], [], 0
    for key in sorted(set(keys)):
        points, faces = read(key)
        vertices.append(points)
        triangles.append(faces + count)
        count += len(points)
    return np.vstack(vertices), np.vstack(triangles)


def compact(points, faces):
    indices, remap = np.unique(faces.ravel(), return_inverse=True)
    return points[indices], remap.reshape(-1, 3).astype(np.int32)


def reduce_mesh(points, faces, limit):
    if len(faces) > limit:
        points, faces = fast_simplification.simplify(points.copy(), faces.copy(), target_count=limit, agg=7)
    if len(faces)>limit*1.15:
        # Collapse tiny disconnected islands and duplicate seam vertices.
        cell = np.ptp(points, axis=0).max() / 128
        for _ in range(24):
            _, ids, remap = np.unique(np.rint(points/cell).astype(np.int32), axis=0,
                                      return_index=True, return_inverse=True)
            mapped = remap[faces]
            keep = (mapped[:,0]!=mapped[:,1]) & (mapped[:,0]!=mapped[:,2]) & (mapped[:,1]!=mapped[:,2])
            if keep.sum() <= limit:
                if keep.sum() >= 4:
                    return compact(points[ids], mapped[keep])
                break
            cell *= 1.25
    return compact(points, faces)


models = {}


def add(key, names, budget, extra=()):
    ids = set(extra)
    for name in names.split('|') if names else ():
        if not index[name]:
            raise KeyError(name)
        ids.update(index[name])
    models[key] = (*combine(ids), budget, sorted(ids))


add('cranium', 'skull', 16000)
add('brain', 'brain', 20000)
add('spine', 'vertebral column', 15500)
add('canal', 'spinal cord', 500)
add('sternum', 'sternum', 1300)
add('pelvis', 'left hip bone|right hip bone', 4600)
# Reduce the heart wall independently so the smaller vessels keep their branches.
walls = {'FJ2438', 'FJ2439', 'FJ2428'}
add('heart', '', 39000, index['heart'] | walls)
add('aorta', 'aorta', 4300)
add('liver', 'liver', 12000)
add('stomach', 'stomach', 2000)
add('colon', 'large intestine', 9000)
add('bowel', 'small intestine', 10500)
add('spleen', 'spleen', 1800)
add('bladder', 'urinary bladder', 1400)
add('pancreas', 'pancreas', 2500)
add('gall', 'gallbladder', 1300)
add('trachea', 'trachea', 2400)
add('diaphragm', '', 3600, ['FJ3131'])
for side, word in [('.L', 'left'), ('.R', 'right')]:
    def named(key, names, budget):
        add(key + side, names.replace('@', word), budget)
    for key, name, budget in [('scapula','scapula',2200),('clavicle','clavicle',950),('kidney','kidney',3000),
                              ('humerus','humerus',2100),('radius','radius',1200),('ulna','ulna',1200),
                              ('femur','femur',2200),('tibia','tibia',1550),('fibula','fibula',900),
                              ('patella','patella',550),('achilles','calcaneal tendon',900),
                              ('brachial','brachial artery',1200),('handBones','hand',3800),('footBones','foot',3800),
                              ('oblique','external oblique',3000),('sternomastoid','sternocleidomastoid',1100),
                              ('gluteus','gluteus maximus',1700),('sartorius','sartorius',650)]:
        named(key, '@ '+name, budget)
    for i, ordinal in enumerate('first second third fourth fifth sixth seventh eighth ninth tenth eleventh twelfth'.split(), 1):
        named('rib'+str(i), '@ '+ordinal+' rib', 660)
    named('deltoid','clavicular part of @ deltoid|acromial part of @ deltoid|spinal part of @ deltoid',2200)
    named('pectoralis','clavicular part of @ pectoralis major|sternocostal part of @ pectoralis major|abdominal part of @ pectoralis major',3200)
    named('trapezius','transverse part of @ trapezius|ascending part of @ trapezius|descending part of @ trapezius',2200)
    named('biceps','long head of @ biceps brachii|short head of @ biceps brachii',2100)
    named('triceps','long head of @ triceps brachii|medial head of @ triceps brachii|lateral head of @ triceps brachii',2200)
    named('quadriceps','@ rectus femoris|@ vastus lateralis|@ vastus medialis|@ vastus intermedius',3400)
    named('gastrocnemius','medial head of @ gastrocnemius|lateral head of @ gastrocnemius|@ soleus',2300)
    named('forearmMuscles','@ brachioradialis|@ flexor carpi radialis|@ extensor carpi radialis longus',2100)
    named('eye','@ eyeball',1300)
    add('lung'+side, '', 16500, ['FMA7370','FMA7371'] if side=='.L' else ['FMA7333','FMA7337','FMA7383'])
    named('bronchi','@ lung',7200)

# Keep the original contiguous skin surface at rest. Split triangle ownership
# once, using nearest limb centre lines in the source reference frame.
def split_skin():
    verts, faces = read('FJ2810')
    center = verts[faces].mean(axis=1)
    x, y, z = center.T * 1000
    ax = abs(x)
    ids = np.full(len(x), 'torso', dtype='<U16')
    ids[y < 1030] = 'hips'
    ids[y > 1435] = 'neck'
    ids[y > 1480] = 'scalp'
    for suffix, sign in [('.L',1),('.R',-1)]:
        half = x*sign >= 0 if sign==1 else x*sign > 0
        arm = half & (ax > np.interp(y,[0,845,1010,1150,1300,1430],[194,187,161,153,145,128])) & (y>620) & (y<1440)
        ids[half & (y<840)] = 'thigh'+suffix
        ids[half & (y<450)] = 'calf'+suffix
        ids[half & (y<115)] = 'foot'+suffix
        ids[arm] = 'arm'+suffix
        ids[arm & (y<1110)] = 'forearm'+suffix
        ids[arm & (y<875)] = 'hand'+suffix
    for key in sorted(set(ids)):
        models[key] = (*compact(verts,faces[ids==key]), 32000 if key=='scalp' else
                       11500 if key=='torso' else 7200 if key.startswith('hand') else 4200, ['FJ2810'])


split_skin()
# Regional teaching overlay derived from the abdominal surface, not a measurement of tissue thickness.
skin, faces, _, _ = models['torso']
p = skin[faces].mean(axis=1)
region = faces[(p[:,1]<1.185) & (p[:,1]>1.04) & (p[:,2]>.022)]
models['adipose'] = (*compact(skin*[.955,1,.93],region),1500,['FJ2810'])

# Each record holds one shared local frame followed by three nested budgets.
# Quantized positions and local indices are little-endian unsigned shorts.
payload = bytearray(b'BP3D1')
provenance = {}
totals = np.zeros(3, dtype=int)
for key, (points, triangles, budget, sources) in models.items():
    lo, hi = points.min(axis=0), points.max(axis=0)
    center, radius = (lo+hi)/2, (hi-lo)/2
    assert radius.min() > 0
    payload += struct.pack('<B',len(key)) + key.encode() + struct.pack('<6f', *center, *radius)
    provenance[key] = sources
    if sources == ['FJ2810'] and key != 'adipose':
        # Keep the original shared edges between articulated skin regions.
        detailed = points, triangles
    elif key == 'heart':
        groups = [(walls, 23500), ([s for s in sources if s.startswith('FJ24') and s not in walls], 5500),
                  ([s for s in sources if s.startswith('FJ26') or s.startswith('FJ27')], 10000)]
        vs, fs, n = [], [], 0
        for ids, cap in groups:
            v, f = reduce_mesh(*combine(ids), cap)
            vs.append(v)
            fs.append(f+n)
            n += len(v)
        detailed = np.vstack(vs), np.vstack(fs)
    else:
        detailed = reduce_mesh(points, triangles, budget)
    for level, cap in enumerate([budget, max(68, budget//10), max(36, budget//21)]):
        v, f = detailed if not level else reduce_mesh(*detailed, cap)
        # Avoid generated points outside the original local bounding box.
        q = np.rint(np.clip((v-lo)/(hi-lo),0,1)*65535).astype('<u2')
        assert len(v) < 65536 and len(f) > 0 and f.min()>=0 and f.max()<len(v), key
        payload += struct.pack('<II',len(v),len(f)) + q.tobytes() + f.astype('<u2').tobytes()
        totals[level] += len(f)
    print(key, len(triangles),len(detailed[1]),flush=True)
args.output.write_bytes(payload)
args.output.with_suffix('.json').write_text(json.dumps(dict(parts=provenance,sha256=used),sort_keys=True,indent=2)+'\n')
print('Totals', totals, len(payload))

"""Build optional VIVID portrait assets from pinned CC0 MakeHuman data. Requires NumPy and Pillow."""
import argparse
import hashlib
import json
import shutil
import tarfile
import tempfile
import zipfile
from pathlib import Path

import numpy as np
import skin_surface
from hair_geometry import Scalp, STYLES, atlas, facial_fibres

BASE = "makehuman-a8bc2d54ff0ac92e78ff71431b1023eda42bf482/makehuman/data/"
MODELS = {
    # id, macro blend, age, outline, jaw, cheek, eye opening, eye fold, nose, lip, skin, brow, iris
    "Female": [
        ("ama", (.92,.03,.05), .10, "oval", -.22,.27,.18,.12,.32,.34,"young_african",1,"brown"),
        ("zuri", (.62,.03,.35), .43, "diamond", -.31,.51,-.12,-.18,-.21,.08,"middleage_african",7,"brownlight"),
        ("iris", (.02,.06,.92), .04, "invertedtriangular", -.2,.12,.25,.22,-.19,-.27,"young_caucasian",9,"blue"),
        ("leila", (.12,.27,.61), .29, "rectangular", .3,-.2,.08,-.12,.07,.17,"middleage_caucasian",7,"green"),
        ("mira", (.32,.33,.35), .03, "round", .26,.16,.32,.21,.19,.22,"young_asian",1,"brown"),
        ("yuna", (.02,.96,.02), .18, "triangular", -.08,.44,-.22,-.29,-.12,-.13,"middleage_asian",9,"brown"),
        ("sol", (.23,.14,.63), .52, "square", .4,-.16,-.14,.18,.18,-.1,"old_caucasian",7,"brownlight"),
    ],
    "Male": [
        ("kofi", (.96,.01,.03), .25, "square", .46,.25,-.23,.1,.24,.15,"young_african",7,"brown"),
        ("dawit", (.7,.02,.28), .60, "rectangular", -.12,.43,.1,-.20,-.14,-.09,"middleage_african",1,"brown"),
        ("luca", (.02,.03,.95), .06, "diamond", .13,.37,.13,.13,-.21,-.1,"young_caucasian",9,"green"),
        ("omar", (.24,.14,.62), .5, "oval", .31,-.31,-.24,.05,.27,-.28,"middleage_caucasian",7,"brown"),
        ("arjun", (.27,.4,.33), .11, "invertedtriangular", -.35,.15,.27,.25,.09,.17,"young_asian",1,"brownlight"),
        ("ren", (.01,.95,.04), .21, "round", .16,.39,-.18,-.25,-.12,.1,"middleage_asian",9,"brown"),
        ("mateo", (.12,.21,.67), .68, "triangular", .23,-.3,.14,-.1,-.09,-.27,"old_caucasian",7,"grey"),
    ],
}


def obj(text, body=False, *, torso=False, hidden=None):
    pos, uv, triangles = [], [], []
    group = ""
    for line in text.splitlines():
        row = line.split()
        if not row:
            continue
        if row[0] == "v":
            pos.append(tuple(map(float, row[1:4])))
        elif row[0] == "vt":
            uv.append((float(row[1]), 1-float(row[2])))
        elif row[0] == "g":
            group = row[1]
        elif row[0] == "f" and (not body or group == "body"):
            face = [tuple(int(i)-1 for i in corner.split("/")[:2]) for corner in row[1:]]
            if body and (min(pos[i][1] for i, _ in face) < 5.75) != torso:
                continue
            if hidden and all(i in hidden for i,_ in face):
                continue
            for j in range(2, len(face)):
                triangles.extend([face[0], face[j-1], face[j]])
    refs, indices = np.unique(np.array(triangles), axis=0, return_inverse=True)
    return np.array(pos), np.array(uv)[refs[:,1]], refs[:,0], indices.reshape(-1,3)


def shape(base, targets, sex, row):
    _, macro, age, outline, jaw, cheek, opening, fold, nose, lip, *_ = row
    result = base.copy()

    def add(name, factor):
        for line in targets[name].splitlines():
            if not line or line.startswith("#"):
                continue
            i, *delta = line.split()
            result[int(i)] += np.array(delta, dtype=float)*factor

    for stage, amount in [("young", 1-age), ("old", age)]:
        for label, share in zip(("african", "asian", "caucasian"), macro):
            add(f"macrodetails/{label}-{sex}-{stage}", share*amount)
        add(f"macrodetails/universal-{sex}-{stage}-averagemuscle-averageweight", amount)
    add("head/head-"+outline, .67)
    for key, strength in [("chin/chin-width", jaw), ("nose/nose-scale-horiz", nose),
                          ("mouth/mouth-upperlip-volume", lip), ("mouth/mouth-lowerlip-volume", lip)]:
        add(key+("-incr" if strength > 0 else "-decr"), abs(strength))
    for side in ("l", "r"):
        add(f"cheek/{side}-cheek-bones-"+("incr" if cheek>0 else "decr"), abs(cheek))
        add(f"eyes/{side}-eye-height2-"+("incr" if opening>0 else "decr"), abs(opening))
        add(f"eyes/{side}-eye-eyefold-"+("up" if fold>0 else "down"), abs(fold))
    return result


def fitted(vertices, text, count):
    # MHCLO is a barycentric attachment map in MakeHuman's bind space.
    scale = np.ones((len(vertices), 3))
    lines = text.splitlines()
    for line in lines:
        if line.startswith(("x_scale ", "y_scale ", "z_scale ")):
            axis = "xyz".index(line[0])
            _, i, j, unit = line.split()
            scale[:,axis] = abs(vertices[:,int(i),axis]-vertices[:,int(j),axis])/float(unit)
    rows = [l.split() for l in lines[lines.index("verts 0")+1:] if l.strip()[:1].isdigit()][:count]
    if len(rows) != count:
        raise ValueError("Incomplete attachment")
    if all(len(r)==1 for r in rows):
        return vertices[:,np.array(rows, dtype=int).flatten()]
    a = np.array(rows, dtype=float)
    return (vertices[:,a[:,:3].astype(int)]*a[None,:,3:6,None]).sum(axis=2)+a[None,:,6:9]*scale[:,None,:]


class Geometry:
    def __init__(self, names):
        self.data = bytearray()
        self.accessors, self.views = [], []
        self.names = names

    def store(self, array, kind="VEC3", *, joints=False):
        index = len(self.views)
        binary = np.asarray(array, dtype="<u2" if joints else "<u4" if kind=="SCALAR" else "<f4").tobytes()
        self.views.append(dict(buffer=0, byteOffset=len(self.data), byteLength=len(binary)))
        self.data.extend(binary)
        item = dict(bufferView=index, count=len(array), componentType=5123 if joints else 5125 if kind=="SCALAR" else 5126, type=kind)
        if kind=="VEC3":
            item.update(min=array.min(axis=0).tolist(), max=array.max(axis=0).tolist())
        self.accessors.append(item)
        return index

    def mesh(self, xyz, uv, ids, faces, tangent=None, *, actor_face=None, bust_base=None):
        # Compute normals across UV splits, then split only for texture coordinates.
        aligned = xyz[:,ids,:]
        a,b,c = (aligned[:,faces[:,k]] for k in range(3))
        area = np.cross(b-a,c-a)
        normals = np.zeros_like(xyz)
        for n in range(len(xyz)):
            for k in range(3):
                np.add.at(normals[n], ids[faces[:,k]], area[n])
        normals = normals[:,ids,:]
        normals /= np.maximum(np.linalg.norm(normals,axis=2,keepdims=True),1e-12)
        if actor_face is not None:
            from facial_folds import refine
            rig, base, channels = actor_face
            aligned,normals,uv,faces,weights = refine(
                aligned,normals,uv,faces,base[ids],rig.weights[ids],channels)
        if bust_base is not None:
            from facial_folds import contour
            aligned,normals,uv,faces,_ = contour(aligned,normals,uv,faces,bust_base[ids])
        if actor_face is not None or bust_base is not None:
            # Skin relief can move lower-lid anchors during a squint. Retain
            # only original samples from the final surface, before serialization.
            self.face_anchors = aligned[:,:len(ids)].copy()
        origin = aligned[0]
        attrs = dict(POSITION=self.store(origin), NORMAL=self.store(normals[0]), TEXCOORD_0=self.store(uv,"VEC2"))
        if tangent is not None:
            normal = normals[0]
            along = tangent-normal*(normal*tangent).sum(axis=1,keepdims=True)
            small = np.linalg.norm(along,axis=1)<1e-6
            along[small] = np.cross(normal[small],np.eye(3)[np.argmin(abs(normal[small]),axis=1)])
            along /= np.maximum(np.linalg.norm(along,axis=1,keepdims=True),1e-12)
            attrs["TANGENT"] = self.store(np.column_stack([along,np.ones(len(along))]),"VEC4")
        targets = [dict(POSITION=self.store(points-origin), NORMAL=self.store(normal-normals[0]))
                   for points,normal in zip(aligned,normals)]
        part = dict(attributes=attrs,indices=self.store(faces.flatten(),"SCALAR"),targets=targets)
        if actor_face is not None:
            rig.bind_weights(part,weights)
        return part


def lid_margin(geometry, ids, base, rig, folder):
    """Rounded wet edge carried by the eyelids, independent of eye rotation."""
    from PIL import Image
    # Paired hm08 loops on the cutaneous edge, starting below each pupil.
    # Use source IDs so UV splitting and adaptive tessellation are irrelevant.
    loops = np.array([
        [6825,6828,6831,6834,11695,6837,6856,6853,6850,6847,6886,6844,6841,6838,
         6785,6784,6790,6793,6796,6799,6802,6805,6808,6811,11693,6814,6817,6820],
        [41,44,47,50,5080,53,72,69,66,63,102,60,57,54,1,0,6,9,12,15,18,21,24,27,5078,30,33,36]])
    if not np.allclose(base[loops[0]]*[-1,1,1],base[loops[1]]):
        raise ValueError("Unexpected eyelid topology")
    # Keep offsets in the neutral frame. Recomputing a transverse direction
    # from the closing slit can flip an entire row at full blink.
    rim = base[loops]
    tangent = np.roll(rim,-1,axis=1)-np.roll(rim,1,axis=1)
    inward = np.stack((tangent[...,1],-tangent[...,0],np.zeros_like(tangent[...,0])),axis=2)
    inward[1] *= -1
    inward /= np.linalg.norm(inward,axis=2,keepdims=True)
    u = np.arange(loops.shape[1])
    inner = np.exp(-((u-7.6)/2.15)**2)
    lower = np.clip((np.cos(2*np.pi*(u-1)/len(u))+.55)*1.3,0,1)
    width = .59+.41*lower+.82*inner
    # Cross-section in millimetres. Both edges recede into the skin.
    along = np.array([-.51,-.29,-.10,.08,.20,.25])
    depth = np.array([-.11,.045,.105,.08,-.05,-.33])
    # Broaden the lower tear film across the skin/globe boundary. Keep
    # the upper lid thin and avoid stacking wide strips in the inner corner.
    spread = (lower*(1-inner))[:,None]
    profile = width[:,None]*along + spread*np.array([-.16,-.09,.04,.16,.25,.31])
    offsets = inward[:,:,None,:]*profile[None,:,:,None]
    offsets[...,2] += depth + spread*np.array([0,.088,.196,.191,.155,.075])
    split = np.searchsorted(ids,loops)
    if not np.array_equal(ids[split],loops):
        raise ValueError("Missing lid anchor")
    # The inner skin row sits higher on steep lower lids. Measure its
    # rise on the neutral hm08 mesh and carry a fixed offset through the
    # targets, preserving the strip's exact attachment to its skin anchors.
    inside = np.array([[3349,3350,3351],[1135,1136,1137]])
    neutral = geometry.face_anchors[0]
    step = neutral[inside]-neutral[split[:,:3]]
    if not np.all((-0.003<step[...,2]) & (step[...,2]<0)):
        raise ValueError("Unexpected inner lid row")
    rise = np.clip(1000*step[...,1].mean(axis=1)-.25,0,.44)
    centre = np.exp(-((np.minimum(u,len(u)-u)/3.8)**2))
    offsets[...,1] += rise[:,None,None]*centre[None,:,None]
    points = geometry.face_anchors[:,split,:][:,:,:,None,:] + .001*offsets
    count = len(along)
    grid = np.arange(loops.size*count).reshape(2,len(u),count)
    a = grid[:,:,:-1].ravel()
    b = np.roll(grid,-1,axis=1)[:,:,:-1].ravel()
    faces = np.vstack((np.column_stack((a,a+1,b)),np.column_stack((a+1,b+1,b))))
    mirror = faces[:,0]>=len(u)*count
    faces[mirror] = faces[mirror,::-1]
    # The centre of the strip is glossy. Pigment and opacity fade at the
    # skin boundary. Warm the medial canthus and keep the upper rim in shade.
    y,x = np.mgrid[:64,:128]/np.array([63,127])[:,None,None]
    # Bell-shaped coverage fades on both sides. Reduce the red cast
    # towards the globe while retaining a warmer lacrimal corner.
    alpha = np.sin(np.pi*y)**1.55
    rgba = np.stack([.45+.15*x-.085*y,.245+.075*x+.035*y,.24+.075*x+.055*y,
                     alpha*(.26+.51*x)],axis=2)
    Image.fromarray(np.rint(rgba*255).astype(np.uint8)).save(folder/"vivid-lid.png")
    colour = np.clip(.11+.43*lower+.84*inner,.02,.98)
    uv = np.stack(np.broadcast_arrays(colour[:,None],np.linspace(.01,.99,count)),axis=2)
    part = geometry.mesh(points.reshape(len(points),-1,3),np.tile(uv.reshape(-1,2),(2,1)),
                         grid.ravel(),faces)
    if rig:
        rig.bind(part,np.repeat(loops.ravel(),count))
    return part


def build(folder, data, assets, sex, recipes, actors=False):
    folder.mkdir()
    base, uv, ids, faces = obj(data["3dobjs/base.obj"], True)
    names = [row[0] for row in recipes]
    vertices = np.stack([shape(base, data, sex.lower(), row) for row in recipes])
    from actor_rig import fit_resting_lids
    blink = fit_resting_lids(data, vertices, base)
    # Align by the eye joints. Keep different head proportions, including cranial height.
    eyes = vertices[:,[13610,13618]].mean(axis=1)
    channels = ["VIVID_ID_"+n for n in names]
    geometry = Geometry(names)
    rig = None
    if actors:
        from actor_rig import Rig, expressions, hidden
        # Freeze the shared neck ring and body in the family bind pose.
        # Blending only above the collar keeps skin weights and positions coincident.
        common = vertices.mean(axis=0)
        t = np.clip((base[:,1:2]-6.15)/.55,0,1)
        vertices = common+(vertices-eyes[:,None,:]+eyes.mean(axis=0)-common)*t*t*(3-2*t)
        extra, poses = expressions(data, vertices[0], base, blink)
        vertices = np.concatenate([vertices, poses])
        channels += extra
        eyes = eyes.mean(axis=0)[None,:]
        rig = Rig(geometry,data,vertices[0]*.1)
    offset = eyes[0]*.1 if actors else 0
    def frame(x):
        return (x-eyes[:,None,:])*.1+offset
    head = frame(vertices)
    # End the open neck on one plane, including the partial loops at the cut.
    edges = np.sort(ids[faces[:,[[0,1],[1,2],[2,0]]]].reshape(-1,2),axis=1)
    edges, counts = np.unique(edges,axis=0,return_counts=True)
    rim = np.unique(edges[counts==1])
    rim = rim[base[rim,1]<6.1]
    if not actors:
        head[:,rim,1] = head[:,rim,1].min(axis=1,keepdims=True)-.002
    parts = {"Head":geometry.mesh(head, uv, ids, faces,
                                  actor_face=(rig,base,channels) if rig else None,
                                  bust_base=None if rig else base)}
    if rig:
        outfit = sex.lower()+"_casualsuit01"
        clothes = {"Outfit":outfit, "Shoes":"shoes01"}
        masked = set()
        for label, garment in clothes.items():
            prefix = f"clothes/{garment}/{garment}"
            mapping = assets.read(prefix+".mhclo").decode()
            masked.update(hidden(mapping))
            v, tex, idx, tri = obj(assets.read(prefix+".obj").decode())
            points = fitted(vertices[:1],mapping,len(v))*.1
            parts[label] = geometry.mesh(points,tex,idx,tri)
            parts[label].pop("targets")
            rig.bind(parts[label],idx,mapping)
        _, tex, idx, tri = obj(data["3dobjs/base.obj"], True, torso=True, hidden=masked)
        parts["Body"] = geometry.mesh(head[:1],tex,idx,tri)
        parts["Body"].pop("targets")
        rig.bind(parts["Body"],idx)
    def attachment(name, path):
        v, tex, idx, tri = obj(assets.read(path+".obj").decode())
        points = fitted(vertices, assets.read(path+".mhclo").decode(), len(v))
        local = frame(points)
        if rig and name in ("Eyes", "Teeth", "Tongue"):
            for side in ("Left", "Right"):
                local[channels.index("cheekSquint"+side)] = local[0]
        if name in ("Teeth","Tongue"):
            # The attachment helper stretches both arches and leaves the
            # tongue tip at the palate. Keep the maxilla fixed and rotate
            # the mandible about a transverse hinge in the actor bind frame.
            jaw = channels.index("jawOpen")
            rest = local[0]
            # The gum mesh connects both arches at the rear. Blend through
            # the hinge using its original attachment displacement.
            lower = np.clip((rest[:,1]-local[jaw,:,1]-.001)/.015,0,1)
            lower = (lower*lower*(3-2*lower))[:,None]
            hinge = head[0,493] + np.array([0.,.035,-.105])
            relative = rest-hinge
            angle = .36
            c,s = np.cos(angle),np.sin(angle)
            opened = relative @ np.array([[1,0,0],[0,c,s],[0,-s,c]])+hinge
            if name=="Teeth":
                local[jaw] = rest+lower*(opened-rest)
            else:
                local[jaw] = rest+.74*(opened-rest)
        if name == "Eyes":
            # Use the same rotated UV island as HumanFaceShape for refraction.
            pos = local[0,idx]
            uv = tex.copy()
            right = (pos[:,0]<0) & (uv[:,1]<.6)
            uv[right] = 1-uv[right]
            a,b,c = tri.T
            u,v = uv[b]-uv[a],uv[c]-uv[a]
            det = u[:,0]*v[:,1]-u[:,1]*v[:,0]
            tangent = np.zeros_like(pos)
            du = ((pos[b]-pos[a])*v[:,1,None]-(pos[c]-pos[a])*u[:,1,None])*np.sign(det[:,None])
            for corner in tri.T:
                np.add.at(tangent,corner,du)
            parts[name] = geometry.mesh(local,tex,idx,tri,tangent)
            if rig:
                rig.bind_eyes(parts[name],pos)
            return
        parts[name] = geometry.mesh(local,tex,idx,tri)
        if rig:
            rig.bind(parts[name],idx,rigid=True)
    attachment("Eyes","eyes/high-poly/high-poly")
    parts["LidMargin"] = lid_margin(geometry,ids,base,rig,folder)
    if rig:
        attachment("Teeth","teeth/teeth_base/teeth_base")
        attachment("Tongue","tongue/tongue01/tongue01")
    attachment("Lashes","eyelashes/eyelashes01/eyelashes01")
    for brow in (1,7,9):
        attachment(f"Brow{brow}",f"eyebrows/eyebrow{brow:03}/eyebrow{brow:03}")
    # Facial expressions should never tug the hairstyle. Only sample the
    # scalp for the seven identities. Share one zero accessor per hairstyle.
    scalp = Scalp(head[:len(names)]-offset, ids[faces])
    atlas(folder/"vivid-strands.png")
    facial_fibres(folder, [(row[0],row[-2]) for row in recipes])
    surfaces = {}
    for row in recipes:
        prefix = "skins/"+row[-3]+"_"+sex.lower()+"/"
        diffuse = next(p for p in assets.namelist() if p.startswith(prefix) and p.endswith(".png") and "normal" not in p)
        with assets.open(diffuse) as source:
            surfaces[row[0]] = skin_surface.generate(folder, row[0], row[2], source)
    for key in STYLES:
        locks, tex, idx, tri, tangent, sections = scalp.mesh(
            key, bust=not actors, drape=rig.drape if rig and key in ("long","waves") else None)
        parts[key] = geometry.mesh(locks+offset,tex,idx,tri,tangent)
        if rig:
            zero = geometry.store(np.zeros((len(idx),3)))
            parts[key]["targets"].extend(dict(POSITION=zero,NORMAL=zero) for _ in extra)
        if rig and key in ("long","waves"):
            rig.bind_locks(parts[key],locks[0]+offset,offset,sections)
        elif rig:
            rig.bind(parts[key],idx,rigid=True)
    (folder/"heads.bin").write_bytes(geometry.data)

    def model(filename, layers):
        mats, images, prims, body = [], [], [], []
        if rig:
            layers = layers+[(label,label,f"clothes/{g}/{g}_diffuse.png") for label,g in clothes.items()]
            body.append(dict(parts["Body"],material=0))
        for part, name, texture in layers:
            pbr = dict(metallicFactor=0,roughnessFactor=.7)
            if texture:
                path = Path(texture).name
                if not (folder/path).exists():
                    (folder/path).write_bytes(assets.read(texture))
                pbr["baseColorTexture"] = {"index":len(images)}
                images.append(dict(uri=path))
            else:
                pbr["baseColorFactor"] = [.38,.38,.38,1]
            mat = dict(name=name,pbrMetallicRoughness=pbr)
            if name in ("Tongue","Teeth"):
                # Occlusion inside the mouth, including the mixed enamel/gum map.
                pbr["baseColorFactor"] = [.40,.34,.30,1] if name=="Teeth" else [.25,.17,.16,1]
            if name == "Skin":
                normal_map, surface_map, _ = surfaces[filename.split("-")[0]]
                mat["normalTexture"] = {"index":len(images),"scale":1.1}
                images.append(dict(uri=normal_map))
                pbr["metallicRoughnessTexture"] = {"index":len(images)}
                images.append(dict(uri=surface_map))
            if name == "Eyes":
                # The outer cornea uses a transparent patch in the eye atlas.
                mat.update(alphaMode="MASK",alphaCutoff=.5)
            if name == "LidMargin":
                pbr["roughnessFactor"] = .38
                mat.update(alphaMode="BLEND",doubleSided=True)
            if name in ("Brows","Lashes"):
                mat.update(alphaMode="BLEND",doubleSided=True)
            if name == "Hair":
                mat.update(alphaMode="MASK",alphaCutoff=.28,doubleSided=True)
            if rig and part in clothes:
                mat.update(doubleSided=True)
                g = clothes[part]
                normal = g+"_normal.png"
                if not (folder/normal).exists():
                    (folder/normal).write_bytes(assets.read(f"clothes/{g}/{normal}"))
                mat["normalTexture"] = {"index":len(images)}
                images.append(dict(uri=normal))
                body.append(dict(parts[part],material=len(mats)))
            else:
                prims.append(dict(parts[part],material=len(mats)))
            mats.append(mat)
        mesh = dict(name="VividHead",primitives=prims,weights=[0]*len(channels),
                    extras={"targetNames":channels})
        doc = dict(asset=dict(version="2.0",generator="VIVID Head Library"),scene=0,scenes=[{"nodes":[0]}],
                   nodes=[dict(name="Head",mesh=0)],meshes=[mesh],materials=mats,
                   buffers=[dict(uri="heads.bin",byteLength=len(geometry.data))],
                   bufferViews=geometry.views,accessors=geometry.accessors)
        if rig:
            rig.attach(doc,body,filename.endswith(("-waves","-long")))
        if images:
            doc.update(images=images,textures=[dict(source=i) for i in range(len(images))])
        (folder/(filename+".gltf")).write_text(json.dumps(doc,separators=(",",":"))+"\n")
    model("clay",[("Head","Clay",None),("Eyes","Eyes","eyes/materials/grey_eye.png")])
    for row in recipes:
        brow, iris = row[-2:]
        layers = [("Head","Skin",surfaces[row[0]][2]),
                  ("Eyes","Eyes","eyes/materials/"+iris+"_eye.png"),
                  (f"Brow{brow}","Brows",f"{row[0]}-brow{brow:03}.png"),
                  ("LidMargin","LidMargin","vivid-lid.png"),
                  ("Lashes","Lashes","eyelashes/eyelashes01/eyelashes01.png")]
        if rig:
            layers += [("Teeth","Teeth","teeth/teeth_base/teeth.png"),
                       ("Tongue","Tongue","tongue/tongue01/tongue01_diffuse.png")]
        model(row[0]+"-bare",layers)
        for key in STYLES:
            model(row[0]+"-"+key,layers+[(key,"Hair","vivid-strands.png")])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("assets", type=Path)
    parser.add_argument("content", type=Path)
    parser.add_argument("--actors", action="store_true", help="Build dressed and rigged VividActors")
    args = parser.parse_args()
    for path, expected in [(args.source,"f3b7c08a02a0780db1ca06e1a39e32aa375b469371f89c6d735c84e07ba4c33c"),
                           (args.assets,"b542127a8e25547c7c29c19f2d1d2adb9a664c80396ecd694095dbc8028a0107")]:
        with path.open("rb") as stream:
            if hashlib.file_digest(stream,"sha256").hexdigest()!=expected:
                parser.error("Unexpected asset digest for "+str(path))
    dest = args.content/("VividActors" if args.actors else "VividHeads")
    if dest.exists():
        parser.error("Choose a content folder without an existing library of this type")
    data = {}
    with tarfile.open(args.source) as archive:
        for entry in archive:
            if entry.name.startswith(BASE) and entry.name.endswith((".target","/3dobjs/base.obj","/rigs/default.mhskel","/rigs/default_weights.mhw")):
                key = entry.name[len(BASE):].removeprefix("targets/").removesuffix(".target")
                data[key] = archive.extractfile(entry).read().decode()
    args.content.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.content.parent) as tmp, zipfile.ZipFile(args.assets) as assets:
        folder = Path(tmp)/dest.name
        folder.mkdir()
        for sex, recipes in MODELS.items():
            build(folder/sex,data,assets,sex,recipes,args.actors)
        shutil.copyfile(Path(__file__).with_name("HEADS-LICENSE.txt"),folder/"LICENSE.txt")
        folder.rename(dest)
    print(dest)


if __name__ == "__main__":
    main()

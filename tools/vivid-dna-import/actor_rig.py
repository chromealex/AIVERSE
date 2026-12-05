"""MakeHuman bind skeleton and shared VIVID preview semantics."""
import json
import re

import numpy as np


def expression_unit(data, base, name):
    delta = np.zeros_like(base)
    for group in ("african","asian","caucasian"):
        for row in data[f"expression/units/{group}/{name}"].splitlines():
            if row and not row.startswith("#"):
                i, *xyz = row.split()
                delta[int(i)] += np.asarray(xyz,float)/3
    # Keep the shared neck seam stationary even for wide jaw opening.
    return delta*np.clip((base[:,1:2]-6.1)/.18,0,1)


def fit_resting_lids(data, vertices, base):
    """Settle wide lids along their authored closure path, in hm08 decimetres."""
    blink = {}
    for side, upper, lower in (("Left",[6784,6785,6838],[6825,6828,6831]),
                               ("Right",[0,1,54],[41,44,47])):
        closure = expression_unit(data, base, "eye-"+side.lower()+"-closure")
        travel = closure[lower,1]-closure[upper,1]
        gaps = vertices[:,upper,1]-vertices[:,lower,1]
        # Preserve narrower eyes. Retain a quarter of the variation above
        # 7.5 mm so that wider identities remain distinct in a blend.
        rest = .75*np.maximum(gaps[:,0]-.075,0)/travel[0]
        vertices += rest[:,None,None]*closure
        # One additive target per side serves every identity in the family.
        # Seat the widest central sample with 0.15 mm overlap at full weight.
        weight = np.max((gaps+.0015)/travel-rest[:,None])
        blink["eyeBlink"+side] = closure*weight
    return blink


def expressions(data, neutral, base, blink):
    """Preserve original target order, then add the preview's ARKit channels."""
    units = {}
    def unit(name):
        if name not in units:
            units[name] = expression_unit(data,base,name)
        return units[name]

    deltas = dict(blink)
    for channel, source in (("mouthSmile","mouth-corner-puller"),("mouthStretch","mouth-retraction"),
                            ("mouthLowerDown","mouth-depression"),("mouthPress","mouth-compression"),
                            ("mouthUpperUp","mouth-elevation"),("mouthFrown","mouth-depression-retraction")):
        for suffix,sign in (("Left",1),("Right",-1)):
            deltas[channel+suffix] = unit(source)*np.clip(.5+sign*neutral[:,0:1]*6,0,1)
    deltas.update(jawOpen=unit("mouth-open"),mouthFunnel=unit("mouth-protusion"),
                  mouthPucker=unit("mouth-pursing"),mouthClose=unit("mouth-compression")*.55,
                  browInnerUp=unit("eyebrows-left-inner-up")+unit("eyebrows-right-inner-up"))
    for suffix,side in (("Left","left"),("Right","right")):
        deltas["browDown"+suffix] = unit(f"eyebrows-{side}-down")
        deltas["browOuterUp"+suffix] = unit(f"eyebrows-{side}-extern-up")
        deltas["eyeWide"+suffix] = unit(f"eye-{side}-opened-up")
        deltas["eyeSquint"+suffix] = unit(f"eye-{side}-slit")
        deltas["noseSneer"+suffix] = unit(f"nose-{side}-elevation")
    # Append to keep the indices of existing clips stable. Use the pinned
    # hm08 bind landmarks (decimetres), independent of identity weights.
    def ramp(t):
        t = np.clip(t, 0, 1)
        return t*t*(3-2*t)

    for suffix, sign, joint in (("Left", 1, 13610), ("Right", -1, 13618)):
        x, y, z = (base-base[joint]).T
        x = sign*x
        # Raise the malar pad up and out, tapering at the nose, mouth and
        # temples. The soft ridge follows the outside of the smile fold.
        front = ramp((z+.24)/.22)
        pad = ramp(1-((x-.115)/.36)**2-((y+.316)/.365)**2)
        fold = x+.068+.31*(y+.32)
        pad *= front*ramp((fold+.10)/.14)*ramp((-y-.04)/.18)
        lift = pad[:,None]*np.array([sign*.031, .088, .048])
        # Use only the lower, ascending part of the fitted eye slit.
        slit = deltas["eyeSquint"+suffix]
        lower = ramp((-y+.01)/.06)*ramp((y+.22)/.10)*ramp((x+.27)/.10)
        lift += slit*(lower*(slit[:,1]>0)*.75)[:,None]
        deltas["cheekSquint"+suffix] = lift
    return list(deltas), [neutral+d for d in deltas.values()]


def hidden(text):
    if "delete_verts" not in text:
        return set()
    result = set()
    for a, b in re.findall(r"(\d+)(?:\s*-\s*(\d+))?", text.split("delete_verts",1)[1]):
        result.update(range(int(a), int(b or a)+1))
    return result


class Rig:
    def __init__(self, geometry, data, rest):
        self.geometry = geometry
        source = json.loads(data["rigs/default.mhskel"])
        bones = source["bones"]
        keep = {"root":"pelvis", "spine05":"spine_01", "spine03":"spine_02", "spine01":"spine_03",
                "neck01":"neck_01", "head":"head"}
        for side in ("L","R"):
            for key, target in (("clavicle","clavicle"), ("upperarm01","upperarm"), ("lowerarm01","lowerarm"),
                                ("wrist","hand"), ("upperleg01","thigh"), ("lowerleg01","calf"), ("foot","foot")):
                keep[key+"."+side] = target+"_"+side.lower()

        def ancestor(key):
            while key and key not in keep:
                key = bones[key]["parent"]
            return key

        self.nodes = []
        self.index = {k:i for i,k in enumerate(keep)}
        centers = {key:rest[source["joints"][bones[key]["head"]]].mean(axis=0) for key in keep}
        inverse = []
        for key, name in keep.items():
            parent = ancestor(bones[key]["parent"])
            center = centers[key]
            if parent:
                self.nodes[self.index[parent]].setdefault("children",[]).append(self.index[key])
            self.nodes.append(dict(name=name, translation=(center-centers.get(parent,0)).tolist()))
            m = np.eye(4)
            m[3,:3] = -center  # glTF column-major
            inverse.append(m.flatten())
        self.inverse = inverse
        self.head_center = centers["head"]
        self.skin = dict(skeleton=0,joints=list(range(len(keep))),
                         inverseBindMatrices=geometry.store(np.array(inverse),"MAT4"))
        self.weights = np.zeros((len(rest),len(keep)))
        for key, entries in json.loads(data["rigs/default_weights.mhw"])["weights"].items():
            j = self.index[ancestor(key)]
            for vertex, weight in entries:
                self.weights[vertex,j] += weight

    def bind_eyes(self, part, xyz):
        # Fit pivots once in bind space, including the transparent cornea shell.
        joints = np.zeros((len(xyz),4), dtype=int)
        weights = np.zeros((len(xyz),4))
        weights[:,0] = 1
        for side, mask in (("l",xyz[:,0]>0),("r",xyz[:,0]<=0)):
            points = xyz[mask]
            center = (points.max(axis=0)+points.min(axis=0))*.5
            index = len(self.nodes)
            joints[mask,0] = index
            self.nodes[self.index["head"]].setdefault("children",[]).append(index)
            self.nodes.append(dict(name="VividEye_"+side,translation=(center-self.head_center).tolist()))
            matrix = np.eye(4)
            matrix[3,:3] = -center
            self.inverse.append(matrix.flatten())
        self.skin.update(joints=list(range(len(self.nodes))),
                         inverseBindMatrices=self.geometry.store(np.array(self.inverse),"MAT4"))
        attrs = part["attributes"]
        attrs["JOINTS_0"] = self.geometry.store(joints,"VEC4",joints=True)
        attrs["WEIGHTS_0"] = self.geometry.store(weights,"VEC4")

    def bind(self, part, ids, mapping=None, rigid=False):
        if rigid:
            w = np.zeros((len(ids),len(self.nodes)))
            w[:,self.index["head"]] = 1
        elif mapping:
            rows = [s.split() for s in mapping.split("verts 0",1)[1].split("delete_verts")[0].splitlines()
                    if s.strip()[:1].isdigit()]
            a = np.array(rows,dtype=float)[ids]
            if a.shape[1] == 1:
                w = self.weights[a[:,0].astype(int)]
            else:
                w = (self.weights[a[:,:3].astype(int)]*a[:,3:6,None]).sum(axis=1)
        else:
            w = self.weights[ids]
        self.bind_weights(part,w)

    def bind_weights(self, part, w):
        joints = np.argsort(-w,axis=1,kind="stable")[:,:4]
        weights = np.maximum(np.take_along_axis(w,joints,axis=1),0)
        total = weights.sum(axis=1,keepdims=True)
        if np.any(total<=0) or not np.isfinite(total).all():
            raise ValueError("Unweighted actor vertex")
        attrs = part["attributes"]
        attrs["JOINTS_0"] = self.geometry.store(joints,"VEC4",joints=True)
        attrs["WEIGHTS_0"] = self.geometry.store(weights/total,"VEC4")

    @staticmethod
    def drape(positions, sections):
        # Route the rest shape in front of or behind the shoulder before
        # dynamics. A guide through the capsule axis has no stable exit side.
        y, z = positions[...,1], positions[...,2]
        t = np.clip((-y-.071)/.098,0,1)
        front = sections%4>=2
        surface = np.where(front,np.maximum(z,-.008),np.minimum(z,-.174))
        z += np.where(sections>=0,t*t*(3-2*t)*(surface-z),0)

    def bind_locks(self, part, xyz, eye, sections):
        # Eight sections around the neck, with six samples from ear to tip.
        # Blend height continuously. Keep scalp and all roots on the head.
        y = xyz[:,1]-eye[1]
        bundle = np.maximum(0,sections)
        height = np.where(sections<0,0,np.clip((-y-.043)/.043,0,5))
        segment = np.minimum(height.astype(int),4)
        u = height-segment
        w = np.zeros((len(y),4))
        w[:,0], w[:,1] = 1-u, u
        joints = np.zeros_like(w,dtype=int)
        joints[:,0] = len(self.nodes)+bundle*6+segment
        joints[:,1] = joints[:,0]+1
        joints[height==0,0] = self.index["head"]
        attrs = part["attributes"]
        attrs["JOINTS_0"] = self.geometry.store(joints,"VEC4",joints=True)
        attrs["WEIGHTS_0"] = self.geometry.store(w,"VEC4")
        if hasattr(self,"lock_nodes"):
            return
        self.lock_nodes = []
        matrices = list(self.inverse)
        for j in range(8):
            for k in range(6):
                local = np.array([(.09 if j<4 else -.09),-.043-.043*k,-.093+.044*(j%4)])
                self.drape(local,j)
                point = eye+local
                self.lock_nodes.append(dict(name=f"VividLock_{j*6+k}",
                    translation=(point-self.head_center).tolist()))
                inverse = np.eye(4)
                inverse[3,:3] = -point
                matrices.append(inverse.flatten())
        self.lock_skin = dict(skeleton=0,joints=list(range(len(matrices))),
                              inverseBindMatrices=self.geometry.store(np.array(matrices),"MAT4"))

    def attach(self, doc, body, moving=False):
        nodes = list(self.nodes)
        if moving:
            head = self.index["head"]
            children = nodes[head].get("children",[])+list(range(len(nodes),len(nodes)+len(self.lock_nodes)))
            nodes[head] = dict(nodes[head],children=children)
            nodes += self.lock_nodes
        doc["meshes"].append(dict(name="VividBody",primitives=body))
        n = len(nodes)
        doc["nodes"] = nodes+[dict(name="root",children=[0]),dict(name="Portrait",mesh=0,skin=0),
                                  dict(name="Body",mesh=1,skin=0)]
        doc["skins"] = [self.lock_skin if moving else self.skin]
        doc["scenes"][0]["nodes"] = [n,n+1,n+2]

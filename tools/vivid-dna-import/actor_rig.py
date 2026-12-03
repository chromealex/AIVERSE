"""MakeHuman bind skeleton and shared VIVID preview semantics."""
import json
import re

import numpy as np


def expressions(data, neutral):
    """Additional glTF channels are relative to rest, independent of identity weights."""
    names, poses = [], []
    for channel, unit in (("eyeBlinkLeft","eye-left-closure"), ("eyeBlinkRight","eye-right-closure"),
                          ("mouthSmileLeft","mouth-corner-puller"), ("mouthSmileRight","mouth-corner-puller")):
        delta = np.zeros_like(neutral)
        for group in ("african","asian","caucasian"):
            for row in data[f"expression/units/{group}/{unit}"].splitlines():
                if row and not row.startswith("#"):
                    i, *xyz = row.split()
                    delta[int(i)] += np.asarray(xyz, float)/3
        if channel.startswith("mouth"):
            side = 1 if channel.endswith("Left") else -1
            delta *= np.clip(.5+side*neutral[:,0:1]*6,0,1)
        names.append(channel)
        poses.append(neutral+delta)
    return names, poses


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
        self.skin = dict(skeleton=0,joints=list(range(len(keep))),
                         inverseBindMatrices=geometry.store(np.array(inverse),"MAT4"))
        self.weights = np.zeros((len(rest),len(keep)))
        for key, entries in json.loads(data["rigs/default_weights.mhw"])["weights"].items():
            j = self.index[ancestor(key)]
            for vertex, weight in entries:
                self.weights[vertex,j] += weight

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
        joints = np.argsort(-w,axis=1,kind="stable")[:,:4]
        weights = np.maximum(np.take_along_axis(w,joints,axis=1),0)
        total = weights.sum(axis=1,keepdims=True)
        if np.any(total<=0) or not np.isfinite(total).all():
            raise ValueError("Unweighted actor vertex")
        attrs = part["attributes"]
        attrs["JOINTS_0"] = self.geometry.store(joints,"VEC4",joints=True)
        attrs["WEIGHTS_0"] = self.geometry.store(weights/total,"VEC4")

    def attach(self, doc, body):
        doc["meshes"].append(dict(name="VividBody",primitives=body))
        n = len(self.nodes)
        doc["nodes"] = self.nodes+[dict(name="root",children=[0]),dict(name="Portrait",mesh=0,skin=0),
                                  dict(name="Body",mesh=1,skin=0)]
        doc["skins"] = [self.skin]
        doc["scenes"][0]["nodes"] = [n,n+1,n+2]

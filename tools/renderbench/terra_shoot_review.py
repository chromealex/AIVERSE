#!/usr/bin/env python3
"""Extract a native Arbor shoot/fork from the exported tree, retaining its real PBR charts."""
import argparse
import copy
import json
from pathlib import Path

import numpy as np


def write_json(path, data):
    path.write_text(json.dumps(data,indent=2)+"\n")


def unit(x):
    return x/max(1e-12,float(np.linalg.norm(x)))


def build(scene):
    model=json.loads((scene/"scene.gltf").read_bytes())
    recipe=json.loads((scene/"scene-tree-review.json").read_bytes())
    tree=json.loads((scene/"asset-manifest.json").read_bytes())["tree"]
    proof=tree["geometryProof"]
    original=(scene/model["buffers"][0]["uri"]).read_bytes()
    nodes={n["name"]:n for n in model["nodes"]}
    def data(index):
        a=model["accessors"][index];view=model["bufferViews"][a["bufferView"]]
        dtype={5125:"<u4",5126:"<f4"}[a["componentType"]]
        cols={"SCALAR":1,"VEC2":2,"VEC3":3,"VEC4":4}[a["type"]]
        return np.ndarray((a["count"],cols),dtype,original,
            offset=view.get("byteOffset",0)+a.get("byteOffset",0),strides=(view.get("byteStride",4*cols),4))
    def mesh(role):
        return model["meshes"][nodes[tree["parts"][role]["node"]]["mesh"]]
    bark=mesh("bark")
    pos=data(bark["primitives"][0]["attributes"]["POSITION"])
    stems=np.array(proof["shoots"])
    start=stems[:,3].astype(int)
    centres=pos[start[:,None,None]+np.array([0,7,14])[None,:,None]+np.arange(6)[None,None,:]].astype(float).mean(2)
    span=np.linalg.norm(centres[:,2]-centres[:,0],axis=1)
    parents=stems[:,1].astype(int)
    children=np.asarray(proof.get("shortShoots") or proof.get("shootCollars") or np.flatnonzero(parents>=0),dtype=int)
    # Choose an actual lateral in a readable, broadside fork. Keep the two
    # axis identities stable for the side view and the close node study.
    sun=unit(np.array([.64,.72,.24]))
    scores=[]
    for child in children:
        p=parents[child]
        lead=unit(centres[p,2]-centres[p,0]);side=unit(centres[child,2]-centres[child,0])
        cross=np.cross(lead,side)
        scores.append(abs(unit(cross)@sun)*.35+np.linalg.norm(cross)
                      -.65*abs(stems[child,2]-.5)-abs(min(.35,span[p])-.15))
    child=int(children[int(np.argmax(scores))]);parent=int(parents[child])
    origin=centres[child,0];lead=unit(centres[parent,2]-centres[parent,0])
    facing=unit(np.cross(lead,centres[child,2]-origin))
    if facing@sun<0:facing=-facing
    up=unit(np.cross(lead,facing))
    if up@(centres[child,2]-origin)<0:up=-up
    # Include the parent and all of its native laterals, including opposed
    # pairs; leaf selection below uses exactly the recorded attachment IDs.
    chosen=np.r_[parent,np.flatnonzero(parents==parent)]
    end=np.r_[start[1:],len(pos)]
    def picked(role):
        if role=="bark":return [(start[i],end[i]) for i in chosen]
        return [(i,i+n) for i,n,owner,_ in proof["leaves"][role] if owner==child]

    for foliage in (False,True):
        out=dict(asset=model["asset"],scene=0,scenes=[dict(nodes=[])],nodes=[],meshes=[],accessors=[],
            bufferViews=[],buffers=[],materials=[],textures=model["textures"],images=model["images"],samplers=model["samplers"])
        blob=bytearray(); material_ids={}
        def add(d,template,target):
            blob.extend(bytes((-len(blob))%4));offset=len(blob);blob.extend(d.tobytes())
            out["bufferViews"].append(dict(buffer=0,byteOffset=offset,byteLength=d.nbytes,target=target))
            a={k:template[k] for k in ("componentType","type")};a.update(bufferView=len(out["bufferViews"])-1,count=len(d))
            if "min" in template:a.update(min=d.min(0).tolist(),max=d.max(0).tolist())
            out["accessors"].append(a);return len(out["accessors"])-1
        for role in (["bark",*proof["leaves"]] if foliage else ["bark"]):
            if role not in tree["parts"]:continue
            intervals=picked(role)
            if not intervals:continue
            primitives=[]
            for primitive in mesh(role)["primitives"]:
                attrs=primitive["attributes"]
                mask=np.zeros(len(data(attrs["POSITION"])),dtype=bool)
                for i,j in intervals:mask[i:j]=True
                source=data(primitive["indices"]).reshape(-1,3)
                kept=source[np.all(mask[source],axis=1)]
                if not len(kept):continue
                ids,local=np.unique(kept,return_inverse=True)
                slots={k:add(data(v)[ids],model["accessors"][v],34962) for k,v in attrs.items()}
                mat=primitive["material"]
                if mat not in material_ids:
                    material_ids[mat]=len(out["materials"]);out["materials"].append(model["materials"][mat])
                idx=add(local.astype("<u4").reshape(-1,1),model["accessors"][primitive["indices"]],34963)
                primitives.append(dict(attributes=slots,indices=idx,material=material_ids[mat]))
            if primitives:
                out["scenes"][0]["nodes"].append(len(out["nodes"]))
                out["nodes"].append(dict(name=role,mesh=len(out["meshes"])))
                out["meshes"].append(dict(name=role,primitives=primitives))
        key="shoot-foliated" if foliage else "shoot-wood"
        out["buffers"]=[dict(uri=key+".bin",byteLength=len(blob))]
        (scene/(key+".bin")).write_bytes(blob);write_json(scene/(key+".gltf"),out)
        views=[]
        for role,distance in (("side",.20),("node",.026),("terminal",.013)):
            target=origin if role!="terminal" else centres[child,1]*.24+centres[child,2]*.76
            if role=="terminal" and tree["preset"]=="maple":
                target=centres[child,2]
            views.append(dict(name=tree["preset"]+"_"+role,eye=(target+distance*facing).tolist(),
                target=target.tolist(),up=up.tolist(),near=.00007,fovYDegrees=42.))
        review=copy.deepcopy(recipe);review.update(model=key+".gltf",cameras=views)
        review["macroShadowSurfaces"]=[m["name"] for m in out["materials"]]
        for k in ("modelWindRig","reviewGround","reviewGrainGroups"):review.pop(k,None)
        write_json(scene/(key+"-review.json"),review)
    sizes=np.linalg.norm(pos[start[chosen,None]+np.array([0,7,14])]-centres[chosen],axis=2)*2
    write_json(scene/"shoot-review-proof.json",dict(species=tree["preset"],parent=parent,child=child,
        shootIndices=chosen.tolist(),parentStation=stems[child,2],centresMetres=centres[chosen].tolist(),
        ringDiametersMetres=sizes.tolist(),source=tree["parts"]["bark"]["node"]))


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scene",type=Path)
    build(parser.parse_args().scene)

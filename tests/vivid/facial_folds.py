"""Compare a refined actor archive with the preceding 38-channel library."""
import importlib.util
import json
from pathlib import Path
import sys
import zipfile

import numpy as np


def load(path, family, pack="VividActors"):
    root = pack+"/"+family+"/"
    with zipfile.ZipFile(path) as source:
        doc = json.loads(source.read(root+"clay.gltf"))
        binary = source.read(root+"heads.bin")
    mesh = doc["meshes"][0]
    part = mesh["primitives"][0]

    def read(index):
        a = doc["accessors"][index]
        v = doc["bufferViews"][a["bufferView"]]
        dt = {5126:"<f4",5125:"<u4",5123:"<u2"}[a["componentType"]]
        return np.frombuffer(binary,dt,offset=v["byteOffset"],
                             count=v["byteLength"]//np.dtype(dt).itemsize).reshape(a["count"],-1)

    attrs = {k:read(i) for k,i in part["attributes"].items()}
    shapes = {name:(read(t["POSITION"]),read(t["NORMAL"])) for name,t in
              zip(mesh["extras"]["targetNames"],part["targets"],strict=True)}
    return attrs, shapes, read(part["indices"]).reshape(-1,3)


def surface(points, triangles):
    a,b,c = points[triangles].transpose(1,0,2).astype(float)
    return np.linalg.norm(np.cross(b-a,c-a),axis=1).sum()


def boundary(points, triangles):
    # Weld UV duplicates for topology checks only.
    _,ids = np.unique(points,axis=0,return_inverse=True)
    edges = np.sort(ids.reshape(-1)[triangles[:,[[0,1],[1,2],[2,0]]]].reshape(-1,2),axis=1)
    unique,count = np.unique(edges,axis=0,return_counts=True)
    assert count.max()==2
    return len(unique[count==1])


def check(old, new, family):
    before,previous,base = load(old,family)
    after,shapes,faces = load(new,family)
    n = len(before["POSITION"])
    pos = after["POSITION"]
    assert n < len(pos) < n*4 and faces.max()<len(pos)
    assert list(shapes)==list(previous)
    for key in before:
        assert np.array_equal(before[key],after[key][:n]),key
    assert boundary(before["POSITION"],base)==boundary(pos,faces)
    changed = []
    for name,(delta,dn) in shapes.items():
        dp0,dn0 = previous[name]
        assert np.isfinite(delta).all() and np.isfinite(dn).all()
        normals = after["NORMAL"]+dn
        assert np.allclose(np.linalg.norm(normals,axis=1),1,atol=2e-5)
        if name.startswith(("mouthSmile","eyeSquint","cheekSquint")):
            changed.append(name)
            side = 1 if name.endswith("Left") else -1
            movement = np.linalg.norm(delta[:n]-dp0,axis=1)
            tilt = np.linalg.norm(dn[:n]-dn0,axis=1)
            assert .00005 < movement.max() < .0015 and .01 < tilt.max() < .65
            assert np.all(movement[pos[:n,0]*side<0]==0)
            assert np.all(tilt[pos[:n,0]*side<0]==0)
        else:
            assert np.array_equal(delta[:n],dp0) and np.array_equal(dn[:n],dn0),name
            if name.startswith("VIVID_ID_"):
                area = surface(before["POSITION"]+dp0,base)
                assert abs(surface(pos+delta,faces)/area-1)<1e-5,name
    assert len(changed)==6
    print(f"{family} face {n} -> {len(pos)} vertices, {len(base)} -> {len(faces)} triangles. "
          "Verified seven identity surfaces and six unilateral fold channels.")


def check_contour(old, new, family, pack):
    before,previous,base = load(old,family,pack)
    after,shapes,faces = load(new,family,pack)
    n = len(before["POSITION"])
    pos = after["POSITION"]
    assert n < len(pos) and len(faces)>1.5*len(base) and faces.max()<len(pos)
    assert list(shapes)==list(previous)
    for key in before:
        assert np.array_equal(before[key],after[key][:n]),key
    assert boundary(before["POSITION"],base)==boundary(pos,faces)
    for name,(delta,dn) in shapes.items():
        prior,normal = previous[name]
        assert np.array_equal(delta[:n],prior) and np.array_equal(dn[:n],normal),name
        assert np.isfinite(delta).all() and np.isfinite(dn).all()
        assert np.allclose(np.linalg.norm(after["NORMAL"]+dn,axis=1),1,atol=2e-5)
        if name.startswith("VIVID_ID_"):
            old_area = surface(before["POSITION"]+prior,base)
            ratio = surface(pos+delta,faces)/old_area
            assert 1.000001 < ratio < 1.015,(name,ratio)
    print(pack,family,"head vertices",n,"->",len(pos),"triangles",len(base),"->",len(faces),
          "boundary, identity area and original morph samples verified")


def check_compression():
    # Isolate the guard from the pose itself. One compressed triangle would
    # flip if the unilateral crease were applied at its nominal depth.
    path = Path(__file__).resolve().parents[2]/"tools/vivid-dna-import/facial_folds.py"
    spec = importlib.util.spec_from_file_location("actor_folds",path)
    folds = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(folds)
    # All partial splits must cover the original triangle exactly once
    # and preserve its winding, including each rotation of a two-edge split.
    corners = np.array([[0.,0.],[1.,0.],[0.,1.]])
    pairs = [(0,1),(1,2),(0,2)]
    coords = np.vstack((corners,corners[np.array(pairs)].mean(axis=1)))
    for bits in range(8):
        edges = {pair:3+i for i,pair in enumerate(pairs) if bits & (1<<i)}
        result = folds._split(np.array([[0,1,2]]),edges)
        a,b,c = coords[result].transpose(1,0,2)
        area = np.linalg.det(np.stack((b-a,c-a),axis=1))
        assert len(result)==1+len(edges) and (area>0).all() and np.isclose(area.sum(),1)
    keys = ["VIVID_ID_test","jawOpen"]+[key+side for key in
            ("mouthSmile","cheekSquint","eyeSquint","mouthUpperUp") for side in ("Left","Right")]
    triangle = np.array([[0.,0.,0.],[.001,0.,0.],[0.,.001,0.]])
    points = np.stack([triangle]*len(keys))
    relief = {keys.index("mouthSmileLeft"):np.zeros_like(triangle)}
    relief[2][2,1] = -.0016
    folds._limit_relief(points,np.array([[0,1,2]]),keys,relief)
    assert -.0005 <= relief[2][2,1] < 0


if __name__=="__main__":
    check_compression()
    for family in ("Female","Male"):
        if "--contour" in sys.argv:
            check_contour(sys.argv[1],sys.argv[2],family,Path(sys.argv[2]).stem)
        else:
            check(sys.argv[1],sys.argv[2],family)

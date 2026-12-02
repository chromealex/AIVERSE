"""Generate deterministic renderbench specimens from the seed-2718 Terra Arbor apple."""
import argparse
import json
import shutil
from pathlib import Path

import numpy as np
from PIL import Image

from terra_apple_geometry import COLLAR_V, Geometry, camera, native_tree, unit
from terra_tree_materials import leaf_half_width
from terra_bark_material import BARK, BARK_TILE, sample

TAU = 2 * np.pi


def grid_faces(rows, cols):
    a = (np.arange(rows - 1)[:, None] * cols + np.arange(cols - 1)).ravel()
    return np.vstack((np.stack((a, a + 1, a + cols), 1),
                      np.stack((a + 1, a + cols + 1, a + cols), 1)))


def smooth_normals(p, faces):
    tri = p[faces]
    normals = np.zeros_like(p)
    face = np.cross(tri[:, 1] - tri[:, 0], tri[:, 2] - tri[:, 0])
    for corner in faces.T:
        np.add.at(normals, corner, face)
    return unit(normals)


class Branch:
    """Refine two native rings with periodic interpolation, then bake metric bark height."""
    def __init__(self, height):
        verts = native_tree("apple")[0]
        axis = verts[verts[:, 8].view("<i4") == 6]
        rings = np.split(axis, np.flatnonzero(np.diff(axis[:, 6]) < -.5) + 1)
        ends = np.array([row[:-1, :3] for row in rings[4:6]], dtype=float)
        self.centres = ends.mean(1)
        self.axis = unit(np.diff(self.centres, axis=0)[0])
        self.length = np.linalg.norm(np.diff(self.centres, axis=0))
        around = np.linspace(0, 1, 145)
        coeff = np.fft.rfft(ends, axis=1) / ends.shape[1]
        phase = np.exp(1j * TAU * around[:, None] * np.arange(1, coeff.shape[1]))
        smooth = self.centres[:, None] + 2 * np.einsum("uk,rkc->ruc", phase, coeff[:, 1:]).real
        along = np.linspace(0, 1, 321)[:, None, None]
        grid = smooth[0] * (1-along) + smooth[1] * along
        outward = unit(np.cross(np.gradient(grid, axis=0), np.gradient(grid, axis=1)))
        sign = np.sign(np.mean(np.sum(outward * (grid-grid.mean(1, keepdims=True)), axis=2)))
        outward *= sign
        outward[:, [0, -1]] = unit(outward[:, 0] + outward[:, -1])[:, None]
        # Wrap at one chart period so the same relief texel meets at the seam.
        u, t = np.meshgrid(around, along.ravel())
        self.uv = np.stack((u, t*self.length/BARK_TILE[1]), axis=-1)
        relief = (2 * sample(height, *self.uv.transpose(2, 0, 1)) - 1) * BARK["apple"].displacement
        self.grid = grid + outward * relief[..., None]
        self.faces = grid_faces(*u.shape)
        if sign > 0:
            self.faces = self.faces[:, ::-1]
        self.p = self.grid.reshape(-1, 3)
        self.n = smooth_normals(self.p, self.faces)
        mid = outward[len(along)//2]
        self.front = around[np.argmax(mid @ unit(np.array([.12, .65, .95])))]

    def at(self, t, u):
        """Barycentric hit on the very triangle exported to the renderer."""
        y, x = np.asarray(t)*(self.grid.shape[0]-1), (np.asarray(u) % 1)*(self.grid.shape[1]-1)
        i, j = np.minimum(y.astype(int), self.grid.shape[0]-2), x.astype(int)
        dy, dx = y-i, x-j
        upper = dx+dy > 1
        a = self.grid[i+upper, j+upper]
        b, c = self.grid[i, j+1], self.grid[i+1, j]
        wb, wc = np.where(upper, 1-dy, dx), np.where(upper, 1-dx, dy)
        p = a + (b-a)*wb[..., None] + (c-a)*wc[..., None]
        n = unit(np.cross(b-a, c-a))
        centre = self.centres[0] + np.asarray(t)[..., None]*np.diff(self.centres, axis=0)[0]
        n *= np.where(np.sum(n*(p-centre), axis=-1) > 0, 1, -1)[..., None]
        return p, n


def tube(path, radius, radial, sides=10):
    tangent = unit(np.gradient(path, axis=0))
    side = unit(np.cross(tangent, radial))
    outward = unit(np.cross(side, tangent))
    angle = np.linspace(0, TAU, sides+1)
    n = outward[:, None]*np.cos(angle)[None, :, None] + side[:, None]*np.sin(angle)[None, :, None]
    grid = path[:, None] + n*radius[:, None, None]
    faces = grid_faces(*grid.shape[:2])
    return grid.reshape(-1, 3), n.reshape(-1, 3), faces


def blades(start, forward, side, length, width, tint):
    """Folded lanceolate blades, shared midrib and progressively tapered tip."""
    normal = unit(np.cross(side, forward))
    t = np.array([0, .37, .70, 1.])
    profile = np.array([.035, 1., .70, .009])
    across = np.array([-1., 0., 1.])
    reach = length[:, None, None, None]
    centre = start[:, None, None] + reach*forward[:, None, None]*t[None, :, None, None]
    fold = (.09*(1-abs(across))[None, :]*profile[:, None] - .12*t[:, None]**2)
    grid = (centre + side[:, None, None]*width[:, None, None, None]*profile[None, :, None, None]*across[None, None, :, None]
            + normal[:, None, None]*reach*fold[None, :, :, None])
    per = len(t)*len(across)
    faces = (grid_faces(len(t), len(across))[None] + np.arange(len(start))[:, None, None]*per).reshape(-1, 3)
    p = grid.reshape(-1, 3)
    color = tint[:, None, None]*((.64+.36*t[:, None]) * (1+.10*(1-abs(across))))[None, :, :, None]
    return p, smooth_normals(p, faces), faces, color.reshape(-1, 3)


def moss(branch):
    rng = np.random.default_rng(2718)
    patches = [(.19,-.035,.059,.067),(.33,.041,.046,.048),(.51,0,.087,.085),
               (.70,-.06,.049,.048),(.79,.025,.038,.058),(.57,.105,.032,.043)]
    starts, axes, lengths = [], [], []
    gaps = []
    for t, u, rt, ru in patches:
        count = round(100000*rt*ru)
        radius = np.sqrt(rng.random(count))
        angle = rng.uniform(0, TAU, count)
        outline = 1+.17*np.sin(3*angle+31*t)+.12*np.sin(5*angle-23*t)+.055*np.cos(9*angle)
        root, n = branch.at(t+rt*outline*radius*np.cos(angle), branch.front+u+ru*outline*radius*np.sin(angle))
        lean = unit(n + rng.normal(0, .17, n.shape))
        size = (.003+.009*(1-radius**2)**.7)*rng.uniform(.70,1.17,count)
        embedded = root - n*.00012
        starts.extend(embedded)
        gaps.extend(np.sum((embedded-root)*n, axis=1))
        axes.extend(lean)
        lengths.extend(size)
    root, axis, size = map(np.asarray, (starts, axes, lengths))
    count = len(size)
    side = unit(np.cross(axis, branch.axis))
    cross = np.cross(axis, side)
    # Overlapping spirals enclose the shoot from its brown base to its green crown.
    levels = 12
    level = np.tile(np.arange(levels), count)
    shoot = np.repeat(np.arange(count), levels)
    angle = level*2.39996 + np.repeat(rng.uniform(0, TAU, count), levels)
    fan = side[shoot]*np.cos(angle[:, None]) + cross[shoot]*np.sin(angle[:, None])
    forward = unit(.84*axis[shoot] + (.72+.25*np.sin(level))[:, None]*fan)
    start = root[shoot]+axis[shoot]*(size[shoot]*level/levels)[:, None]
    length = rng.uniform(.0021,.0039,len(start))*(.8+.2*np.sin(np.pi*level/levels))
    tint = np.column_stack((.08+.07*level/levels,.095+.16*level/levels,.014+.011*level/levels))
    tint *= rng.uniform(.68,1.20,(len(start),1))
    leaves = blades(start, forward, unit(np.cross(axis[shoot],fan)), length, length*.125, tint)
    # Each leaf insertion meets its own tapered shoot axis.
    roots = root[:,None] + axis[:,None]*size[:,None,None]*np.array([0.,1.])[None,:,None]
    radial = side[:,None]*np.cos(np.linspace(0,TAU,5))[None,:,None]+cross[:,None]*np.sin(np.linspace(0,TAU,5))[None,:,None]
    stems = roots[:,:,None]+radial[:,None]*np.array([.00020,.00010])[None,:,None,None]
    faces = (grid_faces(2,5)[None]+np.arange(count)[:,None,None]*10).reshape(-1,3)
    p = stems.reshape(-1,3)
    return [(p,smooth_normals(p,faces),faces,None),leaves], dict(shoots=count, leaves=len(start), rootGapMm=[min(gaps)*1000,max(gaps)*1000])


def vine(branch):
    t = np.linspace(.035,.965,641)
    phase = branch.front + 2.45*(t-.5) + .043*np.sin(TAU*(t-.5))
    hit, normal = branch.at(t, phase)
    # Smooth the centreline's contact normal over small bark fissures.
    radial = unit(hit - (branch.centres[0]+t[:,None]*np.diff(branch.centres,axis=0)[0]))
    nodes = np.arange(48,640,68)
    node_profile = np.exp(-((np.arange(len(t))[:,None]-nodes)/4.3)**2).max(1)
    radius = .00195-.0008*t+.00040*node_profile
    path = hit+radial*(radius*.91)[:,None]
    p,n,f = tube(path,radius,radial)
    tangent = unit(np.gradient(path,axis=0))
    across = unit(np.cross(radial[nodes],tangent[nodes]))
    forward = unit(np.repeat(.48*radial[nodes]+.10*tangent[nodes],2,axis=0)
                   + np.repeat(across,2,axis=0)*np.tile([1,-1],len(nodes))[:,None])
    joint = np.repeat(path[nodes],2,axis=0)
    base = joint+forward*.004
    foliage = Geometry()
    lengths = np.linspace(.057,.029,len(base))
    sides = unit(np.cross(forward, np.repeat(radial[nodes],2,axis=0)))
    for joint_pos, blade_base, direction, side, length in zip(joint,base,forward,sides,lengths):
        foliage.blade(joint_pos,blade_base,direction,side,length,length*.51,
                      COLLAR_V,"apple",leaf_half_width)
    leaf = foliage.data()
    leaves = leaf["position"],leaf["normal"],leaf["indices"],leaf["uv"]
    inner = p.reshape(len(t),-1,3)
    gap = np.min(np.sum((inner-hit[:,None])*normal[:,None],axis=-1),axis=1)*1000
    return [(p,n,f,None),leaves], dict(nodes=len(nodes), turns=float(phase[-1]-phase[0]),
        innerRingTangentPlaneGapMm=[float(gap.min()),float(gap.max())], samples=len(t))


def export(out, name, branch, parts):
    blob = bytearray()
    views, acc, primitives = [], [], []
    def accessor(data, typ):
        index = typ == "SCALAR"
        a = np.ascontiguousarray(data,dtype="<u4" if index else "<f4")
        views.append(dict(buffer=0,byteOffset=len(blob),byteLength=a.nbytes,target=34963 if index else 34962))
        blob.extend(a.tobytes())
        acc.append(dict(bufferView=len(views)-1,componentType=5125 if index else 5126,count=len(a),type=typ,
                        min=np.atleast_1d(a.min(0)).tolist(),max=np.atleast_1d(a.max(0)).tolist()))
        return len(acc)-1
    for i,(p,n,f,c) in enumerate([(branch.p,branch.n,branch.faces,None),*parts]):
        attrs = dict(POSITION=accessor(p,"VEC3"),NORMAL=accessor(n,"VEC3"))
        if i==0:
            attrs["TEXCOORD_0"]=accessor(branch.uv.reshape(-1,2),"VEC2")
        if c is not None:
            if name=="vine":
                attrs["TEXCOORD_0"]=accessor(c,"VEC2")
            else:
                attrs["COLOR_0"]=accessor(c,"VEC3")
        primitives.append(dict(attributes=attrs,indices=accessor(f.ravel(),"SCALAR"),material=i))
    textures=["bark_basecolor","bark_orm","bark_normal"]
    bark=dict(name="Terra apple bark",pbrMetallicRoughness=dict(baseColorTexture=dict(index=0),
              metallicRoughnessTexture=dict(index=1),metallicFactor=0,roughnessFactor=1),normalTexture=dict(index=2))
    stem=dict(name="Shoot axis",doubleSided=True,pbrMetallicRoughness=dict(baseColorFactor=[.11,.041,.032,1],metallicFactor=0,roughnessFactor=.86))
    leaves=dict(name="Blades",doubleSided=True,pbrMetallicRoughness=dict(metallicFactor=0,roughnessFactor=.72))
    if name=="vine":
        textures.extend(["leaf_basecolor","leaf_orm","leaf_normal"])
        leaves["pbrMetallicRoughness"].update(baseColorTexture=dict(index=3),
            metallicRoughnessTexture=dict(index=4),baseColorFactor=[.60,.84,.64,1],roughnessFactor=1.)
        leaves["normalTexture"]=dict(index=5)
    doc=dict(asset=dict(version="2.0"),scene=0,scenes=[dict(nodes=[0])],nodes=[dict(mesh=0)],
             meshes=[dict(primitives=primitives)],buffers=[dict(uri=name+".bin",byteLength=len(blob))],
             accessors=acc,bufferViews=views,materials=[bark,stem,leaves],textures=[dict(source=i) for i in range(len(textures))],
             images=[dict(uri="terra_apple_"+s+".png") for s in textures])
    (out/(name+".bin")).write_bytes(blob)
    (out/(name+".gltf")).write_text(json.dumps(doc))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out",type=Path)
    parser.add_argument("bark_textures",type=Path,help="PR 276 macro_sand_grass apple textures directory")
    args=parser.parse_args()
    out=args.out.resolve()
    out.mkdir(parents=True,exist_ok=True)
    for tissue in ("bark","leaf"):
        for channel in ("basecolor","orm","normal"):
            shutil.copy(args.bark_textures/f"terra_apple_{tissue}_{channel}.png",out)
    height=np.asarray(Image.open(args.bark_textures/"terra_apple_bark_height.png").convert("L"))/255
    branch=Branch(height)
    report={}
    for name,builder in (("bare",None),("moss",moss),("vine",vine)):
        parts,metrics=builder(branch) if builder else ([],{})
        export(out,name,branch,parts)
        report[name]=dict(metrics,triangles=len(branch.faces)+sum(len(part[2]) for part in parts))
    for specimen in ("moss","vine"):
        for scale in ("overview","macro"):
            t=.51 if specimen=="moss" else .035+(.965-.035)*320/640
            hit,n=branch.at(t,branch.front)
            aim=hit if scale=="macro" else branch.centres.mean(0)
            radial=unit(hit-branch.centres.mean(0))
            dist=(.065 if specimen=="moss" else .105) if scale=="macro" else .35
            cam=camera(aim,unit(radial+.14*branch.axis),dist,42,.00015)
            cam["name"]=specimen+"-"+scale
            for model in (specimen,"bare"):
                scene=dict(id=cam["name"],model=str(out/(model+".gltf")),width=960,height=540,
                    cameras=[cam],near=.00015,far=8,fovYDegrees=42,sunDirection=[.38,.82,.60],
                    sunIntensity=2.2,sunColor=[1,.94,.84],skyColor=[.49,.60,.69],groundColor=[.23,.20,.14],
                    clearColor=[.082,.107,.095],materialQuality="high",modelOptimization=dict(lod=False,instancing=False))
                (out/(cam["name"]+"-"+model+".json")).write_text(json.dumps(scene))
    moss_gap = report["moss"]["rootGapMm"]
    vine_gap = report["vine"]["innerRingTangentPlaneGapMm"]
    if not (-.13 < moss_gap[0] <= moss_gap[1] < 0 and -.4 < vine_gap[0] <= vine_gap[1] < 0):
        raise ValueError(f"bark contact outside specimen tolerances: {moss_gap}, {vine_gap}")
    print(json.dumps(report,indent=2))


if __name__=="__main__":
    main()

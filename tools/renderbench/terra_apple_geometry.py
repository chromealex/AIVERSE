"""TerraWeave apple in metres. Regenerate its native source with --bake NATIVE_EXPORTER."""
from pathlib import Path
import argparse
import gzip
import subprocess
import numpy as np

SOURCE = Path(__file__).with_name("assets") / "terra-apple-2718.bin.gz"
LEAF_WIDTH, LEAF_LENGTH, PETIOLE_LENGTH = .036, .072, .012
COLLAR_V = PETIOLE_LENGTH/(PETIOLE_LENGTH+LEAF_LENGTH)
BARK_TILE = np.array([.060, .090])


def leaf_half_width(v):
    """Ovate blade envelope in fractions of the maximum width, petiole to apex."""
    v=np.clip(v,0,1)
    return .48*np.maximum(0,np.sin(np.pi*v))**.81*(1.20-.40*v)


def unit(v):
    return v / np.maximum(np.linalg.norm(v, axis=-1, keepdims=True), 1e-12)


def group(p, n, uv, indices):
    return dict(position=np.asarray(p, dtype="<f4"), normal=np.asarray(n, dtype="<f4"),
                uv=np.asarray(uv, dtype="<f4"), indices=np.asarray(indices, dtype="<u4").reshape(-1, 3))


def settle_root_flare(p, n, root):
    """Tuck the tips of the juvenile apple's basal buttresses into the soil."""
    trunk = p[root]
    def bend(v):
        radius = np.linalg.norm(v[:, [0, 2]], axis=1)
        # Native lower rings carry long exposed mature-tree buttresses. Pull
        # only their tips inwards and below the soil, retaining the trunk collar.
        t = np.clip((.29-v[:, 1])/.27, 0., 1.)
        fade = t*t*(3.-2.*t)
        excess = np.maximum(radius-.15, 0.)
        scale = 1.-.48*fade*excess/np.maximum(radius, 1e-10)
        out = v.copy()
        out[:, [0, 2]] *= scale[:, None]
        out[:, 1] -= .19*fade*excess
        return out
    # Inverse-transpose the native surface normals through the deformation.
    step = np.eye(3)*.00005
    jac = np.stack([(bend(trunk+d)-bend(trunk-d))/.0001 for d in step], axis=2)
    n[root] = unit(np.linalg.solve(jac.transpose(0, 2, 1), n[root, :, None])[:, :, 0])
    p[root] = bend(trunk)


def bark_chart(p, n, source_uv, triangles, owners):
    # A branch is an open cylinder with a single native longitudinal seam.
    # Fit one continuous chart per cylinder to the measured lengths of all
    # its faces. Native ring ordering fixes U around wood and V along growth.
    result = []
    for owner in np.unique(owners[triangles[:,0]]):
        faces = triangles[owners[triangles[:,0]]==owner]
        ids, local = np.unique(faces,return_inverse=True)
        local = local.reshape(-1,3)
        pos = p[ids]
        # U resets from 1 to 0 at each emitted native ring.
        rows = np.cumsum(np.r_[False,np.diff(source_uv[ids,0])<-.5])
        ring = rows[local]
        geo = pos[local]
        area = np.cross(geo[:,1]-geo[:,0],geo[:,2]-geo[:,0])
        keep = np.linalg.norm(area,axis=1)>1e-12
        local,ring,geo,area = (x[keep] for x in (local,ring,geo,area))
        if not len(local):continue
        axis = np.zeros_like(area)
        axial = np.zeros_like(area)
        for i,j in ((0,1),(1,2),(2,0)):
            e = geo[:,j]-geo[:,i]
            same = ring[:,i]==ring[:,j]
            sign = np.sign(source_uv[ids[local[:,j]],0]-source_uv[ids[local[:,i]],0])
            axis[same] = (e*sign[:,None])[same]
            axial += e*np.sign(ring[:,j]-ring[:,i])[:,None]
        tangent = unit(axis)
        along = unit(np.cross(unit(area),tangent))
        along *= np.where((along*axial).sum(1)>=0,1.,-1.)[:,None]
        a = local.reshape(-1)
        b = local[:,[1,2,0]].reshape(-1)
        edge = (pos[b]-pos[a]).reshape(-1,3,3)
        rest = np.stack(((edge*tangent[:,None]).sum(2),(edge*along[:,None]).sum(2)),axis=-1)
        lengths = np.linalg.norm(edge,axis=2)
        # Area-weighted relative length error keeps small bark faces from
        # stretching while larger faces still constrain neighbouring rings.
        weight = (np.where(ring==ring[:,[1,2,0]],12.,1.)*np.linalg.norm(area,axis=1)[:,None]/np.maximum(lengths**2,1e-14)).ravel()
        lap = np.zeros((len(ids),len(ids)))
        np.add.at(lap,(a,a),weight); np.add.at(lap,(b,b),weight)
        np.add.at(lap,(a,b),-weight); np.add.at(lap,(b,a),-weight)
        # A tiny diagonal guard also handles a collapsed native cap vertex.
        lap.flat[::len(ids)+1] += 1e-7
        lap[0,0] += 1
        inverse = np.linalg.inv(lap)
        target = rest
        for iteration in range(5):
            rhs = np.zeros((len(ids),2))
            weighted = target.reshape(-1,2)*weight[:,None]
            np.add.at(rhs,b,weighted);np.add.at(rhs,a,-weighted)
            chart = inverse @ rhs
            if iteration==4:break
            current = (chart[b]-chart[a]).reshape(-1,3,2)
            w = weight.reshape(-1,3)
            dot = ((rest*current).sum(2)*w).sum(1)
            cross = ((rest[:,:,0]*current[:,:,1]-rest[:,:,1]*current[:,:,0])*w).sum(1)
            theta = np.arctan2(cross,dot)*.9
            cs,sn=np.cos(theta)[:,None],np.sin(theta)[:,None]
            target=np.stack((rest[:,:,0]*cs-rest[:,:,1]*sn,rest[:,:,0]*sn+rest[:,:,1]*cs),axis=-1)
        result.append((pos,n[ids],chart/BARK_TILE,local))
    offsets=np.cumsum([0]+[len(r[0]) for r in result])
    return group(*(np.concatenate([r[k] for r in result]) for k in range(3)),
                 np.concatenate([r[3]+offset for r,offset in zip(result,offsets)]))


class Geometry:
    def __init__(self):
        self.p, self.n, self.uv, self.i = [], [], [], []

    def data(self):
        return group(self.p,self.n,self.uv,self.i)

    def shoot(self, a, b, radius):
        axis=unit(b-a)
        side=unit(np.cross(axis,[1,0,0] if abs(axis[0])<.9 else [0,1,0]))
        across=np.cross(axis,side)
        start=len(self.p)
        for t in (0,1):
            for k in range(7):
                angle=2*np.pi*k/6
                normal=np.cos(angle)*side+np.sin(angle)*across
                self.p.append(a+(b-a)*t+normal*radius*(1.-.18*t))
                self.n.append(normal)
                self.uv.append([k*radius/BARK_TILE[0],t*np.linalg.norm(b-a)/BARK_TILE[1]])
        for k in range(6):
            i=start+k
            self.i.extend([(i,i+1,i+7),(i+1,i+8,i+7)])

    def blade(self, joint, base, forward, side):
        # Elliptic ovate outline with a small folded midrib, pointed apex and
        # asymmetric taper. V=0 is the joint with the actual woody petiole.
        side=unit(side-forward*np.dot(side,forward))
        normal=unit(np.cross(side,forward))
        first=len(self.p)
        # Deterministic per-blade variation follows the native branch attachment.
        phase=float(np.dot(base,[17.3,53.1,29.7]))
        length=LEAF_LENGTH*(1.+.12*np.sin(phase))
        width=LEAF_WIDTH*(1.+.11*np.cos(phase*1.7))
        def centre(t):
            return (base+forward*(t*length)+side*(.003*np.sin(phase)*t*t)+
                    normal*(.0024*np.sin(np.pi*t)-.0024*np.cos(phase)*t*t))
        rows=[]
        start_triangle=len(self.i)
        for j in range(33):
            t=j/32
            w=leaf_half_width(t) if j else .00065/width
            row=[]
            for x in ((0.,) if j==32 else (-w,0.,w)):
                serration=1.-(.027 if j%2 else 0.)*abs(np.sign(x))
                # A shallow marginal notch on a subset of blades, independent
                # of the central rib and of the opposite edge.
                if np.sin(phase*3.1)>.38 and x*np.cos(phase)>0:
                    notch=.26+.45*(.5+.5*np.sin(phase*2.7))
                    serration-=.145*np.exp(-((t-notch)/.037)**2)
                arch=.0018*np.sin(t*np.pi)*(1.-abs(x)/max(w,1e-8))
                if j==0 and x==0:arch=.00032
                twist=x*(.006*t*np.sin(phase+t)+.003*np.sin(2*np.pi*t+phase))
                arch+=.0012*(abs(x)/max(w,1e-8))**2*np.sin(t*np.pi)*np.sin(12*t+phase)
                row.append(len(self.p))
                self.p.append(centre(t)+side*(x*width*serration)+normal*(arch+twist))
                self.n.append(np.zeros(3))
                self.uv.append((.5+x,COLLAR_V+(1.-COLLAR_V)*t))
            rows.append(row)
        for lo,hi in zip(rows,rows[1:]):
            if len(lo)==1:
                self.i.extend([(lo[0],hi[1],hi[0]),(lo[0],hi[2],hi[1])])
            elif len(hi)==1:
                self.i.extend([(lo[0],lo[1],hi[0]),(lo[1],lo[2],hi[0])])
            else:
                for k in range(2):
                    self.i.extend([(lo[k],lo[k+1],hi[k+1]),(lo[k],hi[k+1],hi[k])])
        # The distal ring uses the blade's own three basal vertices. Its lower
        # lip continues under the midrib, so both faces share a physical collar.
        left,rib,right=rows[0]
        bottom=len(self.p)
        self.p.append(base-normal*.00028);self.n.append(np.zeros(3));self.uv.append((.5,COLLAR_V))
        distal=(left,rib,right,bottom)
        ring=[]
        for axis,radius,u in ((-side,.00061,.482),(normal,.00049,.5),(side,.00061,.518),(-normal,.00049,.5)):
            ring.append(len(self.p));self.p.append(joint+axis*radius)
            self.n.append(np.zeros(3));self.uv.append((u,0.))
        for i in range(4):
            k=(i+1)%4
            self.i.extend([(ring[i],ring[k],distal[k]),(ring[i],distal[k],distal[i])])
        self.i.extend([(bottom,right,rows[1][1]),(left,bottom,rows[1][1])])
        for a,b,c in self.i[start_triangle:]:
            if min(a,b,c)<first:continue
            face=np.cross(self.p[b]-self.p[a],self.p[c]-self.p[a])
            for i in [a,b,c]: self.n[i]+=face
        self.n[first:]=list(unit(np.asarray(self.n[first:])))
        return centre(.5)+normal*.0018,normal


def camera(point, normal, distance, fov=40., near=.000025):
    return dict(eye=(point+distance*normal).tolist(),target=point.tolist(),
                up=[0,1,0] if abs(normal[1])<.97 else [0,0,1],
                fovYDegrees=fov,near=near)


def load_terra_apple():
    raw=gzip.decompress(SOURCE.read_bytes())
    nv,ni=map(int,np.frombuffer(raw,"<u4",2))
    vertices=np.frombuffer(raw,"<f4",nv*10,8).reshape(-1,10)
    p,n,uv=vertices[:,:3].astype(float),vertices[:,3:6].astype(float),vertices[:,6:8].astype(float)
    mat,owner=vertices.view("<i4")[:,8:].T
    triangles=np.frombuffer(raw,"<u4",ni,8+nv*40).reshape(-1,3)
    settle_root_flare(p,n,(mat==0)&(owner==0))
    wood=triangles[mat[triangles[:,0]]==0]
    bark=bark_chart(p,n,uv,wood,owner)
    # Choose one side of the tree and distributed terminal twigs elsewhere.
    # Each retained source quad starts exactly on its curved Arbor owner.
    cards=np.flatnonzero(mat==1).reshape(-1,4)
    stems=Geometry();leaves=[Geometry() for _ in range(3)]
    foliage_rng=np.random.default_rng(2718)
    targets=[];attachments=[]
    for branch in np.unique(owner[cards[:,0]]):
        local=cards[owner[cards[:,0]]==branch]
        # All close-visible foliage shares the metric leaf and its connected woody shoot.
        for card in local[::max(2,len(local)//3)][:3]:
            q=p[card]
            anchor=(q[0]+q[1])*.5
            forward=unit(q[2]+q[3]-q[0]-q[1])
            side=unit(q[1]-q[0])
            shootEnd=anchor+forward*.115
            stems.shoot(anchor,shootEnd,.00155)
            attachments.append((int(branch),anchor.tolist()))
            for t,sign in ((.42,-1),(.61,1),(.81,-1),(1.,1)):
                joint=anchor+(shootEnd-anchor)*t
                direction=unit(.53*forward+sign*.83*side+np.array([0.,-.12,0.]))
                base=joint+direction*PETIOLE_LENGTH
                variant=foliage_rng.choice(3,p=[.49,.33,.18])
                point,normal=leaves[variant].blade(joint,base,direction,unit(np.cross(forward,side))*.38+forward*.92)
                targets.append((point,normal,base,joint,int(branch)))
    stem=stems.data()
    stem['indices']+=len(bark['position'])
    for k in bark:bark[k]=np.concatenate((bark[k],stem[k]))
    # Front/lower canopy on the open side of the tree; prefer a blade facing
    # that side so the selected view has an unobstructed approach.
    point,normal,base,joint,branch=max(targets,key=lambda t:t[0][2]+.35*abs(t[1][2])-.8*abs(t[0][1]-1.15))
    if normal[2]<0:normal=-normal
    sun=unit(np.array([.64,.72,.24]))
    lit=max(targets,key=lambda t: np.dot(t[0],sun)+.7*abs(np.dot(t[1],sun)))
    trunk=wood[owner[wood[:,0]]==0]
    # The outward-facing lower trunk has a continuous longitudinal chart and
    # a clear view past the canopy. Frame multiple bark fissures at once.
    face=min(trunk,key=lambda f: np.linalg.norm(p[f].mean(0)-np.array([.167,.367,.059])))
    barkPoint=p[face].mean(0);barkNormal=unit(np.cross(p[face[1]]-p[face[0]],p[face[2]]-p[face[0]]))
    return dict(bark=bark,leaf=leaves[0].data(),leafLight=leaves[1].data(),leafMature=leaves[2].data(),
                cameras=dict(bark=camera(barkPoint,barkNormal,.036,47.,.0001),
                             leaf=camera(point,normal,.006),
                             blade=camera(point,normal,.078),
                             collar=camera(base,normal,.012,42.,.00005),
                             backlight=camera(lit[0],-sun,.089,47.,.00015),
                             petiole=camera((base+joint)*.5,-normal,.095,48.,.00015)),
                leafCount=len(targets),branchCount=len(set(x[0] for x in attachments)),
                heroOwner=branch,attachments=attachments)


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bake",type=Path,required=True,help="compiled terra_apple_export.cpp binary")
    args=parser.parse_args()
    SOURCE.write_bytes(gzip.compress(subprocess.check_output([args.bake.resolve()]),compresslevel=9,mtime=0))

"""Native Terra Arbor renderbench geometry, in local Y-up metres."""
from pathlib import Path
import argparse
import gzip
import subprocess
import numpy as np

from terra_bark_material import BARK_TILE, WOOD_TILES, wood_stage

SOURCE = Path(__file__).with_name("assets") / "terra-apple-2718.bin.gz"
LEAF_WIDTH, LEAF_LENGTH, PETIOLE_LENGTH = .036, .072, .012
COLLAR_V = PETIOLE_LENGTH/(PETIOLE_LENGTH+LEAF_LENGTH)


def leaf_half_width(v):
    """Ovate blade envelope in fractions of the maximum width, petiole to apex."""
    v=np.clip(v,0,1)
    return .48*np.maximum(0,np.sin(np.pi*v))**.81*(1.20-.40*v)


def unit(v):
    return v / np.maximum(np.linalg.norm(v, axis=-1, keepdims=True), 1e-12)


def group(p, n, uv, indices):
    return dict(position=np.asarray(p, dtype="<f4"), normal=np.asarray(n, dtype="<f4"),
                uv=np.asarray(uv, dtype="<f4"), indices=np.asarray(indices, dtype="<u4").reshape(-1, 3))


def chart_tangents(part):
    faces=part["indices"]
    p=part["position"][faces].astype(float)
    uv=part["uv"][faces].astype(float)
    dp=p[:,1:]-p[:,:1]
    duv=uv[:,1:]-uv[:,:1]
    det=duv[:,0,0]*duv[:,1,1]-duv[:,1,0]*duv[:,0,1]
    orient=np.sign(det)[:,None]
    along=unit((dp[:,0]*duv[:,1,1,None]-dp[:,1]*duv[:,0,1,None])*orient)
    up=unit((dp[:,1]*duv[:,0,0,None]-dp[:,0]*duv[:,1,0,None])*orient)
    n=unit(part["normal"].astype(float))
    tangent=np.zeros_like(n,dtype=float); bitangent=np.zeros_like(tangent)
    for k in range(3):
        a=unit(p[:,(k+1)%3]-p[:,k]);b=unit(p[:,(k+2)%3]-p[:,k])
        angle=np.arccos(np.clip(np.sum(a*b,axis=1),-1.,1.))[:,None]
        np.add.at(tangent,faces[:,k],angle*along)
        np.add.at(bitangent,faces[:,k],angle*up)
    tangent-=n*np.sum(n*tangent,axis=1)[:,None]
    singular=np.linalg.norm(tangent,axis=1)<1.e-6
    tangent[singular]=np.cross(np.eye(3)[np.argmin(abs(n[singular]),axis=1)],n[singular])
    tangent=unit(tangent)
    parity=np.where(np.sum(np.cross(n,tangent)*bitangent,axis=1)<0.,-1.,1.)
    return np.column_stack((tangent,parity)).astype("<f4")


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
        basal=pos[rows==0]
        diameter=np.linalg.norm(np.ptp(basal,axis=0))/np.sqrt(2) if len(basal)>1 else 0.
        stage=0 if owner==0 else wood_stage(diameter)
        result.append((pos,n[ids],chart/WOOD_TILES[stage],local,stage))
    offsets=np.cumsum([0]+[len(r[0]) for r in result])
    stages=np.concatenate([np.full(len(r[3]),r[4],dtype=np.uint8) for r in result])
    return stages,group(*(np.concatenate([r[k] for r in result]) for k in range(3)),
                 np.concatenate([r[3]+offset for r,offset in zip(result,offsets)]))


class Geometry:
    def __init__(self):
        self.p, self.n, self.uv, self.i = [], [], [], []

    def data(self):
        return group(self.p,self.n,self.uv,self.i)

    def shoot(self, shoot, tile, parent_radius=0., collar=False, spur=False, bud=False):
        path=np.stack((shoot["base"],shoot["mid"],shoot["tip"]))
        lengths=np.linalg.norm(np.diff(path,axis=0),axis=1)
        tangents=unit(np.diff(path,axis=0))
        mid=unit(tangents.sum(0))
        reference=np.eye(3)[np.argmin(abs(mid))]
        # Keep the original three geometric proof rings at indices 0,7,14.
        # Extra rings share the original piecewise-linear native shoot centre.
        stations=[0.,.5,1.]
        insertion=min(.28,max(.014,parent_radius/max(1e-8,2*lengths[0])))
        if collar:
            stations.extend((insertion,insertion+min(.12,shoot["r0"]*2.7/(2*lengths[0]))))
        if spur:
            stations.extend((.74,.81,.88,.94))
        station=np.array(stations)
        half=(station>.5).astype(int);fraction=2*station-half
        centre=path[half]+fraction[:,None]*(path[half+1]-path[half])
        tangent=unit((1-fraction[:,None])*np.array([tangents[0],mid])[half]+
                     fraction[:,None]*np.array([mid,tangents[1]])[half])
        side=unit(np.cross(tangent,reference));cross=np.cross(tangent,side)
        theta=np.arange(7)*np.pi/3.
        n=np.cos(theta)[None,:,None]*side[:,None]+np.sin(theta)[None,:,None]*cross[:,None]
        radii=shoot["r0"]+(shoot["r1"]-shoot["r0"])*station
        radius=np.broadcast_to(radii[:,None],(len(station),7)).copy()
        wood=np.ones((len(station),7,4))
        phase=(int(shoot["id"])%997)/997*2*np.pi
        if collar:
            # Greater shoulder on the lower side of the junction. The raised
            # neck tapers into the actual child axis, without an internal cap.
            radius[3]*=1.48+.22*np.cos(theta+phase)
            radius[4]*=1.09
            wood[3,:,:3]=(.79,.71,.62)
        if spur:
            # Perennial larch short shoots retain overlapping scale bases near
            # the terminal needle rosette. Follow the measured leaf stations.
            for index,scale in zip(range(len(station)-4,len(station)),(1.32,2.50,2.05,2.62)):
                # A woody larch spur retains scale bases from several seasons.
                # Its mm-scale node can be much wider than this year's shoot.
                radius[index]=np.maximum(radius[index],.00062)*scale*(1+.12*np.cos(2*theta+phase))
                wood[index,:,:3]=(.72,.65,.56) if scale>2.3 else (.90,.80,.69)
            radius[2]=np.maximum(radius[2]*1.28,.00049)
            wood[2,:,:3]=(.71,.57,.45)
        pos=centre[:,None]+n*radius[:,:,None]
        order=np.argsort(station)
        ring_pos=pos[order]
        along=np.gradient(ring_pos,axis=0)
        circum=-np.sin(theta)[None,:,None]*side[:,None]+np.cos(theta)[None,:,None]*cross[:,None]
        normals=np.empty_like(n)
        normals[order]=unit(np.cross(circum[order],along))
        distance=lengths[0]*half+fraction*lengths[half]
        uv=np.stack((radius*theta/tile[0],np.broadcast_to(distance[:,None]/tile[1],radius.shape)),axis=2)
        start=len(self.p)
        self.p.extend(pos.reshape(-1,3));self.n.extend(normals.reshape(-1,3));self.uv.extend(uv.reshape(-1,2))
        woody_scales=[]
        for low,high in zip(order,order[1:]):
            woody_scales.extend([spur and station[high]>=.81]*12)
            for k in range(6):
                a=start+low*7+k;b=start+high*7+k
                self.i.extend(((a,a+1,b),(a+1,b+1,b)))
        colours=wood.reshape(-1,4)
        if bud:
            # Close the native maple tip with its terminal bud. Two offset,
            # overlapping scale shoulders break the silhouette below the apex.
            length=np.clip(4.1*shoot["r0"],.0022,.0055)
            direction=tangents[1]
            last=start+14
            phi=np.arange(13)*np.pi/6.
            radial=np.cos(phi)[:,None]*side[2]+np.sin(phi)[:,None]*cross[2]
            for ring_index,(fraction,scale,tint) in enumerate(((.21,1.9,(.86,.75,.66)),(.64,1.55,(1.,.91,.86)),(.84,.9,(1.,.93,.89)))):
                width=max(shoot["r1"],length*.18)*scale*(1+.07*np.cos(2*phi+phase))
                base=path[2]+direction*length*fraction
                ring=base+radial*width[:,None]
                at=len(self.p)
                self.p.extend(ring);self.n.extend(unit(radial+direction*(fraction-.3)))
                self.uv.extend(np.stack((phi/(2*np.pi),np.full(13,fraction)),axis=1))
                colours=np.vstack((colours,np.tile((*tint,1.),(13,1))))
                if ring_index==0:
                    for k in range(6):
                        a=last+k;b=at+2*k
                        self.i.extend(((a,a+1,b+1),(a,b+1,b),(a+1,b+2,b+1)))
                    woody_scales.extend([True]*18)
                else:
                    for k in range(12):self.i.extend(((last+k,last+k+1,at+k),(last+k+1,at+k+1,at+k)))
                    woody_scales.extend([True]*24)
                last=at
            tip=len(self.p);self.p.append(path[2]+direction*length);self.n.append(direction)
            self.uv.append([.5,1.]);colours=np.vstack((colours,[1.,.88,.82,1.]))
            self.i.extend((last+k,last+k+1,tip) for k in range(12))
            woody_scales.extend([True]*12)
        return start,colours,woody_scales

    def blade(self, joint, base, forward, side, length, width, collar_v, species, envelope):
        side=unit(side-forward*np.dot(side,forward))
        normal=unit(np.cross(side,forward))
        phase=float(np.dot(base,[17.3,53.1,29.7]))
        petiole=np.linalg.norm(base-joint)
        size=width/LEAF_WIDTH
        needle=species in ("fir","spruce","pine","larch")

        def morph(x):
            x=np.clip(x,0.,1.)
            return x*x*(3.-2.*x)

        def centre(t):
            positive=np.maximum(t,0.)
            lift=size*.0024*np.sin(np.pi*positive)-size*.0024*np.cos(phase)*positive**2
            if not needle:
                # Shallow whole-blade flex follows its length, independent of
                # how widely the margin flares at a lobe.
                lift=length*(.010*np.sin(np.pi*positive)-.008*np.cos(phase)*positive**2)
            # Start the blade's curvature over several sections of the collar.
            return (base+forward*(t*length)+side*(size*.003*np.sin(phase)*positive**2)+
                    normal*(lift*morph((t+.04)/.12)))

        # One oriented shell from the open twig attachment all the way to its
        # pointed apex. The ellipse flattens progressively into a two-sided
        # blade. There is no transverse face, duplicated sleeve or internal cap.
        stem=-petiole/length
        levels=np.r_[stem,stem*.27,0.,.023,.053,.095,
                     np.linspace(.15,.92,44 if species in ("maple","oak","birch","willow") else 16),.965,.985]
        # Pair a thin, rounded margin with interior samples on both faces.
        # The blade's lighting stays independent of the side wall normal.
        angles=np.deg2rad([8,22,42,66,90,114,138,158,172,
                            188,202,222,246,270,294,318,338,352])
        u,v=-np.cos(angles)/np.cos(angles[0]),np.sin(angles)
        from terra_tree_materials import leaf_edge_station
        grid=np.empty((len(levels),len(u),3))
        uv=np.empty((len(levels),len(u),2))
        for j,t in enumerate(levels):
            blade=max(0.,t)
            # Width and thickness, and their rates of change, cross the old
            # collar continuously. The lower rib becomes part of the lamina.
            flare=morph((t+.045)/.17)
            stemWidth=size*(.00055+.00032*morph((t-stem)/(.12-stem)))
            span=stemWidth*(1.-morph(t/.17))+flare*width*envelope(species,blade)
            thin=morph((t+.018)/.23)
            x=span*u
            if needle:
                halfDepth=(1.-thin)*stemWidth+thin*span*{"fir":.12,"spruce":.74,"pine":.47,"larch":.20}[species]
                bow=size*.0018*np.sin(np.pi*blade)*(1.-u*u)*thin
                twist=size*x/width*(.006*blade*np.sin(phase+blade)+.003*np.sin(2*np.pi*blade+phase))*thin
                edge=size*.0012*u*u*np.sin(blade*np.pi)*np.sin(12*blade+phase)*thin
            else:
                # Evaluate the camber in metric coordinates. An identical
                # transverse position has the same height as a lobe widens
                # and narrows; the margin cannot create an accordion fold.
                camber=width*.008*np.sin(np.pi*blade)
                bow=camber*(1.-4.*(x/width)**2)*thin
                twist=x*.026*np.sin(phase+.9*blade)*thin
                edge=np.zeros_like(x)
                halfDepth=(1.-thin)*stemWidth*.70+thin*(.000065+.000035*(1.-blade))
            shell=v if needle else (1.-thin)*v+thin*np.sign(v)
            grid[j]=centre(t)+x[:,None]*side+(shell*halfDepth+(bow+edge)*(1.-morph((blade-.94)/.045))+twist)[:,None]*normal
            station=leaf_edge_station(species,blade)
            shift=(station-blade)*length*abs(u)**1.4*(.16 if species=="maple" else .62)
            if species=="maple":
                # Rays from the midrib fan into each lobe, including the
                # basal lobes that point back towards the petiole.
                mid=np.interp(blade,[0,.15,.32,.49,.68,.77,.86,.93,1],
                                     [0,.064,.11,.15,.21,.33,.51,.73,1])
                shift=.40*length*((mid-blade)+(station-mid)*abs(u))*morph((blade-.04)/.21)
            if species=="fir":
                # A shallow emarginate tip: the two rounded shoulders extend
                # beyond the central apex of the same continuous shell.
                shift-=length*.014*morph((blade-.88)/.10)*(1.-morph(abs(x)/(width*.20)))
            grid[j]+=shift[:,None]*forward
            if species=="birch":
                vein=blade-.20*abs(u)
                pleat=width*.0011*np.sin(vein*13*np.pi)*np.sin(np.pi*blade)*abs(u)*thin
                grid[j]+=pleat[:,None]*normal
            uv[j,:,0]=.5+x/width
            uv[j,:,1]=collar_v+(1.-collar_v)*t if t>=0 else collar_v*(1.-t/stem)
        # Opposite sides use the same material-space cell diagonal. This
        # keeps folded thin sheets nested even where a quad is nonplanar.
        apex=centre(1.)-forward*(length*.014 if species=="fir" else 0.)
        flat=grid.reshape(-1,3)
        tip=len(flat)
        points=np.vstack((flat,apex))
        cols=len(u)
        a=np.arange((len(levels)-1)*cols).reshape(-1,cols)
        b=np.roll(a,-1,axis=1)
        reverse=(v+np.roll(v,-1)<0.)[None,:]
        lo=np.stack((a,b,np.where(reverse,a+cols,b+cols)),axis=-1)
        hi=np.stack((np.where(reverse,b,a),b+cols,a+cols),axis=-1)
        last=np.arange(tip-cols,tip)
        faces=np.vstack((lo.reshape(-1,3),hi.reshape(-1,3),
                         np.stack((last,np.roll(last,-1),np.full(cols,tip)),axis=-1)))
        chart=np.vstack((uv.reshape(-1,2),[.5,1.]))
        tri=points[faces]
        faceNormal=unit(np.cross(tri[:,1]-tri[:,0],tri[:,2]-tri[:,0]))
        normals=np.zeros_like(points)
        for corner in range(3):
            along=unit(tri[:,(corner+1)%3]-tri[:,corner])
            back=unit(tri[:,(corner+2)%3]-tri[:,corner])
            angle=np.arccos(np.clip(np.sum(along*back,axis=1),-1.,1.))
            np.add.at(normals,faces[:,corner],faceNormal*angle[:,None])
        # At a deep oak or maple notch, the flat rim and blade can carry
        # very different face areas. Keep the shared shading normal in
        # every incident face's outward hemisphere.
        normals=unit(normals)
        if not needle:
            # At the two shared cut-edge vertices, angle averaging includes
            # the vertical sidewall. Use one-sided derivatives from each
            # epidermis so the rim cannot shade the upper blade like a tube.
            along=np.gradient(grid,levels,axis=0)
            for section in (slice(0,cols//2),slice(cols//2,cols)):
                skin=grid[:,section]
                across=np.gradient(skin,axis=1)
                skin_normal=unit(np.cross(across,along[:,section]))
                blend=morph((levels-.035)/.15)[:,None,None]
                target=normals[:-1].reshape(grid.shape)[:,section]
                # A shallow outward tilt keeps the shared margin in the
                # sidewall's hemisphere. Larger angles turn the final band of
                # epidermis into a glossy bevel, even on a flat blade.
                left=unit(np.cross(along[:,section][:,0],skin_normal[:,0]))
                right=unit(np.cross(along[:,section][:,-1],skin_normal[:,-1]))
                skin_normal[:,0]=unit(skin_normal[:,0]-.025*left)
                skin_normal[:,-1]=unit(skin_normal[:,-1]+.025*right)
                target[:]=unit((1.-blend)*target+blend*skin_normal)
        normals[-1]=forward if species=="fir" else unit(apex-grid[-1].mean(0))
        for _ in range(96):
            agreement=np.sum(normals[faces]*faceNormal[:,None],axis=2)
            correction=np.maximum(.012-agreement,0.)
            if correction.max()<.0001:break
            for c in range(3):
                np.add.at(normals,faces[:,c],correction[:,c,None]*faceNormal)
            normals=unit(normals)
        self.i.extend(faces+len(self.p))
        self.p.extend(points);self.n.extend(unit(normals))
        self.uv.extend(chart)
        return centre(.5)+normal*(size*.0018 if needle else width*.008),normal



def camera(point, normal, distance, fov=40., near=.000025):
    return dict(eye=(point+distance*normal).tolist(),target=point.tolist(),
                up=[0,1,0] if abs(normal[1])<.97 else [0,0,1],
                fovYDegrees=fov,near=near)


SHOOT=np.dtype([("id","<u8"),("owner","<i4"),("parent","<i4"),("branchT","<f4"),
                ("parentStation","<f4"),("base","<f4",3),("mid","<f4",3),
                ("tip","<f4",3),("r0","<f4"),("r1","<f4")])
LEAF=np.dtype([("id","<u8"),("shoot","<u4"),("station","<f4"),("base","<f4",3),
               ("forward","<f4",3),("side","<f4",3),("length","<f4"),
               ("width","<f4"),("petiole","<f4")])
ROLES=("leaf","leafLight","leafMature")
TREE_TRIANGLE_LIMIT=460000


def native_tree(species, *, with_sprigs=False):
    raw=gzip.decompress(SOURCE.with_name(f"terra-{species}-2718.bin.gz").read_bytes())
    if raw[:4]!=b"TAR3":raise ValueError("expected native Terra Arbor TAR3 bake")
    _,nv,ni,nb,ns,nl=map(int,np.frombuffer(raw,"<u4",6,4))
    offset=28
    def read(dtype,count):
        nonlocal offset
        a=np.frombuffer(raw,dtype,count,offset)
        offset+=a.nbytes
        return a
    v=read("<f4",nv*9).reshape(nv,9)
    faces=read("<u4",ni).reshape(-1,3)
    parents=read("<i4",nb)
    shoots=read(SHOOT,ns);leaves=read(LEAF,nl)
    nc,ic=map(int,read("<u4",2))
    spray=read("<f4",nc*9).reshape(nc,9);cards=read("<u4",ic).reshape(-1,3)
    placements=None
    if offset<len(raw) and raw[offset:offset+4]==b"SPR1":
        offset+=4
        count=int(read("<u4",1)[0])
        placement=np.dtype([("parent","<u4"),("source","<u4"),("station","<f4"),
                            ("root","<f4",3),("heading","<f4",3),("side","<f4",3)])
        placements=read(placement,count)
    if offset!=len(raw):raise ValueError("invalid native tree extent")
    data=(v,faces,parents,shoots,leaves,spray,cards)
    return (*data,placements) if with_sprigs else data


def compact_conifer_needles(part,rows,species):
    """Metric closed needle with two shoulder vertices and one attached basal ring."""
    axis=unit(rows["forward"].astype(float))
    side=unit(rows["side"].astype(float))
    normal=unit(np.cross(side,axis))
    width=rows["width"].astype(float)
    length=rows["length"].astype(float)+rows["petiole"].astype(float)
    # The basal ring is buried in the wood. Two lateral shoulders keep the
    # native width through the middle instead of tapering from the root.
    station=np.array([0.,0.,0.,.61,.61,1.])
    lateral=np.array([-.31,.31,0.,-.5,.5,0.])
    thickness={"spruce":.33,"pine":.22,"fir":.085}[species]
    section=thickness*np.array([.50,.50,-1.,.50,.50,0.])
    root=rows["base"].astype(float)
    points=(root[:,None]+(length[:,None]*station)[:,:,None]*axis[:,None]+
            (width[:,None]*lateral)[:,:,None]*side[:,None]+
            (width[:,None]*section)[:,:,None]*normal[:,None])
    faces=np.array([[0,1,4],[0,4,3],[3,4,5],[1,2,4],[2,5,4],[2,0,3],[2,3,5]])
    tri=points[:,faces]
    geometric=unit(np.cross(tri[:,:,1]-tri[:,:,0],tri[:,:,2]-tri[:,:,0]))
    normals=np.zeros_like(points)
    for k in range(3):
        a=unit(tri[:,:,(k+1)%3]-tri[:,:,k]);b=unit(tri[:,:,(k+2)%3]-tri[:,:,k])
        angle=np.arccos(np.clip(np.sum(a*b,axis=2),-1.,1.))
        for f,idx in enumerate(faces[:,k]):normals[:,idx]+=geometric[:,f]*angle[:,f,None]
    normals=unit(normals)
    normals[:,-1]=axis
    uv=np.broadcast_to(np.column_stack((.5+lateral,station)),(len(rows),6,2))
    start=len(part.p)
    part.i.extend((faces[None]+(start+np.arange(len(rows))*6)[:,None,None]).reshape(-1,3))
    part.p.extend(points.reshape(-1,3));part.n.extend(normals.reshape(-1,3));part.uv.extend(uv.reshape(-1,2))
    return start,6


def compact_blades(part, rows, species, profile, envelope, dense):
    """Batch closed low-detail leaves. One open ring seats the petiole inside wood."""
    if not len(rows):return
    axis=unit(rows["forward"].astype(float));side=unit(rows["side"].astype(float))
    normal=unit(np.cross(side,axis))
    length,width,petiole=(rows[key].astype(float)[:,None] for key in ("length","width","petiole"))
    blade=np.array([0.,.32,.72]) if species not in ("oak","maple") else np.array([0.,.22,.39,.64])
    if dense:blade=np.array([0.,.46])
    distance=np.concatenate((-petiole,length*blade),axis=1)
    phases=np.r_[-1.,blade]
    span=np.broadcast_to(width*envelope(species,np.maximum(0,phases)),distance.shape).copy()
    span[:,0]=width[:,0]*.032;span[:,1]=width[:,0]*.04
    thick=(width*.16 if profile.needle else np.full_like(width,.000085))*np.ones_like(distance)
    thick[:,0]=span[:,0];thick[:,1]=span[:,1]
    if profile.needle:
        across=np.array([-1.,0.,1.,0.]);above=np.array([0.,1.,0.,-1.])
    else:
        # Keep the top and bottom of the lamina as sheets. A diamond
        # cross section shades an ordinary broadleaf like a thick crystal.
        across=np.array([-1.,1.,1.,-1.]);above=np.array([1.,1.,-1.,-1.])
    centre=rows["base"].astype(float)[:,None]+(distance+petiole)[:,:,None]*axis[:,None]
    p=centre[:,:,None]+(span[:,:,None]*across)[:,:,:,None]*side[:,None,None]+(thick[:,:,None]*above)[:,:,:,None]*normal[:,None,None]
    from terra_tree_materials import leaf_edge_station
    shift=leaf_edge_station(species,np.maximum(0.,phases))-np.maximum(0.,phases)
    p+=length[:,None,:,None]*(.16 if species=="maple" else .62)*shift[None,:,None,None]*(abs(across)**1.4)[None,None,:,None]*axis[:,None,None]
    apex=rows["base"]+(length+petiole)*axis
    points=np.concatenate((p.reshape(len(rows),-1,3),apex[:,None]),axis=1)
    top=points.shape[1]-1
    v=np.r_[0.,profile.collar_v+(1-profile.collar_v)*blade]
    uv=np.empty((len(rows),len(v),4,2))
    uv[:,:,:,0]=.5+span[:,:,None]/width[:,:,None]*across
    uv[:,:,:,1]=v[None,:,None]
    uv=np.concatenate((uv.reshape(len(rows),-1,2),np.broadcast_to([.5,1.],(len(rows),1,2))),axis=1)
    faces=[]
    for i in range(top-4):
        j=i//4*4+(i+1)%4
        faces.extend(((i,j,j+4),(i,j+4,i+4)))
    for i in range(top-4,top):faces.append((i,top-4+(i+1)%4,top))
    faces=np.asarray(faces)
    tri=points[:,faces]
    normals=np.zeros_like(points)
    fn=unit(np.cross(tri[:,:,1]-tri[:,:,0],tri[:,:,2]-tri[:,:,0]))
    for c in range(3):
        a=unit(tri[:,:,(c+1)%3]-tri[:,:,c]);b=unit(tri[:,:,(c+2)%3]-tri[:,:,c])
        angle=np.arccos(np.clip((a*b).sum(2),-1.,1.))
        for f,vertex in enumerate(faces[:,c]):normals[:,vertex]+=fn[:,f]*angle[:,f,None]
    normals=unit(normals)
    # The outer corner of a wide lobed blade can be almost tangent
    # to an upper face. Its radial rim normal bisects both surfaces.
    smooth=np.sum(normals[:,faces]*fn[:,:,None],axis=3)
    batch,face,corner=np.nonzero(smooth<.01)
    vertex=faces[face,corner]
    lateral=vertex%4
    keep=vertex<top
    normals[batch[keep],vertex[keep]]=(across[lateral[keep],None]*side[batch[keep]]+
                                       above[lateral[keep],None]*normal[batch[keep]])
    if not profile.needle:
        # A thin rim contributes little to the smooth blade normal. Near the
        # basal stem preserve the rounder shape of the attachment.
        for ring in range(len(v)):
            edge=.62 if ring<2 else .027
            normals[:,ring*4:ring*4+4]=unit(normal[:,None]*above[None,:,None]+side[:,None]*across[None,:,None]*edge)
    normals[:,-1]=axis
    start=len(part.p);nv=points.shape[1]
    part.i.extend((faces[None]+(start+np.arange(len(rows))*nv)[:,None,None]).reshape(-1,3))
    part.p.extend(points.reshape(-1,3));part.n.extend(unit(normals).reshape(-1,3));part.uv.extend(uv.reshape(-1,2))
    return start,nv


def textured_tree_blades(part, rows, profile, envelope, *, species="oak", close=False):
    """One curved textured surface per native leaf. MACRO fades relief by pixel footprint."""
    from terra_tree_materials import leaf_edge_station
    # Sample each sinus and both shoulders. Keep the opaque silhouette for
    # depth and shadows, including when the fragment uses only the base maps.
    t = np.array([0., .06, .11, .14, .17, .21, .26, .30, .34, .39, .44,
                  .49, .54, .59, .64, .69, .74, .78, .81, .85, .88, .92, .96, .99])
    if close:
        # Cosine spacing closes the tip smoothly. Extra samples around the
        # five sinuses follow the same envelope as the distant texture chart.
        t = .5 - .5*np.cos(np.linspace(0., np.pi, 105 if species in ("oak", "maple") else 65))
        t[-1] = .99999
    span = np.r_[.032, np.maximum(.032*(1.-t)**2, envelope(species, t))]
    station = t + (.12 if species == "maple" else .62) * (leaf_edge_station(species, t) - t)
    axis = unit(rows["forward"].astype(float))
    side = unit(rows["side"].astype(float))
    normal = unit(np.cross(side, axis))
    length = rows["length"][:, None]
    along = np.column_stack((np.zeros(len(rows)), rows["petiole"][:, None] + length * station))
    lift = length * (.018 * np.sin(np.pi * np.r_[0., t]))
    centre = rows["base"][:, None] + along[..., None]*axis[:, None] + lift[..., None]*normal[:, None]
    lateral = (rows["width"][:, None]*span)[..., None]*side[:, None]
    points = np.stack((centre-lateral, centre+lateral), axis=2)
    normals = unit(normal[:, None] - (.018*np.pi*np.cos(np.pi*np.r_[0., t]))[None,:,None]*axis[:,None])
    v = np.r_[0., profile.collar_v + (1-profile.collar_v)*t]
    uv = np.stack((.5 + span[:,None]*np.array([-1.,1.]), np.broadcast_to(v[:,None], (len(v),2))), axis=2)
    nv = len(v)*2
    faces = np.arange(0, nv-2, 2)[:, None] + np.array([0,1,2,2,1,3])
    if close:
        return group(points.reshape(-1,3), np.repeat(normals, 2, axis=1).reshape(-1,3),
                     np.tile(uv.reshape(-1,2), (len(rows),1)),
                     faces[None] + (np.arange(len(rows))*nv)[:,None,None])
    part.p.extend(points.reshape(-1,3))
    part.n.extend(np.repeat(normals, 2, axis=1).reshape(-1,3))
    part.uv.extend(np.tile(uv.reshape(-1,2), (len(rows),1)))
    part.i.extend((faces[None] + (np.arange(len(rows))*nv)[:,None,None]).reshape(-1,3))
    return 0, nv


def oak_neighbours(rows):
    """Pairs within reach under any rotation around the petiole root."""
    from itertools import product
    roots = rows["base"].astype(float)
    reach = np.hypot(rows["length"]+rows["petiole"], .5*rows["width"])+.001
    grid = np.floor(roots/(2*reach.max())).astype(int)
    buckets = {}
    pairs = []
    offsets = list(product((-1,0,1),repeat=3))
    for i,(x,y,z) in enumerate(grid):
        for dx,dy,dz in offsets:
            pairs.extend((j,i) for j in buckets.get((x+dx,y+dy,z+dz),()))
        buckets.setdefault((x,y,z),[]).append(i)
    a,b = np.asarray(pairs,dtype=int).reshape(-1,2).T
    close = np.linalg.norm(roots[a]-roots[b],axis=1) < reach[a]+reach[b]
    return a[close],b[close]


def oak_contacts(rows, a, b):
    """Conservative separating planes for the two curved sheets, in metres."""
    f = unit(rows["forward"].astype(float))
    s = unit(rows["side"].astype(float))
    n = unit(np.cross(s,f))
    centre = rows["base"]+f*(rows["petiole"]+.5*rows["length"])[:,None]
    delta = centre[b]-centre[a]
    # Test blade against blade. The anchored stalk is narrower than the
    # lamina. Enclose the arch and leave clearance for signed relief.
    def radius(i,axis):
        return (.5*rows["length"][i]*np.abs(np.sum(f[i]*axis,axis=1)) +
                .5*rows["width"][i]*np.abs(np.sum(s[i]*axis,axis=1)) +
                (.018*rows["length"][i]+.00025)*np.abs(np.sum(n[i]*axis,axis=1)))
    for direction in (n,f,s):
        for first in (True,False):
            axis = direction[a if first else b]
            overlap = np.abs(np.sum(delta*axis,axis=1)) <= radius(a,axis)+radius(b,axis)
            a,b,delta = a[overlap],b[overlap],delta[overlap]
    # Reject broad-box contacts at the narrow tip and around the
    # petiole. The silhouette fits inside this tapered convex envelope.
    for idx in (0,1):
        i,j = (a,b) if idx == 0 else (b,a)
        axis = n[i]
        start = np.sum((rows["base"][j]-rows["base"][i])*axis,axis=1)
        along = np.sum(f[j]*axis,axis=1)
        side = rows["width"][j]*np.abs(np.sum(s[j]*axis,axis=1))
        bend = rows["length"][j]*.018*np.sum(n[j]*axis,axis=1)
        lo,hi = np.full(len(i),np.inf),np.full(len(i),-np.inf)
        for t,width in ((0.,.04),(.20,.25),(.42,.45),(.62,.50),(.83,.50),(1.,.16)):
            d = start+(rows["petiole"][j]+t*rows["length"][j])*along
            lo = np.minimum(lo,d-width*side)
            hi = np.maximum(hi,d+width*side)
        mask = ((lo+np.minimum(bend,0) < .018*rows["length"][i]+.0005) &
                (hi+np.maximum(bend,0) > -.0005))
        a,b = a[mask],b[mask]
    return a,b


def separate_oak_blades(source):
    """Choose a pose once for both LODs. Keep earlier accepted leaves fixed."""
    rows = source.copy()
    all_a,all_b = a,b = oak_neighbours(rows)
    f = unit(source["forward"].astype(float))
    s = unit(source["side"].astype(float))
    n = unit(np.cross(s,f))
    # Stagger retries by native ID to break symmetry on opposite shoots.
    attempts = np.zeros(len(rows),int)
    for step in range(720):
        left,right = oak_contacts(rows,a,b)
        if not len(right):
            break
        if step and step % 24 == 0:
            # An obstructed root may lie beneath an earlier leaf. Let that
            # neighbour yield too, then resume deterministic priority.
            left,right = right,left
        blocked = np.zeros(len(rows),bool)
        blocked[right] = True
        move = np.unique(right[~blocked[left]])
        attempts[move] += 1
        tries = attempts[move]
        angle = tries*2.39996323 + (rows["id"][move]%97).astype(float)*.0648
        tilt = np.deg2rad(np.where(tries<24,6+3*tries,22+(tries*17)%60))
        radial = np.cos(angle)[:,None]*n[move]+np.sin(angle)[:,None]*s[move]
        axis = np.cos(tilt)[:,None]*f[move]+np.sin(tilt)[:,None]*radial
        rows["forward"][move] = axis
        rows["side"][move] = unit(np.cross(axis,np.cross(s[move],axis)))
        scale = np.clip(1.-.02*np.maximum(tries-18,0),.62,1.)
        for key in ("length","width"):
            rows[key][move] = source[key][move]*scale
        # Keep every neighbour of a pending contact in the next broad phase.
        active = np.zeros(len(rows),bool)
        active[left] = active[right] = True
        mask = active[all_a]|active[all_b]
        a,b = all_a[mask],all_b[mask]
    return rows


def load_terra_tree(species="apple", *, detail="hero", oak_rows=None):
    from terra_tree_materials import TREE_PROFILES, leaf_half_width as envelope
    profile=TREE_PROFILES[species]
    textured = detail == "textured" and species == "oak"
    if not textured and detail not in ("hero","canopy"):raise ValueError("unsupported tree detail")
    v,wood,parents,shoots,rows,spray,cards,placements=native_tree(species,with_sprigs=True)
    if oak_rows is not None:
        if not textured or not np.array_equal(rows["id"],oak_rows["id"]):
            raise ValueError("Oak placement must match the native textured canopy")
        rows = oak_rows
    pos,n,uv=v[:,:3].astype(float),v[:,3:6].astype(float),v[:,6:8].astype(float)
    owner=v[:,8].view("<i4")
    if species=="apple":settle_root_flare(pos,n,owner==0)
    old_stages,bark=bark_chart(pos,n,uv,wood,owner)
    stems=Geometry();offset=len(bark["position"])
    wood_proof=[]; shoot_stages=[]; tint=[]; collars=[]
    # Maple has a dense broadleaf shell; reserve a fixed number of native
    # laterals for close collar detail. Their selection is seed-stable.
    laterals=np.flatnonzero(shoots["parent"]>=0)
    if species=="maple":
        laterals=laterals[np.argsort(shoots["id"][laterals],kind="stable")[:64]]
    detailed=set(map(int,laterals)) if species in ("larch","maple") else set()
    # A true larch whorl comes from the native short-shoot attachment
    # inventory. Long extensions carry separated solitary needles.
    leaf_counts=np.bincount(rows["shoot"].astype(int),minlength=len(shoots))
    spurs=set(map(int,np.flatnonzero(leaf_counts>=30))) if species=="larch" else set()
    for idx,s in enumerate(shoots):
        stage=wood_stage(2*s["r0"])
        parent=int(s["parent"])
        parent_radius=0.
        if parent>=0:
            previous=shoots[parent]
            parent_radius=previous["r0"]+(previous["r1"]-previous["r0"])*s["parentStation"]
        collar=idx in detailed
        start,colours,scales=stems.shoot(s,WOOD_TILES[stage],parent_radius,collar,collar and idx in spurs,collar and species=="maple")
        tint.extend(colours)
        if collar:collars.append(idx)
        shoot_stages.extend(3 if scale else stage for scale in scales)
        wood_proof.append([int(s["owner"]),int(s["parent"]),float(s["parentStation"]),offset+start])
    stem=stems.data()
    stem["indices"]+=offset
    for k in bark:bark[k]=np.concatenate((bark[k],stem[k]))
    joint=rows["base"].astype(float);axis=unit(rows["forward"].astype(float))
    side=unit(rows["side"].astype(float));norm=unit(np.cross(side,axis))
    base=joint+axis*rows["petiole"][:,None]
    centres=base+axis*rows["length"][:,None]*.5
    # Prefer exterior leaves near the viewer's height; keep the two closeup
    # shoots and the transmission subject fully detailed even in a large crown.
    hero=int(np.argmax(centres[:,2]+.35*abs(norm[:,2])-.8*abs(centres[:,1]-1.15)))
    sun=unit(np.array([.64,.72,.24]))
    lit=int(np.argmax(centres@sun+.7*abs(norm@sun)))
    hero_shoot=int(rows[hero]["shoot"]);lit_shoot=int(rows[lit]["shoot"])
    fine=np.isin(rows["shoot"],[hero_shoot,lit_shoot]) if detail=="hero" else np.zeros(len(rows),bool)
    dense=len(rows)>10000
    if detail=="hero":
        # Neighbours in the same close frame must have the same silhouette
        # fidelity as the selected subject. Reserve the triangle budget first.
        proximity=np.minimum(np.linalg.norm(centres-centres[hero],axis=1),
                             np.linalg.norm(centres-centres[lit],axis=1))
        compact_faces=7 if species in ("spruce","fir","pine") else 20 if dense else (36 if species in ("oak","maple") else 28)
        fine_faces=1854 if species in ("oak","maple","birch","willow") else 846
        room=TREE_TRIANGLE_LIMIT-len(bark["indices"])-len(rows)*compact_faces-(7000+4*len(placements) if placements is not None else 0)
        extras=max(0,room//(fine_faces-compact_faces)-int(fine.sum())-3)
        nearby=np.flatnonzero((~fine)&(proximity<max(.12,2.7*profile.length)))
        closest=nearby[np.argsort(proximity[nearby],kind="stable")[:min(64,extras)]]
        fine[closest]=True
    palette=rows["id"]%100
    variants=np.where(palette<49,0,np.where(palette<82,1,2))
    parts={};proof={}
    for variant,key in enumerate(ROLES):
        part=Geometry();records=[]
        coarse=np.flatnonzero((variants==variant)&~fine)
        if len(coarse):
            if textured:
                start,nv=textured_tree_blades(part,rows[coarse],profile,envelope)
            elif species in ("spruce","pine","fir"):
                start,nv=compact_conifer_needles(part,rows[coarse],species)
            else:
                start,nv=compact_blades(part,rows[coarse],species,profile,envelope,dense)
            for i,idx in enumerate(coarse):records.append([start+i*nv,nv,int(rows[idx]["shoot"]),float(rows[idx]["station"])])
        for idx in np.flatnonzero((variants==variant)&fine):
            start=len(part.p)
            centres[idx],norm[idx]=part.blade(joint[idx],base[idx],axis[idx],side[idx],float(rows[idx]["length"]),
                    float(rows[idx]["width"]),profile.collar_v,species,envelope)
            records.append([start,len(part.p)-start,int(rows[idx]["shoot"]),float(rows[idx]["station"])])
        parts[key]=part.data();proof[key]=records
    s=shoots[hero_shoot];parent=int(s["parent"])
    if parent<0:
        siblings=np.flatnonzero(shoots["parent"]==hero_shoot)
        child=int(siblings[0]) if len(siblings) else hero_shoot
        principal=hero_shoot
    else:child,principal=hero_shoot,parent
    leader=shoots[principal]
    cluster_rows=rows["shoot"]==hero_shoot
    cluster_points=np.concatenate((joint[cluster_rows],base[cluster_rows]+axis[cluster_rows]*rows["length"][cluster_rows,None]))
    cluster=cluster_points.mean(0);span=np.ptp(cluster_points,axis=0).max()
    # Aim at the child-to-main-shoot fork and include both orders of wood.
    fork=shoots[child]["base"].astype(float)
    facing=unit(np.cross(leader["tip"]-leader["base"],shoots[child]["tip"]-fork))
    if np.linalg.norm(facing)<.5:facing=norm[hero]
    if facing[2]<0:facing=-facing
    outward=norm[hero]*(-1 if norm[hero,2]<0 else 1)
    trunk=wood[owner[wood[:,0]]==0]
    target=np.array([.167,.367,.059]) if species=="apple" else np.array([0.,min(.8,pos[:,1].max()*.17),.3])
    face=trunk[np.argmin(np.linalg.norm(pos[trunk].mean(1)-target,axis=1))]
    bp=pos[face].mean(0);bn=unit(np.cross(pos[face[1]]-pos[face[0]],pos[face[2]]-pos[face[0]]))
    height=rows[hero]["length"];distance=max(.0025,height*.084)
    cams=dict(bark=camera(bp,bn,.036,47.,.0001),leaf=camera(centres[hero],outward,distance),
              blade=camera(centres[hero],outward,height*1.12),
              collar=camera(base[hero],outward,max(.002,height*.17),42.),
              backlight=camera(centres[lit],-sun,rows[lit]["length"]*1.28,47.),
              petiole=camera((base[hero]+joint[hero])*.5,-outward,height*1.32,48.),
              cluster=camera(cluster,outward,max(.065,span*1.65),48.),
              branch=camera(fork,facing,max(.22,np.linalg.norm(leader["tip"]-leader["base"])*2.1),54.))
    triangles=sum(len(p["indices"]) for p in (bark,*parts.values()))
    if triangles>(850000 if textured else TREE_TRIANGLE_LIMIT):raise ValueError(f"{species} exceeds triangle budget: {triangles}")
    sprigs={}
    source_owners=spray[:,8].view("<i4")
    for idx,role in enumerate(ROLES):
        tri=cards[source_owners[cards[:,0]]%3==idx]
        vertices,indices=np.unique(tri,return_inverse=True)
        a=spray[vertices]
        sprigs[role]=group(a[:,:3],a[:,3:6],a[:,6:8],indices.reshape(-1,3))
    return dict(coniferSprigs=(shoots,placements),bark=bark,barkTint=np.vstack((np.ones((offset,4)),np.asarray(tint))),barkStage=np.r_[old_stages,np.asarray(shoot_stages,np.uint8)],**parts,sprigLod=sprigs,cameras=cams,leafCount=len(rows),branchCount=len(np.unique(shoots["owner"])),
                species=species,triangles=triangles,heroOwner=int(s["owner"]),
                attachments=[(int(q["owner"]),q["base"].tolist()) for q in shoots],
                geometryProof=dict(shoots=wood_proof,leaves=proof,shootCollars=collars,shortShoots=sorted(spurs.intersection(detailed))),shootCount=len(shoots))


def load_terra_apple():
    return load_terra_tree("apple")


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bake",type=Path,required=True,help="compiled terra_apple_export.cpp binary")
    parser.add_argument("--species",default="apple")
    args=parser.parse_args()
    raw=subprocess.check_output([args.bake.resolve(),args.species])
    SOURCE.with_name(f"terra-{args.species}-2718.bin.gz").write_bytes(gzip.compress(raw,compresslevel=9,mtime=0))

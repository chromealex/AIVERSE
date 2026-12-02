"""Triangulate the native seed cones and their overlapping spiral scales."""
import json
from pathlib import Path
import numpy as np
from terra_apple_geometry import unit


def emit_seed_cones(species,origin,materials,nodes,meshes,add_mesh):
    if species not in ("spruce","fir","pine","larch"):
        return None
    rows=json.loads((Path(__file__).with_name("assets")/f"terra-{species}-2718.cones.json").read_text())
    points=[];colors=[];normals=[];subjects=[]
    far_pos=[];far_norm=[];far_indices=[];far_colors=[]
    tint=np.array({"spruce":[.27,.135,.056],"pine":[.23,.125,.061],
                   "fir":[.20,.128,.057],"larch":[.27,.144,.069]}[species])
    def face(a,b,c,shade,reference,smooth=.0):
        n=unit(np.cross(b-a,c-a))
        if n@reference<0:
            b,c=c,b;n=-n
        n=unit(n*(1.-smooth)+reference*smooth)
        points.extend((a,b,c));normals.extend((n,n,n))
        colors.extend([(*np.minimum(tint*shade,1.),1.)]*3)
    for owner,station,root,axis,length,radius,count in rows:
        base=origin+root
        axis=unit(np.asarray(axis))
        x=unit(np.cross(axis,[1.,0.,0.]));y=np.cross(axis,x)
        def radial(a):
            return np.cos(a)*x+np.sin(a)*y
        def width(t):
            if species=="spruce":return np.sin(np.pi*t)**.52*(1.12-.25*t)
            if species=="fir":return np.sin(np.pi*t)**.29*(1.04-.08*t)
            return np.sin(np.pi*t)**.61*(1.32-.62*t)
        stalk=.06*length
        def point(t,r,a):
            lateral=x*(radius*.16*np.sin(np.pi*max(0.,t))) if species=="pine" else 0
            return base+axis*(stalk+t*length)+radial(a)*r+lateral
        # The short peduncle meets the actual native shoot at t=station.
        bands=[(-stalk/length,radius*.095),(0.,radius*.11)]
        bands.extend((t,radius*.85*width(t)) for t in np.linspace(.035,.965,13))
        bands.append((1.,radius*.018))
        for (t,r),(next_t,next_r) in zip(bands,bands[1:]):
            for k in range(10):
                a=k*np.pi/5;b=a+np.pi/5
                q=[point(t,r,a),point(t,r,b),point(next_t,next_r,b),point(next_t,next_r,a)]
                face(q[0],q[1],q[2],.59,radial(a));face(q[0],q[2],q[3],.59,radial(a))
        # In a whole-crown view the scales occupy less than one pixel.
        # Keep each cone's metric silhouette in the lower-cost mesh.
        first=len(far_pos)
        for row,t in enumerate((0.,.09,.29,.55,.80,.95,1.)):
            for k in range(8):
                angle=2*np.pi*k/8
                far_pos.append(point(t,max(.025,width(t))*radius,angle))
                far_norm.append(unit(radial(angle)+axis*(2*t-1)*.55))
                far_colors.append((*tint*(.85+.08*(row%2)),1.))
                if row:
                    lo=first+(row-1)*8+k;right=first+(row-1)*8+(k+1)%8
                    far_indices.extend((lo,right,right+8,lo,right+8,lo+8))
        for j in range(count):
            a=j*np.pi*(3.-np.sqrt(5.))+.43*owner
            dt={"spruce":.104,"fir":.082,"larch":.145,"pine":.13}[species]
            t=.035+(.952-dt)*(j+.5)/count
            w={"spruce":.55,"fir":.51,"pine":.64,"larch":.80}[species]
            def at(h,theta,factor):
                return point(h,radius*width(h)*factor,theta)
            # Three curved transverse rows give the scale a broad, rounded
            # free margin. Pine's umbo projects locally from the centre.
            cols=np.linspace(-1.,1.,5)
            shade=.82+.29*((j*37+owner)%43)/42.
            grid=[];lighting=[]
            for row,advance in enumerate((0.,.59,1.)):
                band=[];ns=[]
                for u in cols:
                    spread=(.30,1.,.89)[row]
                    h=t+dt*(advance-(.22*u*u if row==2 else 0))
                    angle=a+w*u*spread
                    rear=(.79,.94,.98)[row]
                    dome=(1-u*u)*(.045 if species=="fir" else .075)
                    if species=="pine" and row==1:dome+=(1-abs(u))*.16
                    if species=="larch" and row==2:dome+=.14
                    band.append(at(h,angle,rear+dome))
                    ns.append(unit(radial(angle)-axis*(.18+.36*(row==1))))
                grid.append(band);lighting.append(ns)
            for row in (0,1):
                for i in range(4):
                    for fan in (((row,i),(row,i+1),(row+1,i+1)),((row,i),(row+1,i+1),(row+1,i))):
                        tri=[grid[v][u] for v,u in fan]
                        n=unit(np.cross(tri[1]-tri[0],tri[2]-tri[0]))
                        if n@radial(a)<0:fan=fan[::-1];tri=tri[::-1];n=-n
                        points.extend(tri)
                        normals.extend(unit(.30*n+.70*lighting[v][u]) for v,u in fan)
                        colors.extend([(*np.minimum(tint*shade*(.91 if row==0 else 1.06),1.),1.)]*3)
        subjects.append(dict(owner=owner,station=station,root=base.tolist(),axis=axis.tolist(),
                             length=length,radius=radius,scales=count))
    if not subjects:return None
    pos=np.asarray(points,"<f4");norm=np.asarray(normals,"<f4")
    mat=len(materials)
    materials.append(dict(name=f"Terra_{species}_seed_cone",doubleSided=True,
                          pbrMetallicRoughness=dict(baseColorFactor=[1,1,1,1],roughnessFactor=.86,metallicFactor=0)))
    mesh=add_mesh(f"Terra_{species}_seed_cones",(pos,norm,np.zeros((len(pos),2),"<f4"),
                  np.arange(len(pos),dtype="<u4")),mat,colors)
    low=add_mesh(f"Terra_{species}_cone_silhouettes",(np.asarray(far_pos,"<f4"),np.asarray(far_norm,"<f4"),
                 np.zeros((len(far_pos),2),"<f4"),np.asarray(far_indices,"<u4")),mat,far_colors)
    meshes[mesh]["extras"]=dict(aiverseLods=[dict(mesh=low,maxPixels=1600)])
    nodes.append(dict(name=f"Terra_{species}_seed_cones",mesh=mesh))
    return dict(subjects=subjects,triangles=len(points)//3,farTriangles=len(far_indices)//3,node=nodes[-1]["name"])

def cone_review_view(cones,tree,origin,*,whole_branch=False):
    """Choose a side view with a clear line of sight through the actual crown."""
    shoots,placements=tree["coniferSprigs"]
    # Woody tips stand in for the foliage on that physical shoot. Additional
    # native atlas occurrences use their own centres and wider coverage.
    points=[shoots["tip"]+origin]
    radii=[np.full(len(shoots),.025)]
    if placements is not None:
        points.append(placements["root"]+origin+.10*placements["heading"])
        radii.append(np.full(len(placements),.078))
    points=np.concatenate(points);radii=np.concatenate(radii)
    best=None
    sun=unit(np.array([.64,.72,.24]))
    for q in cones["subjects"]:
        axis=np.asarray(q["axis"])
        centre=np.asarray(q["root"])+axis*q["length"]*.54
        delta=points-centre
        near=np.sum(delta*delta,axis=1)<max(.75,q["length"]*5.)**2
        delta=delta[near];r=radii[near]
        outward=centre-origin;outward[1]=0.;outward=unit(outward)
        tangent=np.cross([0,1,0],outward)
        for bearing in (-2.70,-1.80,-1.15,-.56,0.,.56,1.15,1.80,2.70):
            horizontal=outward*np.cos(bearing)+tangent*np.sin(bearing)
            for slope in (-.46,-.20,.12,.43):
                ray=unit(horizontal+np.array([0.,slope,0.]))
                if abs(axis@ray)>.68:continue
                depth=delta@ray
                radial2=np.maximum(0,(delta*delta).sum(1)-depth*depth)
                distance=max(.35,q["length"]*5.2) if whole_branch else q["length"]*2.15
                visible=(depth>q["radius"]*.5)&(depth<distance)
                corridor=r+q["radius"]*.68
                score=np.maximum(0,1.-radial2[visible]/corridor[visible]**2).sum()
                score+=.24*abs(axis@ray)+.02*abs(bearing)+1.15*(1.-ray@sun)
                if best is None or score<best[0]:best=(score,q,centre,ray)
    return best[1:]

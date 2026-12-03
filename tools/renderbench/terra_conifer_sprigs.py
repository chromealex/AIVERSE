"""Publish native re-used conifer sprigs as metric glTF scene instances."""
import numpy as np
from terra_apple_geometry import unit, chart_tangents


def emit_conifer_sprigs(tree, origin, meshes, nodes, push, add_mesh, wood_materials, leaf_materials, atlas):
    shoots,placements=tree["coniferSprigs"]
    if placements is None:
        return None
    proof=tree["geometryProof"]
    # Recover the exact rendered source primitives from the source bough and
    # its attached shoots. Geometry is stored once for each native prototype.
    mesh_ids={};atlas_ids={};inventory={};unique_triangles=0
    bark=tree["bark"]
    starts=np.array([r[3] for r in proof["shoots"]]+[len(bark["position"])])
    for source in np.unique(placements["source"]):
        source=int(source)
        keep=(shoots["parent"]==source)
        keep[source]=True
        stem=shoots[source]
        heading=unit((stem["tip"]-stem["base"]).astype(float))
        up=np.array([0.,1.,0.]) if abs(heading[1])<.98 else np.array([1.,0.,0.])
        side=unit(np.cross(up,heading));frame=np.stack((side,np.cross(heading,side),heading),axis=1)
        primitives=[];allpoints=[];leaf_count=0;face_count=0
        for role,material in [("bark",None),*leaf_materials.items()]:
            part=tree[role]
            selected=np.zeros(len(part["position"]),bool)
            if role=="bark":
                for i in np.flatnonzero(keep):
                    selected[starts[i]:starts[i+1]]=True
            else:
                for first,count,i,_ in proof["leaves"][role]:
                    if keep[i]:
                        selected[first:first+count]=True
                        leaf_count+=1
            faces=part["indices"]
            rows=np.flatnonzero(selected[faces[:,0]])
            if not len(rows):continue
            groups=wood_materials.items() if role=="bark" else [(0,material)]
            for stage,mat in groups:
                subset=rows[tree["barkStage"][rows]==stage] if role=="bark" else rows
                if not len(subset):continue
                indices,mapped=np.unique(faces[subset],return_inverse=True)
                pos=((part["position"][indices]-stem["base"])@frame).astype("<f4")
                norm=(part["normal"][indices]@frame).astype("<f4");uv=part["uv"][indices]
                local_faces=mapped.reshape(-1,3).astype("<u4")
                attrs=dict(POSITION=push(pos,"VEC3",5126,34962,True),NORMAL=push(norm,"VEC3",5126,34962),
                           TEXCOORD_0=push(uv,"VEC2",5126,34962))
                if role=="bark":
                    attrs["COLOR_0"]=push(np.asarray(tree["barkTint"][indices],dtype="<f4"),"VEC4",5126,34962)
                else:
                    tangents=chart_tangents(dict(position=pos,normal=norm,uv=uv,indices=local_faces))
                    attrs["TANGENT"]=push(tangents,"VEC4",5126,34962)
                primitives.append(dict(attributes=attrs,material=mat,indices=push(local_faces.ravel(),"SCALAR",5125,34963)))
                face_count+=len(local_faces);allpoints.append(pos)
        points=np.concatenate(allpoints)
        low,high=points.min(0),points.max(0);centre=(low+high)*.5
        # The atlas follows the same filled volume and growth direction as the
        # source. Local-screen LOD is relative to each sprig's bounds.
        lateral=max(high[0]-low[0],high[1]-low[1])*.5
        layout=np.array([[-1,-1],[1,-1],[1,1],[-1,1]])
        quads=[];normals=[]
        for direction in ([1.,0.,0.],[0.,1.,0.]):
            axis=np.array(direction)
            quads.extend(centre+layout[:,0,None]*lateral*axis+layout[:,1,None]*(high[2]-low[2])*.5*np.array([0,0,1.]))
            normals.extend([np.cross(axis,[0.,0.,1.])]*4)
        uv=np.tile([[.006,.494],[.494,.494],[.494,.006],[.006,.006]],(2,1))
        quad=np.array([0,1,2,0,2,3,4,5,6,4,6,7],dtype="<u4")
        far=add_mesh("Terra_sprig_card_"+str(source),(np.asarray(quads,"<f4"),np.asarray(normals,"<f4"),uv.astype("<f4"),quad),atlas)
        near=len(meshes)
        meshes.append(dict(name="Terra_sprig_"+str(source),primitives=primitives,extras=dict(aiverseLods=[dict(mesh=far,maxPixels=420)])))
        atlas_ids[source]=(np.asarray(quads),np.asarray(normals),uv.astype("<f4"),quad)
        mesh_ids[source]=near
        inventory[str(source)]=dict(needles=leaf_count,triangles=face_count,mesh=near)
        unique_triangles+=face_count
    first=len(nodes)
    total=0;groups={source:[] for source in mesh_ids}
    for ordinal,q in enumerate(placements):
        source=int(q["source"])
        heading=q["heading"].astype(float);side=q["side"].astype(float)
        matrix=np.eye(4)
        matrix[:3,:3]=np.column_stack((side,np.cross(heading,side),heading))
        matrix[:3,3]=q["root"]+origin
        parent=int(q["parent"]);station=float(q["station"])
        # First-generation native needles already span the crown. A sample
        # of secondary occurrences also resolves to its complete source.
        if ordinal%48==0:
            nodes.append(dict(name=f"Terra_sprig_{ordinal}",mesh=mesh_ids[source],
                              matrix=matrix.T.ravel().tolist(),
                              extras=dict(arborParentShoot=parent,arborParentStation=station)))
        else:
            groups[source].append((matrix,parent,station))
        total+=inventory[str(source)]["needles"]
    # One indexed draw per atlas source. Preserve attachment records and
    # contiguous eight-vertex ranges for branch extraction and validation.
    for source,items in groups.items():
        if not items:continue
        pos,norm,uv,indices=atlas_ids[source]
        matrices=np.asarray([r[0] for r in items])
        rotations=matrices[:,:3,:3]
        p=np.einsum("nij,kj->nki",rotations,pos)+matrices[:,None,:3,3]
        n=np.einsum("nij,kj->nki",rotations,norm)
        faces=indices[None,:]+8*np.arange(len(items),dtype="<u4")[:,None]
        name=f"Terra_sprig_atlas_batch_{source}"
        mesh=add_mesh(name,(p.astype("<f4").reshape(-1,3),n.astype("<f4").reshape(-1,3),
                      np.tile(uv,(len(items),1)),faces.ravel()),atlas)
        records=[[r[1],r[2],*r[0][:3,3].tolist()] for r in items]
        nodes.append(dict(name=name,mesh=mesh,extras=dict(arborSprigSource=source,arborAttachments=records)))
        unique_triangles+=4*len(items)
    return dict(firstNode=first,count=len(placements),nodeCount=len(nodes)-first,prototypes=inventory,needles=total,
                storedTriangles=unique_triangles,atlasTriangles=4*len(placements))

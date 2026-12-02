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
        # A dedicated scene mesh references the same atlas buffers. The runtime
        # exclusively owns visibility of the replacement LOD mesh itself.
        atlas_ids[source]=len(meshes)
        meshes.append(dict(name="Terra_sprig_fixed_"+str(source),primitives=meshes[far]["primitives"]))
        mesh_ids[source]=near
        inventory[str(source)]=dict(needles=leaf_count,triangles=face_count,mesh=near,atlasMesh=atlas_ids[source])
        unique_triangles+=face_count
    first=len(nodes);total=0
    # Keep additional individually resolved source whorls distributed through
    # every crown. Other repeated intermediate sprays use the native atlas;
    # all first-generation boughs retain their original individual needles.
    for ordinal,q in enumerate(placements):
        source=int(q["source"]);h=q["heading"].astype(float);x=q["side"].astype(float)
        matrix=np.eye(4);matrix[:3,:3]=np.column_stack((x,np.cross(h,x),h));matrix[:3,3]=q["root"]+origin
        nodes.append(dict(name="Terra_sprig_"+str(len(nodes)-first),mesh=mesh_ids[source] if ordinal%12==0 else atlas_ids[source],
                          matrix=matrix.T.ravel().tolist(),
                          extras=dict(arborParentShoot=int(q["parent"]),arborParentStation=float(q["station"]))))
        total+=inventory[str(source)]["needles"]
    return dict(firstNode=first,count=len(placements),prototypes=inventory,needles=total,
                storedTriangles=unique_triangles,atlasTriangles=4*len(placements))

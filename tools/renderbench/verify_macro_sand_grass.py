#!/usr/bin/env python3
"""Check generated metric assets and optionally paired real RenderBench captures."""
import argparse
import hashlib
import json
from pathlib import Path
import numpy as np
from PIL import Image

def read(path):
    return json.loads(path.read_text())

def require(condition, reason):
    if not condition:
        raise RuntimeError(reason)

def check_root_ground(gltf, array, manifest, rig):
    """Check root burial and both material boundaries against indexed terrain."""
    sections=manifest["trailSections"]
    roots=np.array([node["pivot"] for node in rig["nodes"]])
    ground=np.full(len(roots),-np.inf)
    strips=("MeadowL","ShoulderL","Sand","ShoulderR","MeadowR")
    boundaries={name:{} for name in strips}
    for node in gltf["nodes"]:
        name=node["name"].split("_")[0]
        if name not in boundaries:
            continue
        require(set(node)=={"name","mesh"},"ground fixture expects world-space mesh vertices")
        mesh=gltf["meshes"][node["mesh"]]
        for prim in mesh["primitives"]:
            pos=array(prim["attributes"]["POSITION"]).astype(float)
            tri=pos[array(prim["indices"]).reshape(-1,3)]
            extras=gltf["materials"][prim["material"]]["extras"]
            meadow=name.startswith("Meadow")
            shoulder=name.startswith("Shoulder")
            mix=extras.get("aiverseMacroParticleMix")
            require((mix==manifest["shoulderParticleMix"]) if shoulder else mix is None,
                    "particle mixing escaped its authored shoulder")
            if shoulder:
                partner=gltf["materials"][mix["material"]]
                require(partner["extras"]["aiverseMacro"]==manifest["soilProfile"]
                        and mix["weightSource"]=="COLOR_0.a" and mix["fraction"]==1
                        and 0<mix["cellMetres"]<.001,"invalid soil particle partner/scale")
            require(extras["aiverseMacro"]==manifest["soilProfile" if meadow else "sandProfile"],
                    "incorrect material on terrain strip")
            at=prim["attributes"]
            chart=np.column_stack((pos,array(at["NORMAL"]),array(at["TEXCOORD_0"]),array(at["COLOR_0"])))
            by_z=boundaries[name]
            for z in np.unique(pos[:,2]):
                row=chart[pos[:,2]==z]
                row=row[np.argsort(row[:,0])]
                require(np.all(np.diff(row[:,0])>0),"overlapping or reversed terrain columns")
                if shoulder:
                    coverage=row[:,-1] if name=="ShoulderL" else row[::-1,-1]
                    require(coverage[0]==1 and coverage[-1]==0 and np.all(np.diff(coverage)<=0)
                            and np.count_nonzero((coverage>0)&(coverage<1))>=3,
                            "soil particle coverage must taper continuously towards quartz")
                ends=(row[0],row[-1])
                if z in by_z:
                    require(np.array_equal(ends,by_z[z]),"ground strip changes at chunk boundary")
                by_z[z]=ends
            if not meadow:
                continue
            inside=(roots[:,2]>=pos[:,2].min())&(roots[:,2]<=pos[:,2].max())
            ids=np.flatnonzero(inside)
            if not len(ids):
                continue
            for a,b,c in tri:
                lo=np.minimum(np.minimum(a,c),b);hi=np.maximum(np.maximum(a,c),b)
                cand=ids[(roots[ids,0]>=lo[0])&(roots[ids,0]<=hi[0])&
                         (roots[ids,2]>=lo[2])&(roots[ids,2]<=hi[2])]
                if not len(cand):
                    continue
                x,z=(roots[cand]-a)[:,[0,2]].T
                ab,ac=b-a,c-a
                det=ab[0]*ac[2]-ac[0]*ab[2]
                if det==0:
                    continue
                u=(x*ac[2]-z*ac[0])/det;v=(z*ab[0]-x*ab[2])/det
                hit=(u>=-1.e-9)&(v>=-1.e-9)&(u+v<=1.+1.e-9)
                selected=cand[hit]
                ground[selected]=np.maximum(ground[selected],a[1]+u[hit]*ab[1]+v[hit]*ac[1])
    require(all(len(rows)==len(sections) for rows in boundaries.values()),"missing terrain rows")
    for section in sections:
        z=np.float32(section["z"])
        for first,second in zip(strips,strips[1:]):
            # Ignore vertex alpha here: opaque endpoint materials do not consume
            # particle coverage. Position, normal, UV and visible tint must match.
            require(np.array_equal(boundaries[first][z][1][:-1],boundaries[second][z][0][:-1]),
                    f"mismatched {first}/{second} position, normal, UV or colour")
        for strip,index,key in (("ShoulderL",0,"left"),("ShoulderR",1,"right")):
            expected=np.float32([section[key],section["y"],section["z"]])
            require(np.allclose(boundaries[strip][z][index][:3],expected,rtol=0,atol=2.e-6),
                    "trail/soil seam disagrees with terrain manifest")
    burial=ground-roots[:,1]
    require(np.isfinite(ground).all() and burial.min()>manifest["soilProfile"]["maxDisplacementMetres"]
            and np.all(np.array([node["tip"][1] for node in rig["nodes"]])>ground),
            "root fails to span actual meadow surface and relief envelope")
    print(f"ROOTS PASS: {len(roots)} crossing soil, burial {burial.min()*1000:.3f}.."
          f"{burial.max()*1000:.3f} mm, {4*len(sections)} welded section ends")


def check_bark_maps(scene, model, material, species):
    from terra_bark_material import BARK, BARK_TILE

    def pixels(info, role):
        image = model["textures"][info["index"]]["source"]
        uri = model["images"][image]["uri"]
        require(Path(uri).name == f"terra_{species}_bark_{role}.png", "species bark map " + role)
        with Image.open(scene / uri) as bitmap:
            return np.asarray(bitmap).copy()

    pbr = material["pbrMetallicRoughness"]
    macro = material["extras"]["aiverseMacro"]
    require(tuple(macro["tileMetres"]) == BARK_TILE and
            macro["maxDisplacementMetres"] == BARK[species].displacement, "metric bark chart")
    colour = pixels(pbr["baseColorTexture"], "basecolor")
    normal = pixels(material["normalTexture"], "normal")
    height = pixels(macro["heightTexture"], "height")
    require(colour.shape == (4096,4096,3) and np.ptp(colour) > 40 and
            normal.shape == (2048,2048,3) and height.shape == (2048,2048) and np.ptp(height) > 25,
            "bark texture data")
    metres = (height.astype(float)/255*2-1)*macro["maxDisplacementMetres"]
    dx = (np.roll(metres,1,1)-np.roll(metres,-1,1))*2048/(2*BARK_TILE[0])
    dy = (np.roll(metres,1,0)-np.roll(metres,-1,0))*2048/(2*BARK_TILE[1])
    direction = np.stack((dx,dy,np.ones_like(dx)),axis=-1)
    expected = np.rint(127.5*(1+direction/np.linalg.norm(direction,axis=-1,keepdims=True)))
    require(np.max(np.abs(normal-expected)) <= 1, "bark optical normal and signed height disagree")


def check_tree(scene, model, recipe, manifest, array):
    tree = manifest["tree"]
    groups = tree["materials"]
    from terra_tree_materials import TREE_PROFILES
    species=tree["preset"]
    bare = tree.get("season")=="winter" and species not in ("spruce","fir","pine")
    roles = {"bark"} if bare else {"bark","leaf","leafLight","leafMature"}
    require(species in TREE_PROFILES and set(groups)==roles and len(set(groups.values()))==len(roles),
            "seasonal Terra material roles")
    require(tree["supportingBranches"]>0 and (tree["individualLeaves"]==0 if bare else tree["individualLeaves"]>0),
            "seasonal crown must preserve its wood and expected foliage")
    for uri, digest in tree["maps"].items():
        require(hashlib.sha256((scene/uri).read_bytes()).hexdigest()==digest, "tree map hash "+uri)
    require(not set(groups.values()).intersection(recipe["reviewGround"]["materials"]),
            "tree must be excluded from free-flight ground collision")
    review = read(scene/"scene-tree-review.json")
    poses = review["cameras"]
    expected=["01_terra_"+species]+[f"{i:02d}_{species}_{role}" for i,role in enumerate((
        "bark","leaf","leaf_on_branch","leaf_transmission","leaf_surface","petiolar_junction","branch_fork","foliage_group"),2)]
    if bare:
        expected=[expected[0],expected[1],expected[7]]
    require([pose["name"] for pose in poses]==expected and review==dict(recipe,cameras=poses),
            "species review must share the ordinary trail scene and lighting")
    require(read(scene/"scene-crown-review.json")==dict(recipe,cameras=[poses[0],*poses[-2:]]),
            "crown review must frame the native fork and attached group")
    nodes = {node["name"]:node for node in model["nodes"]}
    visible = set(model["scenes"][model["scene"]]["nodes"])
    origin = np.asarray(tree["originMetres"])
    vertices = []
    collars = 0
    for kind, name in groups.items():
        spec = tree["parts"][kind]
        node = nodes[spec["node"]]
        require(model["nodes"].index(node) in visible and set(node)=={"name","mesh"},
                "tree draw must be present in ordinary scene")
        prim = model["meshes"][node["mesh"]]["primitives"][0]
        mat = model["materials"][prim["material"]]
        require(mat["name"]==name and "normalTexture" in mat and
                "baseColorTexture" in mat["pbrMetallicRoughness"], "tree PBR material "+kind)
        if kind == "bark":
            check_bark_maps(scene,model,mat,species)
        if kind=="bark" or kind.startswith("leaf"):
            require("heightTexture" in mat["extras"]["aiverseMacro"] and
                    mat["extras"]["aiverseMacro"]["maxDetail"]==3, "tree close relief "+kind)
        attrs = prim["attributes"]
        pos = array(attrs["POSITION"])
        verts = array(prim["indices"]).reshape(-1,3)
        if kind=="bark":
            primitives=model["meshes"][node["mesh"]]["primitives"]
            require(len(primitives)>=2 and all(p["attributes"]==attrs for p in primitives),
                    "wood age stages retain native vertex IDs")
            verts=np.concatenate([array(p["indices"]).reshape(-1,3) for p in primitives])
            require(any(model["materials"][p["material"]]["name"]==f"Terra {species} shoot bark"
                        for p in primitives),"young periderm genuinely drawn")
            from terra_bark_material import WOOD_TILES
            for part in primitives[1:]:
                wood=model["materials"][part["material"]]
                role=wood["name"].split()[-2]
                chart=wood["extras"]["aiverseMacro"]
                tile=(.006,.0035) if role=="bud" else WOOD_TILES[1 if role=="branch" else 2]
                require(tuple(chart["tileMetres"])==tile and
                        0<chart["maxDisplacementMetres"]<=.00032,"young wood metric calibration")
                def texture(info):
                    uri=model["images"][model["textures"][info["index"]]["source"]]["uri"]
                    with Image.open(scene/uri) as bitmap:return np.asarray(bitmap).copy()
                h=texture(chart["heightTexture"]).astype(float)
                n=texture(wood["normalTexture"])
                require(h.shape==(512,512) and n.shape==(512,512,3),"young wood physical maps")
                h=(2*h/255-1)*chart["maxDisplacementMetres"]
                du=(np.roll(h,1,1)-np.roll(h,-1,1))*512/(2*tile[0])
                dv=(np.roll(h,1,0)-np.roll(h,-1,0))*512/(2*tile[1])
                slopes=np.stack((du,dv,np.ones_like(h)),axis=2)
                expected=np.rint(127.5*(1+slopes/np.linalg.norm(slopes,axis=2,keepdims=True)))
                require(np.max(np.abs(n-expected))<=1,"young bark tangent normal and height disagree")
            if species in ("larch","maple"):
                role="spur" if species=="larch" else "bud"
                require(tree["geometryProof"]["shootCollars"] and
                        any(model["materials"][p["material"]]["name"]==f"Terra {species} {role} bark"
                            for p in primitives),"native woody terminal structure")
        require(len(verts)==spec["triangles"] and len(verts)>0 and verts.max()<len(pos)
                and np.isfinite(pos).all() and np.isfinite(array(attrs["TEXCOORD_0"])).all()
                and np.allclose(np.linalg.norm(array(attrs["NORMAL"]),axis=1),1.,atol=.02),
                "native tree mesh attributes "+kind)
        if kind.startswith("leaf"):
            from terra_tree_materials import TREE_PROFILES
            collar_v=TREE_PROFILES[tree["preset"]].collar_v
            uv=array(attrs["TEXCOORD_0"])
            basal=np.isclose(uv[:,1],collar_v,atol=1.e-7)
            # Every cross-section is sewn to both adjacent rows, with
            # opposite edge winding. Only the twig attachment is open.
            normals=array(attrs["NORMAL"])
            tangents=array(attrs["TANGENT"])
            require(np.allclose(np.linalg.norm(tangents[:,:3],axis=1),1.,atol=.001) and
                    np.max(np.abs(np.sum(tangents[:,:3]*normals,axis=1)))<.001 and
                    set(np.unique(tangents[:,3]))=={-1.,1.},
                    "leaf tangent basis or underside handedness "+kind)
            tri=pos[verts].astype(float)
            face=np.cross(tri[:,1]-tri[:,0],tri[:,2]-tri[:,0])
            area=np.linalg.norm(face,axis=1)
            require(np.all(area>1.e-12),"degenerate leaf face "+kind)
            alignment=np.sum((face/area[:,None])[:,None,:]*normals[verts],axis=2)
            collar_faces=np.max(uv[verts,1],axis=1)<collar_v+.09
            require(alignment.min()>0 and alignment[collar_faces].min()>(.4 if tree["preset"]=="apple" else .25),
                    "inverted or discontinuous leaf normal "+kind)
            edges=verts[:,[[0,1],[1,2],[2,0]]].reshape(-1,2)
            low=edges.min(axis=1).astype(np.int64)
            high=edges.max(axis=1).astype(np.int64)
            key=low*len(pos)+high
            values,inverse,counts=np.unique(key,return_inverse=True,return_counts=True)
            signed=np.bincount(inverse,weights=np.where(edges[:,0]==low,1,-1))
            require(np.all(counts<=2) and np.all(signed[counts==2]==0),"folded leaf edge "+kind)
            lo,hi=values//len(pos),values%len(pos)
            require(np.all((counts==1)==((uv[lo,1]==0)&(uv[hi,1]==0))),"open blade "+kind)
            ring=basal[lo]&basal[hi]
            require(np.all(counts[ring]==2) and not np.any(np.all(basal[verts],axis=1)),
                    "open collar or transverse cap "+kind)
            # Membership alone cannot prove contact. Read the actual three
            # six-sided rings of each drawn woody axis (slot six is the seam).
            evidence=tree["geometryProof"]
            wood_mesh=nodes[tree["parts"]["bark"]["node"]]["mesh"]
            wood_pos=array(model["meshes"][wood_mesh]["primitives"][0]["attributes"]["POSITION"])
            shoot_rows=evidence["shoots"]
            slots=np.asarray([r[3] for r in shoot_rows],dtype=np.int64)
            require(np.all(slots>=0) and np.all(slots+20<len(wood_pos)),"invalid woody ring range")
            centres=wood_pos[slots[:,None,None]+np.array([0,7,14])[None,:,None]+np.arange(6)[None,None,:]].astype(float).mean(2)
            def on_wood(index,station):
                half=int(station>.5)
                fraction=2.*station-half
                return centres[index,half]*(1.-fraction)+centres[index,half+1]*fraction
            for index,(_,parent,station,_) in enumerate(shoot_rows):
                if parent>=0:
                    require(parent<index and 0<=station<=1 and
                            np.linalg.norm(centres[index,0]-on_wood(parent,station))<.000006,
                            "detached woody lateral")
            cursor=0
            for start,count,shoot,station in evidence["leaves"][kind]:
                require(start==cursor and count>=4 and start+count<=len(pos) and
                        0<=shoot<len(shoot_rows) and 0<=station<=1,"invalid native leaf interval or owner")
                collar=uv[start:start+count,1]==0.
                require(np.count_nonzero(collar)>=3 and np.count_nonzero(uv[start:start+count,1]==1.)==1,
                        "leaf shell must have one basal ring and one tip")
                centre=pos[start:start+count][collar].astype(float).mean(0)
                require(np.linalg.norm(centre-on_wood(shoot,station))<.000006,
                        "petiole detached from its native woody shoot")
                if count>200 and not TREE_PROFILES[tree["preset"]].needle:
                    # Check the resolved epidermis independently of sun, gloss
                    # and the material's tangent-space vein relief.
                    chart=uv[start:start+count]
                    v=(chart[:,1]-collar_v)/(1.-collar_v)
                    body=(v>.18)&(v<.90)
                    surface=pos[start:start+count][body].astype(float)
                    _,_,axes=np.linalg.svd(surface-surface.mean(0),full_matrices=False)
                    plane=axes[-1]
                    envelope=np.ptp(surface@plane)
                    # Measure the inner half of each physical cross section;
                    # deeply lobed leaves have narrow stations near the tips.
                    _,rows=np.unique(chart[:,1],return_inverse=True)
                    span=np.zeros(rows.max()+1)
                    np.maximum.at(span,rows,abs(chart[:,0]-.5))
                    inner=body&(abs(chart[:,0]-.5)<.44*span[rows])
                    agreement=np.abs(normals[start:start+count][inner]@plane)
                    require(envelope<TREE_PROFILES[tree["preset"]].width*.08 and
                            np.percentile(agreement,5)>np.cos(np.deg2rad(12.)),
                            "bulging broadleaf lamina or vertex normals "+kind)
                    # Pair the outer and adjacent epidermal samples by chart
                    # station, lateral side and top/bottom normal orientation.
                    lateral=abs(chart[:,0]-.5)/np.maximum(span[rows],1.e-8)
                    leaf_normals=normals[start:start+count]
                    side=(chart[:,0]>.5).astype(int)*2+(leaf_normals@plane>0)
                    keys=4*rows+side
                    def ring_samples(mask):
                        ids=np.flatnonzero(body&mask)
                        return ids[np.argsort(keys[ids])]
                    rim=ring_samples(lateral>.995)
                    adjacent=ring_samples((lateral>.90)&(lateral<.96))
                    require(len(rim)>0 and np.array_equal(keys[rim],keys[adjacent]) and
                            np.percentile(np.sum(leaf_normals[rim]*leaf_normals[adjacent],axis=1),5)>
                            np.cos(np.deg2rad(12.)), "glossy broadleaf bevel "+kind)
                cursor+=count
            require(cursor==len(pos),"unowned leaf vertices")
            collars+=np.count_nonzero(uv[:,1]==1.)
        vertices.append(pos)
    require(collars==tree["individualLeaves"],"petiole coverage across all blades")
    sprigs=tree.get("coniferSprigs")
    if sprigs:
        start=sprigs["firstNode"]
        instances=model["nodes"][start:start+sprigs["nodeCount"]]
        roots=set(model["scenes"][model["scene"]]["nodes"])
        require(len(instances)==sprigs["nodeCount"] and all(start+i in roots for i in range(len(instances))),
                "missing conifer scene occurrence")
        resolved=0
        for n in instances:
            info=n["extras"]
            if "arborAttachments" in info:
                records=info["arborAttachments"]
                primitive=model["meshes"][n["mesh"]]["primitives"][0]
                require(len(array(primitive["indices"]))==12*len(records),"batched sprig cardinality")
                for owner,station,*root in records:
                    require(0<=owner<len(shoot_rows) and 0<=station<=1 and
                            np.linalg.norm(root-on_wood(owner,station))<.000006,"detached batched conifer sprig")
                resolved+=len(records)
                continue
            resolved+=1
            owner=info["arborParentShoot"]
            station=info["arborParentStation"]
            m=np.asarray(n["matrix"]).reshape(4,4).T
            require(0<=owner<len(shoot_rows) and 0<=station<=1 and
                    np.linalg.norm(m[:3,3]-on_wood(owner,station))<.000006 and
                    abs(np.linalg.det(m[:3,:3])-1)<.00001 and
                    np.allclose(m[:3,:3].T@m[:3,:3],np.eye(3),atol=.00001),
                    "stretched or detached conifer occurrence")
        require(resolved==sprigs["count"],"missing native sprig placements")
    cones=tree.get("seedCones")
    if cones:
        full = read(scene/"scene-cone-review.json")
        mobile = read(scene/"scene-cone-mobile.json")
        post = full["postfx"]
        expected_post = dict(post, physicalSky=dict(post["physicalSky"], godRays=False))
        require(full["postfx"]["physicalSky"]["godRays"] and
                mobile == dict(full, width=960, height=540, postfx=expected_post),
                "mobile cone recipe must preserve cameras, maps, shadows, clouds and post effects")
        primitive=model["meshes"][nodes[cones["node"]]["mesh"]]["primitives"][0]
        cone_vertices=array(primitive["attributes"]["POSITION"])
        require(len(cone_vertices)==3*cones["triangles"] and np.all(np.isfinite(cone_vertices)) and
                0<len(cones["subjects"])<=24,"invalid conifer reproductive geometry")
        material=model["materials"][primitive["material"]]
        surface=material["extras"]["aiverseMacro"]
        require(surface["mode"]=="normalHeight" and surface["maxDetail"]==3,"cone MACRO admission")
        def pixels(slot):
            im=model["textures"][slot["index"]]["source"]
            return np.asarray(Image.open(scene/model["images"][im]["uri"]),dtype=float)
        height=pixels(surface["heightTexture"])
        normal=pixels(material["normalTexture"])
        pigment=pixels(material["pbrMetallicRoughness"]["baseColorTexture"])
        require(height.shape==(1024,1024) and normal.shape==pigment.shape==(1024,1024,3) and
                np.std(pigment[...,0])>8,"shared cone scale pigment and relief")
        metres=(height/127.5-1)*surface["maxDisplacementMetres"]
        tile=np.asarray(surface["tileMetres"])
        dn=[(np.roll(metres,1,k)-np.roll(metres,-1,k))*height.shape[k]/(2*t) for k,t in zip((1,0),tile)]
        expected=np.stack((*dn,np.ones_like(metres)),axis=-1)
        expected/=np.linalg.norm(expected,axis=-1,keepdims=True)
        require(np.abs(normal-(expected+1)*127.5).max()<.51,"physical cone normal/height agreement")
        uv=(array(primitive["attributes"]["TEXCOORD_0"])*tile).reshape(-1,3,2)
        mesh_tris=cone_vertices.reshape(-1,3,3)
        ratio=np.linalg.norm(uv[:,1]-uv[:,0],axis=1)/np.linalg.norm(mesh_tris[:,1]-mesh_tris[:,0],axis=1)
        require(np.median(ratio)>.80 and np.percentile(ratio,99)<1.001 and
                "TANGENT" in primitive["attributes"],"cone texel scale and tangent basis")
        shoot_slots=np.asarray([r[3] for r in tree["geometryProof"]["shoots"]])
        wood=model["meshes"][nodes[tree["parts"]["bark"]["node"]]["mesh"]]["primitives"][0]
        wood_vertices=array(wood["attributes"]["POSITION"])
        rings=wood_vertices[shoot_slots[:,None,None]+np.array([0,7,14])[None,:,None]+np.arange(6)[None,None,:]].mean(2)
        cursor=0
        for subject in cones["subjects"]:
            owner=subject["owner"];t=subject["station"];half=int(t>.5);u=2*t-half
            root=np.asarray(subject["root"]);axis=np.asarray(subject["axis"])
            require(np.linalg.norm(root-(rings[owner,half]*(1-u)+rings[owner,half+1]*u))<.000006,
                    "seed cone owner contact")
            collar=cone_vertices[cursor:cursor+48]
            low=collar[np.abs((collar-root)@axis)<.000003]
            require(len(low)>=16 and np.linalg.norm(np.unique(low,axis=0).mean(0)-root)<.000006,
                    "seed cone peduncle does not meet its rendered shoot")
            cursor+=(9*16+subject["scales"]*18)*3
        require(cursor==len(cone_vertices),"seed cone triangle accounting")
    points = np.concatenate(vertices)
    lower, upper = np.asarray(tree["boundsMetres"])
    require(np.allclose(points.min(0),lower) and np.allclose(points.max(0),upper)
            and 1.<upper[1]-lower[1]<40., "metre-scaled botanical tree bounds")
    # Interpolate the actual meadow vertices on the trunk section.
    section = next(row for row in manifest["trailSections"] if row["z"]==origin[2])
    heights = []
    for node in model["nodes"]:
        if not node["name"].startswith("MeadowR_"):
            continue
        prim = model["meshes"][node["mesh"]]["primitives"][0]
        points = array(prim["attributes"]["POSITION"])
        row = points[points[:,2]==origin[2]]
        if len(row) and row[:,0].min()<=origin[0]<=row[:,0].max():
            row = row[np.argsort(row[:,0])]
            heights.append(np.interp(origin[0], row[:,0], row[:,1]))
    bark_y = vertices[list(groups).index("bark")][:,1]
    require(origin[0]>section["right"] and heights and all(
            bark_y.min()<ground<bark_y.max() and 0<=ground-origin[1]<.05 for ground in heights),
            "tree trunk must cross the actual meadow")
    for idx, pose in enumerate(poses):
        target = np.asarray(pose["target"])
        require(np.all((target>=lower-.001)&(target<=upper+.001)), "tree review target outside tree")
        offset = np.linalg.norm(np.asarray(pose["eye"])-target)
        tree_height = upper[1] - lower[1]
        if idx == 0:
            require(offset > tree_height, "overview must frame the whole crown")
        elif idx >= len(poses) - 2:
            require(.0015 <= offset < tree_height, "shoot and group must fit inside the tree scale")
        else:
            require(.0015 <= offset < .5, "surface review must resolve the bark, leaf or petiole")



def assets(scene):
    m = read(scene/"asset-manifest.json")
    g = read(scene/"scene.gltf")
    auto, off = read(scene/"scene.json"), read(scene/"scene-off.json")
    require(m["units"] == "metres" and m["blades"] > 3000 and m["overhangingBlades"] > 100,
            "missing real leaf geometry / overhangs")
    require(m["nativeEvidence"] is False, "generator must not claim GPU evidence")
    require(m["coreLengthMetres"]==4. and m["pathWidthMetres"]==1.2 and
            m["pathLengthMetres"]>=40 and m["landscapeWidthMetres"]>=60 and
            .10<=m["featherMetres"]<=.25 and 18000<m["coreBlades"]<=m["blades"]<=42001
            and m["overhangingBlades"]>500, "natural trail geometry and bounded dense grass")
    require(auto["macroShadowRadius"]==off["macroShadowRadius"]==3.
            and auto["macroShadowMinRadius"]==off["macroShadowMinRadius"]==.45
            and auto["macroShadowPrecision"]==off["macroShadowPrecision"]
            and auto["look"]==off["look"]
            and auto["look"]["shadowMapSize"]==8192
            and auto["look"]["shadowSoftness"]<=.005,
            "matched metric small-world shadow precision")
    require(auto["far"]==off["far"] and auto["far"]>=60., "extended landscape far plane")
    shadow=read(scene/"scene-shadows.json")
    require(shadow["macroMode"]=="off" and len(shadow["cameras"])==2 and
            shadow["postfx"]["hdr"]=="on" and shadow["postfx"]["effects"]==[] and
            shadow["look"]==auto["look"] and shadow["modelWindRig"]==auto["modelWindRig"]
            and shadow["dynamicGI"]==auto["dynamicGI"] and shadow["sunDirection"]==auto["sunDirection"],
            "fixed exposure shadow-only diagnostic parity")
    sections=m["trailSections"]
    zz=np.array([p["z"] for p in sections])
    xx=np.array([.5*(p["left"]+p["right"]) for p in sections])
    widths=np.array([p["right"]-p["left"] for p in sections])
    require(np.all(np.diff(zz)>0) and abs(zz[-1]-zz[0]-m["pathLengthMetres"])<1e-6
            and np.all((widths>=1.08)&(widths<=1.32)), "actual path sections")
    # Establish the requested diagonal composition at the authored overview.
    eye=np.array(auto["cameras"][0]["eye"])
    f=np.array(auto["cameras"][0]["target"])-eye
    f=f/np.linalg.norm(f)
    right=np.cross(f,[0.,1.,0.]);right/=np.linalg.norm(right)
    def screen_x(z):
        p=np.array([np.interp(z,zz,xx),0.,z])-eye
        return float(np.dot(p,right)/np.dot(p,f))
    require(screen_x(.7)<0 and screen_x(-4.)>0,"overview must lead from near-left to distant-right")
    require(len(auto["cameras"]) == 8 and auto["macroMode"] == "auto" and off["macroMode"] == "off",
            "expected eight matched poses")
    require(auto["cameras"] == off["cameras"] and auto["near"] == off["near"], "A/B camera parity")
    require(auto["postfx"] == off["postfx"] and auto["dynamicGI"] == off["dynamicGI"]
            and auto["modelWindRig"] == off["modelWindRig"], "A/B environment parity")
    backlit=read(scene/"scene-backlight-on.json")
    control=read(scene/"scene-backlight-off.json")
    require(backlit==dict(control,model=auto["model"]) and backlit["cameras"]==auto["cameras"][-1:]
            and not backlit["postfx"]["effects"] and backlit["postfx"]["physicalSky"]==auto["postfx"]["physicalSky"]
            and backlit["postfx"]["physicalSky"]["clouds"] and backlit["sunDirection"]==auto["dynamicGI"]["sunDirection"],
            "backlight A/B must share one fixed-exposure camera, directional sun and cloud field")
    off_model=read(scene/control["model"])
    expected=[]
    for mat in g["materials"]:
        if "aiverseSubsurface" in mat.get("extras",{}):
            extras=dict(mat["extras"])
            del extras["aiverseSubsurface"]
            mat=dict(mat,extras=extras)
        expected.append(mat)
    require(off_model==dict(g,materials=expected),"control model may differ only by the leaf subsurface blocks")
    rig = read(scene/"wind-rig.json")
    require(rig["version"]==1 and len(rig["nodes"])==m["blades"]==m["windRigNodes"]
            and 0<len(rig["nodes"])<=65534, "wind rig node coverage")
    section_z = [section["z"] for section in m["trailSections"]]
    section_y = [section["y"] for section in m["trailSections"]]
    left_edge=[section["left"] for section in m["trailSections"]]
    right_edge=[section["right"] for section in m["trailSections"]]
    for node in rig["nodes"]:
        pivot, tip = np.asarray(node["pivot"]), np.asarray(node["tip"])
        ground_y = np.interp(pivot[2],section_z,section_y)
        left=np.interp(pivot[2],section_z,left_edge)
        right=np.interp(pivot[2],section_z,right_edge)
        require(pivot[0]<left or pivot[0]>right,"root planted outside soil")
        require(pivot[1] < ground_y - .0003 and tip[1] > ground_y,
                "grass root must cross the soil at grain scale")
        require(np.isfinite(pivot).all() and np.isfinite(tip).all() and
                np.linalg.norm(tip-pivot)>.01, "metric wind rig node")
    sky=auto["postfx"]["physicalSky"]
    require(auto["postfx"]["hdr"]=="on" and sky["enabled"] and sky["clouds"] and sky["godRays"]
            and sky["haze"]>0 and sky["rayDistance"]>0,"physical atmosphere and volumetric sunlight")
    require({x["type"] for x in auto["postfx"]["effects"]} ==
            {"ambientOcclusion","autoExposure","temporalResolve","bloom","colorGrade","smaa"},
            "complete requested post chain")
    for recipe in (auto, off):
        temporal = next(effect for effect in recipe["postfx"]["effects"] if effect["type"] == "temporalResolve")
        require(temporal["jitterPixels"] == 0 and temporal["historyWeight"] > 0 and temporal["renderScale"] == 1,
                "sand review requires fixed native sample centres and temporal history")
    leaves = [x for x in g["materials"] if x["name"] in auto["modelWindRig"]["materials"]]
    require(len(leaves)==3 and all(x["extras"]["aiverseSubsurface"]["mode"]=="thin"
            and x["extras"]["aiverseSubsurface"]["thicknessTexture"]["index"]<len(g["textures"])
            and "occlusionTexture" not in x for x in leaves), "leaf SSS/texture-slot binding")
    require((scene/"scene.bin").stat().st_size == g["buffers"][0]["byteLength"], "buffer length")
    for a in g["accessors"]:
        view = g["bufferViews"][a["bufferView"]]
        components = {"SCALAR":1, "VEC2":2, "VEC3":3, "VEC4":4}[a["type"]]
        require(a["count"]*components*4 == view["byteLength"], "accessor extent")
        require(view["byteOffset"] % 4 == 0 and view["byteOffset"]+view["byteLength"] <= g["buffers"][0]["byteLength"],
                "buffer range")
    # Exact per-triangle rest-pose metric check for the analytical admission.
    blob = (scene/"scene.bin").read_bytes()
    def array(aid):
        a = g["accessors"][aid]
        view = g["bufferViews"][a["bufferView"]]
        nc = {"SCALAR":1, "VEC2":2, "VEC3":3, "VEC4":4}[a["type"]]
        dtype = "<u4" if a["componentType"]==5125 else "<f4"
        return np.frombuffer(blob, dtype=dtype, count=a["count"]*nc,
                             offset=view["byteOffset"]).reshape(-1,nc)
    check_root_ground(g,array,m,rig)
    check_tree(scene,g,auto,m,array)
    checked = 0
    terrain_checked=0
    wind_names=set(auto["modelWindRig"]["materials"])
    require(auto["modelOptimization"]["lod"] and off["modelOptimization"]["lod"],
            "camera selection must use authored grass LODs")
    def wind_ids(primitive):
        packed=np.rint(array(primitive["attributes"]["COLOR_0"])[:,:2]*255).astype(np.int32)
        return np.unique(packed[:,0]+256*packed[:,1])
    drawn={node["mesh"] for node in g["nodes"] if "mesh" in node}
    lod_count=0
    for base in drawn:
        mesh=g["meshes"][base]
        levels=mesh.get("extras",{}).get("aiverseLods",[])
        for level in levels:
            if mesh["name"].startswith("Terra_"):
                far=g["meshes"][level["mesh"]]["primitives"][0]
                material=g["materials"][far["material"]]
                if mesh["name"].endswith("_seed_cones"):
                    require(level["mesh"] not in drawn and level["maxPixels"]>0 and
                            "aiverseMacro" not in material.get("extras",{}) and
                            len(array(far["indices"]))==3*m["tree"]["seedCones"]["farTriangles"] and
                            len(array(far["indices"]))<len(array(mesh["primitives"][0]["indices"])),
                            "seed cone silhouette LOD")
                    continue
                require(level["mesh"] not in drawn and level["maxPixels"]>0 and
                        material["alphaMode"]=="MASK" and material["doubleSided"] and
                        len(array(far["indices"]))<len(array(mesh["primitives"][0]["indices"])),
                        "native botanical atlas must be a lower-cost replacement mesh")
                continue
            require(mesh["name"].startswith("Grass_") and level["mesh"] not in drawn and
                    0<level["maxPixels"]<=256,"grass LOD must replace its parent only at distance")
            source=mesh["primitives"][0]
            coarse=g["meshes"][level["mesh"]]["primitives"][0]
            require(source["material"]==coarse["material"] and
                    len(array(coarse["indices"]))<len(array(source["indices"])),"far grass material and triangle budget")
            require(np.isin(wind_ids(coarse),wind_ids(source)).all(),"far blade must retain a base wind node")
            lod_count+=1
    require(lod_count>0,"authored skyline grass LOD coverage")
    for mesh in g["meshes"]:
        for primitive in mesh["primitives"]:
            at = primitive["attributes"]
            mat=g["materials"][primitive["material"]]
            if mat["name"] not in wind_names:
                if mesh["name"].startswith(("Sand_","ShoulderL_","ShoulderR_","MeadowL_","MeadowR_")):
                    require("COLOR_0" in at,"missing world-space ground tint")
                    color=array(at["COLOR_0"])
                    require(np.isfinite(color).all() and np.all((color>=0)&(color<=1)),
                            "ground tint outside linear vertex colour range")
                    if mesh["name"].startswith(("Sand_","ShoulderL_","ShoulderR_")):
                        position = array(at["POSITION"])
                        uv = array(at["TEXCOORD_0"])
                        tile = np.asarray(mat["extras"]["aiverseMacro"]["tileMetres"],dtype=np.float32)
                        require(np.all(np.frexp(tile)[0] == .5) and
                                np.array_equal(uv*tile,position[:,[0,2]]),
                                "sand metric UV must preserve float32 position differences")
                    terrain_checked+=1
                continue
            require("COLOR_0" in at,"wind leaf missing node IDs")
            c = array(at["COLOR_0"])
            ids = np.round(c[:,:2]*255).astype(np.int32)
            require(np.all(ids[:,0]+256*ids[:,1]<len(rig["nodes"])), "wind vertex index")
            p = array(at["POSITION"]).astype(np.float64)
            uv = array(at["TEXCOORD_0"]).astype(np.float64)*np.array(mat["extras"]["aiverseMacro"]["tileMetres"])
            idx = array(primitive["indices"]).reshape(-1,3)
            q, t = p[idx], uv[idx]
            du, dv = t[:,1]-t[:,0], t[:,2]-t[:,0]
            e, f = q[:,1]-q[:,0], q[:,2]-q[:,0]
            det = du[:,0]*dv[:,1]-du[:,1]*dv[:,0]
            require(np.all(np.abs(det)>1e-15), "degenerate leaf UV chart")
            u = (e*dv[:,1,None]-f*du[:,1,None])/det[:,None]
            v = (f*du[:,0,None]-e*dv[:,0,None])/det[:,None]
            require(np.max(np.abs(np.sum(u*u,axis=1)-1))<.02 and
                    np.max(np.abs(np.sum(v*v,axis=1)-1))<.02 and
                    np.max(np.abs(np.sum(u*v,axis=1)))<.02, "leaf UV not metric")
            checked += len(idx)
    require(checked>0 and terrain_checked>100,"missing checked metric leaves or continuous tinted landscape")
    for name, info in m["maps"].items():
        p = scene/info["uri"]
        require(hashlib.sha256(p.read_bytes()).hexdigest() == info["sha256"], "map hash "+name)
        with Image.open(p) as im:
            size = 1024 if name in ("soil_albedo","soil_orm") else 512
            require(im.size == (info["width"],info["height"]) == (size,size) and im.mode == "RGB", "map format "+name)
            if name.endswith("_orm"):
                require(np.all(np.asarray(im)[...,2] == 0), "sand/grass must be nonmetallic")
    trail_materials = set(auto["modelWindRig"]["materials"] + auto["reviewGround"]["materials"])
    profiles = [x["extras"]["aiverseMacro"] for x in g["materials"] if x["name"] in trail_materials]
    require(len(profiles) == 6 and [x["mode"] for x in profiles].count("granular") == 3
            and [x["mode"] for x in profiles].count("normalHeight") == 3, "import profiles")
    groups=auto["reviewGrainGroups"]
    quartz_names=[mat["name"] for mat in g["materials"] if mat.get("extras",{}).get("aiverseMacro")==m["sandProfile"]]
    earth_names=[mat["name"] for mat in g["materials"] if mat.get("extras",{}).get("aiverseMacro")==m["soilProfile"]]
    require(groups[:2]==[dict(label="Sand",materials=quartz_names), dict(label="Soil",materials=earth_names)]
            and groups[2:]==[dict(label="Bark",materials=[m["tree"]["materials"]["bark"],
                                *(mat["name"] for mat in g["materials"] if mat["name"].endswith(" bark") and mat["name"]!=m["tree"]["materials"]["bark"])]),
                            *([dict(label="Leaves",materials=[m["tree"]["materials"][k] for k in ("leaf","leafLight","leafMature")])] if m["tree"]["individualLeaves"] else [])]
            and off["reviewGrainGroups"]==groups,"real granular review groups")
    for profile,pattern in ((m["sandProfile"],"sedimentLight"),(m["soilProfile"],"sedimentDark")):
        appearance=profile["appearance"]
        require(appearance["pattern"]==pattern and .025<=appearance["firstScaleMetres"]<=.15
                and appearance["firstScaleMetres"]*2**(1-appearance["maxOctaves"])<=appearance["minScaleMetres"],
                "sediment and the fine pigment must both fit in the authored octave budget")
    midrange=read(scene/"scene-sediment-review.json")
    midviews=midrange["cameras"]
    require(len(midviews)==2 and all(1.74<np.linalg.norm(np.subtract(c["eye"],c["target"]))<1.83 for c in midviews)
            and midrange["model"]==auto["model"] and midrange["postfx"]==auto["postfx"],
            "along-trail and cross-trail review cameras must use the live recipe")
    for profile in profiles:
        if profile==m["sandProfile"]:
            grain=profile["grain"]
            sand_height=g["textures"][profile["heightTexture"]["index"]]["source"]
            require(m["maps"]["sand_height"]["runtimeBound"]
                    and g["images"][sand_height]["uri"]==m["maps"]["sand_height"]["uri"]
                    and grain["layoutVersion"]==10
                    and profile["density"]==1. and 1.4*grain["cellMetres"]<=grain["minDiameter"]
                    <=grain["maxDiameter"]<=2.*grain["cellMetres"]
                    and m["sandSitesPerSquareMetre"]>=3.8e7,
                    "dense overlapping granular layout")
        elif profile==m["soilProfile"]:
            grain=profile["grain"]
            soil_height=g["textures"][profile["heightTexture"]["index"]]["source"]
            require(profile["mode"]=="granular" and profile["maxDetail"]==3 and grain["layoutVersion"]==3
                    and 0<grain["maxHeight"]<=.5*grain["cellMetres"]<profile["maxDisplacementMetres"]<.0008
                    and 0<grain["minDiameter"]<.14*grain["maxDiameter"]<.5*grain["cellMetres"]
                    and m["soilSitesPerSquareMetre"]==profile["density"]/grain["cellMetres"]**2
                    and m["soilSitesPerSquareMetre"]>4*m["sandSitesPerSquareMetre"]
                    and m["maps"]["soil_height"]["runtimeBound"]
                    and g["images"][soil_height]["uri"]==m["maps"]["soil_height"]["uri"],
                    "resolved angular earth aggregates over explicit gravel relief")
        else:
            fine=profile["fineRelief"]
            require(profile["heightTexture"]["index"] < len(g["textures"])
                    and fine["twoSided"] and fine["subdivisionsU"]==4 and fine["subdivisionsV"]==2
                    and 0<fine["amplitudeMetres"]<=profile["maxDisplacementMetres"]*.5,
                    "leaf fine procedural height binding")
    for name in ("sand","soil"):
        profile=m[name+"Profile"]
        relief=profile["maxDisplacementMetres"]
        with Image.open(scene/m["maps"][name+"_height"]["uri"]) as im:
            h=(np.asarray(im)[...,0].astype(np.float64)/255.*2.-1.)*relief
        require(h.max()+profile["grain"]["maxHeight"]<=relief,"grain and substrate exceed the camera envelope")
        if name=="soil":
            require((h>0).mean()>.95 and np.ptp(h)>.00040,"compacted earth does not expose the fine aggregates")
        else:
            require(.000025<np.ptp(h)<.000055,"quartz substrate must remain shallower than the analytical grains")
        dx=(np.roll(h,-1,1)-np.roll(h,1,1))*h.shape[1]/(2*profile["tileMetres"][0])
        dy=(np.roll(h,-1,0)-np.roll(h,1,0))*h.shape[0]/(2*profile["tileMetres"][1])
        n=np.stack((-dx,-dy,np.ones_like(h)),axis=-1)
        expected=np.rint((.5+.5*n/np.linalg.norm(n,axis=-1,keepdims=True))*255)
        with Image.open(scene/m["maps"][name+"_normal"]["uri"]) as im:
            require(np.abs(np.asarray(im,dtype=np.float64)-expected).max()<=1,
                    name+" normal disagrees with the bound signed height")
    track = read(scene/"tour.json")
    require(.001 <= track["minDistanceMetres"] <= .01, "millimetre-scale tour opt-in")
    for camera in auto["cameras"]:
        d = np.asarray(camera["eye"])-np.asarray(camera["target"])
        distance = np.linalg.norm(d)
        require(distance > auto["near"] and distance >= track["minDistanceMetres"], "camera distance")
        require(abs(np.arcsin(d[1]/distance)) <= 1.55, "tour pitch")
    print("ASSETS PASS: %d triangles, %d blades, %d overhangs, %d maps" %
          (m["triangles"], m["blades"], m["overhangingBlades"], len(m["maps"])))
    return auto["cameras"]

def material_counts(scene):
    materials = read(scene/"scene.gltf")["materials"]
    authored = sum("aiverseMacro" in m.get("extras",{}) for m in materials)
    subsurface = [m.get("extras",{}).get("aiverseSubsurface",{}) for m in materials]
    thin = sum(sss.get("mode")=="thin" and sss.get("thinTransmission",0)>0 for sss in subsurface)
    return authored, thin


def captures(folder, cameras, scene):
    authored, thin = material_counts(scene)
    for i, camera in enumerate(cameras):
        pair = {}
        for mode in ("auto", "off"):
            stem = folder/("%02d-%s"%(i, mode))
            report = read(stem.with_suffix(".json"))
            require(report.get("complete") is True, "incomplete native report "+str(stem))
            require(report.get("macroMode") == mode and report.get("macroAuthoredMaterials",0) == authored,
                    "invalid MACRO import / mode "+str(stem))
            require(report.get("macroThinMaterials")==thin and report.get("dynamicGiBackend")=="cpu"
                    and report.get("windRigMaterials")==3 and report.get("windRigNodes",0)>3000,
                    "missing imported thin materials, wind rig or native GI")
            frames = report.get("frames", [])
            require(len(frames) >= 30, "missing measured frames "+str(stem))
            for row in frames:
                require(row.get("camera") == camera["name"], "camera mismatch")
                d = row.get("macroDetailDraws", [])
                require(len(d)==4 and all(isinstance(x,int) and x>=0 for x in d)
                        and row.get("macroModelError") == "", "missing valid native tier counts")
                require(row.get("physicalSkyEncoded") is True and row.get("macroDynamicGiBound") is True
                        and row.get("windRigEnabled") is True, "native sky, GI or wind not admitted")
                require(row.get("macroAutoDetail") == (mode=="auto"), "per-frame auto detail reset")
                require(0<row.get("shadowWorldTexelMetres",0)<.002
                        and row.get("sunShadowModelTriangles",0)>0,
                        "missing native sun caster pass / metre-scale shadow precision")
                if i in (3,4,6):
                    require(row["shadowWorldTexelMetres"]<.00025,
                            "close-up shadow map is too coarse")
                for key in ("macroThinDetailDraws","macroGranularDetailDraws","macroWindDetailDraws"):
                    family = row.get(key, [])
                    require(len(family)==4 and all(isinstance(x,int) and 0<=x<=d[i]
                            for i,x in enumerate(family)), "invalid family tier counts")
                if mode == "off":
                    require(sum(d)==0, "MACRO executed in off comparison")
            require(any(row.get("temporalResolved") is True for row in frames),
                    "no real temporal resolve")
            fx = {x["type"]:x for x in report.get("capturedPrismaEffects", [])}
            for effect in ("ambientOcclusion","autoExposure","temporalResolve","bloom","colorGrade","smaa"):
                require(fx.get(effect,{}).get("encoded") is True, "PRISMA effect not encoded: "+effect)
            with Image.open(stem.with_suffix(".ppm")) as img:
                require(img.size==(1920,1080), "invalid native capture size")
                pair[mode] = (np.array(img.convert("RGB")), frames)
        a, rows = pair["auto"]
        b, _ = pair["off"]
        # Center aimed at sand/leaf. Counts identify the material family, not exact pixel ownership.
        fraction = float(np.any(a[486:594,864:1056] != b[486:594,864:1056], axis=2).mean())
        tiers = [max(r["macroDetailDraws"][t] for r in rows) for t in range(4)]
        print(camera["name"], "native tier maxima", tiers, "center changed", fraction)
        if i in (4,6):
            family = "macroGranularDetailDraws" if i==4 else "macroThinDetailDraws"
            require(any(sum(r[family][2:])>0 for r in rows),
                    "no native analytical close-up for expected material family")
            if i==6:
                require(any(sum(r["macroWindDetailDraws"][2:])>0 for r in rows),
                        "wind rig and analytic relief did not share the main pass")
            require(fraction > .01, "close-up indistinguishable from base PBR")
    print("NATIVE ACTIVITY PASS (visual quality and performance still require review)")

def shadow_captures(folder,scene):
    _, thin = material_counts(scene)
    recipe=read(scene/"scene-shadows.json")
    for i,camera in enumerate(recipe["cameras"]):
        pair={}
        for mode in ("1","0"):
            stem=folder/("%02d-%s"%(i,mode))
            report=read(stem.with_suffix(".json"))
            require(report.get("complete") is True and report.get("macroMode")=="off",
                    "incomplete isolated shadow capture")
            rows=report.get("frames",[])
            require(len(rows)>=30 and all(r.get("camera")==camera["name"] and
                0<r.get("shadowWorldTexelMetres",0)<(.00025 if i==0 else .002)
                and r.get("sunShadowModelTriangles",0)>0 and r.get("macroModelError")=="" for r in rows),
                "missing native shadow caster pass / requested metric precision")
            with Image.open(stem.with_suffix(".ppm")) as img:
                require(img.size==(1920,1080),"shadow capture extent")
                pair[mode]=np.asarray(img.convert("RGB"),dtype=np.float32)
        # Match fixed-exposure receiver images; the procedural sky, indirect
        # light and frozen wind are unchanged. Test actual darkened pixels,
        # not just the number of submitted shadow triangles.
        a,b=pair["1"][270:810,480:1440],pair["0"][270:810,480:1440]
        delta=np.sum((b-a)*np.array([.2126,.7152,.0722],dtype=np.float32),axis=2)
        fraction=float((delta>3.).mean())
        print(camera["name"],"shadowed ROI fraction",fraction,"max darkening",float(delta.max()))
        require(fraction>.01 and delta.max()>8.,"no meaningful native sun-shadow darkening")
    # Fixed native crops on two viewing axes intersect the diagonal leaf shadows.
    # Subtract the same unshadowed leaf to exclude its fibre and pigment contrast.
    for variant in ("relief","ordinary"):
        for i,box in enumerate((np.s_[290:850,650:1040],np.s_[220:740,490:900])):
            images=[]
            for sample in ("1","0"):
                stem=folder/("leaf-%s-%d-%s"%(variant,i,sample))
                report=read(stem.with_suffix(".json"))
                rows=report.get("frames",[])
                require(report.get("complete") and len(rows)>=30 and report.get("macroThinMaterials")==thin and
                        all(r.get("sunShadowModelTriangles",0)>0 and not r.get("macroModelError") and
                            (sum(r["macroThinDetailDraws"][2:])>0)==(variant=="relief") for r in rows),
                        "missing expected thin-sheet permutation in close shadow capture")
                with Image.open(stem.with_suffix(".ppm")) as img:
                    require(img.size==(1920,1080),"close leaf shadow extent")
                    images.append(np.asarray(img.convert("RGB"),dtype=np.float32)[box])
            on,ref=images
            leaf=(ref[:,:,1]>1.3*ref[:,:,2])&(ref[:,:,1]>1.15*ref[:,:,0])
            interior=leaf[1:-1,1:-1]&leaf[:-2,1:-1]&leaf[2:,1:-1]&leaf[1:-1,:-2]&leaf[1:-1,2:]
            require(interior.sum()>10000,"missing close leaf shadow region")
            dark=ref[:,:,1]-on[:,:,1]
            jump=np.maximum(np.abs(np.diff(dark,n=2,axis=0)[:,1:-1]),
                            np.abs(np.diff(dark,n=2,axis=1)[1:-1,:]))
            curvature=float(np.percentile(jump[interior],99.9))
            core=float(np.percentile(dark[leaf],90))
            print("Close shadow",variant,i,"p99.9 curvature",curvature,"core darkening",core)
            require(curvature<10. and core>25.,"close shadow staircase or lost cast-shadow contrast")
    print("NATIVE SHADOW A/B PASS")

def transmission_captures(folder,scene):
    _, thin = material_counts(scene)
    recipe=read(scene/"scene-backlight-on.json")
    camera=recipe["cameras"][0]
    images={}
    for side in ("on","off"):
        report=read(folder/(side+".json"))
        frames=report.get("frames",[])
        require(report.get("complete") and not report.get("error")
                and report.get("macroThinMaterials")== (thin if side=="on" else 0)
                and len(frames)>=30 and all(f["physicalSkyEncoded"] and f["windRigEnabled"]
                    and f["camera"]==camera["name"] and f["sunShadowModelTriangles"]>0 for f in frames),
                "missing thin-material, physical-sky or caster verification")
        require(not any(e.get("encoded") and e["type"]=="autoExposure"
                        for e in report.get("capturedPrismaEffects",[])),"automatic exposure in control")
        with Image.open(folder/(side+".ppm")) as img:
            images[side]=np.asarray(img.convert("RGB"),dtype=np.float32)
    on,off=images["on"],images["off"]
    require(on.shape==off.shape,"transmission image extents differ")
    h,w,_=on.shape
    # In the middle of the hero blade measure its back face; omit sky gaps.
    roi=np.s_[int(.40*h):int(.60*h),int(.43*w):int(.50*w)]
    ref=off[roi]
    leaf=(ref[:,:,1]>1.20*ref[:,:,0]) & (ref[:,:,1]>1.20*ref[:,:,2])
    require(leaf.mean()>.35,"hero blade missing in transmission comparison")
    weights=np.array([.2126,.7152,.0722])
    gain=float(np.median(((on[roi]-ref)@weights)[leaf]))
    require(gain>20.,"thin-sheet transmission is not legible on the hero blade")
    # Locate the real half-degree solar disc using the same direction as the sun shadow.
    forward=np.subtract(camera["target"],camera["eye"])
    forward/=np.linalg.norm(forward)
    right=np.cross(forward,[0.,1.,0.]);right/=np.linalg.norm(right)
    up=np.cross(right,forward)
    sun=np.asarray(recipe["sunDirection"]);sun/=np.linalg.norm(sun)
    scale=.5*h/np.tan(np.deg2rad(camera["fovYDegrees"])*.5)
    x=.5*w+scale*(sun@right)/(sun@forward)
    y=.5*h-scale*(sun@up)/(sun@forward)
    radius=scale*np.tan(.00465)/(sun@forward)
    yy,xx=np.ogrid[:h,:w]
    dist=(xx+.5-x)**2+(yy+.5-y)**2
    lum=on@weights
    core=lum[dist<(.65*radius)**2]
    ring=lum[(dist>(1.8*radius)**2)&(dist<(3.*radius)**2)]
    require(core.size>3 and ring.size>20,"predicted solar disc outside frame")
    contrast=float(np.median(core)-np.median(ring))
    require(contrast>10.,"solar disc missing at the directional-light position")
    # Reported left blade, native 1920x1080 capture: subtract the same lit
    # surface without directional shadows to isolate coverage from its fibres.
    unshadowed_report=read(folder/"unshadowed.json")
    require(unshadowed_report.get("complete") and unshadowed_report.get("macroThinMaterials")==thin,
            "missing unshadowed thin-sheet control")
    with Image.open(folder/"unshadowed.ppm") as img:
        unshadowed=np.asarray(img.convert("RGB"),dtype=np.float32)
    require(on.shape==unshadowed.shape==(1080,1920,3),"contact shadow control extent")
    box=np.s_[498:1064,4:240]
    ref=unshadowed[box]
    green=(ref[:,:,1]>ref[:,:,0]*1.3)&(ref[:,:,1]>ref[:,:,2]*1.3)
    attenuation=ref[:,:,1]-on[box][:,:,1]
    row,col=np.indices(green.shape)
    edge=green&(row>65)&(row<320)&(np.abs(col-(.31*row-11))<23)
    require(edge.sum()>100,"missing left blade in analytical contact shadow fixture")
    # Second differences detect the discrete jumps along a slanted shadow.
    # Check its core stays dark as well: a broad blur would pass the first check.
    curvature=np.abs(attenuation[2:]-2*attenuation[1:-1]+attenuation[:-2])
    jump=float(np.percentile(curvature[edge[1:-1]],99))
    core_darkening=float(np.percentile(attenuation[green],90))
    require(jump<28. and core_darkening>48.,"shadow staircase or loss of leaf contact contrast")
    print("CONTACT PASS: 99th-percentile jump %.1f, darkening %.1f (green 8-bit)"%(jump,core_darkening))
    print("BACKLIGHT PASS: median leaf gain %.1f, sun centre (%.1f, %.1f), disc contrast %.1f (8-bit luma)"
          %(gain,x,y,contrast))

def distance_captures(folder, scene):
    views=read(scene/"scene-distance.json")["cameras"]
    for camera in views:
        report=read(folder/(camera["name"]+".json"))
        hud=report["macroReviewHud"]
        require(report["complete"] and report["macroReview"] and report["windRigNodes"]>0
                and hud["macroOn"] and hud["estimateValid"],"missing native review / wind")
        actual=hud["centreChartMetres"]
        expected=np.linalg.norm(np.subtract(camera["target"],camera["eye"]))
        require(actual is not None and abs(actual-expected)<max(.0001,.001*expected),
                "free-flight centre ray missed the reference sand chart")
        tiers=hud["sandDetailDraws"]
        require(sum(tiers)>0,"no granular submissions")
        names=("Base","MACRO 1","MACRO 2","MACRO 3")
        require(hud["sandDrawTierSummary"]==" + ".join(n for n,v in zip(names,tiers) if v),
                "HUD omitted a submitted granular tier")
        if expected<.2:
            require(tiers[3]>0,"nearby sand lost analytical grains")
        if 4<=expected<30:
            require(tiers[1]>0 and not any(tiers[2:]),"midrange pigment must resolve without relief or grains")
        if expected>=100:
            require(tiers[0]==sum(tiers),"subpixel sediment and granular detail must both retreat to Base")
        print(camera["name"],"centre metres",actual,"encoded sand tiers",tiers)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("scene", type=Path)
    p.add_argument("--captures", type=Path)
    p.add_argument("--distance-captures", type=Path)
    p.add_argument("--shadow-captures", type=Path)
    p.add_argument("--transmission-captures", type=Path)
    args = p.parse_args()
    cameras = assets(args.scene)
    if args.distance_captures:
        distance_captures(args.distance_captures,args.scene)
    if args.captures:
        captures(args.captures, cameras, args.scene)
    if args.shadow_captures:
        shadow_captures(args.shadow_captures,args.scene)

    if args.transmission_captures:
        transmission_captures(args.transmission_captures,args.scene)

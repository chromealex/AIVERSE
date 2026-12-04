"""Validate the optional VividHeads distribution without installing the pack."""
import json
import math
import sys
import struct
import zipfile
from pathlib import PurePosixPath


def check_actor(doc, binary, seen):
    skin, = doc["skins"]
    joints = skin["joints"]
    assert any(n["name"]=="root" and n.get("children")==[skin["skeleton"]] for n in doc["nodes"])
    assert {"pelvis","head","neck_01","thigh_l","upperarm_r"} <= {doc["nodes"][j]["name"] for j in joints}
    assert doc["accessors"][skin["inverseBindMatrices"]]["count"] == len(joints)
    assert [n["mesh"] for n in doc["nodes"] if n.get("skin")==0] == [0,1]

    def read(index, fmt):
        a = doc["accessors"][index]
        view = doc["bufferViews"][a["bufferView"]]
        start = view["byteOffset"]
        return list(struct.iter_unpack("<"+fmt,binary[start:start+view["byteLength"]]))

    for mesh in doc["meshes"]:
        for p in mesh["primitives"]:
            a = p["attributes"]
            if a["POSITION"] in seen:
                continue
            seen.add(a["POSITION"])
            weights = read(a["WEIGHTS_0"],"4f")
            indices = read(a["JOINTS_0"],"4H")
            assert len(indices)==len(weights)==doc["accessors"][a["POSITION"]]["count"]
            assert all(min(w)>=0 and abs(sum(w)-1)<1e-5 for w in weights)
            assert all(max(j)<len(joints) for j in indices)
            if doc["materials"][p["material"]]["name"]=="Eyes":
                assert "TANGENT" in a
                head = next(i for i in joints if doc["nodes"][i]["name"]=="head")
                for (x,_,_),j,w in zip(read(a["POSITION"],"3f"),indices,weights):
                    node = joints[j[0]]
                    assert w==(1,0,0,0) and node in doc["nodes"][head]["children"]
                    assert doc["nodes"][node]["name"]==("VividEye_l" if x>0 else "VividEye_r")
    # Check the textured mouth attachments too, absent on the clay model.
    label = "mouth" if any(x["name"]=="Teeth" for x in doc["materials"]) else "seam"
    if label in seen:
        return
    seen.add(label)
    face, body = (m["primitives"][0] for m in doc["meshes"])
    def vertices(part):
        a = part["attributes"]
        return list(zip(read(a["POSITION"],"3f"),read(a["JOINTS_0"],"4H"),read(a["WEIGHTS_0"],"4f")))
    names = doc["meshes"][0]["extras"]["targetNames"]
    # Paired hm08 split landmarks, measured in metres at full weight.
    for side, cheek, lid, opposite, other_lid, sign in (
            ("Left",4033,2377,1837,40,1), ("Right",1837,40,4033,2377,-1)):
        channel = names.index("cheekSquint"+side)
        motion = read(face["targets"][channel]["POSITION"],"3f")
        x, y, z = motion[cheek]
        assert .002 < sign*x < .005 and .006 < y < .011 and .003 < z < .006
        assert .001 < motion[lid][1] < .0045
        assert all(motion[i]==(0,0,0) for i in (opposite,other_lid,474,493))
        for p in doc["meshes"][0]["primitives"]:
            material = doc["materials"][p["material"]]["name"]
            if material in ("Eyes","Teeth","Tongue"):
                assert all(v==(0,0,0) for v in read(p["targets"][channel]["POSITION"],"3f")), material
    jaw = names.index("jawOpen")
    delta = read(face["targets"][jaw]["POSITION"],"3f")
    if label == "mouth":
        # Match the actual generated skin atlas, including both lateral gaps.
        uv = read(face["attributes"]["TEXCOORD_0"],"2f")
        anchors = ((.90502,.51683),(.91372,.51685),(.90530,.52300),
                   (.91322,.52347),(.905237,.510648),(.913127,.510219))
        vertices_uv = []
        for u,v in anchors:
            match, = (i for i,(x,y) in enumerate(uv) if (x-u)**2+(y-v)**2 < .00012**2)
            vertices_uv.append(match)
        def heights(target):
            values = read(target,"3f")
            return [values[i][1] for i in vertices_uv]
        def channel_y(key):
            return heights(face["targets"][names.index(key)]["POSITION"])
        base = heights(face["attributes"]["POSITION"])
        jaw_y, funnel = channel_y("jawOpen"), channel_y("mouthFunnel")
        stretch = [l+r for l,r in zip(channel_y("mouthStretchLeft"),channel_y("mouthStretchRight"))]
        for key in names[:7]:
            rest = [a+b for a,b in zip(base,channel_y(key))]
            def gap(jaw_weight,extra,weight):
                y = [y0+.55*(jaw_weight*j+weight*x) for y0,j,x in zip(rest,jaw_y,extra)]
                return sum(max(0,y[i]-y[i+1]) for i in (0,2,4))/3
            narrow,wide = gap(.25,stretch,.7),gap(.95,funnel,.15)
            assert 0 < narrow < .008 and .012 < wide < .024, (key,narrow,wide)
    # Pinned hm08 lip seam, split vertex IDs 474 (upper) and 493 (lower).
    # Aa uses 0.95 * 0.55 in applyHumanPreviewExpression.
    excursion = (delta[474][1]-delta[493][1])*.95*.55
    assert .010 < excursion < .025, "Speech must separate the lips"
    for p in doc["meshes"][0]["primitives"]:
        material = doc["materials"][p["material"]]["name"]
        if material in ("Teeth","Tongue"):
            motion = read(p["targets"][jaw]["POSITION"],"3f")
            assert min(v[1] for v in motion)<-.012, material+" detached from jaw"
            if material=="Teeth":
                assert max(v[1] for v in motion)<.001
                assert sum(v==(0.,0.,0.) for v in motion)>len(motion)//3, "Upper teeth must stay fixed"
    torso = set(vertices(body))
    seam = [i for i,v in enumerate(vertices(face)) if v in torso]
    assert len(seam)>=12, "Neck ring or bind weights differ"
    for target in face["targets"]:
        delta = read(target["POSITION"],"3f")
        assert all(max(map(abs,delta[i]))<1e-6 for i in seam), "Morph opens the neck"
    assert all(any(any(v) for v in read(t["POSITION"],"3f")) for t in face["targets"][7:])


def check_lids(doc, binary, seen, clay, margin=False):
    mesh = doc["meshes"][0]
    margins = [p for p in mesh["primitives"] if doc["materials"][p["material"]]["name"]=="LidMargin"]
    if clay:
        assert not margins
        return
    part, = margins
    mat = doc["materials"][part["material"]]
    assert mat["alphaMode"]=="BLEND" and mat["doubleSided"]
    pbr = mat["pbrMetallicRoughness"]
    assert 0 < pbr["roughnessFactor"] < .4 and pbr["metallicFactor"]==0
    tex = doc["textures"][pbr["baseColorTexture"]["index"]]
    assert doc["images"][tex["source"]]["uri"]=="vivid-lid.png"
    key = ("lid",part["attributes"]["POSITION"])
    if key in seen:
        return
    seen.add(key)

    def read(index, i, fmt="3f"):
        acc = doc["accessors"][index]
        assert 0<=i<acc["count"]
        start = doc["bufferViews"][acc["bufferView"]]["byteOffset"]
        return struct.unpack_from("<"+fmt,binary,start+i*struct.calcsize("<"+fmt))

    face = mesh["primitives"][0]
    # Independent split head indices, including both corners and central lids.
    anchors = [2378,2381,2384,2387,3816,2390,2409,2406,2403,2400,2439,2397,2394,2391,
               2338,2337,2343,2346,2349,2352,2355,2358,2361,2364,3814,2367,2370,2373,
               41,44,47,50,1608,53,72,69,66,63,102,60,57,54,1,0,6,9,12,15,18,21,24,27,1606,30,33,36]
    attrs = part["attributes"]
    assert doc["accessors"][attrs["POSITION"]]["count"]==len(anchors)*6
    assert doc["accessors"][part["indices"]]["count"]==len(anchors)*5*6
    # Each eye is one strip with two continuous boundary loops. Verify
    # the wrap at the last station and the opposite winding across the face.
    triangles = [read(part["indices"],i,"I")[0] for i in range(len(anchors)*5*6)]
    directed = set()
    for i in range(0,len(triangles),3):
        a,b,c = triangles[i:i+3]
        assert len({a,b,c})==3 and a//168==b//168==c//168
        for edge in ((a,b),(b,c),(c,a)):
            assert edge not in directed
            directed.add(edge)
    boundary = [(a,b) for a,b in directed if (b,a) not in directed]
    assert len(boundary)==112 and all(a%6==b%6 and a%6 in (0,5) for a,b in boundary)
    assert (6,0) in directed and (168,174) in directed
    if margin:
        # Sample both centres in metres. The medial corners are deliberately
        # narrower than the central lower strip relative to the old rim.
        for offset in (0,28):
            def profile(station):
                start = (station+offset)*6
                return [read(attrs["POSITION"],start+j) for j in range(6)]
            bottom, top = profile(0), profile(15)
            assert .00115 < math.dist(bottom[0],bottom[-1]) < .00135
            assert math.dist(top[0],top[-1]) < .0006
            assert all(a[1]<b[1] for a,b in zip(bottom,bottom[1:]))
            assert all(a[1]>b[1] for a,b in zip(top,top[1:]))
            assert bottom[2][2]-bottom[0][2] > .00028
            # Verify the transverse placement against a second hm08 row.
            inner = 3349 if offset==0 else 1135
            def height(i):
                return read(face["attributes"]["POSITION"],i)[1]
            rise = sum(height(inner+j)-height(anchors[offset+j]) for j in range(3))/3
            lift = min(.00044,max(0,rise-.00025))
            assert abs(bottom[2][1]-height(anchors[offset])-lift+.00006)<.00001
    for i,anchor in enumerate(anchors):
        centre = read(face["attributes"]["POSITION"],anchor)
        for j in range(i*6,i*6+6):
            assert math.dist(read(attrs["POSITION"],j),centre)<.0011
            if "skins" in doc:
                for k,fmt in (("JOINTS_0","4H"),("WEIGHTS_0","4f")):
                    assert read(attrs[k],j,fmt)==read(face["attributes"][k],anchor,fmt)
            normal = read(attrs["NORMAL"],j)
            for skin,edge in zip(face["targets"],part["targets"],strict=True):
                assert math.dist(read(skin["POSITION"],anchor),read(edge["POSITION"],j))<1e-7
                dn = read(edge["NORMAL"],j)
                assert abs(math.hypot(*(a+b for a,b in zip(normal,dn)))-1)<1e-5
    print("Two lid loops follow all 56 skin anchors across",len(part["targets"]),"targets")


def check_aperture(mesh, doc, binary, actor):
    face = mesh["primitives"][0]
    def y(attributes, i):
        acc = doc["accessors"][attributes["POSITION"]]
        view = doc["bufferViews"][acc["bufferView"]]
        offset = view.get("byteOffset",0)+acc.get("byteOffset",0)+i*view.get("byteStride",12)
        return 1000*struct.unpack_from("<f",binary,offset+4)[0]

    targets = dict(zip(mesh["extras"]["targetNames"],face["targets"],strict=True))
    for side, pairs in (("Left",[(2337,2378),(2338,2381),(2391,2384)]),
                        ("Right",[(0,41),(1,44),(54,47)])):
        centres = []
        for name, identity in list(targets.items())[:7]:
            for upper,lower in pairs:
                def gap(attrs):
                    return y(attrs,upper)-y(attrs,lower)
                rest = gap(face["attributes"])+gap(identity)
                assert 6.5 < rest < 8.65, (name,side,rest)
                if actor:
                    closed = rest+gap(targets["eyeBlink"+side])
                    assert -1.65 < closed < -.10, (name,side,closed)
                    other = "Right" if side=="Left" else "Left"
                    assert abs(gap(targets["eyeBlink"+other])) < 1e-5
                if upper==pairs[0][0]:
                    centres.append(rest)
        assert 7 < min(centres) < 7.3 and 7.75 < max(centres) < 8.1
        assert len(set(round(v,2) for v in centres))>=6
        print(side,"central apertures (mm)",[round(v,2) for v in centres])


def check_margin_map(data):
    from io import BytesIO
    from PIL import Image
    with Image.open(BytesIO(data)) as image:
        assert image.size==(128,64) and image.mode=="RGBA"
        for x in (14,69,124):
            alpha = [image.getpixel((x,y))[3] for y in range(64)]
            assert alpha[0]==alpha[-1]==0 and alpha[:32]==sorted(alpha[:32])
            assert alpha==alpha[::-1] and alpha[31]>60
            assert image.getpixel((x,49))[0] < image.getpixel((x,14))[0]
        assert image.getpixel((14,31))[3]<image.getpixel((69,31))[3]<image.getpixel((124,31))[3]


def check(path, lids=False, relaxed=False, margin=False):
    with zipfile.ZipFile(path) as z:
        assert z.testzip() is None
        files = set(z.namelist())
        actor = "VividActors/LICENSE.txt" in files
        root = "VividActors" if actor else "VividHeads"
        assert root+"/LICENSE.txt" in files
        assert all(n.startswith(root+"/") and ".." not in PurePosixPath(n).parts
                   and not n.endswith(".meta") for n in files)
        for family in ("Female", "Male"):
            prefix = f"{root}/{family}/"
            if margin:
                check_margin_map(z.read(prefix+"vivid-lid.png"))
            clay = json.loads(z.read(prefix+"clay.gltf"))
            names = clay["meshes"][0]["extras"]["targetNames"]
            if actor:
                assert names[7:11] == ["eyeBlinkLeft","eyeBlinkRight","mouthSmileLeft","mouthSmileRight"]
                assert len(names)==len(set(names))<=64
                assert {"jawOpen","mouthFunnel","mouthPucker","mouthClose","browInnerUp",
                        "mouthStretchLeft","mouthStretchRight","mouthPressLeft","mouthPressRight",
                        "mouthLowerDownLeft","mouthLowerDownRight"} <= set(names)
            identities = names[:7]
            assert len(set(identities)) == 7
            binary = z.read(prefix+"heads.bin")
            seen = set()
            variants = ["clay"] + [n.removeprefix("VIVID_ID_")+"-"+style
                                   for n in identities for style in ("bare","short","bob","curls","long","waves")]
            for variant in variants:
                doc = json.loads(z.read(prefix+variant+".gltf"))
                mesh = doc["meshes"][0]
                assert mesh["name"] == "VividHead" and mesh["extras"]["targetNames"] == names
                buf = doc["buffers"][0]
                assert z.getinfo(prefix+buf["uri"]).file_size == buf["byteLength"]
                for image in doc["images"]:
                    assert prefix+image["uri"] in files
                if relaxed and variant=="clay":
                    check_aperture(mesh,doc,binary,actor)
                if lids or margin:
                    check_lids(doc,binary,seen,variant=="clay",margin)
                if actor:
                    check_actor(doc,binary,seen)
                    if variant!="clay":
                        assert {"Teeth","Tongue"} <= {m["name"] for m in doc["materials"]}
                for p in mesh["primitives"]:
                    count = doc["accessors"][p["attributes"]["POSITION"]]["count"]
                    assert len(p["targets"]) == len(names)
                    for t in p["targets"]:
                        for attr in ("POSITION","NORMAL"):
                            assert doc["accessors"][t[attr]]["count"] == count
            print(f"{family}: verified {len(variants)} glTF files, {len(names)} targets each")


if __name__ == "__main__":
    check(sys.argv[1], "--lids" in sys.argv[2:], "--relaxed" in sys.argv[2:], "--margin" in sys.argv[2:])

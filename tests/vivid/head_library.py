"""Validate the optional VividHeads distribution without installing the pack."""
import json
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


def check(path):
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
    check(sys.argv[1])

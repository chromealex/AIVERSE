"""Validate fitted hair in a freshly built VividHeads or VividActors ZIP."""
import json
import math
import statistics
import struct
import sys
import zipfile


def check_root_tile(data):
    # Run with --atlas in the generator environment. Plain archive checks
    # remain available without image dependencies.
    from io import BytesIO
    from PIL import Image
    with Image.open(BytesIO(data)) as image:
        alpha = image.getchannel("A")
        assert alpha.crop((768,0,1024,55)).getextrema()==(0,0)
        assert alpha.crop((768,60,1024,174)).getextrema()[1]<107
        assert alpha.crop((845,460,947,550)).getextrema()[0]>140
        assert alpha.crop((0,60,768,174)).getextrema()[1]>200
        assert alpha.crop((0,1022,1024,1024)).getextrema()[1]<64


def check_fibres(archive, folder):
    from io import BytesIO
    from PIL import Image
    files = {"eyebrow001.png","eyebrow007.png","eyebrow009.png","eyelashes01.png"}
    used = set()
    for name in archive.namelist():
        if not name.startswith(folder) or not name.endswith(".gltf"):
            continue
        doc = json.loads(archive.read(name))
        roles = set()
        for mat in doc["materials"]:
            role = mat["name"]
            if role not in ("Brows","Lashes"):
                continue
            assert mat["alphaMode"]=="BLEND" and mat["doubleSided"] and "alphaCutoff" not in mat
            tex = mat["pbrMetallicRoughness"]["baseColorTexture"]["index"]
            uri = doc["images"][doc["textures"][tex]["source"]]["uri"]
            assert uri in files and (uri=="eyelashes01.png")== (role=="Lashes")
            used.add(uri)
            roles.add(role)
        assert roles==(set() if name.endswith("/clay.gltf") else {"Brows","Lashes"})
    assert used==files
    for filename in sorted(files):
        with Image.open(BytesIO(archive.read(folder+filename))) as image:
            assert image.mode=="RGBA" and image.size==(1024,1024)
            alpha = image.getchannel("A")
            # Probe the interior of each island independently, after mip filtering.
            regions = {
                "eyebrow001.png": [(30,162,455,249),(50,296,480,389)],
                "eyebrow007.png": [(28,227,440,273),(65,349,480,395)],
                "eyebrow009.png": [(28,130,475,290),(30,310,480,492)],
                "eyelashes01.png": [(50,20,300,140),(50,166,300,280),
                                    (212,295,421,390),(227,401,437,501)]}
            means = []
            for box in regions[filename]:
                region = alpha.resize((256,256), Image.Resampling.BOX).crop(tuple(v//2 for v in box))
                hist = region.histogram()
                count = sum(hist)
                density = sum(i*n for i,n in enumerate(hist))/(255*count)
                assert .025<density<.65 and sum(hist[20:180])>.035*count, (filename,box,density)
                means.append(round(density,3))
            if filename=="eyelashes01.png":
                assert max(means[2:]) < min(means[:2])
            print(folder,filename,"filtered alpha",means)


def check(pack, atlas_check=False, fine=False, fibres=False):
    with zipfile.ZipFile(pack) as archive:
        actors = "VividActors/LICENSE.txt" in archive.namelist()
        root = "VividActors" if actors else "VividHeads"
        for family, identity in (("Female", "iris"), ("Male", "luca")):
            folder = f"{root}/{family}/"
            binary = archive.read(folder+"heads.bin")
            assert len(binary) < 128*1024**2
            atlas = archive.read(folder+"vivid-strands.png")
            assert struct.unpack_from(">II", atlas, 16) == (1024,1024) and atlas[25] == 6
            if atlas_check:
                check_root_tile(atlas)
            if fibres:
                check_fibres(archive,folder)
            shapes = set()
            for style in ("bare","clay","bob","short","curls","long","waves"):
                name = "clay" if style == "clay" else identity+"-"+style
                doc = json.loads(archive.read(folder+name+".gltf"))
                hair = [part for part in doc["meshes"][0]["primitives"]
                        if doc["materials"][part["material"]]["name"] == "Hair"]
                if style in ("bare","clay"):
                    assert not hair
                    continue
                part, = hair
                mat = doc["materials"][part["material"]]
                assert mat["alphaMode"] == "MASK" and mat["doubleSided"]
                tex = mat["pbrMetallicRoughness"]["baseColorTexture"]["index"]
                assert doc["images"][doc["textures"][tex]["source"]]["uri"] == "vivid-strands.png"

                def read(index, fmt):
                    accessor = doc["accessors"][index]
                    view = doc["bufferViews"][accessor["bufferView"]]
                    a = view["byteOffset"]
                    return list(struct.iter_unpack("<"+fmt, binary[a:a+view["byteLength"]]))

                attr = part["attributes"]
                xyz = read(attr["POSITION"],"3f")
                count = len(xyz)
                assert 4000 < count < 30000
                # Exclude the scalp, hairline and wisps. The remaining strip
                # vertices are paired across each lock in model metres.
                start = 19*81 + 2*(480*6 + 156*7)
                assert count > start and (count-start)%2 == 0
                # Edge locks should emerge from the skin and layer over the
                # recessed cap. Check paired roots, not the card's outside edge.
                ring = xyz[18*81:19*81]
                roots = [tuple((a+b)*.5 for a,b in zip(xyz[i],xyz[i+1]))
                         for i in range(19*81,19*81+480*12,12)]
                offsets = [min(math.dist(v,r) for r in ring) for v in roots]
                assert .002 < statistics.median(offsets) < .012
                assert max(offsets)<.035
                assert all(math.dist(xyz[i],xyz[i+1])<math.dist(xyz[i+4],xyz[i+5])
                           for i in range(19*81,19*81+480*12,12))
                widths = [math.dist(xyz[i],xyz[i+1]) for i in range(start,count,2)]
                limit = {"short":.005,"curls":.008}.get(style,.011)
                assert .001 < statistics.median(widths) < limit, (family,style)
                if fine:
                    median = statistics.median(widths)
                    assert median < {"short":.002,"curls":.003}.get(style,.0036),(style,median)
                    print(f"{family} {style} median card width {median*1000:.2f} mm")
                assert all(math.isfinite(i) for v in xyz for i in v)
                coords = read(attr["TEXCOORD_0"],"2f")
                assert all(0 <= i <= 1 for uv in coords for i in uv)
                assert all(.75<u<1 for u,_ in coords[19*81:19*81+480*12])
                assert all(0<u<.75 for u,_ in coords[19*81+480*12:])
                assert all(.94<v<.96 for _,v in coords[:18*81])
                assert all(.99<v<1 for _,v in coords[18*81:19*81])
                tangents = read(attr["TANGENT"],"4f")
                assert len(tangents)==count
                for tangent,normal in zip(tangents,read(attr["NORMAL"],"3f")):
                    assert abs(math.hypot(*tangent[:3])-1)<1e-4 and tangent[3]==1
                    assert abs(sum(a*b for a,b in zip(tangent,normal)))<1e-4
                indices = read(part["indices"],"I")
                assert len(indices)%3 == 0 and max(indices)[0] < count
                assert len(part["targets"]) == len(doc["meshes"][0]["extras"]["targetNames"])
                if actors:
                    assert len({t[k] for t in part["targets"][7:] for k in ("POSITION","NORMAL")}) == 1
                for i, target in enumerate(part["targets"]):
                    delta = read(target["POSITION"],"3f")
                    assert len(delta) == count
                    assert all(math.isfinite(x) and abs(x)<.12 for v in delta for x in v)
                    if 0 < i < 7:
                        assert any(abs(x)>.0001 for v in delta for x in v)
                if actors:
                    skin = doc["skins"][0]
                    head = next(i for i,j in enumerate(skin["joints"]) if doc["nodes"][j]["name"]=="head")
                    bindings = read(attr["JOINTS_0"],"4H")
                    weights = read(attr["WEIGHTS_0"],"4f")
                    used = {j for js,ws in zip(bindings,weights) for j,w in zip(js,ws) if w>0}
                    if style in ("long","waves"):
                        names = [doc["nodes"][j]["name"] for j in skin["joints"]]
                        assert len(names)==70 and head in used and len(used)>12
                        assert all(names[j].startswith("VividLock_") for j in used if j!=head)
                        assert all(j[0]==head for j in bindings[:start])
                    else:
                        assert used=={head}
                shapes.add(tuple(xyz[-32:]))
            assert len(shapes)==5
            print(root, family, "five distinct fitted styles, bare and clay verified")


if __name__ == "__main__":
    check(sys.argv[1], "--atlas" in sys.argv[2:], "--fine" in sys.argv[2:], "--fibres" in sys.argv[2:])

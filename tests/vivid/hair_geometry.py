"""Validate fitted hair in a freshly built VividHeads or VividActors ZIP."""
import json
import math
import struct
import sys
import zipfile


def check(pack):
    with zipfile.ZipFile(pack) as archive:
        actors = "VividActors/LICENSE.txt" in archive.namelist()
        root = "VividActors" if actors else "VividHeads"
        for family, identity in (("Female", "iris"), ("Male", "luca")):
            folder = f"{root}/{family}/"
            binary = archive.read(folder+"heads.bin")
            assert len(binary) < 128*1024**2
            atlas = archive.read(folder+"vivid-strands.png")
            assert struct.unpack_from(">II", atlas, 16) == (1024,1024) and atlas[25] == 6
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
                assert all(math.isfinite(i) for v in xyz for i in v)
                assert all(0 <= i <= 1 for uv in read(attr["TEXCOORD_0"],"2f") for i in uv)
                indices = read(part["indices"],"I")
                assert len(indices)%3 == 0 and max(indices)[0] < count
                assert len(part["targets"]) == (11 if actors else 7)
                for i, target in enumerate(part["targets"]):
                    delta = read(target["POSITION"],"3f")
                    assert len(delta) == count
                    assert all(math.isfinite(x) and abs(x)<.12 for v in delta for x in v)
                    if 0 < i < 7:
                        assert any(abs(x)>.0001 for v in delta for x in v)
                if actors:
                    skin = doc["skins"][0]
                    head = next(i for i,j in enumerate(skin["joints"]) if doc["nodes"][j]["name"]=="head")
                    assert all(j[0]==head for j in read(attr["JOINTS_0"],"4H"))
                    assert all(w==(1,0,0,0) for w in read(attr["WEIGHTS_0"],"4f"))
                shapes.add(tuple(xyz[-32:]))
            assert len(shapes)==5
            print(root, family, "five distinct fitted styles, bare and clay verified")


if __name__ == "__main__":
    check(sys.argv[1])

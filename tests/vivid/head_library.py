"""Validate the optional VividHeads distribution without installing the pack."""
import json
import sys
import zipfile
from pathlib import PurePosixPath


def check(path):
    with zipfile.ZipFile(path) as z:
        assert z.testzip() is None
        files = set(z.namelist())
        assert "VividHeads/LICENSE.txt" in files
        assert all(n.startswith("VividHeads/") and ".." not in PurePosixPath(n).parts
                   and not n.endswith(".meta") for n in files)
        for family in ("Female", "Male"):
            prefix = f"VividHeads/{family}/"
            clay = json.loads(z.read(prefix+"clay.gltf"))
            names = clay["meshes"][0]["extras"]["targetNames"]
            assert len(set(names)) == len(names) == 7
            variants = ["clay"] + [n.removeprefix("VIVID_ID_")+"-"+style
                                   for n in names for style in ("bare","short","bob","curls","long","waves")]
            for variant in variants:
                doc = json.loads(z.read(prefix+variant+".gltf"))
                mesh = doc["meshes"][0]
                assert mesh["name"] == "VividHead" and mesh["extras"]["targetNames"] == names
                buf = doc["buffers"][0]
                assert z.getinfo(prefix+buf["uri"]).file_size == buf["byteLength"]
                for image in doc["images"]:
                    assert prefix+image["uri"] in files
                for p in mesh["primitives"]:
                    count = doc["accessors"][p["attributes"]["POSITION"]]["count"]
                    assert len(p["targets"]) == len(names)
                    for t in p["targets"]:
                        for attr in ("POSITION","NORMAL"):
                            assert doc["accessors"][t[attr]]["count"] == count
            print(f"{family}: verified {len(variants)} glTF files, {len(names)} targets each")


if __name__ == "__main__":
    check(sys.argv[1])

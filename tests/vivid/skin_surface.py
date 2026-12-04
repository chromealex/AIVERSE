"""Validate generated VIVID skin channels, UV placement and glTF bindings."""
import hashlib
import json
from pathlib import Path
import sys
from zipfile import ZipFile

import numpy as np
from PIL import Image


def check(path):
    with ZipFile(path) as z:
        root = Path(path).stem
        for group in ("Female","Male"):
            prefix = f"{root}/{group}/"
            normal_name, mr_name = "vivid-skin-normal.png", "vivid-skin-roughness.png"
            identities = {Path(n).stem.split("-")[0] for n in z.namelist()
                          if n.startswith(prefix) and n.endswith("-bare.gltf")}
            assert len(identities)==7
            individual = prefix+normal_name not in z.namelist()
            if "--individual" in sys.argv:
                assert individual
            signatures = [set(),set()]
            for key in sorted(identities) if individual else ["vivid"]:
                normal_name, mr_name = key+"-skin-normal.png", key+"-skin-roughness.png"
                for seen,filename in zip(signatures,(normal_name,mr_name)):
                    seen.add(hashlib.sha256(z.read(prefix+filename)).digest())
                with Image.open(z.open(prefix+normal_name)) as image:
                    assert image.size == (4096,4096)
                    assert image.getpixel((0,0)) == (128,128,255)
                    normal = np.asarray(image.crop((3008,1664,4096,2560)),dtype=np.float32)/127.5-1
                    assert np.max(np.abs(np.linalg.norm(normal,axis=2)-1)) < .009
                    assert normal[:,:,2].min() > .7
                    # Inspect relief on the nose, excluding neutral atlas padding.
                    x,y=int(.863*4096)-3008,int(.51684*4096)-1664
                    patch=normal[y-40:y+40,x-40:x+40,:2]
                    assert np.all(patch.std(axis=(0,1))>.03)
                with Image.open(z.open(prefix+mr_name)) as image:
                    assert image.size == (2048,2048)
                    packed = np.asarray(image)
                    assert packed[:,:,0].min()==255 and packed[:,:,2].max()==0
                    def rough(u,v):
                        x,y=int(2048*u),int(2048*v)
                        return packed[y-6:y+6,x-6:x+6,1].mean()
                    cheek = rough(.865,.555)
                    assert rough(.906,.51684)<rough(.863,.51684)<cheek<255
                    assert rough(.3,.2)==255
                if individual:
                    def detail(u,v):
                        x,y=int(u*4096)-3008,int(v*4096)-1664
                        tile=normal[y-24:y+24,x-24:x+24,:2]
                        return tile.reshape(12,4,12,4,2).mean(axis=(1,3)).std()
                    assert detail(.863,.51684)>.016
                    assert detail(.865,.555)>detail(.836,.552)
                    print(key,"4x nose and cheek slope deviation",round(float(detail(.863,.51684)),4),
                          round(float(detail(.865,.555)),4))
            assert all(len(seen)==(7 if individual else 1) for seen in signatures)
            count = 0
            for name in z.namelist():
                if not name.startswith(prefix) or not name.endswith(".gltf"):
                    continue
                key = Path(name).stem.split("-")[0] if individual else "vivid"
                normal_name, mr_name = key+"-skin-normal.png", key+"-skin-roughness.png"
                doc = json.loads(z.read(name))
                def uri(slot):
                    return doc["images"][doc["textures"][slot["index"]]["source"]]["uri"]
                for mat in doc["materials"]:
                    pbr = mat["pbrMetallicRoughness"]
                    if mat["name"]=="Skin":
                        if individual:
                            assert key in identities and mat["normalTexture"]["scale"]==1.1
                        assert uri(mat["normalTexture"])==normal_name
                        assert uri(pbr["metallicRoughnessTexture"])==mr_name
                        assert pbr["metallicFactor"]==0 and "baseColorTexture" in pbr
                        count += 1
                    else:
                        assert "normalTexture" not in mat or uri(mat["normalTexture"])!=normal_name
                        assert "metallicRoughnessTexture" not in pbr or uri(pbr["metallicRoughnessTexture"])!=mr_name
            assert count==42
            print(root,group,count,"mapped skin variants, unit normals and regional roughness passed")


if __name__ == "__main__":
    check(sys.argv[1])
    if "--compare" in sys.argv:
        other = sys.argv[sys.argv.index("--compare")+1]
        with ZipFile(sys.argv[1]) as left, ZipFile(other) as right:
            maps = [n for n in left.namelist() if n.endswith(("-skin-normal.png","-skin-roughness.png"))]
            assert len(maps)==28
            for name in maps:
                assert left.read(name)==right.read(Path(other).stem+"/"+name.split("/",1)[1]),name
            print("14 matching skin map pairs in both packs")

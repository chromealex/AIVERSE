"""Validate generated VIVID skin channels, UV placement and glTF bindings."""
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
            count = 0
            for name in z.namelist():
                if not name.startswith(prefix) or not name.endswith(".gltf"):
                    continue
                doc = json.loads(z.read(name))
                def uri(slot):
                    return doc["images"][doc["textures"][slot["index"]]["source"]]["uri"]
                for mat in doc["materials"]:
                    pbr = mat["pbrMetallicRoughness"]
                    if mat["name"]=="Skin":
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

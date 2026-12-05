"""Validate generated VIVID skin channels, UV placement and glTF bindings."""
import hashlib
import json
from pathlib import Path
import sys
from zipfile import ZipFile

import numpy as np
from PIL import Image


def compare_colour(path, baseline):
    """Check the decoded sRGB pixels against the previous pinned source atlases."""
    with ZipFile(path) as current, ZipFile(baseline) as previous:
        names = [n for n in current.namelist() if n.endswith("-skin-colour.png")]
        assert len(names)==14 and len({hashlib.sha256(current.read(n)).digest() for n in names})==14
        for name in sorted(names):
            doc = json.loads(previous.read(name.replace("-skin-colour.png","-bare.gltf")))
            mat, = (m for m in doc["materials"] if m["name"]=="Skin")
            index = mat["pbrMetallicRoughness"]["baseColorTexture"]["index"]
            source = doc["images"][doc["textures"][index]["source"]]["uri"]
            with Image.open(previous.open(str(Path(name).with_name(source)))) as old, Image.open(current.open(name)) as new:
                assert old.mode==new.mode=="RGB" and old.size==new.size==(2048,2048)
                base = np.asarray(old,dtype=np.int16)
                delta = np.asarray(new,dtype=np.int16)-base
            # Body and atlas padding, eye centres, lip centre and nostrils.
            assert not delta[:862].any() and not delta[1250:].any()
            assert not delta[:,:1515].any() and not delta[:,2000:].any()
            def patch(u,v,r,layer=delta):
                x,y = round(2048*u),round(2048*(.51684+v))
                return layer[y-r:y+r,x-r:x+r]
            for u,v in ((.836,.035),(.836,-.035),(.906,0),(.879,0)):
                assert not patch(u,v,5).any(), (name,u,v)
            for u,v in ((.865,.038),(.865,-.038),(.863,0),(.797,0)):
                area = patch(u,v,18)
                # The generator multiplies source channels. Measure the
                # relative shift so dark and light albedos have the same bound.
                ratio = area/np.maximum(patch(u,v,18,base),1)
                chroma = ratio[:,:,0]-ratio[:,:,1]
                assert .01<chroma.std()<.06 and np.abs(area).mean()<18, (name,u,v)
                if u==.865:
                    assert chroma.mean()>.01
            def slope(pack):
                with Image.open(pack.open(name.replace("colour","normal"))) as image:
                    return np.asarray(image.crop((3500,2088,3570,2145)))[:,:,:2].std()
            ratio = slope(current)/slope(previous)
            assert .7<ratio<.97, (name,ratio)
            print(name,"protected texels and chroma passed, nose slope ratio",round(float(ratio),3))


def check_cheek_relief(path, baseline):
    """Measure both sides against the matched pre-relief package."""
    with ZipFile(path) as current, ZipFile(baseline) as previous:
        names = sorted(n for n in current.namelist() if n.endswith("-skin-normal.png"))
        assert len(names)==14
        for name in names:
            def change(channel, size):
                key = name.replace("-normal.", "-"+channel+".")
                box = (int(.82*size), int(.45*size), int(.93*size), int(.58*size))
                with Image.open(current.open(key)) as new, Image.open(previous.open(key)) as old:
                    return np.asarray(new.crop(box),float)-np.asarray(old.crop(box),float)
            normal = change("normal",4096)
            colour = change("colour",2048)
            rough = change("roughness",2048)
            def samples(layer, size, side, offset):
                # Independent hm08 landmarks from the ala to the outer lip.
                u = np.linspace(.879,.896,40)
                v = .51684+side*(np.interp(u,[.879,.887,.896],[.0176,.0224,.0273])+offset)
                return layer[(v*size).astype(int)-int(.45*size),
                             (u*size).astype(int)-int(.82*size)]
            for side in (-1,1):
                near = samples(normal,4096,side,-.0012)[:,1]*side
                far = samples(normal,4096,side,.0006)[:,1]*side
                # Opposite slopes on either side, with rougher crease floor.
                assert near.mean()>2 and far.mean()<-2, (name,side,near.mean(),far.mean())
                assert samples(rough,2048,side,0)[:,1].mean()>1
                assert samples(colour,2048,side,0).mean()<-1
            print(name, "bilateral nasolabial slope, roughness and pigment passed")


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
                        if "--colour" in sys.argv:
                            assert uri(pbr["baseColorTexture"])==key+"-skin-colour.png"
                        count += 1
                    else:
                        assert "normalTexture" not in mat or uri(mat["normalTexture"])!=normal_name
                        assert "metallicRoughnessTexture" not in pbr or uri(pbr["metallicRoughnessTexture"])!=mr_name
            assert count==42
            print(root,group,count,"mapped skin variants, unit normals and regional roughness passed")


if __name__ == "__main__":
    check(sys.argv[1])
    if "--colour" in sys.argv:
        compare_colour(sys.argv[1],sys.argv[sys.argv.index("--colour")+1])
    if "--relief" in sys.argv:
        check_cheek_relief(sys.argv[1],sys.argv[sys.argv.index("--relief")+1])
    if "--compare" in sys.argv:
        other = sys.argv[sys.argv.index("--compare")+1]
        with ZipFile(sys.argv[1]) as left, ZipFile(other) as right:
            maps = [n for n in left.namelist() if n.endswith(("-skin-normal.png","-skin-roughness.png"))]
            assert len(maps)==28
            if "--colour" in sys.argv:
                maps += [n for n in left.namelist() if n.endswith("-skin-colour.png")]
                assert len(maps)==42
            for name in maps:
                assert left.read(name)==right.read(Path(other).stem+"/"+name.split("/",1)[1]),name
            print(len(maps),"matching skin maps in both packs")

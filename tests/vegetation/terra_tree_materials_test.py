"""Check procedural metric foliage and bark against the native Arbor registry."""
import argparse
from pathlib import Path
import re
import sys
import tempfile

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/"tools/renderbench"))
from terra_tree_materials import TREE_PROFILES, build_terra_tree_materials, leaf_half_width


def check(out):
    from terra_apple_geometry import native_tree, oak_neighbours, oak_contacts, separate_oak_blades
    source = native_tree("oak")[4]
    pairs = oak_neighbours(source)
    resolved = separate_oak_blades(source)
    assert np.array_equal(source["base"], resolved["base"])
    assert np.array_equal(source["id"], resolved["id"])
    assert not len(oak_contacts(resolved, *pairs)[0])
    registry = (ROOT/"engine/world/TerraWeaveTreePresets.h").read_text()
    entries = re.findall(r'add\(\d+,"(\w+)",CrownShape::\w+,[^;]*?"(\w+_bark)","(\w+_leaves)"',registry)
    assert [(s,p.bark,p.foliage) for s,p in TREE_PROFILES.items()] == entries
    for species,p in TREE_PROFILES.items():
        widths = leaf_half_width(species,np.linspace(0,1,1001))
        assert np.min(widths)>=0 and .36<np.max(widths)<.55
        assert widths[0]<1e-6 and widths[-1]<1e-6
        uris=[]
        def tex(uri):
            assert (out/uri).is_file()
            if uri not in uris:
                uris.append(uri)
            return {"index":uris.index(uri)}
        materials=build_terra_tree_materials(out,tex,species)
        assert len(materials)==4
        def read(ref):
            with Image.open(out/uris[ref["index"]]) as img:
                return np.array(img,dtype=float)/255
        colors=[]
        for i,m in enumerate(materials):
            assert m["doubleSided"] is False and m["alphaMode"]=="OPAQUE"
            macro=m["extras"]["aiverseMacro"]
            tile=macro["tileMetres"]
            assert np.allclose(tile,([p.width,p.length+p.petiole] if i else [.24,.36]))
            h=read(macro["heightTexture"])
            n=read(m["normalTexture"])*2-1
            assert h.shape==((512,512) if i else (2048,2048)) and np.ptp(h)>.05
            z=(2*h-1)*macro["maxDisplacementMetres"]
            slopes=[(np.roll(z,1,k)-np.roll(z,-1,k))*h.shape[k]/(2*s) for k,s in [(1,tile[0]),(0,tile[1])]]
            expected=np.stack((*slopes,np.ones_like(z)),axis=-1)
            expected/=np.linalg.norm(expected,axis=-1,keepdims=True)
            assert np.max(np.abs(expected-n))<.0041,(species,i)
            if i:
                thin=m["extras"]["aiverseSubsurface"]
                assert thin["mode"]=="thin" and np.ptp(read(thin["thicknessTexture"]))>.09
                colors.append(read(m["pbrMetallicRoughness"]["baseColorTexture"]))
                if species=="oak":
                    thickness=read(thin["thicknessTexture"])
                    assert thickness[100:355,255:257].mean() > .9
                    # Check the secondary network away from midrib and edges.
                    for part in (np.s_[140:380,152:230],np.s_[140:380,282:360]):
                        vascular=thickness[part]>.50
                        tissue=thickness[part]<.27
                        assert .035 < vascular.mean() < .22 and tissue.mean()>.35
                        assert z[part][vascular].mean()>z[part][tissue].mean()+.000030
                        red=colors[-1][part][...,0]
                        assert .005 < red[vascular].mean()-red[tissue].mean() < .035
        assert all(np.mean(np.abs(a-b))>.003 for a,b in zip(colors,colors[1:]))
        print(species,"4 registered charts",flush=True)


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--out",type=Path)
    args=parser.parse_args()
    if args.out:
        args.out.mkdir(parents=True,exist_ok=True)
        check(args.out)
    else:
        with tempfile.TemporaryDirectory() as out:
            check(Path(out))

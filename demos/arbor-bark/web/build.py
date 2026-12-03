"""Export a common crop of the authored Arbor apple PBR textures and physical scale."""
import argparse
import json
from pathlib import Path
from PIL import Image

def build(source, out):
    material_scene=json.loads(source.read_text())
    mat=next(m for m in material_scene["materials"] if m["name"]=="Terra apple bark")
    macro=mat["extras"]["aiverseMacro"]
    out.mkdir(parents=True,exist_ok=True)
    for name,ref in (("albedo",mat["pbrMetallicRoughness"]["baseColorTexture"]),
                     ("normal",mat["normalTexture"]),("height",macro["heightTexture"])):
        tex=material_scene["textures"][ref["index"]]
        path=source.parent/material_scene["images"][tex["source"]]["uri"]
        with Image.open(path) as im:
            w,h=im.size
            im.crop((3*w//8,3*h//8,4*w//8,4*h//8)).save(out/(name+".png"),optimize=True)
    params={"widthMm":macro["tileMetres"][0]*125,"heightMm":macro["tileMetres"][1]*125,
            "heightBoundMm":1000*macro["maxDisplacementMetres"]}
    (out/"surface.json").write_text(json.dumps(params,sort_keys=True)+"\n")
    for name in ("index.html","viewer.js"):
        (out/name).write_bytes((Path(__file__).parent/name).read_text().encode())

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("scene",type=Path);p.add_argument("output",type=Path)
    args=p.parse_args();build(args.scene,args.output)

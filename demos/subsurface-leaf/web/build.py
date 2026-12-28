"""Build the WebGL sample with the native birch authoring and optical shader."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / "tools/renderbench"))
from terra_tree_materials import TREE_PROFILES, build_terra_tree_materials, leaf_half_width


def build(out):
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=out.parent) as tmp:
        tmp = Path(tmp)
        textures = []
        def register(uri):
            textures.append(tmp / uri)
            return {"index": len(textures)-1}
        _, leaf, _, _ = build_terra_tree_materials(tmp, register, "birch")
        profile = TREE_PROFILES["birch"]
        paint = leaf["pbrMetallicRoughness"]["baseColorTexture"]["index"]
        with Image.open(textures[paint]) as pigment:
            size = pigment.width
            u, v = np.meshgrid((np.arange(size)+.5)/size, (np.arange(size)+.5)/size)
            blade = leaf_half_width("birch", (v-profile.collar_v)/(1-profile.collar_v))
            width = np.where(v<profile.collar_v, .009, np.maximum(blade,.008*(1-v)))
            pigment.putalpha(Image.fromarray(np.uint8(abs(u-.5)<width)*255))
            pigment.save(out/"pigment.png")
        sss = leaf["extras"]["aiverseSubsurface"].copy()
        thickness = sss.pop("thicknessTexture")["index"]
        shutil.copyfile(textures[thickness], out/"thickness.png")
        shutil.copyfile(textures[leaf["normalTexture"]["index"]], out/"normal.png")
        (tmp/"leaf.json").write_text(json.dumps(sss))
        subprocess.run(["cc","-std=gnu11","-O1","-fwrapv","-ffp-contract=off","-fno-strict-aliasing","-w","-c",
                        ROOT/"engine/fledge/generated/nemi_fdg.c","-o",tmp/"nemi_fdg.o"],check=True)
        subprocess.run(["c++","-std=c++20","-I",ROOT,HERE/"export.cpp",
                        ROOT/"engine/render/Subsurface.cpp",tmp/"nemi_fdg.o",
                        ROOT/"engine/data/Json.cpp",ROOT/"engine/core/Fixed.cpp",
                        "-lpthread","-lm","-o",tmp/"export"],check=True)
        subprocess.run([tmp/"export", tmp/"leaf.json", out/"leaf.frag"], check=True)
    for name in ("index.html","viewer.js"):
        (out/name).write_bytes((HERE/name).read_text().encode())


if __name__ == "__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out",type=Path)
    build(parser.parse_args().out.resolve())

#!/usr/bin/env python3
"""Render and check the trail's 50% coverage against its real material endpoints."""
import argparse
import json
import os
from pathlib import Path
import subprocess

import numpy as np
from PIL import Image


def read(path):
    return json.loads(path.read_text())


def capture(binary, scene, output, variant):
    folder=output/variant
    folder.mkdir(parents=True,exist_ok=True)
    for asset in ("textures","scene.bin","wind-rig.json","scene.gltf.batching.json"):
        link=folder/asset
        if not link.exists():
            link.symlink_to(scene/asset,target_is_directory=(scene/asset).is_dir())
        if link.resolve()!=(scene/asset).resolve():
            raise ValueError(f"{link} points to a different source scene")
    model=read(scene/"scene.gltf")
    mats=model["materials"]
    mixed=next(i for i,mat in enumerate(mats) if "aiverseMacroParticleMix" in mat.get("extras",{}))
    if variant!="mixture":
        soil=mats[mixed]["extras"]["aiverseMacroParticleMix"]["material"]
        quartz=next(i for i,mat in enumerate(mats)
                    if i!=mixed and mat.get("extras",{}).get("aiverseMacro")==mats[mixed]["extras"]["aiverseMacro"]
                    and mat.get("pbrMetallicRoughness")==mats[mixed].get("pbrMetallicRoughness"))
        mats[mixed]=dict(mats[soil if variant=="pure-soil" else quartz],name=mats[mixed]["name"])
    (folder/"scene.gltf").write_text(json.dumps(model))
    manifest=read(scene/"asset-manifest.json")
    sections=manifest["trailSections"]
    z=.10
    edge=np.interp(z,[row["z"] for row in sections],[row["right"] for row in sections])
    x=edge-.5*manifest["featherMetres"]
    recipe=read(scene/"scene.json")
    recipe["cameras"]=[dict(name="close_half_particle_coverage",eye=[x,.012,z+.003],
                            target=[x,0,z],fovYDegrees=38,near=.000045)]
    (folder/"view.json").write_text(json.dumps(recipe))
    env=dict(os.environ,AIVERSE_BACKGROUND="1",AIVERSE_MODEL_SSR="0",AIVERSE_REFLECTION_PROBES="0",
             AIVERSE_PRISMA_TEMPORAL="0",AIVERSE_PRISMA_AUTO_EXPOSURE="0",
             AIVERSE_PRISMA_UPSCALE="0",AIVERSE_PRISMA_ADAPTIVE="0",
             AIVERSE_MACRO_TEMPORAL_RECEIVERS="0",AIVERSE_MACRO_LOCAL_TILES="0")
    with (folder/"render.log").open("w") as log:
        subprocess.run([binary,"--scene",folder/"view.json","--profile","hdr","--camera","0","--warmup","60",
                        "--samples","30","--freeze-time","0","--output",folder/"report.json",
                        "--capture",folder/"frame.ppm"],env=env,stdout=log,stderr=log,check=True)
    report=read(folder/"report.json")
    if not report.get("complete") or report.get("error") or len(report["frames"])!=30:
        raise ValueError(f"{variant}: native capture incomplete")
    with Image.open(folder/"frame.ppm") as frame:
        # Keep the central focused chart and exclude the shallow far edge.
        width,height=frame.size
        return np.asarray(frame.crop((width//4,height//4,3*width//4,3*height//4)),dtype=np.float32)


def compare(sand,soil,mix):
    delta=soil-sand
    squared=np.sum(delta*delta,axis=2)
    separated=squared>32**2
    if separated.mean()<.5:
        raise ValueError("the two physical endpoint controls are insufficiently different")
    # Signed position along each pixel's actual soil-minus-quartz colour range.
    # A uniform cross-fade is near 0.5. Resolved particles reach both endpoints.
    t=np.sum((mix-sand)*delta,axis=2)/np.maximum(squared,1.)
    quartz_fraction=float(np.mean(t[separated]<.2))
    soil_fraction=float(np.mean(t[separated]>.8))
    # Coherent clusters should be substantially more alike at 1 pixel than at
    # a quarter of the chart. Independent per-pixel noise fails this comparison.
    labels=t>=.5
    def disagreement(offset):
        valid=separated[:,offset:]&separated[:,:-offset]
        return float(np.mean((labels[:,offset:]!=labels[:,:-offset])[valid]))
    adjacent=disagreement(1)
    distant=disagreement(labels.shape[1]//4)
    result=dict(quartzFraction=quartz_fraction,soilFraction=soil_fraction,
                adjacentDisagreement=adjacent,distantDisagreement=distant)
    if min(quartz_fraction,soil_fraction)<.1 or distant<=.12 or adjacent>.5*distant:
        raise ValueError(f"unresolved, uniform or missing particle endpoint: {result}")
    return result


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary",type=Path)
    parser.add_argument("scene",type=Path)
    parser.add_argument("output",type=Path)
    args=parser.parse_args()
    frames=[capture(args.binary.resolve(),args.scene.resolve(),args.output.resolve(),variant)
            for variant in ("pure-sand","pure-soil","mixture")]
    metrics=compare(*frames)
    (args.output/"measurements.json").write_text(json.dumps(metrics,indent=2)+"\n")
    print("Shoulder particle controls passed",metrics)

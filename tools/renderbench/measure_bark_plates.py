"""Capture the same tip and route on Mac, including a same-texture MACRO 2 control."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess

import numpy as np
from PIL import Image

from verify_bark_mobile import verify_assets


def read(path):
    return json.loads(path.read_bytes())


def capped_scene(scene):
    recipe = read(scene / "after.json")
    for name in ("vine", "moss"):
        old = name+"-mobile.gltf"
        new = name+"-cap2.gltf"
        doc = read(scene / old)
        doc["materials"][0]["extras"]["aiverseMacro"]["maxDetail"] = 2
        (scene / new).write_text(json.dumps(doc))
        shutil.copy(scene / (old+".batching.json"), scene / (new+".batching.json"))
    recipe["model"] = "moss-cap2.gltf"
    recipe["models"][0]["path"] = "vine-cap2.gltf"
    (scene / "cap2.json").write_text(json.dumps(recipe))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("before", "after", "bench", "output"):
        parser.add_argument(key, type=Path)
    a = parser.parse_args()
    output = a.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    for recipe in ("after.json", "route.json"):
        assert read(a.before / recipe) == read(a.after / recipe)
    verify_assets(a.after)
    capped_scene(a.after)
    cases = [("before","tip"), ("after","tip"), ("cap2","tip")]
    for run in range(1,4):
        for variant in (("after","before") if run == 2 else ("before","after")):
            cases.append((variant,str(run)))
    tours = {"before": [], "after": []}
    pose = {}
    reference = None
    samples = []
    for variant, label in cases:
        key = variant+"-"+label
        fixed = label == "tip"
        extra = ["--capture", str(output/(key+".ppm"))] if fixed else ["--benchmark-tour","--tour","route.json"]
        command = [str(a.bench.resolve()), "--scene", "cap2.json" if variant=="cap2" else "after.json",
                   "--profile","hdr","--warmup","30","--samples","120","--camera","2" if fixed else "0",
                   "--output",str(output/(key+".json")), *extra]
        with (output/(key+".log")).open("w") as log:
            subprocess.run(command, cwd=a.before if variant=="before" else a.after,
                           stdout=log, stderr=subprocess.STDOUT, check=True, timeout=180)
        report = read(output/(key+".json"))
        frames = report["frames"]
        assert report["complete"] and not report["assetWarnings"] and len(frames)==120
        assert all(f["gpuMs"] and f["gpuMs"]>0 and f["rigidHeroTriangles"]<=90000 for f in frames)
        assert sum("submissionIntervalMs" in f for f in frames)==119
        if fixed:
            pose[variant] = frames[60]["macroDetailDraws"]
            assert (pose[variant][3]>0) == (variant!="cap2")
        else:
            signature = [(f["tourEye"], f["cameraModelTriangles"], f["sunShadowModelTriangles"]) for f in frames]
            if reference is None:
                reference = signature
            assert signature == reference
            tours[variant].extend(frames)
        fields = ["cpuFrameMs","gpuMs","submissionIntervalMs","cameraModelTriangles","sunShadowModelTriangles","macroDetailDraws","tourEye"]
        samples.append(dict(run=key,frames=[{k:f[k] for k in fields if k in f} for f in frames]))
    metrics = {}
    for variant, frames in tours.items():
        metrics[variant] = {}
        for k in ("cpuFrameMs","gpuMs","submissionIntervalMs","cameraModelTriangles","sunShadowModelTriangles"):
            values = np.array([f[k] for f in frames if k in f])
            metrics[variant][k] = dict(median=float(np.median(values)),p95=float(np.percentile(values,95)),
                    maximum=float(values.max()),overBudget=int((values>16.7).sum()) if k.endswith("Ms") else None)
    img = lambda v: np.asarray(Image.open(output/(v+"-tip.ppm")),dtype=float)
    assert np.abs(img("cap2")-img("after")).mean() > .1
    summary = dict(device=report["device"],resolution=[report["scene"][k] for k in ("width","height")],
                   route=metrics,tipDetailDraws=pose)
    (output/"frames.json").write_text(json.dumps(samples,separators=(",",":"))+"\n")
    (output/"summary.json").write_text(json.dumps(summary,indent=2)+"\n")
    print(json.dumps(summary,indent=2))


if __name__ == "__main__":
    main()

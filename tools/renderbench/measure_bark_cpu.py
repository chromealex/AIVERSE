"""Compare direct, instanced and CPU-authored MDI submissions on the same bark tour."""
import argparse
import gzip
import json
import os
from pathlib import Path
import subprocess

import numpy as np


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("scene", "baseline", "updated", "output"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    scene, output = args.scene.resolve(), args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    base = json.loads((scene / "after.json").read_bytes())
    # One moss model plus 1, 15 or 63 instances of the shared flowering branch.
    sites = sorted(((x,z) for x in range(-5,6) for z in range(-5,6)),
                   key=lambda pt: pt[0]**2 + pt[1]**2)
    modes = ("direct", "instanced", "mdi")
    fields = ("cpuFrameMs","gpuMs","submissionIntervalMs","drawCalls","instancedModelDraws",
              "mdiSubmissions","mdiCommands","cameraModelTriangles","sunShadowModelTriangles")
    summary, samples = {}, {}
    for count in (2,16,64):
        reference = None
        series = {mode: [] for mode in modes}
        for repeat in range(3):
            for mode in modes[repeat:]+modes[:repeat]:
                recipe = json.loads(json.dumps(base))
                recipe["modelOptimization"].update(instancing=mode!="direct",multiDraw=mode=="mdi")
                if count>2:
                    recipe["models"][0]["instances"] = [
                        dict(translation=[.09+x*.19,.025,-.08+z*.22]) for x,z in sites[:count-1]]
                # Keep the recipe next to the original relative glTF and texture paths.
                stem = f"cpu-{count}-{mode}-{repeat}"
                path = scene / (stem+".json")
                path.write_text(json.dumps(recipe))
                binary = args.baseline if mode=="direct" else args.updated
                env = dict(os.environ, AIVERSE_METAL_CPU_MDI="1" if mode=="mdi" else "0")
                with (output/(stem+".log")).open("w") as log:
                    subprocess.run([str(binary.resolve()),"--scene",path.name,"--profile","hdr",
                        "--warmup","30","--samples","120","--camera","0","--benchmark-tour",
                        "--tour","route.json","--output",str(output/(stem+".json"))],
                        cwd=scene,env=env,stdout=log,stderr=subprocess.STDOUT,check=True,timeout=240)
                report=json.loads((output/(stem+".json")).read_bytes())
                frames=report["frames"]
                assert report["complete"] and not report["assetWarnings"] and len(frames)==120
                assert all(f["gpuMs"]>0 and f["rigidHeroTriangles"]<=90000 for f in frames)
                signature=[(f["tourEye"], f["cameraModelTriangles"],f["sunShadowModelTriangles"],
                            f["cameraLodNodes"],f["rigidHeroTriangles"]) for f in frames]
                if reference is None:
                    reference=signature
                assert signature==reference,stem
                assert max(f["macroDetailDraws"][3] for f in frames)>0
                assert frames[0]["macroDetailDraws"][3]==frames[-1]["macroDetailDraws"][3]==0
                rows=[{k:f[k] for k in (*fields,"macroDetailDraws") if k in f} for f in frames]
                series[mode].extend(rows)
                samples[stem]=rows
        summary[str(count)]={}
        for mode,rows in series.items():
            metrics={}
            for key in fields:
                values=[row[key] for row in rows if key in row]
                if values:
                    metrics[key]=dict(median=float(np.median(values)),p95=float(np.percentile(values,95)),
                                      maximum=float(max(values)))
            summary[str(count)][mode]=metrics
    (output/"frames.json.gz").write_bytes(gzip.compress(json.dumps(samples,separators=(",",":")).encode(),mtime=0))
    (output/"summary.json").write_text(json.dumps(summary,indent=2)+"\n")
    print(json.dumps(summary,indent=2))


if __name__=="__main__":
    main()

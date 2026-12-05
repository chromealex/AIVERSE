#!/usr/bin/env python3
"""Native renderbench acceptance for a deterministic Full -> Reduced -> Full transition.

Timing is measured by renderbench; forced tier sequence is NOT adaptive FPS evidence.
--mode dual requests the real dual path; --require-dual fails if no dual frame was encoded.
"""
import argparse
import base64
import json
import math
import os
from pathlib import Path
import re
import statistics
import struct
import subprocess
import sys


def require(condition, message):
    if not condition:
        raise ValueError(message)


def ppm(path):
    with path.open("rb") as f:
        require(f.readline().strip() == b"P6", str(path))
        w, h = map(int, f.readline().split())
        require(int(f.readline()) == 255, str(path))
        data = f.read()
    require(w > 0 and h > 0 and len(data) == w*h*3, str(path))
    return w, h, data


def mae(a, b):
    require(a[:2] == b[:2], "capture dimensions changed")
    return sum(abs(x-y) for x, y in zip(a[2], b[2])) / len(a[2])


def expected(sample):
    if sample < 4 or sample >= 32:
        return 0, 2, 1., True
    down = sample < 20
    step = sample - (3 if down else 19)
    step = min(12, step)
    divisor = (2 if down else 3) if step < 6 else (3 if down else 2)
    u = abs(6-step)/6
    return (2 if down else 0), divisor, u*u*(3-2*u), step == 12


def audit(rows, w, h, mode, require_dual=False, require_all_dual=False):
    require(len(rows) >= 36, "missing measured frames")
    captures = []
    dual = 0
    dual_direction = {"down": 0, "up": 0}
    requested_direction = {"down": 0, "up": 0}
    by_tier = {}
    for i, row in enumerate(rows):
        tier, div, weight, settled = expected(i)
        require(row["sample"] == i and row["nereidGovernorValidationForced"] is True, "not a deterministic validation row")
        require(row["nereidGovernorEvidenceSubmitted"] is False, "forced capture trained adaptive governor")
        require(row["nereidGovernorTier"] == tier and row["nereidGovernorSettled"] is settled, f"tier/settled at {i}")
        require(row["nereidGovernorReflectionDivisor"] == div, f"requested divisor at {i}")
        require(abs(row["nereidGovernorReflectionWeight"]-weight) < 2e-6, f"fade at {i}")
        require(row["nereidReflectionEncoded"] is True and not row["nereidReflectionPromoted"], f"reflection failed at {i}")
        require(row["nereidGovernorReflectionActualWidth"] == max(w//div,16) and
                row["nereidGovernorReflectionActualHeight"] == max(h//div,16), f"actual RTT at {i}")
        require(row["nereidWaterDraws"] > 0 and row["nereidOceanFollowResidents"] == 1, f"missing ocean at {i}")
        require(row["nereidOceanFollowMeshUploads"] == 0, f"unexpected ocean rebuild at {i}")
        active = (4 <= i < 15 or 20 <= i < 31)
        requested = mode == "dual" and active
        require(row["nereidReflectionDualRequested"] is requested, f"dual request at {i}")
        encoded = row["nereidReflectionDualEncoded"]
        require(type(encoded) is bool and (not encoded or requested), f"dual admission at {i}")
        if requested:
            requested_direction["down" if i < 20 else "up"] += 1
        require(not require_all_dual or not requested or encoded, f"required dual frame fell back at {i}")
        if encoded:
            dual += 1
            dual_direction["down" if i < 20 else "up"] += 1
            other = 3 if div == 2 else 2
            require(row["nereidReflectionSecondaryWidth"] == max(w//other,16) and
                    row["nereidReflectionSecondaryHeight"] == max(h//other,16), f"secondary RTT at {i}")
            pair_bytes = (max(w//div,16)*max(h//div,16) +
                          max(w//other,16)*max(h//other,16))*16
            require(row["nereidReflectionDualPairBytes"] == pair_bytes <= 16*1024*1024, f"pair budget at {i}")
        else:
            require(row["nereidReflectionDualPairBytes"] == 0 and
                    row["nereidReflectionSecondaryWidth"] == 0 and row["nereidReflectionSecondaryHeight"] == 0,
                    f"stale secondary telemetry at {i}")
        if "nereidValidationCaptureIndex" in row:
            captures.append((row["nereidValidationCaptureIndex"], i))
        if settled:
            by_tier.setdefault(tier, []).append(row)
    require(captures == [(i,i) for i in range(36)], "full cycle capture/sample identity incomplete")
    require(not (require_dual or require_all_dual) or all(n > 0 for n in dual_direction.values()), "dual route absent in one transition direction")
    require(not require_all_dual or (mode == "dual" and dual_direction == requested_direction == {"down": 11, "up": 11}),
            "strict dual cycle must encode all 22 requested frames")
    def metric(group, key):
        values = [r.get(key) for r in group]
        if not all(type(v) in (float,int) and math.isfinite(v) and v > 0 for v in values):
            return None
        return statistics.median(values)
    timings = {str(t): {"settledFrames": len(g), "cpuP50Ms": metric(g,"cpuFrameMs"),
                       "gpuP50Ms": metric(g,"gpuMs")} for t,g in by_tier.items()}
    return captures, {"dualFrames": dual, "dualFramesByDirection": dual_direction,
                      "dualRequestedByDirection": requested_direction, "settledTiming": timings}


def audit_adaptive(rows):
    require(len(rows) >= 36, "missing live benchmark rows")
    submitted = 0
    for i, row in enumerate(rows):
        require(row["sample"] == i and row["nereidGovernorValidationForced"] is False,
                "live run is not an ordinary benchmark")
        require(row["nereidGovernorFrameOwner"] in ("platform", "local"), "unrecognized frame owner")
        require(row["nereidGovernorFps"] == 60 and row["nereidWaterDraws"] > 0, "inactive live governor fixture")
        evidence = row["nereidGovernorEvidenceSubmitted"]
        require(type(evidence) is bool, "missing evidence telemetry")
        require(not evidence or row["nereidGovernorSettled"], "unsettled budget trained governor")
        if evidence:
            require(math.isfinite(row["cpuFrameMs"]) and row["cpuFrameMs"] > 0, "invalid CPU evidence")
            submitted += 1
    require(submitted > 0, "ordinary native host submitted no governor evidence")
    return {"submittedFrames": submitted, "measuredFrames": len(rows),
            "tiers": sorted({r["nereidGovernorTier"] for r in rows})}


def self_test():
    rows = []
    for i in range(36):
        tier, div, weight, settled = expected(i)
        row = dict(sample=i, nereidGovernorValidationForced=True, nereidGovernorEvidenceSubmitted=False, nereidGovernorTier=tier,
                   nereidGovernorSettled=settled, nereidGovernorReflectionDivisor=div,
                   nereidGovernorReflectionWeight=weight, nereidReflectionEncoded=True,
                   nereidReflectionPromoted=False, nereidGovernorReflectionActualWidth=max(320//div,16),
                   nereidGovernorReflectionActualHeight=max(180//div,16), nereidWaterDraws=5,
                   nereidOceanFollowResidents=1, nereidOceanFollowMeshUploads=0,
                   nereidReflectionDualRequested=False, nereidReflectionDualEncoded=False,
                   nereidReflectionDualPairBytes=0,nereidReflectionSecondaryWidth=0,
                   nereidReflectionSecondaryHeight=0,cpuFrameMs=2.,gpuMs=None)
        row["nereidValidationCaptureIndex"] = i
        rows.append(row)
    _, result = audit(rows,320,180,"fade")
    require(result["settledTiming"]["0"]["gpuP50Ms"] is None,"missing GPU time not fabricated")
    for sample in (9,25,35):
        bad=[dict(r) for r in rows]
        bad[sample].pop("nereidValidationCaptureIndex")
        try:
            audit(bad,320,180,"fade")
        except ValueError:
            pass
        else:
            raise AssertionError("missing cycle capture must fail")
    wrong=[dict(r) for r in rows]
    wrong[25]["nereidValidationCaptureIndex"]=24
    try:
        audit(wrong,320,180,"fade")
    except ValueError:
        pass
    else:
        raise AssertionError("mislabelled capture must fail")
    for field, value in [("nereidReflectionEncoded",False),("nereidGovernorReflectionActualWidth",0),
                         ("nereidOceanFollowMeshUploads",1),("nereidReflectionDualEncoded",True)]:
        bad = [dict(r) for r in rows]
        bad[9][field] = value
        try:
            audit(bad,320,180,"fade")
        except ValueError:
            pass
        else:
            raise AssertionError(field)
    require(mae((1,1,b"\x00\x10\x20"),(1,1,b"\x03\x13\x23")) == 3., "image difference")
    live = [dict(r, nereidGovernorValidationForced=False, nereidGovernorFps=60,
                 nereidGovernorFrameOwner="platform", nereidGovernorEvidenceSubmitted=r["nereidGovernorSettled"])
            for r in rows]
    require(audit_adaptive(live)["submittedFrames"] > 0, "live evidence accepted")
    try:
        audit_adaptive([dict(r,nereidGovernorEvidenceSubmitted=False) for r in live])
    except ValueError:
        pass
    else:
        raise AssertionError("no evidence must fail")
    dual_rows = [dict(r) for r in rows]
    for i, row in enumerate(dual_rows):
        if 4 <= i < 15 or 20 <= i < 31:
            div = row["nereidGovernorReflectionDivisor"]
            other = 3 if div == 2 else 2
            row.update(nereidReflectionDualRequested=True, nereidReflectionDualEncoded=True,
                       nereidReflectionSecondaryWidth=320//other, nereidReflectionSecondaryHeight=180//other,
                       nereidReflectionDualPairBytes=16*((320//div)*(180//div)+(320//other)*(180//other)))
    require(audit(dual_rows,320,180,"dual",require_all_dual=True)[1]["dualFrames"] == 22,
            "all requested dual frames")
    fallback = [dict(r) for r in dual_rows]
    fallback[9].update(nereidReflectionDualEncoded=False, nereidReflectionSecondaryWidth=0,
                       nereidReflectionSecondaryHeight=0, nereidReflectionDualPairBytes=0)
    require(audit(fallback,320,180,"dual",require_dual=True)[1]["dualFrames"] == 21,
            "ordinary dual gate allows an explicit fallback")
    try:
        audit(fallback,320,180,"dual",require_all_dual=True)
    except ValueError:
        pass
    else:
        raise AssertionError("strict dual gate must reject fallback")
    wrong_budget = [dict(r) for r in dual_rows]
    wrong_budget[9]["nereidReflectionDualPairBytes"] -= 16
    try:
        audit(wrong_budget,320,180,"dual",require_all_dual=True)
    except ValueError:
        pass
    else:
        raise AssertionError("incorrect pair memory estimate must fail")
    print("PASS governor transition, strict dual cycle and live-evidence audit (synthetic rows only)")


def fixture(out):
    # Closed opaque box above the water, plus a point light to enable planar reflection.
    verts = [-3,1,-12, 3,1,-12, 3,7,-12, -3,7,-12,
             -3,1,-6, 3,1,-6, 3,7,-6, -3,7,-6]
    indices = [0,2,1,0,3,2,4,5,6,4,6,7,0,4,7,0,7,3,
               1,2,6,1,6,5,3,7,6,3,6,2,0,1,5,0,5,4]
    raw = struct.pack("<24f36H",*verts,*indices)
    gltf = dict(asset={"version":"2.0"},scene=0,scenes=[{"nodes":[0]}],
        nodes=[{"mesh":0}],meshes=[{"primitives":[{"attributes":{"POSITION":0},"indices":1,"material":0}]}],
        materials=[{"pbrMetallicRoughness":{"baseColorFactor":[.9,.2,.08,1.],"metallicFactor":0.,"roughnessFactor":.7}}],
        buffers=[{"byteLength":len(raw),"uri":"data:application/octet-stream;base64,"+base64.b64encode(raw).decode()}],
        bufferViews=[{"buffer":0,"byteLength":96},{"buffer":0,"byteOffset":96,"byteLength":72}],
        accessors=[{"bufferView":0,"componentType":5126,"count":8,"type":"VEC3","min":[-3,1,-12],"max":[3,7,-6]},
                   {"bufferView":1,"componentType":5123,"count":36,"type":"SCALAR"}])
    model = out/"reflector.gltf"
    model.write_text(json.dumps(gltf))
    scene = dict(model=str(model),width=320,height=180,near=.2,far=1200,
        cameras=[{"name":"reflection","eye":[0,5,12],"target":[0,1,-12],"fovYDegrees":60}],
        sunDirection=[-.5,.7,-.4],sunColor=[1,1,1],sunIntensity=1,
        skyColor=[.55,.65,.8],groundColor=[.1,.1,.1],fogDensity=0,
        clearColor=[.55,.65,.8],pointLights=[{"position":[3,8,-4],"color":[1,.8,.6],"radius":25,"intensity":3}],
        nereidOceanFollowCamera=True,nereidReflectionDualMaxMiB=16,
        nereidWater={"surfaces":[{"id":1,"kind":"ocean","shape":"infinite","surfaceY":0,"bottomY":-100,
            "oceanLod":"rings","oceanPatchRadius":512,"oceanInnerCell":4,"oceanInnerCells":8,"rippleTileGrid":2,
            "lod":"medium","style":{"deepColor":[.03,.15,.25],"opacity":.85}}]})
    path = out/"scene.json"
    path.write_text(json.dumps(scene))
    return path


def main():
    if sys.argv[1:] == ["--self-test"]:
        self_test()
        return
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("binary",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("--mode",choices=("fade","dual"),default="fade")
    p.add_argument("--require-dual",action="store_true")
    p.add_argument("--require-all-dual",action="store_true",help="require all 22 actual dual reflection frames")
    args = p.parse_args()
    require(not (args.require_dual or args.require_all_dual) or args.mode=="dual","dual acceptance flags need --mode dual")
    out = args.output.resolve()
    out.mkdir(parents=True,exist_ok=True)
    sequence = out/"sequence"
    sequence.mkdir(exist_ok=True)
    for old in sequence.glob("*.ppm"):
        old.unlink()
    scene = fixture(out)
    env = dict(os.environ)
    env.pop("AIVERSE_NEREID_DIAGNOSTIC",None)
    env.pop("AIVERSE_BENCH_QUICK",None)
    for key in ("AIVERSE_NEREID_WAVE_LOD","AIVERSE_NEREID_OPTICS_LOD","AIVERSE_NEREID_RIPPLE_ATLAS"):
        env[key]="0"
    report = out/"report.json"
    final = out/"final.ppm"
    log = out/"render.log"
    for old in (report,final):
        old.unlink(missing_ok=True)
    with log.open("w") as stream:
        rc = subprocess.run([str(args.binary.resolve()),"--scene",str(scene),"--output",str(report),
              "--capture",str(final),"--sequence",str(sequence),"--warmup","12","--samples","36",
              "--camera","0","--freeze-time","0","--profile","baseline",
              "--nereid-governor-validation",args.mode],env=env,stdout=stream,stderr=subprocess.STDOUT,timeout=300).returncode
    if rc!=0 or not report.is_file():
        # Preserve the platform startup error instead of masking it with a
        # later FileNotFoundError. Do not mistake exit 0 for a rendered scene.
        print(log.read_text(errors="replace")[-4000:],file=sys.stderr)
        raise ValueError(f"native renderer failed (exit={rc}, report={report.is_file()}); see render.log")
    data = json.loads(report.read_text())
    require(data.get("complete") and not data.get("error"),"incomplete native report")
    text = log.read_text()
    require("GL frame error" not in text and all(int(x)==0 for x in re.findall(r"pipelineFailures=(\d+)",text)),
            "native pipeline failure")
    endpoint = ppm(final)
    captures, result = audit(data["frames"],endpoint[0],endpoint[1],args.mode,args.require_dual,args.require_all_dual)
    images = [ppm(sequence/f"0-{i}.ppm") for i,_ in captures]
    endpoint_delta = mae(images[0],endpoint)
    steps = [mae(a,b) for a,b in zip(images,images[1:])]
    # Full→Reduced frames 4..15; Reduced→Full frames 20..31.
    down_steps, up_steps = steps[3:15], steps[19:31]
    settled_recovery = mae(images[0],images[31])
    result.update(mode=args.mode,captureSamples=[s for _,s in captures],
                  endpointMeanAbsRgb=endpoint_delta, maxCapturedStepMeanAbsRgb=max(steps),
                  maxDownStepMeanAbsRgb=max(down_steps),maxUpStepMeanAbsRgb=max(up_steps),
                  recoveredFrameMeanAbsRgb=settled_recovery,
                  captureChanges=[mae(images[0],im) for im in images],
                  timingCaveat="forced tiers, readback workload; not a physical FPS certification")
    (out/"transition-result.json").write_text(json.dumps(result,indent=2))
    require(endpoint_delta<=2.0 and settled_recovery<=2.0,"full-quality recovery differs from initial image")
    require(max(steps)<=12.0,"excessive captured-frame image discontinuity")
    if args.mode=="fade":
        require(max(mae(images[3],im) for im in images[4:16])>.02,"no visible downshift fade observed")
        require(max(mae(images[19],im) for im in images[20:32])>.02,"no visible recovery fade observed")
    print("PASS native NEREID governor transition",json.dumps(result))
    # Separate ordinary benchmark: no forced tier, no capture readback, no
    # manufactured timing. A fast GPU may legitimately stay at Full.
    live_scene = out/"adaptive-scene.json"
    cfg = json.loads(scene.read_text())
    cfg["nereidGovernorFps"] = 60
    cfg["nereidReflectionFade"] = True
    live_scene.write_text(json.dumps(cfg))
    live_report = out/"adaptive-report.json"
    live_report.unlink(missing_ok=True)
    live_log = out/"adaptive-render.log"
    with live_log.open("w") as stream:
        rc = subprocess.run([str(args.binary.resolve()),"--scene",str(live_scene),"--output",str(live_report),
              "--warmup","12","--samples","48","--camera","0","--freeze-time","0","--profile","baseline"],
              env=env,stdout=stream,stderr=subprocess.STDOUT,timeout=300).returncode
    require(rc==0 and live_report.is_file(), "native adaptive run failed; see adaptive-render.log")
    live = json.loads(live_report.read_text())
    require(live.get("complete") and not live.get("error"), "incomplete adaptive report")
    result["liveEvidence"] = audit_adaptive(live["frames"])
    (out/"transition-result.json").write_text(json.dumps(result,indent=2))
    print("PASS native NEREID live evidence",json.dumps(result["liveEvidence"]))


if __name__ == "__main__":
    main()

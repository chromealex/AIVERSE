"""Check paired native submissions and report frame distributions."""
import argparse
import json
import math
from pathlib import Path


def percentile(values, p):
    values = sorted(values)
    position = (len(values)-1)*p
    low = math.floor(position)
    return round(values[low]+(values[math.ceil(position)]-values[low])*(position-low), 3)


def verify(directory):
    summary = {}
    for pose in ("tour", "0", "1", "2", "3"):
        pair = {}
        for variant in (("original", "before", "after") if pose == "tour" else ("before", "after")):
            key = variant+"-"+pose
            report = json.loads((directory/(key+"-report.json")).read_bytes())
            frames = report["frames"]
            assert report["complete"] and not report["assetWarnings"] and len(frames) == 120
            assert all(math.isfinite(f["gpuMs"]) and f["gpuMs"] > 0 for f in frames)
            pair[variant] = frames
            summary[key] = {"device": report["device"], "sceneSize": [report["scene"][k] for k in ("width","height")]}
            if "drawableWidth" in report:
                summary[key]["drawableSize"] = [report[k] for k in ("drawableWidth","drawableHeight")]
            for field in ("cpuFrameMs","gpuMs","submissionIntervalMs","cameraModelTriangles",
                          "sunShadowModelTriangles","rigidHeroTriangles","rigidHeroDenials"):
                values = [f[field] for f in frames if field in f]
                if values:
                    summary[key][field] = dict(median=percentile(values,.5), p95=percentile(values,.95), maximum=max(values))
            if variant == "after":
                assert max(f["rigidHeroTriangles"] for f in frames) <= 90000
                if pose == "tour":
                    for field in ("cameraLodNodes","macroDetailDraws","rigidHeroTriangles","cameraModelTriangles"):
                        assert frames[0][field] == frames[-1][field], field
                    assert frames[0]["rigidHeroTriangles"] == 0
                    assert all(any(f["macroDetailDraws"][tier] for f in frames) for tier in (1,2,3))
                    assert any(f["rigidHeroDenials"] for f in frames)
                if pose == "2":
                    assert all(f["cameraLodNodes"][0] < sum(f["cameraLodNodes"]) for f in frames)
        if pose == "tour":
            assert [f["tourEye"] for f in pair["before"]] == [f["tourEye"] for f in pair["after"]]
        for field in ("cameraModelTriangles","sunShadowModelTriangles"):
            assert sum(f[field] for f in pair["after"]) < sum(f[field] for f in pair["before"]), (pose, field)
    return summary


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reports", type=Path, nargs="+")
    args = parser.parse_args()
    print(json.dumps({p.name: verify(p) for p in args.reports}, indent=2))

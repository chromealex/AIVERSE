"""Exercise the registered Workspace operation on an isolated synthetic project."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

exe, root = sys.argv[1:]
op = "anatomy_atlas_preview"


def calls(project, cases):
    messages = [("initialize", {"protocolVersion": "2024-11-05", "capabilities": {},
                                "clientInfo": {"name": "atlas", "version": "1"}}), ("tools/list", {})]
    messages += [("tools/call", {"name": op, "arguments": {"compact": True, **case}}) for case in cases]
    lines = [json.dumps(dict(id=i, jsonrpc="2.0", method=m, params=p)) for i, (m, p) in enumerate(messages)]
    lines.insert(1, '{"jsonrpc":"2.0","method":"notifications/initialized","params":{}}')
    run = subprocess.run([exe, "--engine", root, "--game", str(project), "--port", "0", "--no-editor"],
                         input="\n".join(lines)+"\n", text=True, capture_output=True, timeout=120, check=True)
    replies = {r["id"]: r["result"] for r in map(json.loads, run.stdout.splitlines()) if "id" in r}
    assert op in {tool["name"] for tool in replies[1]["tools"]}
    return [r["content"][0]["text"] if r.get("isError") else json.loads(r["content"][0]["text"])
            for r in [replies[i+2] for i in range(len(cases))]]


with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp)/"fixture"
    shutil.copytree(Path(root)/"tests/checksums/games/triggerlab", project)
    facility, bad_facility = calls(project, [{"hospital": {}}, {"hospital": {"document": {}}}])
    assert isinstance(bad_facility, str) and facility["route"]["reachable"]
    site = facility["document"]
    from hospital_capture import check_capture
    check_capture(calls, project, site)
    flow, lab = calls(project, [{"hospital": {"action": "flow", "tick": 6}},
                                {"hospital": {"action": "compare", "repeats": 2}}])
    assert flow["flow"]["tick"] == 6 and len(lab["lab"]["layouts"]) == 10
    assert flow["flow"]["arrivals"] == lab["lab"]["streams"][0]["arrivals"]
    for edge in site["layout"]["edges"]:
        if edge["kind"] == "lift":
            edge["closed"] = True
    blocked, walk = calls(project, [{"hospital": {"document": site}},
                                    {"hospital": {"document": site, "journey": {**site["journey"], "mode": "walk"}}}])
    assert not blocked["route"]["reachable"] and blocked["route"]["excluded"]
    assert any(leg["edge"] == "stair" for leg in walk["route"]["legs"])
    initial, invalid_case = calls(project, [{"patient": {}}, {"patient": {"document": {}}}])
    assert isinstance(invalid_case, str) and initial["known"] == [] and len(initial["pulse"]["rows"]) == 81
    answer, = calls(project, [{"patient": {"document": initial["document"], "choose": 0}}])
    assert answer["trust"] == 60 and len(answer["known"]) == 1 and answer["visits"][-1]["tick"] == 39
    replay, = calls(project, [{"patient": {"document": answer["document"]}}])
    assert replay == answer
    soft, invalid_soft = calls(project, [{"softBody": {"compact": True}}, {"softBody": {"document": {}}}])
    assert soft["tetrahedra"] == 384 and len(soft["frames"]) == 120 and "points" not in soft["frames"][0]
    assert isinstance(invalid_soft, str) and "version 1" in invalid_soft
    rehab, invalid_rehab = calls(project, [{"rehab": {}}, {"rehab": {"workbook": {}}}])
    assert rehab["durationRatio"] == 2 and rehab["rmsMm"] < .01 and rehab["outcome"] == "Complete"
    assert isinstance(invalid_rehab, str) and "workbook" in invalid_rehab
    rehab["workbook"]["history"][1]["notes"].append({"tick": 20, "text": "Review"})
    restored, = calls(project, [{"rehab": {"workbook": rehab["workbook"]}}])
    assert restored["frames"] == rehab["frames"] and restored["workbook"] == rehab["workbook"]
    motion, bad = calls(project, [{"motion": {"render": False}}, {"motion": {"session": {}}}])
    assert len(motion["frames"]) == 81 and motion["streams"][1]["offsetUs"] == -25000
    assert "supportN" not in motion["frames"][54] and "supportN" in motion["frames"][59]
    assert isinstance(bad, str) and "version 1" in bad
    doc = {"version": 1, "language": "ru", "selected": "heart", "hiddenLayers": ["organ"]}
    steps = ["heart", "aorta", "lung.L"]
    intro, posed, passed, invalid, bad_time = calls(project, [
        {"document": doc, "query": "СЕРДЦЕ"},
        {"document": {**doc, "ms": 800, "arm": 90, "isolate": True}, "model": True},
        {"document": {**doc, "progress": {"lesson": "chest", "studied": steps, "answers": steps[:2]}},
         "submit": "lung.L", "render": False},
        {"document": {**doc, "progress": {"answers": steps}}, "render": False},
        {"document": {**doc, "ms": 9000}}])
    assert intro["structures"][0]["name"] == "Сердце" and len(intro["layers"]) == 9
    assert next(p for p in intro["frame"]["parts"] if p["node"] == "heart")["alpha"] == 0
    assert [p["node"] for p in posed["frame"]["parts"] if p["alpha"]] == ["heart"]
    assert posed["model"]["graph"]["output"] == "pose" and posed["response"]["face"]["eyeBlinkLeft"] == 1
    assert passed["lesson"]["score"] == 3
    assert isinstance(invalid, str) and isinstance(bad_time, str)
    restored, = calls(project, [{"document": passed["document"], "render": False}])
    assert passed["lesson"] == restored["lesson"]
    print("Atlas discovery, bilingual lookup, visibility, rig, VITAL, invalid progress and exam reopen passed")

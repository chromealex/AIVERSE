"""Exercise the registered Workspace operation on an isolated synthetic project."""
import base64
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile

exe, root = sys.argv[1:]
op = "medical_viewer_preview"


def calls(project, cases):
    messages = [("initialize", {"protocolVersion": "2024-11-05", "capabilities": {},
                                "clientInfo": {"name": "volume", "version": "1"}}), ("tools/list", {})]
    messages += [("tools/call", {"name": op, "arguments": {"side": 40, "steps": 32, **case}}) for case in cases]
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
    folder = project/".medical"
    folder.mkdir()
    label = {"kind": "range", "low": 160, "high": 180}
    mask, delta, fit = calls(project, [
        {"edits": [label], "surface": True, "export": "mask", "cursor": [12, -6, 1]},
        {"display": "difference", "export": "delta"},
        {"display": "fusion", "fit": "translation", "pairs": [[[0, 0, 0], [2, 3, -4]]]}])
    assert isinstance(mask, dict), mask
    assert mask["value"] == 166 and mask["counts"] == [257, 0, 0] and mask["triangles"] > 0
    for view in mask["views"]:
        assert base64.b64decode(view["png"]).startswith(b"\x89PNG")
        for i in range(3):
            mm = view["origin"][i]+view["x"]*view["right"][i]+view["y"]*view["down"][i]
            assert abs(mm-mask["cursor"][i]) < 1e-4
    assert len(mask["views"]) == 4 and fit["matrix"][12:15] == [2, 3, -4] and fit["rms"] == 0
    assert delta["before"] == 257 and delta["after"] > delta["before"] and delta["changed"] > 0
    assert struct.unpack_from("<h", base64.b64decode(delta["nii"]), 70)[0] == 16
    (folder/"mask.nii").write_bytes(base64.b64decode(mask["nii"]))
    source = {"files": ["mask.nii"], "reviewed": True}
    review, same, reopened, *errors = calls(project, [
        {"candidate": source}, {"source": source, "followup": source, "display": "difference"},
        {"edits": [label], "expected": mask["fingerprint"], "export": "mask"},
        {"source": {"files": ["mask.nii"]}}, {"source": {"files": ["../mask.nii"], "reviewed": True}},
        {"expected": "changed"}, {"fit": "rigid", "pairs": []}, {"white": -10}])
    assert all(isinstance(error, str) for error in errors)
    assert same["changed"] == 0 and same["compared"] == 64**3
    assert review["review"]["added"] == 257 and review["counts"][0] == 0
    assert reopened["nii"] == mask["nii"]
    accept = {"kind": "accept", "candidate": source, "digest": review["review"]["digest"]}
    accepted, stale = calls(project, [{"edits": [accept]}, {"edits": [label, accept]}])
    assert accepted["counts"] == mask["counts"] and isinstance(stale, str)
    changed = bytearray((folder/"mask.nii").read_bytes())
    changed[-1] ^= 1
    (folder/"mask.nii").write_bytes(changed)
    rejected, = calls(project, [{"source": source, "followup": source, "display": "difference",
                                  "expected": same["fingerprint"]}])
    assert isinstance(rejected, str)
print("Medical Viewer MCP projections, alignment, export, review, source guard and comparison passed")

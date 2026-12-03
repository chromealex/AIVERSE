"""Round-trip a deterministic three-way debrief through the actual MCP registry."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

exe, root = sys.argv[1:]
plan = {"ticks": 25, "branches": [
    {"name": "Original", "notes": [{"tick": 3, "text": "Review", "bookmark": True}]},
    {"name": "A", "fork": 10, "commands": [{"tick": 10, "player": 1, "command": "surrender"}]},
    {"name": "B", "fork": 10, "commands": [{"tick": 15, "player": 1, "command": "surrender"}]}
]}
params = {"plan": plan, "branch": 1, "tick": 13}


def call(project, cases):
    requests = [("initialize", {"protocolVersion": "2024-11-05", "capabilities": {},
                                "clientInfo": {"name": "timeline", "version": "1"}}), ("tools/list", {})]
    requests.extend(("tools/call", {"name": "scenario_timeline_preview", "arguments": p}) for p in cases)
    lines = [json.dumps(dict(jsonrpc="2.0", id=i, method=m, params=p)) for i, (m, p) in enumerate(requests)]
    lines.insert(1, '{"jsonrpc":"2.0","method":"notifications/initialized","params":{}}')
    run = subprocess.run([exe, "--engine", root, "--no-editor", "--port", "0", "--game", str(project)],
                         input="\n".join(lines)+"\n", text=True, capture_output=True, check=True, timeout=90)
    replies = {r["id"]: r["result"] for r in map(json.loads, run.stdout.splitlines()) if "id" in r}
    assert "scenario_timeline_preview" in {t["name"] for t in replies[1]["tools"]}
    return [replies[i+2] for i in range(len(cases))]


with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp)/"game"
    shutil.copytree(Path(root)/"tests/checksums/games/triggerlab", project)
    first, = call(project, [params])
    assert not first.get("isError"), first
    data = json.loads(first["content"][0]["text"])
    original, a, b = data["branches"]
    assert a["difference"] == 11 and b["difference"] == 16
    assert original["checksums"][:11] == a["checksums"][:11] == b["checksums"][:11]
    assert data["restored"] == a["checksums"][13] and a["frames"][0]["tick"] == 10
    assert any(e["bookmark"] and e["tick"] == 3 for e in a["journal"])
    bad = [dict(params, tick=26), dict(params, expected="stale"), dict(params, branch=3),
           dict(params, plan={"ticks": 12, "branches": [{"name": "x", "commands": [{"tick": 2.5}]}]})]
    *errors, restored = call(project, bad+[dict(params, expected=data["digest"])])
    assert all(r.get("isError") for r in errors)
    assert first == restored, restored["content"][0]["text"][:200]
print("MCP discovery, divergence, bookmarks, invalid requests and exact reopen passed")

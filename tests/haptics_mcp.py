"""haptics_get / haptics_validate / haptics_set / haptics_preview through the standalone MCP server on a copied
fixture game: defaults, validation errors with paths, save + read-back + stale-version refusal, previews of an
effect, an inline definition and an event through the rules, and removal back to the defaults."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

server, engine = sys.argv[1:]

BLOCK = {"effects": {"thud": {"duration": 0.2, "keys": [[0, 1, 0.1], [0.2, 0, 0.1]]}},
         "rules": [{"event": "hit", "effect": "thud", "who": "target", "magnitude": "fixed", "min": 0, "max": 40, "cooldown": 0.1},
                   {"event": "physics.contact", "effect": "impact", "min": 1, "max": 12}]}


def call(name, **params):
    return "tools/call", {"name": name, "arguments": params}


def run(project, requests):
    requests = [("initialize", {"protocolVersion": "2024-11-05", "capabilities": {}, "clientInfo": {"name": "haptics", "version": "1"}}),
                ("tools/list", {})] + requests
    lines = [json.dumps(dict(jsonrpc="2.0", id=i, method=m, params=p)) for i, (m, p) in enumerate(requests)]
    proc = subprocess.run([server, "--no-editor", "--engine", engine, "--port", "0", "--game", str(project)],
                          input="\n".join(lines) + "\n", capture_output=True, text=True, encoding="utf-8", check=True, timeout=90)
    replies = {r["id"]: r["result"] for r in map(json.loads, proc.stdout.splitlines()) if "id" in r}
    tools = {t["name"] for t in replies[1]["tools"]}
    assert {"haptics_get", "haptics_validate", "haptics_set", "haptics_preview"} <= tools, sorted(t for t in tools if "hapt" in t)
    return [replies[i] for i in range(2, len(requests))]


def payload(reply):
    assert not reply.get("isError"), reply
    return json.loads(reply["content"][0]["text"])


def error(reply):
    assert reply.get("isError"), reply
    return reply["content"][0]["text"]


with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp) / "game"
    shutil.copytree(Path(engine) / "tests/checksums/games/triggerlab", project)
    first = run(project, [
        call("haptics_get"),
        call("haptics_validate", haptics=BLOCK),
        call("haptics_validate", haptics={"rules": [{"event": "x", "effect": "nope"}]}),
        call("haptics_validate", haptics={"effects": {"e": {"duration": 0.1, "keys": [[0.5, 1]]}}}),
        call("haptics_set", haptics={"rules": [{"event": "x", "effect": "tap", "min": 3, "max": 1}]}),
        call("haptics_set", haptics=BLOCK, expectedVersion="null"),
        call("haptics_get"),
        call("haptics_set", haptics=None, expectedVersion="null"),
        call("haptics_preview", effect="thud", scale=0.5, step=0.05),
        call("haptics_preview", definition={"duration": 0.05, "intensity": 1, "sharpness": 1}),
        call("haptics_preview", event="hit", magnitude=20),
        call("haptics_preview", event="physics.contact", magnitude=0.2),
        call("haptics_preview", effect="missing"),
    ])
    get = payload(first[0])
    assert get["haptics"] is None and get["valid"] and "impact" in get["resolved"]["effects"], get
    assert get["defaults"] == get["resolved"] and "physics.contact" in get["summary"]["events"], get
    ok = payload(first[1])
    assert ok["ok"] and ok["rules"] == 2 and ok["events"] == ["hit", "physics.contact"], ok
    assert "unknown effect 'nope'" in error(first[2])
    assert "haptics.effects.e.keys[0]" in error(first[3])
    assert "max must be greater" in error(first[4])
    saved = payload(first[5])
    assert saved["changed"] and saved["ok"], saved
    back = payload(first[6])
    assert back["haptics"] == BLOCK and back["valid"] and back["resolved"]["effects"]["thud"]["duration"] == 0.2, back
    assert "changed" in error(first[7])   # stale version: the block is no longer null
    thud = payload(first[8])
    assert [round(s["t"], 2) for s in thud["samples"]] == [0, 0.05, 0.1, 0.15, 0.2], thud
    assert thud["samples"][0]["intensity"] == 0.5 and thud["samples"][0]["low"] == 0.5 and thud["samples"][0]["high"] == 0.1, thud
    assert thud["phone"]["totalMs"] == 200, thud["phone"]
    crisp = payload(first[9])
    assert crisp["samples"][0]["high"] == 1 and crisp["samples"][0]["low"] == 0, crisp
    hit = payload(first[10])
    assert len(hit["fired"]) == 1 and hit["fired"][0]["effect"] == "thud" and hit["fired"][0]["level"] == 0.5, hit
    assert payload(first[11])["fired"] == []
    assert "unknown effect 'missing'" in error(first[12])
    assert '"thud"' in (project / "game.json").read_text(encoding="utf-8")

    # a new server process reads the saved block; removing it restores the defaults
    second = run(project, [call("haptics_get")])
    current = payload(second[0])
    assert current["haptics"] == BLOCK, current
    third = run(project, [call("haptics_set", haptics=None, expectedVersion=current["version"]), call("haptics_get")])
    removed = payload(third[0])
    assert removed["changed"] and removed["version"] == "null", removed
    assert payload(third[1])["haptics"] is None
    assert '"haptics"' not in (project / "game.json").read_text(encoding="utf-8")
print("haptics_mcp: get, validate, set (read-back, stale refusal, removal) and previews OK")

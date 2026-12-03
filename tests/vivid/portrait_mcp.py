"""Project-local character look round trip against a real standalone MCP host."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

exe, root = sys.argv[1:]
with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp) / "fixture"
    shutil.copytree(Path(root) / "tests/checksums/games/triggerlab", project)
    guid = "abcdef0123456789abcdef0123456789"
    look = dict(name="Portrait", hairstyle=guid, materials={"Eyebrows__coverage_core": "hair",
                "Top": "hair", "Beard": "hair", "Incisors": "teeth", "Tongue": "oral"},
                values={"portrait.age": 34, "portrait.lockGray": 1, "hair.gray": .7518,
                        "brows.gray": .05, "beard.gray": .1, "skin.wrinkles": .4,
                        "eyes.scleraDetail": .3, "mouth.wetness": .6})
    calls = [("human_look_schema", {}), ("human_look_save", look),
             ("human_look_save", dict(look, overwrite=True, hairstyle="../bad")),
             ("human_look_get", {"name": "Portrait"})]
    messages = [("initialize", {"protocolVersion": "2024-11-05", "capabilities": {},
                                "clientInfo": {"name": "portrait", "version": "1"}}), ("tools/list", {})]
    messages += [("tools/call", {"name": name, "arguments": args}) for name, args in calls]
    lines = [json.dumps(dict(id=i, jsonrpc="2.0", method=m, params=p)) for i, (m, p) in enumerate(messages)]
    lines.insert(1, '{"jsonrpc":"2.0","method":"notifications/initialized","params":{}}')
    run = subprocess.run([exe, "--engine", root, "--game", str(project), "--port", "0", "--no-editor"],
                         input="\n".join(lines)+"\n", text=True, capture_output=True, timeout=120, check=True)
    replies = {r["id"]: r for r in map(json.loads, run.stdout.splitlines()) if "id" in r}
    assert {name for name, _ in calls} <= {t["name"] for t in replies[1]["result"]["tools"]}
    def payload(i):
        return json.loads(replies[i]["result"]["content"][0]["text"])
    assert set(look["values"]) <= {f["key"] for f in payload(2)["schema"]}
    assert "error" in replies[4] or replies[4]["result"]["isError"]
    saved = payload(5)["look"]
    assert saved == payload(3)["look"] and saved["hairstyle"] == guid
    assert saved["materials"]["Eyebrows__coverage_core"] == "brows" and saved["materials"]["Beard"] == "beard"
    for key, value in look["values"].items():
        assert abs(saved["values"][key] - value) < .00001
    print("VIVID portrait schema, legacy roles, save, invalid overwrite and reopen passed")

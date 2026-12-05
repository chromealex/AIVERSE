#!/usr/bin/env python3
"""Exercise building functional modules through a real standalone MCP process (aiversemcp), not a mock.

building_module_simulate runs the native runtime owners headless; building_module_list must report
that no live play session is attached in a standalone server."""
import json
import subprocess
import sys


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: test_building_modules_stdio.py MCP ENGINE")
    binary, engine = sys.argv[1:]
    script = [
        {"tick": 1, "socket": "entrance/1/0", "action": "open"},
        {"tick": 2, "socket": "window/2/0", "action": "toggle", "speed": 100},
        {"tick": 3, "socket": "roof/3", "action": "open", "durationMs": 250},
        {"tick": 40, "socket": "entrance/1/0", "action": "close", "speed": 250},
    ]
    requests = [
        {"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {
            "protocolVersion": "2024-11-05", "capabilities": {},
            "clientInfo": {"name": "building-modules", "version": "1"}}},
        {"jsonrpc": "2.0", "method": "notifications/initialized", "params": {}},
        {"jsonrpc": "2.0", "id": 2, "method": "tools/call", "params": {"name": "building_module_simulate",
            "arguments": {"style": "scifi", "recipeFile": "functional-modules", "ticks": 60, "sampleEvery": 5,
                          "script": script}}},
        {"jsonrpc": "2.0", "id": 3, "method": "tools/call", "params": {"name": "building_module_list",
            "arguments": {"sceneId": "1"}}},
        {"jsonrpc": "2.0", "id": 4, "method": "tools/call", "params": {"name": "building_module_simulate",
            "arguments": {"style": "scifi", "script": [{"tick": 1, "socket": "entrance/1/0", "action": "open", "speed": 999}]}}},
    ]
    done = subprocess.run([binary, "--no-editor", "--port", "0", "--engine", engine],
                          input="\n".join(map(json.dumps, requests)) + "\n",
                          text=True, capture_output=True, timeout=120, check=True)
    responses = {}
    for line in done.stdout.splitlines():
        try:
            row = json.loads(line)
        except ValueError:
            continue
        if isinstance(row, dict) and isinstance(row.get("id"), int):
            responses[row["id"]] = row

    def payload(ident):
        result = responses.get(ident, {}).get("result", {})
        if result.get("isError") or not result.get("content"):
            raise RuntimeError("call %d failed: %s" % (ident, json.dumps(responses.get(ident))))
        return json.loads(next(x["text"] for x in result["content"] if x.get("type") == "text"))

    sim = payload(2)
    assert sim.get("ok") is True, sim.get("error")
    modules = {m["socketId"]: m for m in sim["modules"]}
    assert set(modules) == {"entrance/0/0", "entrance/1/0", "window/2/0", "roof/3"}, modules.keys()
    assert all(m["permille"] == 0 for m in modules.values())
    last = {m["socketId"]: m for m in sim["timeline"][-1]["modules"]}
    assert last["window/2/0"]["open"] and last["roof/3"]["open"], last
    assert last["entrance/1/0"]["permille"] == 0 and not last["entrance/1/0"]["passable"], last
    kinds = [(e["socketId"], e["event"]) for e in sim["events"]]
    for need in [("entrance/1/0", "opened"), ("entrance/1/0", "closed"), ("window/2/0", "opened"), ("roof/3", "opened")]:
        assert need in kinds, (need, kinds)
    assert sim["replay"]["rerunMatches"] and sim["replay"]["snapshotRestoreMatches"], sim["replay"]
    print("PASS building_module_simulate: %d samples, %d events, replay+restore parity" %
          (len(sim["timeline"]), len(sim["events"])))
    live = payload(3)
    assert live.get("available") is False and live.get("reason"), live
    print("PASS building_module_list: unavailable without a live play session")
    bad = responses.get(4, {})
    assert "error" in bad or bad.get("result", {}).get("isError") is True, bad
    print("PASS out-of-range speed rejected by schema")


if __name__ == "__main__":
    main()

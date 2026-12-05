"""Check the actual Workspace projection and lossless text export over MCP."""
import json
import subprocess
import sys

source = "AITS1\n@ x sensor mm 0 100\n0 0\n100 65536\n200 ?\n300 0\n@ y tracking Hz -10 100\n60 9007199254740993\n210 1\n"
requests = [
    ("initialize", {"protocolVersion": "2024-11-05", "capabilities": {}, "clientInfo": {"name": "series", "version": "1"}}),
    ("tools/list", {}),
    ("tools/call", {"name": "mcp_registry", "arguments": {"prefix": "time_series_"}}),
]
for recording in (source, "invalid", "AITS1\n", source + "210 3\n", source):
    requests.append(("tools/call", {"name": "time_series_preview", "arguments": {"recording": recording}}))
lines = [json.dumps(dict(jsonrpc="2.0", id=i, method=m, params=p)) for i, (m, p) in enumerate(requests, 1)]
lines.insert(1, '{"jsonrpc":"2.0","method":"notifications/initialized","params":{}}')
run = subprocess.run([sys.argv[1], "--engine", sys.argv[2], "--no-editor", "--port", "0"],
                     text=True, capture_output=True, input="\n".join(lines)+"\n", check=True, timeout=45)
replies = {r["id"]: r["result"] for r in map(json.loads, run.stdout.splitlines()) if "id" in r}
assert "time_series_preview" in {t["name"] for t in replies[2]["tools"]}
assert "time_series_preview" in replies[3]["content"][0]["text"]
data = json.loads(replies[4]["content"][0]["text"])
assert data["recording"] == source and data["timeUs"] == [0, 50, 51, 100, 200, 300]
assert data["channels"][0]["readings"][1] == {"raw": "32768", "recorded": False}
assert data["channels"][0]["readings"][4] is None
assert data["channels"][1]["readings"][1]["raw"] == "9007199254740993"
assert data["channels"][1]["readings"][2] is None
assert all(replies[i]["isError"] for i in (5, 6, 7))
assert replies[4] == replies[8]
print("Time series MCP discovery, shared clock, exact raw export and invalid imports passed")

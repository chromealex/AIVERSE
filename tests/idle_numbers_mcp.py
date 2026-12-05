"""number_format_preview and prestige_preview through the standalone MCP server (capability I2)."""
import json
import subprocess
import sys

server, engine = sys.argv[1:]

GRAPH = {"layers": [
    {"id": "run"},
    {"id": "prestige", "currency": "stars", "source": "run.cash", "threshold": "1e6", "gain": "root", "root": 2,
     "resets": ["run"], "keep": [{"layer": "run", "value": "autobuy", "after": 1}]},
    {"id": "ascension", "currency": "souls", "source": "prestige.stars", "threshold": 100, "gain": "log10",
     "resets": ["run", "prestige"]}]}


def call(name, **params):
    return "tools/call", {"name": name, "arguments": params}


def run(requests):
    messages = [dict(jsonrpc="2.0", id=i, method=m, params=p) for i, (m, p) in enumerate(requests)]
    proc = subprocess.run([server, "--no-editor", "--engine", engine, "--port", "0"],
                          input="".join(json.dumps(m) + "\n" for m in messages),
                          capture_output=True, text=True, encoding="utf-8", check=True, timeout=60)
    responses = {r["id"]: r["result"] for r in map(json.loads, proc.stdout.splitlines()) if "id" in r}
    return [responses[i] for i in range(len(messages))]


def payload(response):
    assert not response.get("isError"), response
    return json.loads(response["content"][0]["text"])


replies = run([("initialize", {}), ("tools/list", {}),
               call("number_format_preview", value="1234567"),
               call("number_format_preview", value="1.5e36", language="ru", notation="letters"),
               call("number_format_preview", value=123456, language="ja"),
               call("number_format_preview", value="abc"),
               call("prestige_preview", definition=GRAPH,
                    state={"run": {"values": {"cash": "1.6e7", "autobuy": "1", "workers": "5"}}}, prestige="prestige"),
               call("prestige_preview", definition={"layers": [{"id": "run"}, {"id": "p", "currency": "s", "source": "p.x", "threshold": 1}]}),
               call("prestige_preview", definition=GRAPH, prestige="ascension")])
tools = {t["name"]: t for t in replies[1]["tools"]}
assert "number_format_preview" in tools and "prestige_preview" in tools
assert tools["prestige_preview"]["inputSchema"]["required"] == ["definition"]

en = payload(replies[2])
assert en["canonical"] == "1.234567e6" and en["text"] == "1.23M", en
assert en["notations"] == {"suffix": "1.23M", "scientific": "1.23e6", "engineering": "1.23e6",
                           "letters": "1.23M", "full": "1,234,567"}, en
ru = payload(replies[3])
assert ru["text"] == "1,5ah", ru  # letters continue after the Russian table (trln = 10^12)
ja = payload(replies[4])
assert ja["text"] == "12.3万", ja
assert replies[5].get("isError"), replies[5]

done = payload(replies[6])
assert done["valid"] and done["pending"]["prestige"]["gain"] == "4e0" and not done["pending"]["ascension"]["available"], done
result = done["result"]
assert result["ok"] and result["gained"] == "4e0" and result["dropped"] == ["run"], result
assert result["state"]["run"]["values"] == {"autobuy": "1e0"} and result["state"]["prestige"] == {"resets": 1, "values": {"stars": "4e0"}}, result

# The server flags a result with "valid": false as an error; the structured reason is still returned.
assert replies[7].get("isError"), replies[7]
invalid = json.loads(replies[7]["content"][0]["text"])
assert not invalid["valid"] and "lower layer" in invalid["error"], invalid
low = payload(replies[8])
assert not low["result"]["ok"] and low["result"]["error"] == "below threshold", low
print("idle_numbers_mcp: number_format_preview and prestige_preview OK")

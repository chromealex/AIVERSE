"""map_softlock_check through the standalone MCP server and aiverse_headless --softlock (docs/softlock-check.md) on a small
game written here: a dead end, its repair, puzzles given to the real solvers, the playtest report section, refused paths
and untouched game data. Usage: softlock_mcp.py MCP ENGINE [HEADLESS]"""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

server, engine = sys.argv[1:3]
headless = sys.argv[3] if len(sys.argv) > 3 and sys.argv[3] else None

RULES = {
    "victory": {"mode": "survive", "seconds": 90000}, "fogOfWar": {"mode": "none"},
    "types": {"hero": {"name": "Hero", "hero": True, "health": {"max": 100}, "move": {"speed": 6}, "sight": 8},
              "door": {"name": "Door", "structure": {"footprint": [1, 1]}, "health": {"max": 100, "invulnerable": True}}}}
MAP = {
    "name": "Vault", "size": [20, 9], "players": [{"name": "Explorer", "team": 1}],
    "terrain": {"rows": ["####################", "#....#######...#####", "#....#######...#...#", "#..............#...#", "#....#######.......#",
                         "#....#######...#...#", "##.#########...#...#", "##...###############", "####################"]},
    "areas": {"key": [3, 7, 2, 1], "trap": [9, 3, 1, 1], "vaultDoor": [14, 4, 1, 1], "treasure": [17, 4, 2, 1], "doorway": [15, 4, 1, 1]},
    "entities": [{"type": "hero", "owner": 1, "pos": [2.5, 3.5]}, {"type": "door", "owner": 0, "pos": [15.5, 4.5]}],
    "triggers": [
        {"id": "take key", "once": True, "event": {"type": "enterArea", "area": "key"}, "actions": [{"type": "setVariable", "name": "key", "value": 1}]},
        {"id": "grille falls", "once": True, "event": {"type": "enterArea", "area": "trap"}, "actions": [{"type": "spawn", "unit": "door", "player": "neutral", "at": [7.5, 3.5]}]},
        {"id": "unlock vault", "once": True, "event": {"type": "enterArea", "area": "vaultDoor"}, "conditions": [{"type": "variable", "name": "key", ">=": 1}],
         "actions": [{"type": "remove", "kind": "structure", "player": "neutral", "area": "doorway"}]},
        {"id": "treasure", "event": {"type": "enterArea", "area": "treasure"}, "actions": [{"type": "victory"}]}]}


def vault(**changes):
    return {**json.loads(json.dumps(MAP)), **changes}


def altar(puzzle):   # the same vault with its logic in a script, described by the block "softlock"
    return vault(triggers=[], entities=MAP["entities"][:1], softlock={
        "goals": ["treasure"], "gates": [{"id": "vault", "area": "doorway"}],
        "actions": [{"id": "crystal", "area": "key", "gives": {"crystal": 1}, "puzzle": puzzle},
                    {"id": "altar", "area": "vaultDoor", "takes": {"crystal": 1}, "opens": "vault"}]})


SOKOBAN = {"type": "sokoban", "rows": ["######", "#@$.##", "######"]}
CORNERED = {"type": "sokoban", "rows": ["#####", "#$ .#", "# @ #", "#####"]}
MAPS = {"stuck": vault(), "fixed": vault(areas={**MAP["areas"], "key": [13, 1, 1, 1]}), "solvable": altar(SOKOBAN), "unsolvable": altar(CORNERED),
        "wrong": vault(softlock={"goals": ["nowhere"]})}


def run(project, requests):
    requests = [("initialize", {"protocolVersion": "2024-11-05", "capabilities": {}, "clientInfo": {"name": "softlock", "version": "1"}}),
                ("tools/list", {})] + [("tools/call", {"name": n, "arguments": a}) for n, a in requests]
    lines = [json.dumps(dict(jsonrpc="2.0", id=i, method=m, params=p)) for i, (m, p) in enumerate(requests)]
    proc = subprocess.run([server, "--no-editor", "--engine", engine, "--port", "0", "--game", str(project)],
                          input="\n".join(lines) + "\n", capture_output=True, text=True, encoding="utf-8", check=True, timeout=300)
    replies = {r["id"]: r["result"] for r in map(json.loads, (l for l in proc.stdout.splitlines() if l.startswith("{"))) if "id" in r}
    assert "map_softlock_check" in {t["name"] for t in replies[1]["tools"]}
    return [replies[i] for i in range(2, len(requests))]


def payload(reply):
    assert not reply.get("isError"), reply
    return json.loads(reply["content"][0]["text"])


def error(reply):
    assert reply.get("isError"), reply
    return reply["content"][0]["text"]


def png(path):
    return path.read_bytes()[:4] == b"\x89PNG"


with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp) / "game"
    (project / "maps").mkdir(parents=True)
    (project / "game.json").write_text(json.dumps({"name": "Vault", "id": "com.aiverse.test.vault", "version": "0.1.0", "module": "game", "rules": "rules.json",
                                                   "maps": [{"file": f"maps/{n}.json", "title": n} for n in MAPS]}))
    (project / "rules.json").write_text(json.dumps(RULES))
    for name, m in MAPS.items():
        (project / f"maps/{name}.json").write_text(json.dumps(m))
    before = {p: p.read_bytes() for p in project.rglob("*") if p.is_file()}

    calls = []
    for name in MAPS:
        calls += [("map_open", {"file": f"maps/{name}.json"}), ("map_softlock_check", {"out": f"playtest/{name}"})]
    calls += [("map_softlock_check", {"out": "../escape"}), ("map_open", {"file": "maps/stuck.json"}), ("map_softlock_check", {"player": 7}),
              ("playtest_run", {"runs": 1, "seconds": 10, "checkDeterminism": False})]
    r = run(project, calls)
    for (name, _), reply in zip(calls, r):
        assert name != "map_open" or not reply.get("isError"), reply
    got = {name: r[i * 2 + 1] for i, name in enumerate(MAPS)}
    stuck = payload(got["stuck"])
    assert stuck["status"] == "stuck" and stuck["ok"] is False and stuck["notModelled"] == [], stuck
    finding = stuck["findings"][0]
    assert finding["steps"][-1]["what"] == "grille falls" and finding["missing"][0]["for"] == "unlock vault", finding
    assert finding["frame"].startswith("playtest/stuck/frames/") and png(project / finding["frame"]), finding
    assert json.loads((project / "playtest/stuck/softlock.json").read_text())["status"] == "stuck"
    fixed = payload(got["fixed"])
    assert fixed["status"] == "safe" and fixed["proof"] is True and fixed["findings"] == [] and fixed["solution"], fixed
    solvable, unsolvable = payload(got["solvable"]), payload(got["unsolvable"])
    assert solvable["status"] == "safe" and solvable["proof"] is True, solvable
    assert unsolvable["status"] == "no-goal" and unsolvable["unsolvablePuzzles"] == ["crystal"], unsolvable
    assert "softlock.goals[0]" in error(got["wrong"])
    tail = r[2 * len(MAPS):]
    assert "escapes" in error(tail[0]) and "no such slot" in error(tail[2])
    play = payload(tail[3])
    assert play["softlock"]["status"] == "stuck" and png(project / play["softlock"]["findings"][0]["frame"]), play["softlock"]
    page = (project / "playtest/latest/report.html").read_text()
    assert "Can a player get stuck?" in page and "grille falls" in page and "frames/softlock-1.png" in page
    assert "## Can a player get stuck?" in (project / "playtest/latest/report.md").read_text()

    if headless:
        for name, code in (("stuck", 1), ("fixed", 0), ("unsolvable", 1)):
            out = Path(tmp) / name
            p = subprocess.run([headless, "--project", str(project), "--map", f"maps/{name}.json", "--quiet", "--softlock", str(out)], capture_output=True, text=True, timeout=120)
            assert p.returncode == code, (name, p.returncode, p.stdout, p.stderr)
            assert json.loads((out / "softlock.json").read_text())["ok"] is (code == 0)
        assert png(Path(tmp) / "stuck/frames/softlock-1.png")
    changed = [p.name for p, v in before.items() if p.read_bytes() != v]
    assert not changed, changed
    print("softlock_mcp: OK;", stuck["summary"])

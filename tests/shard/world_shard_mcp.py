"""The trial of a distributed world over MCP (docs/distributed-world.md)."""
from pathlib import Path
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "audio"))
from sound_gen_mcp import bad, call_all, ok

with tempfile.TemporaryDirectory() as tmp:
    project = Path(tmp)
    (project / "maps").mkdir()
    (project / "game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
    (project / "rules.json").write_text('{"types":{"unit":{}}}')
    (project / "maps/map.json").write_text('{"size":[24,16],"entities":[]}')
    before = {p.name: p.read_bytes() for p in project.rglob("*.json")}
    four, nine, crowd, wrong = call_all(sys.argv[1], Path(sys.argv[2]), project, [
        ("world_shard_trial", {"ticks": 200, "stops": 4}),
        ("world_shard_trial", {"ticks": 200, "stops": 0, "servers": 9}),
        ("world_shard_trial", {"ticks": 300, "gather": True, "seed": 3}),
        ("world_shard_trial", {"servers": 99})])
    four, nine, crowd = ok(four), ok(nine), ok(crowd)
    assert four["same"] and four["stops"] == 4 and four["movedBetweenServers"] > 20 and four["packetsSentAgain"] > 0, four
    assert nine["same"] and nine["checksum"] == four["checksum"], (nine, four)
    assert crowd["same"] and crowd["regionsMoved"] > 0, crowd
    bad(wrong, "'servers' is 1 to 16")
    assert all((project / ("maps/" if n == "map.json" else "") / n).read_bytes() == b for n, b in before.items())
print("world shard over MCP: OK")

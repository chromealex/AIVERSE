"""Soft ground over MCP (docs/soft-ground.md): materials, a walk that leaves a track, setting the map section, refusals."""
import json
from pathlib import Path
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "audio"))
from sound_gen_mcp import bad, call_all, ok


def main(binary, engine):
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp)
        (project / "maps").mkdir()
        (project / "game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
        (project / "rules.json").write_text('{"types":{"tank":{}}}')
        (project / "maps/map.json").write_text('{"size":[24,16],"entities":[]}')
        snow = {"fields": [{"at": [2, 0, 2], "size": [10, 6], "is": "snow", "depth": 0.5}],
                "loads": {"tank": {"kind": "tracks", "mass": 40000}}}
        unknown = json.loads(json.dumps(snow))
        unknown["loads"]["ghost"] = {"kind": "none"}
        broken = json.loads(json.dumps(snow))
        broken["fields"][0]["is"] = "jam"
        r = call_all(binary, engine, project, [
            ("ground_materials", {}),
            ("ground_preview", {"ground": snow}),
            ("ground_preview", {"ground": snow, "type": "tank"}),
            ("ground_preview", {}),
            ("ground_set", {"ground": snow}),
            ("ground_preview", {"path": [[1, 1], [9, 5]], "times": 2}),
            ("ground_set", {"ground": unknown}),
            ("ground_set", {"ground": broken}),
        ])
        table = {m["name"]: m for m in ok(r[0])["grounds"]}
        assert table["powder"]["sinkPerson"] > table["snow"]["sinkPerson"] > table["sand"]["sinkPerson"] > table["soil"]["sinkPerson"], table
        walk, tank = ok(r[1]), ok(r[2])
        assert walk["prints"] > 8 and 0.05 < walk["deepest"] < 0.25, walk
        assert tank["changedSquareMetres"] > 3 * walk["changedSquareMetres"], tank
        bad(r[3], "ground_set")
        ok(r[4])
        assert ok(r[5])["trackLeft"] > 0.05
        bad(r[6], "unknown type 'ghost'")
        bad(r[7], "ground.fields[0]: is")
    print("soft ground over MCP: OK")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

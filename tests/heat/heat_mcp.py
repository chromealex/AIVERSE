"""Heat over MCP (docs/heat.md): materials, a preview that melts and freezes, setting the map section, refusals."""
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
        (project / "rules.json").write_text('{"types":{"unit":{}}}')
        (project / "maps/map.json").write_text('{"size":[24,16],"entities":[]}')
        wall = {"volumes": [{"at": [10, 0, 4], "size": [1, 2, 4], "ambient": -5, "speed": 600, "walls": True,
                             "matter": [{"is": "ice", "at": [0, 0, 0], "size": [1, 2, 4], "temperature": -8}]}],
                "sources": [{"at": [10.5, 0.8, 6], "radius": 2.5, "temperature": 1200, "wind": 10}]}
        cold = json.loads(json.dumps(wall))
        cold["volumes"][0]["matter"][0].update({"is": "water", "temperature": 3})
        cold["volumes"][0].update({"ambient": -40, "speed": 30000})
        del cold["sources"]
        broken = json.loads(json.dumps(wall))
        broken["volumes"][0]["matter"][0]["is"] = "cheese"
        r = call_all(binary, engine, project, [
            ("heat_materials", {}),
            ("heat_preview", {"heat": wall, "seconds": 30}),
            ("heat_preview", {"heat": cold, "seconds": 30}),
            ("heat_preview", {}),
            ("heat_set", {"heat": wall}),
            ("heat_preview", {"seconds": 30}),
            ("heat_set", {"heat": broken}),
        ])
        table = {m["name"]: m for m in ok(r[0])["materials"]}
        assert table["ice"]["melts"] == 0 and table["ice"]["boils"] == 100 and table["iron"]["melts"] > 1500, table
        fire, frost = ok(r[1]), ok(r[2])
        assert fire["melted"] > 20 and fire["firstMelting"] > 0 and len(fire["moments"]) == 11, fire["summary"]
        assert fire["moments"][0]["matter"]["ice"] == {"solid": 512, "liquid": 0}, fire["moments"][0]
        assert frost["frozen"] > 20 and frost["moments"][0]["matter"]["ice"]["liquid"] == 512, frost["summary"]
        bad(r[3], "heat_set")
        ok(r[4])
        assert ok(r[5])["melted"] == fire["melted"]
        bad(r[6], "heat.volumes[0].matter[0]")
    print("heat over MCP: OK")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

"""Sound propagation over MCP (docs/sound-propagation.md): walls of a map, the way of a sound, refusals, removal."""
import json
from pathlib import Path
import sys
import tempfile

from sound_gen_mcp import bad, call_all, ok


def main(binary, engine):
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp)
        (project / "maps").mkdir()
        (project / "game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/yard.json"}]}')
        (project / "rules.json").write_text('{"types":{"wall":{"health":{"max":50},"structure":{"footprint":[2,2]}}}}')
        walls = [{"type": "wall", "owner": 1, "pos": [11, y]} for y in range(4, 16, 2)]
        (project / "maps/yard.json").write_text(json.dumps({"size": [24, 20], "players": [{"name": "A", "team": 1}], "entities": walls}))
        (project / "audio.json").write_text(json.dumps({"sounds": {"blip": {"synth": {"wave": "sine"}}}}))
        ask = {"listener": [4, 1, 10], "sources": [[18, 1, 10], [4, 1, 16]]}
        block = {"cell": 0.5, "structures": "stone"}
        r = call_all(binary, engine, project, [
            ("audio_sound_paths", ask),
            ("audio_sound_paths", {**ask, "propagation": block}),
            ("audio_sound_walls", {"propagation": block}),
            ("audio_sound_paths", ask),
            ("audio_sound_walls", {"propagation": {"structures": "cheese"}}),
            ("audio_sound_paths", {**ask, "sources": [[1, 2]]}),
        ])
        bad(r[0], "audio_sound_walls")
        tried, saved = ok(r[1]), ok(r[3])
        behind, beside = tried["paths"]
        assert behind["hidden"] > 0.3 and behind["decibels"] < -6 and behind["metres"] > 14.5 and behind["cutoff"] > 0, behind
        assert len(behind["way"]) >= 3, behind
        assert beside["hidden"] == 0 and beside["decibels"] > -0.5, beside
        assert saved["paths"] == tried["paths"]
        assert ok(r[2])["solidCells"] > 0
        bank = json.loads((project / "audio.json").read_text())
        assert bank["propagation"] == block and bank["sounds"]["blip"], bank
        bad(r[4], "brick")
        bad(r[5], "sources[0]")
        ok(call_all(binary, engine, project, [("audio_sound_walls", {})])[0])
        assert "propagation" not in json.loads((project / "audio.json").read_text())
    print("sound propagation over MCP: OK")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

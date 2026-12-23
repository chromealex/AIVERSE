"""Contact sounds over MCP (docs/contact-sound.md): materials, preview, saving to audio.json, refusals."""
import base64
import json
from pathlib import Path
import sys
import tempfile

from sound_gen_mcp import bad, call_all, ok


def main(binary, engine):
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp)
        (project / "maps").mkdir()
        (project / "game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
        (project / "rules.json").write_text('{"types":{"tree":{"health":{"max":100}}}}')
        (project / "maps/map.json").write_text('{"size":[16,16],"entities":[]}')
        (project / "audio.json").write_text(json.dumps({"sounds": {"pipe": {"synth": {"wave": "sine"}, "volume": 0.7}}}))
        pipe = {"material": "steel", "shape": {"cylinder": [0.03, 0.8], "wall": 0.002}, "speed": [0.5, 5], "variations": 3}
        r = call_all(binary, engine, project, [
            ("audio_contact_materials", {}),
            ("audio_contact_preview", pipe),
            ("audio_contact_preview", {**pipe, "material": "rubber", "includeAudio": False}),
            ("audio_contact_sound", {"name": "pipe", **pipe}),
            ("audio_contact_sound", {"name": "crate", "material": {"base": "wood", "loss": 0.03}, "shape": {"box": [0.6, 0.5, 0.6]}, "motion": "scrape", "speed": 1.2}),
            ("audio_contact_preview", {**pipe, "material": "mithril"}),
            ("audio_contact_sound", {"name": "x", "material": "steel", "shape": {"cone": 1}}),
        ])
        names = {m["name"] for m in ok(r[0])["materials"]}
        assert {"steel", "glass", "wood", "stone", "rubber"} <= names, names
        steel, rubber = ok(r[1]), ok(r[2])
        assert len(steel["stems"]) == 3 and base64.b64decode(steel["stems"][0]["wav_base64"])[:4] == b"RIFF"
        loud = [s["decibels"] for s in steel["stems"]]
        assert loud == sorted(loud) and loud[2] > loud[0] + 10, loud
        assert steel["modes"][0]["seconds"] > 5 * rubber["modes"][0]["seconds"], (steel["summary"], rubber["summary"])
        assert "wav_base64" not in rubber["stems"][0]
        ok(r[3])
        ok(r[4])
        bank = json.loads((project / "audio.json").read_text())["sounds"]
        assert bank["pipe"] == {"volume": 0.7, "contact": pipe}, bank["pipe"]
        assert bank["crate"]["loop"] is True and bank["crate"]["contact"]["motion"] == "scrape", bank["crate"]
        bad(r[5], "expected one of")
        bad(r[6], "cone")
        assert "x" not in bank
    print("contact sound over MCP: OK")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

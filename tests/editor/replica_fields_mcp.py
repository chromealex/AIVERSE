"""Persist a Place field policy through the same file operations as Studio."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from ui_sprites_mcp import call


def verify(binary, engine, player):
    with tempfile.TemporaryDirectory() as temp:
        game = Path(temp)
        (game / "game.json").write_text('{"name":"Replica","rules":"rules.json"}')
        (game / "rules.json").write_text('{"types":{"unit":{}}}')
        name = "place/arena.json"
        scene = game / name
        scene.parent.mkdir()
        original = (Path(engine) / "examples" / name).read_text()
        scene.write_bytes(original.encode())
        read = ("game_file_read", {"path": name})
        reply, = call(binary, engine, game, [read])
        assert json.loads(reply["content"][0]["text"])["text"] == original
        doc = json.loads(original)
        doc["replication"][1]["initial"] = 3
        updated = json.dumps(doc)
        save = ("game_file_write", {"path": name, "text": updated, "expectedText": original})
        stale = ("game_file_write", {"path": name, "text": original, "expectedText": original})
        saved, rejected = call(binary, engine, game, [save, stale])
        assert not saved.get("isError") and rejected.get("isError")
        reopened, = call(binary, engine, game, [read])
        assert json.loads(reopened["content"][0]["text"])["text"] == updated
        subprocess.run([sys.executable, "-B", str(Path(engine) / "tests/place/studio_group.py"),
                        player, str(scene)], check=True, timeout=120)
        print("PASS MCP policy save, stale write rejection, reopen and launch")


if __name__ == "__main__":
    verify(*sys.argv[1:])

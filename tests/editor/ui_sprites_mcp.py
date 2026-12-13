"""Exercise UI sprites through the real stdio host, including no-clobber and traversal checks."""
import base64
import json
from pathlib import Path
import subprocess
import sys
import tempfile


def call(binary, engine, root, operations):
    requests = [{"jsonrpc":"2.0", "id":0, "method":"initialize", "params":{}}]
    for index, (name, args) in enumerate([("open_game", {"game":str(root)}), *operations], 1):
        requests.append({"jsonrpc":"2.0", "id":index, "method":"tools/call",
                         "params":{"name":name, "arguments":args}})
    result = subprocess.run([binary, "--engine", engine, "--no-editor", "--port", "0"],
                            input="".join(json.dumps(r)+"\n" for r in requests),
                            text=True, capture_output=True, timeout=60, check=True)
    replies = {r["id"]:r["result"] for r in map(json.loads, result.stdout.splitlines())}
    assert not replies[1].get("isError")
    return [replies[i] for i in range(2,len(requests))]


def verify(binary, engine):
    with tempfile.TemporaryDirectory() as temp:
        game = Path(temp)
        (game/"game.json").write_text('{"name":"Sprites","rules":"rules.json"}')
        (game/"rules.json").write_text('{"types":{"unit":{}}}')
        recipe = dict(style="pixel", accent="#288BBB", scale=2)
        create = "ui_sprites_create"
        result = call(binary, engine, game, [
            ("ui_sprites_preview", recipe), (create, dict(recipe, name="demo")),
            (create, dict(style="relic", name="demo")), (create, dict(recipe, name="../escape")),
            (create, dict(recipe, name="bad", scale=1.5)), (create, dict(recipe, name="bad", accent="red")),
            (create, dict(recipe, name="bad", style="missing"))])
        assert all(r.get("isError") for r in result[2:])
        png, meta = result[0]["content"]
        pack = game/"ui/sprites/demo"
        assert (pack/"sprites.png").read_bytes() == base64.b64decode(png["data"])
        saved = json.loads((pack/"sprites.json").read_text())
        assert saved == json.loads(meta["text"]) and len(saved["sprites"]) == 19
        assert json.loads(result[1]["content"][0]["text"])["stylesheet"] == "ui/sprites/demo/sprites.rcss"
        assert sorted(p.name for p in (game/"ui/sprites").iterdir()) == ["demo"]
        assert not (game/"ui/escape").exists()
        reopened = call(binary, engine, game, [("game_file_read", {"path":"ui/sprites/demo/sprites.rcss"})])
        assert "ninepatch(kit-button" in reopened[0]["content"][0]["text"]
        preview = call(binary, engine, game, [("ui_sprites_preview", {"style":"auto"})])[0]
        png, info = preview["content"]
        meta = json.loads(info["text"])
        assert 0 <= meta["seed"] <= 4294967295 and "design" in meta
        result = call(binary, engine, game, [
            (create, dict(style="auto", seed=meta["seed"], name="replay")),
            *[(create, dict(style="auto", seed=seed, name="bad")) for seed in (-1, 2**32, 0.5, "23", None)],
            (create, dict(style="pixel", seed=123, name="bad"))])
        assert not result[0].get("isError") and all(r.get("isError") for r in result[1:])
        assert not (game/"ui/sprites/bad").exists()
        replay = game/"ui/sprites/replay"
        assert json.loads((replay/"sprites.json").read_text()) == meta
        assert (replay/"sprites.png").read_bytes() == base64.b64decode(png["data"])
        print("PASS automatic preview and exact seed replay across independent MCP processes")
        painted = dict(style="illustrated", variant=26, seed=17, expanded=True)
        result = call(binary, engine, game, [
            ("ui_sprites_preview", painted), (create, dict(painted, name="painted")),
            (create, dict(painted, expanded=1, name="bad")),
            *[(create, dict(painted, variant=v, name="bad")) for v in (0, 101, 2.5, "12", None)]])
        png, info = result[0]["content"]
        meta = json.loads(info["text"])
        assert meta["variant"] == 26 and meta["expanded"] and len(meta["sprites"]) == 59 and "kit-orb" in meta["sprites"]
        assert (game/"ui/sprites/painted/sprites.png").read_bytes() == base64.b64decode(png["data"])
        assert all(r.get("isError") for r in result[2:]) and not (game/"ui/sprites/bad").exists()
        print("PASS illustrated 50-resource export and expanded option type checks")
        if sys.platform != "win32":
            (game/"ui/sprites").rename(game/"saved")
            (game/"ui/sprites").symlink_to(game/"saved", target_is_directory=True)
            refused = call(binary, engine, game, [(create, dict(recipe, name="redirect"))])
            assert refused[0]["isError"] and not (game/"saved/redirect").exists()
        print("PASS sprite preview, saved bytes, reopen, duplicate and invalid input checks")


if __name__ == "__main__":
    verify(*sys.argv[1:])

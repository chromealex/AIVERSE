"""terrain_picture_stones finds the stones of a layer's texture, writes the list and adds a stones kind."""
import json
import math
from pathlib import Path
import random
import struct
import subprocess
import sys
import tempfile
import zlib

from terrain_season_mcp import fixture

SIDE = 256


def png(path, pixels):
    """8-bit RGB PNG of SIDE x SIDE from a function (x, y) -> (r, g, b)."""
    raw = b"".join(b"\0" + bytes(c for x in range(SIDE) for c in pixels(x, y)) for y in range(SIDE))
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", SIDE, SIDE, 8, 2, 0, 0, 0)) +
                     chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


def bed():
    """Round stones on a flat bed: heights in tile units and which stone covers a pixel."""
    dice, stones = random.Random(4), []
    while len(stones) < 24:
        s = (dice.random() * SIDE, dice.random() * SIDE, 7 + 9 * dice.random())
        if all(math.hypot((s[0] - o[0] + SIDE / 2) % SIDE - SIDE / 2, (s[1] - o[1] + SIDE / 2) % SIDE - SIDE / 2) > 1.3 * (s[2] + o[2]) for o in stones):
            stones.append(s)
    high, owner = [[0.0] * SIDE for _ in range(SIDE)], [[-1] * SIDE for _ in range(SIDE)]
    for k, (cx, cy, r) in enumerate(stones):
        for y in range(int(cy - r) - 1, int(cy + r) + 2):
            for x in range(int(cx - r) - 1, int(cx + r) + 2):
                d = 1 - ((x + .5 - cx) ** 2 + (y + .5 - cy) ** 2) / (r * r)
                if d > 0:
                    high[y % SIDE][x % SIDE], owner[y % SIDE][x % SIDE] = .5 * r / SIDE * math.sqrt(d), k
    return stones, high, owner


def verify(server, engine, game):
    fixture(game)
    (game / "textures").mkdir(exist_ok=True)
    stones, high, owner = bed()
    top = max(map(max, high))
    png(game / "textures/bed.png", lambda x, y: (190, 120, 60) if owner[y][x] >= 0 else (40, 40, 40))
    png(game / "textures/bed_height.png", lambda x, y: (round(high[y][x] / top * 255),) * 3)

    def normal(green):
        def at(x, y):
            su = (high[y][(x + 1) % SIDE] - high[y][x - 1]) * SIDE / 2
            sv = (high[(y + 1) % SIDE][x] - high[y - 1][x]) * SIDE / 2
            n = math.sqrt(su * su + sv * sv + 1)
            return tuple(round(127.5 + 127.5 * c / n) for c in (-su, -sv * green, 1))
        return at
    png(game / "textures/bed_down.png", normal(1))
    png(game / "textures/bed_up.png", normal(-1))
    manifest = game / "game.json"
    data = json.loads(manifest.read_text())
    layers = [{"id": n, "texture": "textures/bed.png", "normal": "textures/bed_" + n + ".png", "scale": 2} for n in ("down", "up")]
    layers.append({"id": "plain", "texture": "textures/bed.png", "scale": 2})
    data["terrain"].update(layers=layers, groundCover={"kinds": [{"id": "fern", "model": "a.glb", "perCell": {"up": 1}}]})
    manifest.write_text(json.dumps(data))
    proc = subprocess.Popen([server, "--no-editor", "--port", "0", "--engine", engine, "--game", str(game)],
                            stdin=subprocess.PIPE, stdout=subprocess.PIPE, encoding="utf-8")

    def call(op="terrain_picture_stones", fails=False, **params):
        print(json.dumps(dict(jsonrpc="2.0", id=1, method="tools/call", params={"name": op, "arguments": params})), file=proc.stdin, flush=True)
        for line in proc.stdout:
            if line.startswith("{"):
                reply = json.loads(line)["result"]
                text = reply["content"][0]["text"]
                assert bool(reply.get("isError")) == fails, (op, params, text[:300])
                return text if fails else json.loads(text)
        raise AssertionError("MCP exited before replying")

    listed = game / "textures/bed.stones.json"
    try:
        # Bad requests write nothing.
        assert "layer" in call(fails=True, layer="mud")
        assert "height" in call(fails=True, layer="plain")
        assert "not in the project" in call(fails=True, layer="plain", height="textures/none.png")
        call(fails=True, layer="plain", height="../outside.png")
        call(fails=True, layer="plain", height="textures/bed_height.png", minSize=-1)
        count = call(layer="plain", height="textures/bed_height.png", depth=top * 2, apply=False)
        assert count["stones"] == len(stones) and not count["applied"] and not listed.exists(), count
        # Either kind of normal map, then the height map: the same stones.
        for params in ({"layer": "down"}, {"layer": "up"}, {"layer": 2, "height": "textures/bed_height.png", "depth": top * 2}):
            done = call(**params)
            assert done["applied"] and done["file"] == "textures/bed.stones.json" and done["stones"] == len(stones), done
            rows = json.loads(listed.read_text())["stones"]
            for cx, cy, r in stones:
                u, v, size = min(rows, key=lambda q: math.hypot((q[0] - cx / SIDE + .5) % 1 - .5, (q[1] - cy / SIDE + .5) % 1 - .5))[:3]
                assert math.hypot((u - cx / SIDE + .5) % 1 - .5, (v - cy / SIDE + .5) % 1 - .5) < .01, (params, u, v, cx, cy)
                assert abs(size * SIDE / (2 * r) - 1) < .25, (params, size * SIDE, 2 * r)
            assert all(abs(q[6] - .515) < .06 and abs(q[8] - .045) < .03 for q in rows), rows[0]     # linear colour of the stones, not of the bed
        kinds = call("terrain_ground_cover")
        assert not kinds["warnings"], kinds["warnings"]
        assert [k["id"] for k in kinds["kinds"]] == ["fern", "down-stones", "up-stones", "plain-stones"]
        assert kinds["kinds"][3]["stones"] == "textures/bed.stones.json" and kinds["kinds"][3]["layer"] == "plain"
        # Asked again: the author's settings stay, no second kind.
        cover = kinds["cover"]
        cover["kinds"][3].update(radius=5, bury=.5)
        call("terrain_ground_cover", cover=cover)
        again = call(layer="plain", height="textures/bed_height.png", depth=top * 2, castShadow=True)["cover"]["kinds"]
        assert len(again) == 4 and again[3]["radius"] == 5 and again[3]["bury"] == .5 and again[3]["castShadow"] is True
        call("open_game", game=str(game))
        assert call("terrain_ground_cover")["cover"]["kinds"] == again
        print("PASS picture stones:", len(stones), "stones from a height map and both kinds of normal map, refusals, settings kept, reopen")
    finally:
        proc.stdin.close()
        try:
            proc.wait(10)
        except subprocess.TimeoutExpired:
            proc.kill()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(sys.argv[1], sys.argv[2], Path(folder) / "game")

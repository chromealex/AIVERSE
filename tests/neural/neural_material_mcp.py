"""Neural materials over MCP (docs/neural-materials.md): a preview saves nothing, applying, a changed original, restoring, refusals."""
import json
from pathlib import Path
import struct
import sys
import tempfile
import zlib

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "audio"))
from sound_gen_mcp import bad, call_all, ok


def png(path, w, h, pixel):
    rows = b"".join(b"\0" + b"".join(bytes(pixel(x, y)) for x in range(w)) for y in range(h))
    chunk = lambda kind, data: struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)) + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


def main(binary, engine):
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp)
        (project / "maps").mkdir()
        (project / "game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
        (project / "rules.json").write_text('{"types":{"unit":{}}}')
        (project / "maps/map.json").write_text('{"size":[24,16],"entities":[]}')
        joint = lambda x, y: x % 16 < 2 or y % 16 < 2
        art = project / "content/textures"
        png(art / "floor.png", 64, 64, lambda x, y: (60, 55, 50) if joint(x, y) else (170, 150, 120 + x))
        png(art / "floor_n.png", 64, 64, lambda x, y: (100, 128, 250) if joint(x, y) else (128, 128, 255))
        png(art / "floor_mr.png", 64, 64, lambda x, y: (0, 230, 0) if joint(x, y) else (0, 90, 0))
        png(art / "wide.png", 128, 64, lambda x, y: (128, 128, 255))
        maps = {"texture": "content/textures/floor.png", "normalMap": "content/textures/floor_n.png", "metallicRoughnessMap": "content/textures/floor_mr.png"}
        run = lambda *calls: call_all(binary, engine, project, list(calls))
        library = lambda: ok(run(("material_list", {}))[0])["library"]

        r = run(("material_set", {"name": "floor", "material": {**maps, "uvScale": [2, 2]}}),
                ("material_set", {"name": "mixed", "material": {**maps, "normalMap": "content/textures/wide.png"}}),
                ("material_set", {"name": "plain", "material": {"color": [1, 0, 0]}}),
                ("neural_material_compress", {"material": "floor", "tier": "small", "steps": 600}),
                ("neural_material_compress", {"material": "mixed", "steps": 100}),
                ("neural_material_compress", {"material": "plain", "steps": 100}),
                ("neural_material_restore", {"material": "floor"}),
                ("neural_material_check", {}))
        for first in r[:3]:
            ok(first)
        seen = ok(r[3])
        assert not seen["applied"] and seen["comparison"]["neural"]["timesSmaller"] > 30 and seen["comparison"]["neural"]["db"]["color"] > 25, seen
        bad(r[4], "the other maps are 64x64")
        bad(r[5], "no maps")
        bad(r[6], "not compressed")
        assert ok(r[7]) ["materials"] == [] and "neural" not in library()["floor"] and not (art / "neural").exists()

        done = ok(run(("neural_material_compress", {"material": "floor", "tier": "small", "steps": 600, "apply": True}))[0])
        floor = library()["floor"]
        assert done["applied"] and floor["uvScale"] == [2, 2] and not set(maps) & set(floor), floor
        assert floor["neural"]["features"] == done["features"] and all((project / f).stat().st_size > 100 for f in done["features"])
        fresh = ok(run(("neural_material_check", {}))[0])
        assert fresh["ok"] and fresh["materials"][0]["comparison"] == done["comparison"], fresh

        png(art / "floor.png", 64, 64, lambda x, y: (200, 20, 20))
        stale = ok(run(("neural_material_check", {"material": "floor"}))[0])
        assert not stale["ok"] and stale["materials"][0]["stale"], stale
        ok(run(("neural_material_restore", {"material": "floor"}))[0])
        assert library()["floor"] == {**maps, "uvScale": [2, 2]}, library()["floor"]
        ok(run(("neural_material_compress", {"material": "floor", "steps": 100, "keepNormalMap": True, "apply": True}))[0])
        kept = library()["floor"]
        assert kept["normalMap"] == maps["normalMap"] and kept["neural"]["maps"] == ["color", "orm"] and "texture" not in kept, kept
        ok(run(("neural_material_restore", {"material": "floor"}))[0])
        assert library()["floor"] == {**maps, "uvScale": [2, 2]}
    print("neural materials over MCP: OK")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])

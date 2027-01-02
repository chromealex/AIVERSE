"""Verify the shipped rules against native Lua, including transitive source checks."""
import argparse
import json
import sys
import shutil
import subprocess
import tempfile
from pathlib import Path


def combined(templates, root):
    sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
    from tools.fledge.build_battle import _document
    from tools.fledge.headless_data import inputs

    for source, extra in (("boss_arena", "raid.lua"), ("scripted", "boss.lua")):
        name = "mixed_" + source
        game = root / name
        game.mkdir()
        shutil.copyfile(templates / source / "game.json", game / "game.json")
        shutil.copyfile(templates / source / "rules.json", game / "rules.json")
        for folder in ("maps", "scripts"):
            shutil.copytree(templates / source / folder, game / folder)
        additions = ["scripts/" + extra, "scripts/perks.lua"]
        for script, origin in zip(additions, ("extraction" if extra == "raid.lua" else "boss_arena", "perk_arena")):
            text = (templates / origin / script).read_bytes().replace(b"\r\n", b"\n")
            (game / script).write_bytes(text.replace(b"\n", b"\r\n"))
        first = game / _document(game / "game.json")["maps"][0]["file"]
        doc = _document(first)
        doc["scripts"] = additions + [additions[0]]
        first.write_text(json.dumps(doc), encoding="utf-8")
        assert set(additions) <= set(inputs(game, bound=True, catalog=True))
        yield name


def check(native, fledge, templates, root):
    def run(program, name, *options, status=0):
        proc = subprocess.run([program, "--project", name, "--quiet", "--seed", "7",
                               "--max-seconds", "31", *options], cwd=root,
                              capture_output=True, text=True, timeout=300)
        assert proc.returncode == status, (name, proc.returncode, proc.stdout[-512:], proc.stderr[-512:])
        return proc.stdout + proc.stderr

    standard = ("boss_arena", "extraction", "perk_arena", "scripted")
    for name in (*standard, *combined(templates, root)):
        if name in standard:
            shutil.copytree(templates / name, root / name)
        results = []
        for program, key in [(native, "old"), (fledge, "new")]:
            text = run(program, name, "--checksum-log", key + ".log", "--record", key + ".rpl")
            results.append([s for s in text.splitlines()
                            if s.startswith(("Player:", "Events:", "Checksum:", "Progression:", "Raid receipt:"))])
        assert results[0] == results[1], (name, results)
        assert results[0][-1].startswith("Checksum:")
        assert (root / "old.log").read_bytes() == (root / "new.log").read_bytes()
        for program, key in [(native, "new"), (fledge, "old")]:
            assert "Replay OK" in run(program, name, "--replay", key + ".rpl")
        print(name, results[0][-1], flush=True)

    for name, file in [("scripted", "lib/util.lua"), ("extraction", "raid.lua")]:
        with (root / name / "scripts" / file).open("ab") as out:
            out.write(b"\n-- changed by test\n")
        assert "changed rule script" in run(fledge, name, "--max-seconds", "0", status=2)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("native", "fledge", "templates"):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check(args.native.resolve(), args.fledge.resolve(), args.templates.resolve(), Path(tmp))

#!/usr/bin/env python3
"""Exercise the CMake headless binary bound to lab_rules.fdg and lua_lab."""
import argparse
import json
import shutil
import subprocess
import tempfile
from pathlib import Path


LAB = Path(__file__).resolve().parents[2] / "tests/checksums/games/lua_lab"
# Native deterministic headless, seed 1. The end row repeats a whole second.
NATIVE_LOG = """# tickRate 20
20 9e9aa38ac4fd5023
40 5b23b37f020b5d11
60 9d04f38e0e5c886a
80 82040c48d7632d9e
100 3018a27294671583
120 942cacfa6b263d37
140 7d3dec2196240b99
160 ac166e81058411d2
180 4f9bee7ac2b38ae5
200 d26e09df573458e6
200 d26e09df573458e6
"""


def split_entries(game, mapped=False):
    # Keep the original data and load all scripts from nested fragments.
    rules = game / "rules.json"
    text = rules.read_text(encoding="utf-8")
    start = text.index('"scripts":')
    end = text.index("]", start) + 1
    entries = json.loads(text[text.index("[", start):end])
    rules.write_text(text[:start] + '"include":["parts/base.json","parts/end.json"]' + text[end:])
    parts = game / "parts"
    parts.mkdir()
    (parts / "base.json").write_text(json.dumps({"scripts": entries[:2], "include": "more.json"}))
    (parts / "more.json").write_text(json.dumps({"scripts": entries[1:4]}))
    (parts / "end.json").write_text(json.dumps({"scripts": entries[4:5] if mapped else entries[4:]}))
    if mapped:
        path = game / "maps/valley.json"
        text = path.read_text()
        # The map repeats a rules entry before introducing the final one.
        path.write_text(text.replace("{", '{"scripts":' + json.dumps(entries[4:]) + ",", 1))


def direct_entries(game, composed, mapped):
    rules = game / "rules.json"
    original = json.loads(rules.read_text())
    ids = original.pop("fledgeRules")
    assert ids == ["lab"] and not original.get("scripts")
    if mapped:
        target = game / "maps/valley.json"
        level = json.loads(target.read_text())
        level["fledgeRules"] = ids
        target.write_text(json.dumps(level))
    elif composed:
        parts = game / "parts"
        parts.mkdir()
        original["include"] = ["parts/base.json"]
        (parts / "base.json").write_text(json.dumps({"include": "more.json"}))
        target = parts / "more.json"
        target.write_text(json.dumps({"fledgeRules": ids}))
    else:
        return rules
    rules.write_text(json.dumps(original))
    return target


def check(fledge, native, root, builtin=False, composed=False, mapped=False, legacy=False):
    game = root / "lab project"
    historical = legacy or native is not None or not builtin
    if historical:
        from fledge_legacy_lab import materialize
        materialize(game)
        if composed or mapped:
            split_entries(game, mapped)
    else:
        shutil.copytree(LAB, game)
        target = direct_entries(game, composed, mapped)

    def invoke(program, *options, status=0, seconds=10, quiet=True):
        proc = subprocess.run([program, "--project", game.name, *(["--quiet"] if quiet else []), "--seed", "1",
                               "--max-seconds", str(seconds), *options],
                              cwd=root, text=True, capture_output=True, timeout=180)
        assert proc.returncode == status, (options, proc.returncode, proc.stdout[-512:], proc.stderr[-512:])
        return proc.stderr if status else proc.stdout

    programs = {"bound": fledge}
    if native:
        programs["native"] = native
    for name, program in programs.items():
        out = invoke(program, "--checksum-log", name + ".log", "--record", name + ".rpl",
                     "--save-at", "5", "--save", name + ".sav")
        assert "Checksum: d26e09df573458e6" in out and "commands=26" in out, out
        actual = (root / (name + ".log")).read_text()
        assert actual == NATIVE_LOG, (name, actual)

    for name, program in programs.items():
        source = "native" if name == "bound" and native else "bound"
        replay = invoke(program, "--replay", source + ".rpl")
        assert "Replay OK: 200 ticks, 26 commands, 10 checkpoints" in replay, replay
        resumed = invoke(program, "--load", source + ".sav")
        assert "Checksum: d26e09df573458e6" in resumed, resumed

    if not historical:
        original = json.loads(target.read_text())
        for extra in ({"fledgeRules": ["lab", "lab"]}, {"fledgeRules": ["lab", "bench"]},
                      {"scripts": ["scripts/fire.lua"]}):
            target.write_text(json.dumps({**original, **extra}))
            assert invoke(fledge, status=2)
        target.write_text(json.dumps(original))
    else:
        # Changing an imported library must invalidate the binding even when the
        # list of scripts is unchanged. Alter only the temporary copy.
        library = game / "scripts/lib/grid.lua"
        original = library.read_bytes()
        library.write_bytes(original + b"\n-- changed library\n")
        assert "changed rule script: scripts/lib/grid.lua" in invoke(fledge, status=2)
        library.write_bytes(original)
        rules = game / ("parts/base.json" if composed or mapped else "rules.json")
        first, second = b"scripts/abilities.lua", b"scripts/fire.lua"
        text = rules.read_bytes()
        assert first in text and second in text
        rules.write_bytes(text.replace(first, b"@first@").replace(second, first).replace(b"@first@", second))
    if not builtin:
        assert "rule script list changed" in invoke(fledge, status=2)
    else:
        # Verified Lab handlers follow the project's registration order.
        minute = [
            "[script t=1200] fire: burning=0 trees=516",
            "[script t=1200] attrition: hits=0 damage=0 killed=0",
            "[script t=1200] programs:",
            "[script t=1200] rewind: used=0 restored=0 respawned=0",
            "[script t=1200] bounty: placed=4 paid=0 expired=0 tracked=0",
        ]

        def reports(out):
            return [line.rstrip() for line in out.splitlines() if line.startswith("[script t=1200] ")]
        for name, program in programs.items():
            out = invoke(program, "--checksum-log", name + ".log", "--record", name + ".rpl",
                         "--save-at", "5", "--save", name + ".sav", seconds=61, quiet=False)
            assert reports(out) == minute, (name, reports(out))
            assert "Checksum: 2290a2b443187496" in out and "commands=51" in out, out
            log = (root / (name + ".log")).read_text().splitlines()
            assert log[:11] == NATIVE_LOG.splitlines()[:-1]
            assert len(log) == 63 and log[-1] == "1220 2290a2b443187496"
        if native:
            for suffix in (".log", ".sav", ".sav.ai"):
                assert (root / ("native" + suffix)).read_bytes() == (root / ("bound" + suffix)).read_bytes()
        for name, program in programs.items():
            source = "native" if name == "bound" and native else "bound"
            replay = invoke(program, "--replay", source + ".rpl", seconds=61)
            assert "Replay OK: 1220 ticks, 51 commands, 61 checkpoints" in replay, replay
            resumed = invoke(program, "--load", source + ".sav", seconds=61)
            assert "Checksum: 2290a2b443187496" in resumed, resumed

        if not historical:
            print("direct lab registration OK, 1220 ticks, 2290a2b443187496")
            return
        if not composed and not mapped:
            a, b = b"scripts/rewind.lua", b"scripts/bounty.lua"
            rules.write_bytes(rules.read_bytes().replace(a, b"@last@").replace(b, a).replace(b"@last@", b))
            for name, program in programs.items():
                actual = reports(invoke(program, seconds=61, quiet=False))
                assert actual == minute[:-2] + minute[-2:][::-1], (name, actual)

        # A stale compiled registration must never ignore unsupported code.
        fire = game / "scripts/fire.lua"
        original_fire = fire.read_bytes()
        if not composed and not mapped:
            fire.write_bytes(original_fire + b'\non("start", function() game.log("edited fire") end)\n')
            for program in programs.values():
                assert "edited fire" in invoke(program, quiet=False)
        fire.write_bytes(original_fire + b"\nlocal bad = coroutine.create(function() end)\n")
        assert "the project needs compiled rule scripts" in invoke(fledge, status=2)
    print("lua_lab binding OK, 200 ticks, d26e09df573458e6")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("--legacy", action="store_true", help="exercise the historical Lua source and stale-handler checks")
    parser.add_argument("--builtin", action="store_true")
    parser.add_argument("--composed", action="store_true")
    parser.add_argument("--mapped", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check(args.fledge.resolve(), args.native.resolve() if args.native else None, Path(tmp), args.builtin, args.composed, args.mapped, args.legacy)

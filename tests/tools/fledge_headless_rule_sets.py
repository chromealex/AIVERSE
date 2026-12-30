"""One standalone program with different ordered rule entries in two maps."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge.build_battle import rule_inputs, stage_rules
from tools.fledge.headless_data import inputs


def create(root):
    root.mkdir()
    (root / "scripts").mkdir()
    (root / "game.json").write_text(json.dumps({"maps": [{"file": name + ".json"} for name in "abx"]}))
    (root / "rules.json").write_text(json.dumps({
        "victory": {"mode": "score", "seconds": 100000, "keyLoses": False},
        "types": {"hall": {"structure": {"footprint": [2, 2]}, "health": {"max": 500}}},
    }))
    arena = {"size": [12, 12], "players": [{"team": 1}, {"team": 2}],
             "entities": [{"type": "hall", "owner": i, "pos": [x, x]}
                          for i, x in enumerate([3, 8], start=1)]}
    (root / "x.json").write_text(json.dumps(arena))
    ports = {}
    for name, order, value in [("a", "ba", 11), ("b", "ab", 22)]:
        (root / f"scripts/{name}.lua").write_text(
            f'on("start", function() state.choice = {value} end)\n')
        # Script state stores a slot per registered handler. Both
        # start handlers must execute, including the overwritten first write.
        handlers = "".join(
            f'    rules.on(s,"start",(g,e)=>tables.set_whole(rules.state(g),"choice",{11 if key == "a" else 22}))\n'
            for key in order)
        (root / f"{name}.fdg").write_text(
            'use game/rule_scripts as rules\nuse game/tables\n'
            'fn register(s:rules.Scripts) {\n' + handlers + '}\n')
        (root / f"{name}.json").write_text(json.dumps(
            {**arena, "scripts": [f"scripts/{key}.lua" for key in order + order[0]]}))
        ports[name + ".json"] = name + ".fdg"
    (root / "ports.json").write_text(json.dumps(ports))


def exercise(base):
    root = base / "game"
    create(root)
    index = root / "ports.json"
    assert len(list(rule_inputs(root, index))) == 6
    inputs(root, bound=True, index=index)
    stage_rules(base, index, root)
    source = (base / "headless_binding.fdg").read_text()
    assert "project_rules_1.register" in source and "headless_rules.Registration" in source
    assert str(root) not in source
    for invalid in [{"a.json": "a.fdg"}, {"a.json": "a.fdg", "b.json": "../project_rules.fdg"},
                    {"a.json": "a.fdg", "b.json": "missing.fdg"}]:
        index.write_text(json.dumps(invalid))
        try:
            inputs(root, bound=True, index=index)
        except ValueError:
            continue
        raise AssertionError("invalid index accepted")
    index.write_text('{"a.json":"a.fdg","b.json":"b.fdg"}')
    (root / "a.json").write_bytes((root / "b.json").read_bytes())
    try:
        inputs(root, bound=True, index=index)
    except ValueError as error:
        assert "conflicting ports" in str(error)
    else:
        raise AssertionError("ambiguous registration")


def compare(base, native, standalone):
    root = base / "game"
    create(root)

    def invoke(program, *opts, status=0):
        proc = subprocess.run([program, "--project", "game", "--seed", "7", "--quiet",
                               "--max-seconds", "3", *opts], cwd=base, capture_output=True,
                              text=True, timeout=90)
        assert proc.returncode == status, (opts, proc.returncode, proc.stdout, proc.stderr)
        return proc.stderr if status else proc.stdout

    results = set()
    for name in "abx":
        checks = []
        for i, program in enumerate([native, standalone]):
            stem = name + str(i)
            out = invoke(program, "--map", name + ".json", "--record", stem + ".rpl",
                         "--save", stem + ".sav", "--save-at", "1", "--checksum-log", stem + ".log")
            checksum = re.search(r"Checksum: ([a-f0-9]{16})", out)[1]
            checks.append((checksum, (base / (stem + ".log")).read_text()))
            other = standalone if i == 0 else native
            assert "Replay OK" in invoke(other, "--replay", stem + ".rpl")
            assert "Checksum: " + checksum in invoke(other, "--map", name + ".json", "--load", stem + ".sav")
        assert checks[0] == checks[1], checks
        results.add(checksum)
        print(name, checksum, flush=True)
    assert len(results) == 3
    (root / "scripts/a.lua").write_text("-- changed")
    assert "changed rule script" in invoke(standalone, "--map", "b.json", status=2)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--native", type=Path)
    parser.add_argument("--standalone", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        exercise(Path(temp))
    if args.native and args.standalone:
        with tempfile.TemporaryDirectory() as temp:
            compare(Path(temp), args.native.resolve(), args.standalone.resolve())
    print("map rule registrations OK")

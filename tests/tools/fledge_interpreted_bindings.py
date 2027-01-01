"""Check one C or C++ Pulse v1 provider against an unextended interpreter."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from fledge_interpreted_live import LIVE, check_counter, check_record, run
from fledge_interpreted_twins import INCOME, PULSE, SOURCES, run as parity


def rejected(exe, project, module, reason):
    why = parity(exe, project, status=2)
    assert module + ":" in why and reason in why, why
    why = run(exe, project, "--fledge-twin", module, "--record", "refused.rpl", error=True)
    assert reason in why and not (project / "refused.rpl").exists(), why


def exercise(exe, plain, project, floats):
    for name in ("game.json", "map.json", "rules.json"):
        shutil.copyfile(PULSE / name, project / name)
    native = project / "native"
    native.mkdir()
    target = native / "pulse.twin.fdg"
    original = (SOURCES / target.name).read_text(encoding="utf-8")
    assert original.count("pulse+amount") == 1
    target.write_text(original, encoding="utf-8")
    assert parity(plain, project)["twinned"] == ["pulse"]

    def bind(expression):
        source = original.replace("pulse+amount", f"pulse+bonus({expression})").encode()
        target.write_bytes(source)
        return source

    bind("amount/2")
    rejected(plain, project, "pulse", "bonus")
    ok = parity(exe, project, ticks=300)
    assert ok["twinned"] == ["pulse"] and ok["firstDivergence"] == -1, ok
    source = bind("amount")
    diff = parity(exe, project, ticks=300, status=1)
    assert diff["firstDivergence"] == 1 and diff["differences"] == [
        {"module": "pulse", "key": "pulse", "compiled": "98304", "interpreted": "196608"}], diff

    # Compare actual NativeState, since the source text itself affects checksums.
    run(exe, project, "--save-at", "1", "--save", "compiled.sav")
    check_counter(project / "compiled.sav", 20, 1)
    output = run(exe, project, *LIVE, "--record", "live.rpl", "--save-at", "1", "--save", "live.sav",
                 "--verify-restore-at", "2", "--verify-restore-ticks", "20")
    for method in ("snapshot", "serialized", "fresh serialized"):
        assert f"Restore OK ({method}): 20 per-tick checks, from tick 40" in output, output
    checksum, = re.findall(r"^Checksum: ([a-f0-9]{16})$", output, re.M)
    check_counter(project / "live.sav", 20, 2)
    replay = project / "live.rpl"
    assert check_record(replay, source) == 1
    assert replay.read_bytes().endswith(b"|float" if floats else b"|deterministic")
    target.rename(project / "saved-source.fdg")
    loaded = run(exe, project, "--load", "live.sav", "--save-at", "4", "--save", "end.sav")
    assert "Loaded live.sav: t=1s" in loaded and "Checksum: " + checksum in loaded, loaded
    check_counter(project / "end.sav", 80, 2)
    assert run(exe, project, "--replay", "live.rpl").strip() == "Replay OK: 80 ticks, 1 commands, 4 checkpoints"

    # The recording carries source, never native code. A host without
    # the matching binding must reject the restored script before use.
    if not floats:
        for option, name in (("--load", "live.sav"), ("--replay", "live.rpl")):
            refused = subprocess.run([plain, "--project", ".", "--seed", "5", "--max-seconds", "4", option, name],
                                     cwd=project, capture_output=True, text=True, timeout=60)
            assert refused.returncode == 2, refused
            if option == "--load":
                assert "Load failed: invalid native configuration record" in refused.stdout, refused
            else:
                assert "replay:" in refused.stderr and "bonus" in refused.stderr, refused
                assert "DESYNC" not in refused.stdout and "Replay OK" not in refused.stdout, refused

    bind("-amount")
    rejected(exe, project, "pulse", "invalid Pulse bonus")

    # In the same match Pulse may call bonus, but Income must not inherit it.
    bind("amount/2")
    rules = json.loads((project / "rules.json").read_text(encoding="utf-8"))
    rules["nativeModules"].append({"id": "income"})
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    (project / "rules.json").write_text(json.dumps(rules), encoding="utf-8")
    income = native / INCOME.name
    base = INCOME.read_text(encoding="utf-8")
    income.write_text(base, encoding="utf-8")
    assert sorted(parity(exe, project)["twinned"]) == ["income", "pulse"]
    assert base.count("return amount") == 1
    income.write_text(base.replace("return amount", "return bonus(amount)"), encoding="utf-8")
    rejected(exe, project, "income", "bonus")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, help="Pulse v1 interpreter with pulse.c or pulse.cpp")
    parser.add_argument("--plain", required=True, type=Path, help="Pulse v1 interpreter without a provider")
    parser.add_argument("--float", action="store_true", help="expect a float replay")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(args.runner.resolve(strict=True), args.plain.resolve(strict=True), Path(work), args.float)
    print("Pulse bindings passed parity, live edit, restore, replay, host trap and module isolation.")

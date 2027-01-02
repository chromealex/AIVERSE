"""Check one C or C++ Pulse v1 provider against an unextended interpreter."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from fledge_interpreted_live import LIVE, check_counter, check_record, check_records, run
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

    both = ("--fledge-twin", "income") + LIVE

    def refuse(host, options):
        why = run(host, project, *options, "--record", "refused.rpl", "--save-at", "1",
                  "--save", "refused.sav", "--checksum-log", "refused.log", error=True)
        assert "bonus" in why, why
        for name in ("refused.rpl", "refused.sav", "refused.sav.ai", "refused.log"):
            assert not (project / name).exists(), name

    # Even when Pulse has already been prepared, its provider is private.
    refuse(exe, both)
    refuse(exe, LIVE + ("--fledge-twin", "income"))
    target.write_text(original, encoding="utf-8")
    refuse(plain, both)
    assert base.count("give(player,resource,amount)") == 1
    income.write_text(base.replace("give(player,resource,amount)", "give(player,resource,2*amount)"),
                      encoding="utf-8")

    def match(host, case, multiplier):
        save, replay = case + ".sav", case + ".rpl"
        out = run(host, project, *both, "--record", replay, "--save-at", "1", "--save", save)
        check_counter(project / save, 20, multiplier)
        assert re.findall(r" gold=([0-9]+)", out) == ["40", "40"], out
        edits = [(b"fledge:pulse", target.read_bytes()), (b"fledge:income", income.read_bytes())]
        assert check_records(project / replay, edits) == 2
        checksum, = re.findall(r"^Checksum: ([a-f0-9]{16})$", out, re.M)
        loaded = run(host, project, "--load", save)
        assert "Checksum: " + checksum in loaded, loaded
        assert run(host, project, "--replay", replay).strip() == "Replay OK: 80 ticks, 2 commands, 4 checkpoints"
        return checksum

    # Merely linking the provider cannot change an unextended match.
    control = match(plain, "plain", 1)
    assert match(exe, "unused", 1) == control
    bind("amount")
    refuse(plain, both)
    match(exe, "extended", 2)
    refuse(plain, both)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, help="Pulse v1 interpreter with pulse.c or pulse.cpp")
    parser.add_argument("--plain", required=True, type=Path, help="Pulse v1 interpreter in the same numeric mode without a provider")
    parser.add_argument("--float", action="store_true", help="expect a float replay")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(args.runner.resolve(strict=True), args.plain.resolve(strict=True), Path(work), args.float)
    print("Pulse bindings passed parity, live edit, restore, replay, host trap and module isolation.")

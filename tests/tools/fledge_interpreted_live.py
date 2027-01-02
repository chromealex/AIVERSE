"""Run a Pulse v1 headless with interpreter support through a live tick-zero edit."""
import argparse
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PROJECT = ROOT / "tests/fledge/pulse"
TWINS = ROOT / "tests/livepatch/twins"
LIVE = ("--fledge-twin", "pulse")


def run(exe, project, *args, error=False):
    result = subprocess.run([exe, "--project", ".", "--seed", "5", "--max-seconds", "4", *args],
                            cwd=project, capture_output=True, text=True, timeout=60)
    assert result.returncode == (2 if error else 0), (args, result.stderr[:240], result.stdout[:240])
    if error:
        assert result.stderr.strip() and "Checksum:" not in result.stdout, (args, result.stdout[:240])
        return result.stderr
    return result.stdout


def check_counter(save, ticks, version):
    # NativeState serializes sorted names and signed 64-bit values. The full
    # checksum also covers the source, so a change of checksum alone cannot
    # show whether the interpreter actually replaced the compiled tick.
    fields = {b"cfg.amount": 98304, b"cfg.period": 7, b"cfg.unit": 0,
              b"pulse": ((ticks + 6) // 7) * version * 98304}
    record = struct.pack("<I", len(fields))
    for key, value in sorted(fields.items()):
        record += struct.pack("<I", len(key)) + key + struct.pack("<q", value)
    assert save.read_bytes().count(record) == 1, (save.name, ticks, fields[b"pulse"])


def check_record(replay, source):
    return check_records(replay, [(b"fledge:pulse", source)])


def check_records(replay, edits):
    data = replay.read_bytes()
    assert data.startswith(b"RTRP\x03\0\0\0")
    offset = 8
    for _ in range(3):  # module, rules path and map path
        offset += 4 + struct.unpack_from("<I", data, offset)[0]
    # Data hash, seed, tick rate, delay, end, checksum, sampling period.
    offset += struct.calcsize("<QQIIIQI")
    count, = struct.unpack_from("<I", data, offset)
    offset += 4
    assert count == sum((len(source) + 31999) // 32000 for _, source in edits)
    # replay.command_io writes an empty selection, entity and point, then
    # the DATA parameter and live_command.pieces packed as 64-bit words.
    command = struct.Struct("<IBBHII8x24xqI")
    piece = struct.Struct("<4Q16s5Q")
    for target, source in edits:
        chunks = (len(source) + 31999) // 32000
        for i in range(chunks):
            tick, player, flags, kind, seq, units, param, words = command.unpack_from(data, offset)
            assert (tick, player, flags, kind, units, param) == (0, 0, 2, 0x7ffe, 0, 4)
            offset += command.size
            ver, op, size, reserved, name, index, parts, total, digest, length = piece.unpack_from(data, offset)
            assert (ver, op, size, reserved, name[:size]) == (1, 4, len(target), 0, target)
            expected = source[32000*i:32000*(i+1)]
            if i == 0:
                checksum = digest
            assert (index, parts, total, digest, length) == (i, chunks, len(source), checksum, len(expected))
            assert words * 8 == piece.size + ((length + 7) // 8) * 8
            start = offset + piece.size
            assert data[start:start+length] == expected
            offset += words * 8
    return count


def exercise(exe, project):
    for name in ("game.json", "map.json", "rules.json"):
        shutil.copyfile(PROJECT / name, project / name)
    native = project / "native"
    native.mkdir()
    target = native / "pulse.twin.fdg"
    run(exe, project, *LIVE, error=True)
    for version, filename, padded in ((1, "pulse.twin.fdg", False),
                                      (2, "pulse_v2.twin.fdg", False),
                                      (2, "pulse_v2.twin.fdg", True)):
        source = (TWINS / filename).read_bytes()
        if padded:
            # Split the tick body itself across commands.
            source = b"//" + b"x" * 31877 + b"\n" + source
        target.write_bytes(source)
        case = f"v{version}" + ("-split" if padded else "")
        save, replay = case + ".sav", case + ".rpl"
        out = run(exe, project, *LIVE, "--save", save, "--save-at", "1",
                  "--record", replay, "--checksum-log", "full.log",
                  "--verify-restore-at", "2", "--verify-restore-ticks", "20")
        for method in ("snapshot", "serialized", "fresh serialized"):
            assert f"Restore OK ({method}): 20 per-tick checks, from tick 40" in out, out
        check_counter(project / save, 20, version)
        count = check_record(project / replay, source)
        assert count == (2 if padded else 1)
        sums = (project / "full.log").read_text().splitlines()
        assert [int(s.split()[0]) for s in sums[1:]] == [20, 40, 60, 80, 80]
        assert re.fullmatch(r"80 [a-f0-9]{16}", sums[-1])
        final = "Checksum: " + sums[-1].split()[1]
        assert final in out
        # Reject the conflicting options while a valid script still exists.
        for conflict in (("--load", save), ("--replay", replay)):
            reason = run(exe, project, *LIVE, *conflict, error=True)
            assert "--fledge-twin requires a new match" in reason, reason
        target.rename(project.parent / (case + ".fdg"))
        assert not target.exists()
        loaded = run(exe, project, "--load", save, "--checksum-log", "resume.log",
                     "--save-at", "4", "--save", "end.sav")
        assert f"Loaded {save}: t=1s" in loaded and final in loaded, loaded
        assert (project / "resume.log").read_text().splitlines()[1:] == sums[2:]
        check_counter(project / "end.sav", 80, version)
        expected = f"Replay OK: 80 ticks, {count} commands, 4 checkpoints"
        assert run(exe, project, "--replay", replay).strip() == expected

    # Generated projects keep the twin next to their module. The same
    # script must produce the same counter regardless of the layout.
    nested = native / "pulse" / target.name
    nested.parent.mkdir()
    nested.write_bytes(source)
    run(exe, project, *LIVE, "--save-at", "4", "--save", "nested.sav")
    check_counter(project / "nested.sav", 80, 2)
    target.write_bytes((TWINS / "pulse.twin.fdg").read_bytes())
    assert "ambiguous" in run(exe, project, *LIVE, error=True).lower()
    nested.unlink()

    # An on-disk v2 edit without an explicit request must leave v1 in control.
    target.write_bytes(source)
    run(exe, project, "--save-at", "4", "--save", "compiled.sav")
    check_counter(project / "compiled.sav", 80, 1)
    for unsupported in (("--fledge-twin", "unknown"), ("--fledge-twin", "income"), LIVE + LIVE,
                        ("--fledge-twin", "../pulse"), ("--fledge-twin", "pulse:other")):
        reason = run(exe, project, *unsupported, error=True)
        assert "invalid Fledge twin module" in reason, reason
    for invalid in (b"", b"static", b"fn tick(", source + b"\0"):
        target.write_bytes(invalid)
        run(exe, project, *LIVE, error=True)
    target.write_text("fn tick(now,period,amount,pulse:long) -> long { return amount/now }",
                      encoding="utf-8")
    reason = run(exe, project, *LIVE, "--record", "trap.rpl", error=True)
    assert "division by zero" in reason and not (project / "trap.rpl").exists(), reason
    print("Pulse live v1/v2, tick zero, restore, source-free load and replay, and errors passed.")


def multiple(exe, project):
    for name in ("game.json", "map.json"):
        shutil.copyfile(PROJECT / name, project / name)
    rules = json.loads((PROJECT / "rules.json").read_text(encoding="utf-8"))
    rules["nativeModules"].append({"id": "income"})
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    (project / "rules.json").write_text(json.dumps(rules), encoding="utf-8")
    native = project / "native"
    native.mkdir()
    pulse = native / "pulse.twin.fdg"
    income = native / "income.twin.fdg"
    # End the first DATA piece inside the Pulse tick. Income follows both pieces.
    source = b"//" + b"x" * 31877 + b"\n" + (TWINS / "pulse_v2.twin.fdg").read_bytes()
    grants = b"""fn tick(now,rate,resource,amount:long) -> long {
    if now%rate==0 {
        for seat in live_players() { give(seat,resource,3*amount) }
    }
    return amount
}
"""
    help_text = subprocess.run([exe, "--help"], cwd=project, capture_output=True, text=True, timeout=60)
    assert "--fledge-twin ID" in help_text.stdout and "--fledge-twin-parity" in help_text.stdout
    assert "--lua-twin-parity" not in help_text.stdout
    pulse.write_bytes(source)
    extra = ("--fledge-twin", "income")
    forward, reverse = LIVE + extra, extra + LIVE

    def refused(options, expected):
        outputs = ("failed.rpl", "failed.sav", "failed.log")
        why = run(exe, project, *options, "--record", outputs[0], "--save-at", "1",
                  "--save", outputs[1], "--checksum-log", outputs[2], error=True)
        assert expected in why, why
        assert not any((project / file).exists() for file in (*outputs, "failed.sav.ai"))

    refused(forward, "missing Fledge twin for income")
    generated = ("--generate", "field", "--gen-params", '{"size":[36,24]}', "--gen-out", "out.json")
    refused(reverse + generated, "missing Fledge twin for income")
    assert not (project / "failed.rpl.map.json").exists() and not (project / "out.json").exists()
    income.write_bytes(b"fn tick(")
    refused(forward, "income:")
    income.write_bytes(b"fn tick(now,rate,resource,amount:long) -> long { return amount/now }")
    refused(forward, "division by zero")
    income.write_bytes(grants)
    for duplicate in (forward + LIVE, reverse + extra):
        refused(duplicate, "invalid Fledge twin module")

    # Source bytes affect the checksum. Check both actual effects independently.
    def balances(out, gold):
        assert re.findall(r" gold=(\d+)", out) == [str(gold)] * 2, out

    balances(run(exe, project, "--save-at", "1", "--save", "compiled.sav"), 20)
    check_counter(project / "compiled.sav", 20, 1)
    traces = []
    for case, options in (("forward", forward), ("reverse", reverse), ("shared", reverse + ("--cow-snapshots",))):
        save, replay, log = case + ".sav", case + ".rpl", case + ".log"
        out = run(exe, project, *options, "--save-at", "1", "--save", save, "--record", replay,
                  "--checksum-log", log, "--verify-restore-at", "2", "--verify-restore-ticks", "20")
        for method in ("snapshot", "serialized", "fresh serialized"):
            assert f"Restore OK ({method}): 20 per-tick checks, from tick 40" in out, out
        balances(out, 60)
        check_counter(project / save, 20, 2)
        assert check_records(project / replay, [(b"fledge:pulse", source), (b"fledge:income", grants)]) == 3
        checksum, = re.findall(r"^Checksum: ([a-f0-9]{16})$", out, re.M)
        sums = (project / log).read_text().splitlines()[1:]
        assert [int(line.split()[0]) for line in sums] == [20, 40, 60, 80, 80]
        assert sums[-1] == "80 " + checksum
        traces.append((checksum, sums, (project / replay).read_bytes(), (project / save).read_bytes()))
    assert traces[0] == traces[1] == traces[2], "CLI order or snapshot sharing changed the match or recording"

    run(exe, project, *reverse, *generated, "--record", "generated.rpl")
    assert (project / "generated.rpl.map.json").is_file() and (project / "out.json").is_file()
    pulse.rename(project.parent / "saved-pulse.fdg")
    income.rename(project.parent / "saved-income.fdg")
    assert not list(native.rglob("*.fdg"))
    assert "Replay OK:" in run(exe, project, "--replay", "generated.rpl")
    loaded = run(exe, project, "--load", "forward.sav", "--checksum-log", "resume.log",
                 "--save-at", "4", "--save", "end.sav")
    assert "Loaded forward.sav: t=1s" in loaded and "Checksum: " + checksum in loaded, loaded
    assert (project / "resume.log").read_text().splitlines()[1:] == sums[1:]
    balances(loaded, 60)
    check_counter(project / "end.sav", 80, 2)
    assert run(exe, project, "--replay", "reverse.rpl").strip() == "Replay OK: 80 ticks, 3 commands, 4 checkpoints"
    print("Pulse + Income, both flag orders, split edits, restore, source-free load/replay and refusals passed.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        project = Path(work) / "Pulse project"
        project.mkdir()
        exercise(args.executable.resolve(), project)
        pair = Path(work) / "Pulse and Income"
        pair.mkdir()
        multiple(args.executable.resolve(), pair)

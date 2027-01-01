"""Run a Pulse v1 headless with interpreter support through a live tick-zero edit."""
import argparse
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
    data = replay.read_bytes()
    assert data.startswith(b"RTRP\x03\0\0\0")
    offset = 8
    for _ in range(3):  # module, rules path and map path
        offset += 4 + struct.unpack_from("<I", data, offset)[0]
    # Data hash, seed, tick rate, delay, end, checksum, sampling period.
    offset += struct.calcsize("<QQIIIQI")
    count, = struct.unpack_from("<I", data, offset)
    offset += 4
    assert count == (len(source) + 31999) // 32000
    # replay.command_io writes an empty selection, entity and point, then
    # the DATA parameter and live_command.pieces packed as 64-bit words.
    command = struct.Struct("<IBBHII8x24xqI")
    piece = struct.Struct("<4Q16s5Q")
    for i in range(count):
        tick, player, flags, kind, seq, units, param, words = command.unpack_from(data, offset)
        assert (tick, player, flags, kind, units, param) == (0, 0, 2, 0x7ffe, 0, 4)
        offset += command.size
        ver, op, size, reserved, name, index, parts, total, digest, length = piece.unpack_from(data, offset)
        assert (ver, op, size, reserved, name[:size]) == (1, 4, 12, 0, b"fledge:pulse")
        expected = source[32000*i:32000*(i+1)]
        if i == 0:
            checksum = digest
        assert (index, parts, total, digest, length) == (i, count, len(source), checksum, len(expected))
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


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        project = Path(work) / "Pulse project"
        project.mkdir()
        exercise(args.executable.resolve(), project)

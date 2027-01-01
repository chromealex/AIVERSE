"""Local authority and replay, using no inference provider or network."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_gather"


def inspect_record(record, ticks):
    # Replay.cpp encode. No provider means no commands before the checkpoints.
    assert struct.unpack_from("<II", record) == (0x50525452, 3)
    offset = 8
    for name in (b"game", b"rules.json", b"map.json"):
        size, = struct.unpack_from("<I", record, offset)
        offset += 4
        assert record[offset:offset + size] == name
        offset += size
    _, seed, rate, delay, end, _, interval, count, checkpoints = struct.unpack_from(
        "<QQIIIQIII", record, offset
    )
    assert (seed, rate, delay, end, interval, count, checkpoints) == (29, 20, 2, ticks, 20, 0, ticks // 20)
    final = offset + struct.calcsize("<QQIII")
    start = offset + struct.calcsize("<QQIIIQIII")
    for index in range(checkpoints):
        tick, = struct.unpack_from("<I", record, start + index * 12)
        assert tick == (index + 1) * interval
    trailer = start + checkpoints * 12
    mode, size = struct.unpack_from("<BI", record, trailer)
    build = record[trailer + 5:]
    assert mode in (0, 1) and len(build) == size
    assert build.endswith(b"|float" if mode else b"|deterministic")
    return record[:trailer + 1], build, mode, final, start + 4


def mismatches(record):
    _, _, _, final, checkpoint = inspect_record(record, 21)
    for at in (final, checkpoint):
        copy = bytearray(record)
        copy[at] ^= 1
        yield copy


def check(games, root, numeric_mode=None):
    def run(game, *args, expected=0, error=""):
        proc = subprocess.run([game, *args], cwd=root, capture_output=True,
                              text=True, timeout=90)
        assert proc.returncode == expected, (proc.returncode, proc.stderr[-250:])
        if error:
            assert error in proc.stderr, proc.stderr[-250:]
        return proc.stdout.splitlines()

    captures = {}

    def playback(name, path, ticks, case):
        payload, build, mode, _, _ = inspect_record((root / path).read_bytes(), ticks)
        if numeric_mode is not None:
            assert mode == int(numeric_mode == "float")
        if case in captures:
            baseline, identity = captures[case]
            assert payload == baseline, (case, "native and Fledge replay data differ")
            assert identity != build, "expected independent compiler build IDs"
        else:
            captures[case] = payload, build
        for other, binary in games.items():
            if mode and other != name:
                # Replay::playableHere requires the exact producer in float.
                assert run(binary, "--replay", path, expected=2,
                           error="Replay input refused: float replay from another build") == []
            else:
                assert run(binary, "--replay", path) == [f"Replay OK: {ticks} ticks"]

    rules = json.loads((PROJECT / "rules.json").read_text(encoding="utf-8"))
    cfg = rules["nativeModules"][0]["config"]["community"]
    file = root / "rules.json"
    file.write_text(json.dumps(rules), encoding="utf-8")
    (root / "map.json").write_bytes((PROJECT / "maps/gather.json").read_bytes())
    live = ("--live", "rules.json", "map.json")
    spool = root / "jobs"
    for game in games.values():
        run(game, expected=2, error="Usage: nemi_community_llm_host")
        run(game, "--replay", "missing.rpl", expected=2, error="Replay input refused:")
        for count in ("0", "1 ", "100001"):
            run(game, *live, "jobs", "bad.rpl", count, expected=2, error="Invalid tick count")
        run(game, *live, "jobs", "bad.rpl", "1", expected=2, error="Enable community")
        assert not spool.exists() and not (root / "bad.rpl").exists()

    for mode, dialogue, strategy in (("dialogue", 2, 0), ("strategy", 0, 2), ("both", 2, 2)):
        cfg.update(llmReplyTicks=dialogue, llmStrategyTicks=strategy)
        file.write_text(json.dumps(rules), encoding="utf-8")
        for name, game in games.items():
            path = f"{name}-{mode}.rpl"
            if mode == "both":
                spool.mkdir()
                run(game, *live, "jobs", path, "1", expected=2, error="new private directory")
                spool.rmdir()
                run(game, *live, "jobs", ".", "1", expected=2, error="Cannot save replay")
                assert not spool.exists()
            folder = 'jobs "local"' if mode == "strategy" else "jobs"
            lines = run(game, *live, folder, path, "  +021")
            assert lines[0] == "Spool ready: " + json.dumps(folder)
            assert lines[-1] == "Recorded 0 commands, submitted 0; replay: " + path
            assert not (root / folder).exists()
            playback(name, path, 21, mode)
            assert not (root / folder).exists()
            if mode == "both":
                final, checkpoint = mismatches((root / path).read_bytes())
                bad = root / "bad.rpl"
                bad.write_bytes(final)
                assert run(game, "--replay", bad.name, expected=1) == ["Replay MISMATCH: 21 ticks"]
                bad.write_bytes(checkpoint)
                assert run(game, "--replay", bad.name, expected=1, error="Replay mismatch at 20") == []
                assert not spool.exists()

    # The first opportunity occurs at tick 162. Stop while the job is
    # pending, then let its two-tick lease expire without a provider.
    for ticks in (162, 180):
        for name, game in games.items():
            path = f"{name}-pending-{ticks}.rpl"
            assert run(game, *live, "jobs", path, str(ticks)) == [
                'Spool ready: "jobs"',
                "LLM request queued at tick 162",
                "Recorded 0 commands, submitted 0; replay: " + path,
            ]
            assert not spool.exists()
            playback(name, path, ticks, ticks)
            assert not spool.exists()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"))
    args = parser.parse_args()
    binaries = {"fledge": args.fledge.resolve(strict=True)}
    if args.native:
        binaries["native"] = args.native.resolve(strict=True)
    with tempfile.TemporaryDirectory() as work:
        check(binaries, Path(work), args.numeric_mode)

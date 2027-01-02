"""Local authority, file-based strategy replies and offline replay."""
import argparse
import json
import struct
import subprocess
import tempfile
import time
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_gather"


def record_header(record, ticks, commands):
    # Replay.cpp encode. Commands precede the checkpoint count.
    assert struct.unpack_from("<II", record) == (0x50525452, 3)
    offset = 8
    for name in (b"game", b"rules.json", b"map.json"):
        size, = struct.unpack_from("<I", record, offset)
        offset += 4
        assert record[offset:offset + size] == name
        offset += size
    _, seed, rate, delay, end, _, interval, count = struct.unpack_from(
        "<QQIIIQII", record, offset
    )
    assert (seed, rate, delay, end, interval, count) == (29, 20, 2, ticks, 20, commands)
    final = offset + struct.calcsize("<QQIII")
    return final, offset + struct.calcsize("<QQIIIQII"), interval


def inspect_record(record, ticks, command_bytes=0):
    final, start, interval = record_header(record, ticks, int(bool(command_bytes)))
    start += command_bytes
    checkpoints, = struct.unpack_from("<I", record, start)
    assert checkpoints == ticks // 20
    start += 4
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


def answer(game, root, path):
    spool = root / "jobs"
    job = spool / "job-1"
    ready = job / "request.json"
    assert not spool.exists()
    with subprocess.Popen([game, "--live", "rules.json", "map.json", "jobs", path, "180"],
                          cwd=root, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) as proc:
        try:
            # Both hosts publish a complete file atomically. Do not rely on
            # pipe buffering or on a fixed delay between startup and tick 162.
            deadline = time.monotonic() + 60
            while not ready.is_file():
                if proc.poll() is not None or time.monotonic() >= deadline:
                    raise AssertionError("No strategy request")
                time.sleep(0.002)
            request = json.loads(ready.read_bytes())
            assert request["schema"] == 1 and request["purpose"] == "strategy"
            assert [o["id"] for o in request["options"]] == [1, 2]
            for key in ("request", "fingerprint"):
                value = request[key]
                assert isinstance(value, str) and value.isascii() and value.isdecimal() and str(int(value)) == value
            reply = dict(schema=1, request=request["request"], fingerprint=request["fingerprint"], choice=2)
            temporary = job / "reply.tmp"
            temporary.write_text(json.dumps(reply, separators=(",", ":")), encoding="utf-8")
            temporary.replace(job / "reply.json")
            out, err = proc.communicate(timeout=30)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.communicate()
    assert proc.returncode == 0 and not err
    assert out.splitlines() == ['Spool ready: "jobs"', "LLM request queued at tick 162",
                                "Recorded 1 commands, submitted 1; replay: " + path]
    assert not spool.exists()
    return request


def answered(games, root, numeric_mode, legacy=None):
    root.mkdir()
    rules = json.loads((PROJECT / "rules.json").read_bytes())
    rules["nativeModules"][0]["config"]["community"].update(llmReplyTicks=0, llmStrategyTicks=60)
    (root / "rules.json").write_text(json.dumps(rules), encoding="utf-8")
    (root / "map.json").write_bytes((PROJECT / "maps/gather.json").read_bytes())
    # Command.h / replay.command_io: one actor, no target, zero position,
    # request id, then three 64-bit args (fingerprint halves and choice).
    command = struct.Struct("<IBBHIIQQqqqQIQQQ")
    identities = {}
    first = None
    producers = dict(games)
    if legacy:
        producers["legacy"] = legacy
    for name, game in producers.items():
        path = name + ".rpl"
        request = answer(game, root, path)
        record = (root / path).read_bytes()
        _, start, _ = record_header(record, 180, 1)
        _, build, mode, _, _ = inspect_record(record, 180, command.size)
        identities[name] = build
        if numeric_mode is not None:
            assert mode == int(numeric_mode == "float")
        (tick, player, flags, kind, seq, units, actor, target, x, y, z,
         req, count, low, high, choice) = command.unpack_from(record, start)
        # Pump polls before enqueue and submits for the following tick.
        # A busy provider may miss the first poll without changing the request.
        assert 164 <= tick < 180
        assert (player, flags, seq, units, x, y, z, count, choice) == (0, 2, 1, 1, 0, 0, 0, 3, 2)
        assert kind == (0x7ffe if name == "legacy" else 0x7ffd)
        assert target == 0xffffffff and actor & 0xffffffff != 0xffffffff
        stamp = int(request["fingerprint"])
        assert req == int(request["request"]) and (low, high) == (stamp & 0xffffffff, stamp >> 32)
        if first is None:
            first = (actor, request)
        assert first == (actor, request)
        changed = bytearray(record)
        struct.pack_into("<Q", changed, start + command.size - 8, 1)
        altered = name + "-changed.rpl"
        (root / altered).write_bytes(changed)
        readers = dict(games)
        if name == "legacy":
            readers[name] = legacy
        for other, binary in readers.items():
            if mode and other != name:
                # The ordinary playback tests cover new float builds.
                if name != "legacy":
                    continue
                if identities[other] != build:
                    result = subprocess.run([binary, "--replay", path], cwd=root, capture_output=True,
                                            text=True, timeout=30)
                    assert result.returncode == 2 and "float replay from another build" in result.stderr
                    continue
            for file in (path, altered):
                result = subprocess.run([binary, "--replay", file], cwd=root, capture_output=True,
                                        text=True, timeout=30)
                if file == altered and name != "legacy":
                    assert (result.returncode, result.stdout, result.stderr) == (1, "", "Replay mismatch at 180\n")
                else:
                    # The former LiveEdit collision only recorded the choice.
                    assert (result.returncode, result.stdout, result.stderr) == (0, "Replay OK: 180 ticks\n", "")
                assert not (root / "jobs").exists()


def check(games, root, numeric_mode=None):
    _check(games, root, numeric_mode, None)


def _check(games, root, numeric_mode, legacy):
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

    answered(games, root / "answered", numeric_mode, legacy)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("--legacy", type=Path, help="host that recorded strategy replies as LiveEdit")
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"))
    args = parser.parse_args()
    binaries = {"fledge": args.fledge.resolve(strict=True)}
    if args.native:
        binaries["native"] = args.native.resolve(strict=True)
    with tempfile.TemporaryDirectory() as work:
        _check(binaries, Path(work), args.numeric_mode, args.legacy.resolve(strict=True) if args.legacy else None)

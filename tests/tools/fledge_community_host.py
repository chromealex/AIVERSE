"""Local authority and replay, using no inference provider or network."""
import argparse
import json
import struct
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_gather"


def mismatches(record):
    # Replay.cpp encode, after the magic, version and three length-prefixed paths.
    offset = 8
    for _ in range(3):
        offset += 4 + struct.unpack_from("<I", record, offset)[0]
    _, seed, rate, delay, end, _, interval, count, checkpoints, tick = struct.unpack_from(
        "<QQIIIQIIII", record, offset
    )
    assert (seed, rate, delay, end, interval, count, checkpoints, tick) == (29, 20, 2, 21, 20, 0, 1, 20)
    final = offset + struct.calcsize("<QQIII")
    checkpoint = offset + struct.calcsize("<QQIIIQIIII")
    for at in (final, checkpoint):
        copy = bytearray(record)
        copy[at] ^= 1
        yield copy


def check(games, root):
    def run(game, *args, expected=0, error=""):
        proc = subprocess.run([game, *args], cwd=root, capture_output=True,
                              text=True, timeout=90)
        assert proc.returncode == expected, (proc.returncode, proc.stderr[-250:])
        if error:
            assert error in proc.stderr, proc.stderr[-250:]
        return proc.stdout.splitlines()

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
            for other in games.values():
                assert run(other, "--replay", path) == ["Replay OK: 21 ticks"]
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
            for other in games.values():
                assert run(other, "--replay", path) == [f"Replay OK: {ticks} ticks"]
                assert not spool.exists()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path, nargs="?")
    args = parser.parse_args()
    binaries = {"fledge": args.fledge.resolve(strict=True)}
    if args.native:
        binaries["native"] = args.native.resolve(strict=True)
    with tempfile.TemporaryDirectory() as work:
        check(binaries, Path(work))

"""Cross-check voxel_sandbox with native and Fledge headless runners."""
import argparse
import subprocess
import tempfile
from pathlib import Path


def check(native, fledge, game, root, float_mode=False):
    def run(program, *options, status=0):
        proc = subprocess.run([program, "--project", game, "--seed", "1", "--max-seconds", "10",
                               *options], cwd=root, text=True, capture_output=True, timeout=300)
        assert proc.returncode == status, (options, proc.returncode, proc.stdout[-512:], proc.stderr[-512:])
        return proc.stdout + proc.stderr

    def summary(text):
        return [s for s in text.splitlines() if s.startswith(("Player:", "Events:", "Checksum:", "  --dump:"))]

    reports = []
    for program, key in [(native, "a"), (fledge, "b")]:
        text = run(program, "--dump", "--save", key + ".sav", "--save-at", "1",
                   "--record", key + ".rpl", "--checksum-log", key + ".log")
        assert "no unit list" in text
        reports.append(summary(text))
        assert "not supported on voxel projects" in run(program, "--bench-paths", "10", status=2)
    assert reports[0] == reports[1], reports
    for ext in (".log", ".sav", ".sav.ai"):
        expected = (root / ("a" + ext)).read_bytes()
        assert expected and expected == (root / ("b" + ext)).read_bytes(), ext
    if float_mode:
        from fledge_headless_float_catalog import replay_pair
        replay_pair((root / "a.rpl").read_bytes(), (root / "b.rpl").read_bytes())
    for program, own, other in [(native, "a", "b"), (fledge, "b", "a")]:
        assert "Replay OK: 200 ticks" in run(program, "--replay", own + ".rpl")
        if float_mode:
            assert "float replay from another build (" in run(program, "--replay", other + ".rpl", status=2)
        else:
            assert "Replay OK: 200 ticks" in run(program, "--replay", other + ".rpl")
        assert summary(run(program, "--load", other + ".sav", "--dump")) == reports[0]
    plays = [summary(run(program, "--max-seconds", "1", "--playtest", name))
             for program, name in [(native, "old"), (fledge, "new")]]
    assert plays[0] == plays[1] and plays[0][-1].startswith("Checksum:"), plays
    proof = run(fledge, "--cow-snapshots", "--verify-restore-at", "1", "--verify-restore-ticks", "3")
    assert proof.count("Restore OK") == 3 and reports[0][-1] in proof
    print("Voxel save, replay, restore, per-second checksums and dump agree.", reports[0][-1])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("native", "fledge", "game"):
        parser.add_argument(key, type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        check(args.native.resolve(), args.fledge.resolve(), args.game.resolve(), Path(tmp), args.float)

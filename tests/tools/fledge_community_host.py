"""Local authority and replay, using no inference provider or network."""
import argparse
import json
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_gather"


def check(games, root):
    def run(game, *args, expected=0):
        proc = subprocess.run([game, *args], cwd=root, capture_output=True,
                              text=True, timeout=90)
        assert proc.returncode == expected, (proc.returncode, proc.stderr[-250:])
        return proc.stdout.splitlines()

    rules = json.loads((PROJECT / "rules.json").read_text(encoding="utf-8"))
    cfg = rules["nativeModules"][0]["config"]["community"]
    cfg.update(llmReplyTicks=2, llmStrategyTicks=2)
    (root / "rules.json").write_text(json.dumps(rules), encoding="utf-8")
    (root / "map.json").write_bytes((PROJECT / "maps/gather.json").read_bytes())
    for name, game in games.items():
        path = name + ".rpl"
        args = ("--live", "rules.json", "map.json", "jobs", path)
        run(game, *args, "100001", expected=2)
        assert not (root / "jobs").exists()
        (root / "jobs").mkdir()
        run(game, *args, "1", expected=2)
        (root / "jobs").rmdir()
        lines = run(game, *args, "21")
        assert lines[0].startswith("Spool ready: ")
        assert lines[-1] == "Recorded 0 commands, submitted 0; replay: " + path
        assert not (root / "jobs").exists()
        for other in games.values():
            assert run(other, "--replay", path) == ["Replay OK: 21 ticks"]
            assert not (root / "jobs").exists()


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

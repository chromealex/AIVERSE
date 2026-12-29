"""AI Director checkpoints, component rollback and native interoperability."""
import argparse
import hashlib
import json
import shutil
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_director"
LOG = "edecc5fb4575030f6b0e390c2c2d89fae0348c99a6dfdadd0b16456c6e9b30e6"
FINAL = "Checksum: 3999bea5887467eb"


# The first three actors plan. The fourth uses a pinned policy.
ROUTES = {
    "complete": ("d85a81c30227b0bf9493226b5b772c5e137744b7c6b842ef3533d36669a87850", "5048b4202d044f5a"),
    "collective": ("3f9eec851f135d94005bc362b909a60a1b7216e5338731efded9214e1f17f094", "007feb50e9d13f32"),
    "planners": ("f8ea14a4acebcab8990f4d33477e27f6f0169cdbb0cc6be26121249daafd6db2", "46c4cb3a532162dd"),
    "frozen": ("77accae42bd15b9a9662c3a7bc6a0bdf37fcf05e914f4b143f9cdd5932129b5b", "e519f58c3de1f8d1"),
    "online": ("736f7c60c4cbad1d9c6d855f57f0bd17d457d21b0784063aabb22a14f09e6096", "c525839c620e7903"),
}


def check(games, root, waypoints):
    project, seed, digest, final = PROJECT, "1", LOG, FINAL
    if waypoints:
        project = root / "planners"
        shutil.copytree(PROJECT.parent / "universal_ai", project)
        rules = project / "rules.json"
        doc = json.loads(rules.read_text(encoding="utf-8"))
        config = doc["nativeModules"][0]["config"]
        if waypoints != "complete":
            del config["decisionAnalysis"]
        if waypoints not in ("complete", "collective"):
            del config["livingWorld"]
        if waypoints in ("planners", "frozen"):
            del config["onlineLearning"]
        if waypoints == "planners":
            del config["learnedModel"]
            config["actors"] = [a for a in config["actors"] if not a.get("learned")]
        if waypoints != "complete":
            rules.write_text(json.dumps(doc), encoding="utf-8")
        seed = "29"
        digest, checksum = ROUTES[waypoints]
        final = "Checksum: " + checksum

    def run(program, *options):
        proc = subprocess.run([program, "--project", project, "--seed", seed,
                               "--max-seconds", "30", "--quiet", *options],
                              cwd=root, text=True, capture_output=True, timeout=180)
        assert not proc.returncode, (options, proc.returncode, proc.stderr[-256:], proc.stdout[-256:])
        return proc.stdout.splitlines()

    for name, program in games.items():
        lines = run(program, "--record", name + ".rpl", "--save", name + ".sav",
                    "--save-at", "5", "--checksum-log", name + ".log")
        text = (root / (name + ".log")).read_text(encoding="ascii")
        assert hashlib.sha256(text.encode("ascii")).hexdigest() == digest, name
        assert final in lines
        for args in ([], ["--cow-snapshots"]):
            result = run(program, *args, "--verify-restore-at", "4", "--verify-restore-ticks", "40")
            assert final in result and any(line.startswith("Restore OK") for line in result), result
    for name, program in games.items():
        other = "native" if name == "fledge" and "native" in games else "fledge"
        assert final in run(program, "--load", other + ".sav")
        assert "Replay OK: 600 ticks, 0 commands, 30 checkpoints" in run(program, "--replay", other + ".rpl")
        for ext in (".sav", ".sav.ai"):
            assert (root / (name + ext)).read_bytes() == (root / (other + ext)).read_bytes(), ext
        print(name, final, "OK")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("--waypoints", nargs="?", const="planners", choices=ROUTES)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        games = {"fledge": args.fledge.resolve()}
        if args.native:
            games["native"] = args.native.resolve()
        check(games, Path(work), args.waypoints)

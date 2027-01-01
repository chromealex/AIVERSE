"""AI Director checkpoints, component rollback and native interoperability."""
import argparse
import hashlib
import json
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_director"
LOG = "edecc5fb4575030f6b0e390c2c2d89fae0348c99a6dfdadd0b16456c6e9b30e6"
FINAL = "Checksum: 3999bea5887467eb"


# The first three actors plan. The fourth uses a pinned policy.
ROUTES = {
    # Compare every log row directly with the supplied native runner.
    "capture": (None, "f1c1e67689a0e714"),
    "complete": ("d85a81c30227b0bf9493226b5b772c5e137744b7c6b842ef3533d36669a87850", "5048b4202d044f5a"),
    "collective": ("3f9eec851f135d94005bc362b909a60a1b7216e5338731efded9214e1f17f094", "007feb50e9d13f32"),
    "planners": ("f8ea14a4acebcab8990f4d33477e27f6f0169cdbb0cc6be26121249daafd6db2", "46c4cb3a532162dd"),
    "frozen": ("77accae42bd15b9a9662c3a7bc6a0bdf37fcf05e914f4b143f9cdd5932129b5b", "e519f58c3de1f8d1"),
    "online": ("736f7c60c4cbad1d9c6d855f57f0bd17d457d21b0784063aabb22a14f09e6096", "c525839c620e7903"),
}


def check_capture(save):
    # PersistentEcs writes a length-prefixed key, kind, schema version and
    # payload size. A present resource starts with 1. Samples have no padding.
    key = b"ai.training.capture"
    payload = struct.pack("<B5I", 1, 5, 2, 1, 2, 5)
    for i, sample in enumerate((256, 257, 258, 22274, 22785)):
        action = 1 if i < 3 else 2
        features = [0] * 8
        features[action - 1] = 1000
        payload += struct.pack("<QI8i", sample, action, *features)
    header = struct.pack("<I", len(key)) + key + struct.pack("<BII", 2, 1, len(payload))
    assert save.count(header) == 1 and header + payload in save, "invalid training capture"


def check(games, root, waypoints):
    project, seed, digest, final = PROJECT, "1", LOG, FINAL
    if waypoints:
        project = root / "planners"
        shutil.copytree(PROJECT.parent / "universal_ai", project)
        rules = project / "rules.json"
        doc = json.loads(rules.read_text(encoding="utf-8"))
        config = doc["nativeModules"][0]["config"]
        if waypoints == "capture":
            config["authorizeCapture"] = True
            config["planning"]["capture"] = {"capacity": 5, "labels": [1, 2]}
        elif waypoints != "complete":
            del config["decisionAnalysis"]
        if waypoints not in ("complete", "collective", "capture"):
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

    logs = {}
    for name, program in games.items():
        lines = run(program, "--record", name + ".rpl", "--save", name + ".sav",
                    "--save-at", "5", "--checksum-log", name + ".log")
        text = (root / (name + ".log")).read_text(encoding="ascii")
        logs[name] = text
        if digest is not None:
            assert hashlib.sha256(text.encode("ascii")).hexdigest() == digest, name
        else:
            check_capture((root / (name + ".sav")).read_bytes())
            assert "200 " + format(766307505370806854, "016x") in text.splitlines()
        assert final in lines
        for args in ([], ["--cow-snapshots"]):
            result = run(program, *args, "--verify-restore-at", "4", "--verify-restore-ticks", "40")
            assert final in result, result
            assert [line for line in result if line.startswith("Restore ")] == [
                f"Restore OK ({mode}): 40 per-tick checks, from tick 80"
                for mode in ("snapshot", "serialized", "fresh serialized")], result
    if waypoints == "capture":
        assert logs["native"] == logs["fledge"], "capture checkpoint log"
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
    if args.waypoints == "capture" and not args.native:
        parser.error("--waypoints capture requires a native waypoint runner")
    with tempfile.TemporaryDirectory() as work:
        games = {"fledge": args.fledge.resolve()}
        if args.native:
            games["native"] = args.native.resolve()
        check(games, Path(work), args.waypoints)

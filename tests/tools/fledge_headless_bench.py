"""Replay the eight benchmark handlers on real maps, with optional native comparison."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from fledge_headless_binding import LAB

# Native deterministic seed 1 after two seconds, including the first order.
CASES = {
    "n100_idle": "29b77ede0e596ca4",
    "n100_read": "782e958abc97140d",
    "n100_unit": "ee0fad677ecd8088",
    "n100_state": "0f0b683d12760481",
    "n100_order": "2ec16e155879d8fd",
    "n100_field": "a189a73fa121bcf2",
    "n100_data": "bf25f9e5d671614c",
    "n1000_near": "cadb28cb993904ee",
}


def run(runner, root, name, label, expected, project=LAB):
    def invoke(*args):
        p = subprocess.run([runner, "--project", project / "bench", "--map", f"maps/{name}.json",
                            "--quiet", "--seed", "1", "--max-seconds", "2", *args],
                           cwd=root, text=True, capture_output=True, timeout=180)
        assert p.returncode == 0, (name, p.stderr[-250:])
        return p.stdout

    log = root / (label + ".log")
    record = label + ".rpl"
    out = invoke("--checksum-log", log.name, "--record", record)
    if expected:
        assert "Checksum: " + expected in out, (name, out[-250:])
    assert "Replay OK: 40 ticks" in invoke("--replay", record), name
    return log.read_bytes()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("--native", type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        if args.native:
            from fledge_legacy_lab import materialize
            legacy = materialize(Path(temp) / "legacy_lab")
        for name, checksum in CASES.items():
            expected = None if args.float else checksum
            result = run(args.runner.resolve(), Path(temp), name, "fdg", expected)
            if args.native:
                assert result == run(args.native.resolve(), Path(temp), name, "native", expected, legacy), name
            print(name, "OK", flush=True)

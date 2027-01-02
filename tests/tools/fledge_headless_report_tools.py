"""Compare offline headless reports and diagnostics using a pre-switch executable."""
from pathlib import Path
import json
import subprocess
import sys
import tempfile

from fledge_headless_desync import compare


def verify(before, after):
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        runs = root / "case/runs"
        reports = ("summary.json", "report.md", "report.html")

        def run(exe, args):
            p = subprocess.run([exe, *args], cwd=root, capture_output=True, timeout=30)
            return p.returncode, p.stdout, p.stderr

        def check(args, status, files=False):
            expected = run(before, args)
            assert expected[0] == status, (args, expected[0])
            paths = [root / "case" / name for name in reports] if files else []
            original = [p.read_bytes() for p in paths]
            for p in paths:
                p.write_bytes(b"stale")
            actual = run(after, args)
            assert actual == expected, (args, expected, actual)
            for path, data in zip(paths, original):
                assert path.read_bytes() == data, path.name

        report = ["--playtest-report", "case"]
        diff = ["--desync-diff", "a", "missing"]
        check(report, 2)
        check(diff, 2)
        (root / "a").write_bytes(b"garbage")
        check(diff + report, 2)
        runs.mkdir(parents=True)
        (runs / ".json").write_text("{")
        (runs / "ignored.txt").write_text("{")
        check(report, 2)
        for name in ("b", "a"):
            (runs / (name + ".json")).write_text("{")
        check(report, 2)
        for seed, name in enumerate(("b", "a"), 1):
            (runs / (name + ".json")).write_text(json.dumps(
                dict(map=name, seed=seed, result=seed, seconds=seed, incidents=[])))
        check(report, 0, True)
        check(report + diff, 2)
    print("Both report commands agree on precedence, diagnostics and three report files.")


if __name__ == "__main__":
    old, new, project = (Path(arg).resolve() for arg in sys.argv[1:])
    verify(old, new)
    compare(old, new, project, False)

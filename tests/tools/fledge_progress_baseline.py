"""The port must still have a nonzero delta after publication."""
from pathlib import Path
import runpy
import subprocess

root = Path(__file__).resolve().parents[2]
progress = runpy.run_path(str(root / "tools/fledge/progress.py"))
baseline = progress["baseline"]
release = progress["UNPORTED"]
assert baseline(release) == release
assert baseline("595c9c81b0").startswith("2b2a783bbe1d")
if subprocess.run(["git", "merge-base", "--is-ancestor", release, "HEAD"]).returncode == 0:
    assert baseline("HEAD") == release
    assert baseline("HEAD") != subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
print("progress baseline OK")

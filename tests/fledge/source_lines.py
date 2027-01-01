"""Check the bytes a fresh Git checkout gives Fledge, even with core.autocrlf=true."""
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[2]
files = subprocess.check_output(
    ["git", "-c", "core.autocrlf=true", "ls-files", "--eol", "--", "*.fdg", "tests/fledge/modules/*.txt"],
    cwd=root, text=True,
)
wrong = []
for line in files.splitlines():
    info, name = line.split("\t", 1)
    if (root / name).is_symlink():
        continue
    if "attr/text eol=lf" not in info or "w/lf" not in info:
        wrong.append(name)
if wrong:
    raise SystemExit("Expected LF in checkout and Git attributes for " + ", ".join(wrong))
print("PASS Fledge sources and module fixtures use LF")

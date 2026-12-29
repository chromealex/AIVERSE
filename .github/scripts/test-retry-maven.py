"""Run the retry wrapper against a disposable build command without network access."""
import contextlib
import io
import os
from pathlib import Path
import runpy
import sys
import tempfile
from unittest.mock import patch


run = runpy.run_path(str(Path(__file__).with_name("retry-maven.py")))["run"]
fixture = """
import pathlib, sys
counter = pathlib.Path(sys.argv[1])
index = int(counter.read_text())
counter.write_text(str(index + 1))
print(sys.argv[2 + index], file=sys.stderr)
sys.exit(0 if sys.argv[2 + index] == 'ok' else 17)
"""
missing = "      > Could not find pay-11.2.0.aar (ru.rustore.sdk:pay:11.2.0)."
limit = "Could not GET 'https://repo.maven.apache.org/maven2/org/lib.jar'. Received status code 429 from server"


def check(lines, expected, delays):
    with tempfile.TemporaryDirectory() as work, patch("time.sleep") as sleep:
        os.environ["GRADLE_USER_HOME"] = work
        modules = Path(work) / "caches" / "modules-2"
        for name in ("metadata-2.106", "files-2.1"):
            (modules / name).mkdir(parents=True)
        counter = Path(work) / "attempts"
        counter.write_text("0")
        out = io.TextIOWrapper(io.BytesIO())
        with contextlib.redirect_stdout(out):
            status = run([sys.executable, "-c", fixture, str(counter), *lines])
        assert status == expected
        assert int(counter.read_text()) == len(lines)
        assert (modules / "files-2.1").is_dir()
        assert (modules / "metadata-2.106").is_dir() == (missing not in lines)
        assert [c.args[0] for c in sleep.call_args_list] == delays
        for line in lines:
            assert line.encode() in out.buffer.getvalue()


check(["ok"], 0, [])
check([limit, "ok"], 0, [60])
check([limit.replace("GET", "HEAD"), limit, "ok"], 0, [60, 180])
check([limit] * 3, 17, [60, 180])
check([limit, "compilation failed"], 17, [60])
check([limit.replace("429", "403")], 17, [])
check([limit.replace("repo.maven.apache.org", "other.invalid")], 17, [])
check(["compilation failed"], 17, [])
check([missing, "ok"], 0, [])
check([missing, missing], 17, [])
check([limit, missing, "ok"], 0, [60])
check(["Could not find method implementation() for arguments"], 17, [])
print("PASS 12 Android build retry cases")

"""Read one explicitly selected local capture for the Workspace PULSE tools."""
import argparse
import hashlib
import io
import json
import os
from pathlib import Path
import stat
import sys

# Workspace starts this trusted script with isolated Python (-I). Never import
# from the game, caller's current directory or a trace's parent.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from analyze import analyze, VIEWS

MAX_BYTES = 16 * 1024 * 1024
MAX_ROWS = 32768


def selected(key):
    path = os.environ.get(key)
    if not path:
        raise ValueError("unset")
    file = Path(path)
    if not file.is_absolute() or file.is_symlink() or not file.is_file():
        raise ValueError("invalid input")
    with file.open("rb") as stream:
        if not stat.S_ISREG(os.fstat(stream.fileno()).st_mode):
            raise ValueError("invalid input")
        data = stream.read(MAX_BYTES + 1)
    if len(data) > MAX_BYTES or data.count(b"\n") + int(not data.endswith(b"\n")) > MAX_ROWS:
        raise ValueError("input too large")
    return io.BytesIO(data), hashlib.sha256(data).hexdigest()


def query(args):
    trace, digest = selected("AIVERSE_PULSE_CAPTURE")
    baseline = None
    if args.view == "compare":
        baseline, previous = selected("AIVERSE_PULSE_BASELINE")
    result = analyze(trace, view=args.view, baseline=baseline, limit=args.limit,
                     budget_ms=1000 / args.fps, frame=args.frame, cell_size=args.cell)
    result["snapshotOnly"] = True
    result["captureSha256"] = digest
    if baseline:
        result["baselineSha256"] = previous
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("view", choices=VIEWS)
    parser.add_argument("fps", type=int)
    parser.add_argument("cell", type=int)
    parser.add_argument("limit", type=int)
    parser.add_argument("frame", type=int, nargs="?")
    try:
        print(json.dumps(query(parser.parse_args()), allow_nan=False, separators=(",", ":")))
    except (OSError, ValueError, ArithmeticError):
        # Keep trace contents and local paths out of MCP errors.
        sys.exit(2)

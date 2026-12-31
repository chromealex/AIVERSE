"""Exercise the same wizard_catalog.fdg admission used by CMake AUTO."""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--engine", type=Path, default=Path(__file__).resolve().parents[2] / "engine/fledge")
    parser.add_argument("--work", type=Path, required=True)
    args = parser.parse_args()
    command = [args.fledge.resolve(), "run", "--interpret", "tools/wizard_catalog.fdg"]
    entry, library, leaf = "scripts/project.lua", "scripts/lib/a.lua", "scripts/lib/b.lua"
    sources = {
        entry: "local a=require('lib.a')\non('start', function() state.x=a end)",
        library: "local v=require 'lib.b'\nreturn v",
        leaf: "return 7",
    }
    with tempfile.TemporaryDirectory(dir=args.work) as folder:
        path = Path(folder).absolute() / "catalog.json"

        def check(name, files, expected):
            path.write_text(json.dumps({"sequences": [[entry]], "sources": files}), encoding="utf-8")
            result = subprocess.run([*command, path], cwd=args.engine, capture_output=True, timeout=60)
            if expected:
                if result.returncode or result.stdout.strip() != b"ok":
                    raise RuntimeError(f"{name} unexpectedly rejected")
            elif result.returncode <= 0 or result.stdout.strip() == b"ok":
                raise RuntimeError(f"{name} did not fail cleanly")

        check("reachable transitive source", sources, True)
        check("unrelated source", {**sources, "scripts/extra.lua": "return 1"}, False)
        check("missing required file", {entry: sources[entry], library: sources[library]}, False)
        check("executed float", {**sources, leaf: "return 1.5"}, False)
        check("comment float", {**sources, entry: "-- require 'lib.a'\nfunction on_start() end",
                                leaf: "return 1.5"}, True)
    print("project inventory: 5 checks passed")


if __name__ == "__main__":
    main()

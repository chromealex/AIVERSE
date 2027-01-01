"""Compare default project resolution with explicit --project on the same hosts."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile

from fledge_headless_test import fixture


def check(root, programs):
    projects = ["templates/skirmish", "override/skirmish", "packages/templates/skirmish"]
    for index, name in enumerate(projects):
        project = root / name
        fixture(project)
        path = project / "base.json"
        doc = json.loads(path.read_text())
        doc["types"]["hall"]["health"]["max"] += index
        path.write_text(json.dumps(doc))
    env = dict(os.environ, NEMI_PACKAGES_HOME="packages")
    env.pop("NEMI_TEMPLATES_DIR", None)

    def invoke(program, *args, **overrides):
        p = subprocess.run([program, "--quiet", "--seed", "7", "--workers", "0",
                            "--max-seconds", "1", *args], cwd=root,
                           env={**env, **overrides}, text=True, capture_output=True, timeout=60)
        checksums = [line for line in p.stdout.splitlines() if line.startswith("Checksum: ")]
        assert p.returncode == 0 and len(checksums) == 1, p.returncode
        return checksums[0].split()[-1]

    reference = None
    for program in programs:
        explicit = [invoke(program, "--project", name) for name in projects]
        assert len(set(explicit)) == len(projects), explicit
        if reference is not None:
            assert explicit == reference, explicit
        reference = explicit
        # The local folder wins over the package cache. A nonempty override
        # takes precedence over both. Explicit selection always wins.
        assert invoke(program) == explicit[0]
        assert invoke(program, NEMI_TEMPLATES_DIR="") == explicit[0]
        assert invoke(program, NEMI_TEMPLATES_DIR="override") == explicit[1]
        assert invoke(program, "--project", projects[2], NEMI_TEMPLATES_DIR="override") == explicit[2]
    print("Default, empty, override and explicit project OK", *reference)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, nargs="+")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        check(Path(work), [p.resolve() for p in args.runner])

"""Run BwAITests.inc scenarios against the project-installed Fledge controller."""
import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_sources

GAME = ROOT / "games/bunker-wars"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--templates", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    parser.add_argument("--filter", default="bwai_")
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    binary = args.compiler.resolve()
    pin = (ENGINE / "generated/VERSION").read_text().strip()
    if subprocess.check_output([binary, "--version"], text=True).strip() != pin:
        raise SystemExit("use the compiler pinned by engine/fledge/generated/VERSION")
    tests = GAME / "tests/bw_acceptance.fdg"
    names = re.findall(r'^test "(bwai_\w+)"', tests.read_text(), re.M)
    reference = GAME / "tests/BwAITests.inc"
    if reference.exists():
        native = re.findall(r"^TEST\((\w+)\)", reference.read_text(), re.M)
        if sorted(names) != sorted(native):
            raise SystemExit("Bunker Wars case list differs from BwAITests.inc")
    selected = sum(args.filter in name for name in names)
    if len(set(names)) != 10 or not selected:
        raise SystemExit("expected ten unique cases and a nonempty selection")
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work, prefix="bw-suite-") as tmp:
        folder = Path(tmp)
        stage_sources(folder, native=GAME / "native/project_native.fdg", ai=GAME / "native/project_ai.fdg")
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", tests, args.templates.resolve() / "shroomwars"):
            stage(path, folder)
        env = dict(os.environ, TMPDIR=tmp, CPATH=str(ROOT))
        subprocess.run([binary, "fetch", "--locked"], cwd=folder, env=env, check=True)
        flags = ["--feature", "float"] if args.float else []
        proc = subprocess.run([binary, "test", *flags, "--filter", args.filter, tests.name],
                              cwd=folder, env=env, text=True, stdout=subprocess.PIPE)
        print(proc.stdout, end="")
        if proc.returncode or not proc.stdout:
            raise SystemExit("Bunker Wars suite failed")
        result = json.loads(proc.stdout.splitlines()[-1])
        if not result.get("ok") or result.get("passed") != selected or result.get("failed") != 0:
            raise SystemExit("Bunker Wars suite incomplete")


if __name__ == "__main__":
    main()

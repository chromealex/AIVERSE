"""Stage locked standalone match tests with their actual installed templates."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_sources


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--templates", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), required=True)
    parser.add_argument("suite", choices=["parallel_tick"])
    args = parser.parse_args()
    compiler = args.compiler.resolve()
    pin = (ENGINE / "generated/VERSION").read_text().strip()
    if subprocess.check_output([compiler, "--version"], text=True).strip() != pin:
        raise SystemExit("use the pinned release compiler")
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work, prefix=args.suite + "-") as tmp:
        folder = Path(tmp)
        stage_sources(folder)
        case = ROOT / "tests/fledge/modules" / (args.suite + "_test.fdg")
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", case):
            stage(path, folder)
        env = dict(os.environ, CPATH=str(ROOT), TMPDIR=tmp, NEMI_PARALLEL_TICK="full",
                   NEMI_TEMPLATES_DIR=str(args.templates.resolve()))
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, env=env, check=True)
        flags = ["--feature", "float"] if args.numeric_mode == "float" else []
        result = subprocess.run([compiler, "test", *flags, "--filter", "parallel tick mixed", case.name],
                                cwd=folder, env=env, text=True, stdout=subprocess.PIPE)
        print(result.stdout, end="")
        result.check_returncode()
        report = json.loads(result.stdout.splitlines()[-1])
        if not report.get("ok") or report.get("passed") != 2 or report.get("failed") != 0:
            raise SystemExit("expected the grid and match tests")


if __name__ == "__main__":
    main()

"""Stage locked standalone match tests with their actual installed templates."""
import argparse
import json
import os
import re
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_sources


# Restrict selection to the test bodies of the original scenario modules.
# Tests imported from the engine are exercised by module_tests.py.
SUITES = {
    "parallel_tick": {"parallel_tick": 2},
    "ecs_derived": {"headless_derived": 6, "match_audit": 3},
    "shared_match": {
        "shared_actor": 3, "shared_cars": 4, "shared_crowd": 6, "shared_damage": 6,
        "shared_result": 3, "shared_snapshot": 2, "shared_triggerlab": 8,
        "actor_authority_stress": 1, "actor_commander": 4, "actor_prediction": 3, "actor_wire_grid": 3,
    },
}


def stage_cases(folder, suite):
    modules = ROOT / "tests/fledge/modules"
    if suite == "shared_match":
        stage(modules / "shared_arena_fixture.fdg", folder)
        for name in ("rules", "map"):
            source = ROOT / "examples/actor/last-standing" / f"{name}.json"
            (folder / f"authority_{name}.json").write_bytes(source.read_bytes())
    imports = []
    for name, count in SUITES[suite].items():
        source = modules / (name + "_test.fdg")
        tagged, actual = re.subn(r'^test "', 'test "acceptance.', source.read_text(), flags=re.M)
        if actual != count:
            raise ValueError(f"{name} has {actual} tests, expected {count}")
        (folder / source.name).write_text(tagged)
        imports.append("use " + source.stem)
    (folder / "cases.fdg").write_text("\n".join(imports) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--templates", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), required=True)
    parser.add_argument("suite", choices=list(SUITES))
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
        stage_cases(folder, args.suite)
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock"):
            stage(path, folder)
        env = dict(os.environ, CPATH=str(ROOT), TMPDIR=tmp, NEMI_PARALLEL_TICK="full",
                   NEMI_TEMPLATES_DIR=str(args.templates.resolve()))
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, env=env, check=True)
        flags = ["--feature", "float"] if args.numeric_mode == "float" else []
        result = subprocess.run([compiler, "test", *flags, "--filter", "acceptance.", "cases.fdg"],
                                cwd=folder, env=env, text=True, stdout=subprocess.PIPE)
        print(result.stdout, end="")
        result.check_returncode()
        report = json.loads(result.stdout.splitlines()[-1])
        if not report.get("ok") or report.get("passed") != sum(SUITES[args.suite].values()) or report.get("failed") != 0:
            raise SystemExit(f"{args.suite} suite incomplete")


if __name__ == "__main__":
    main()

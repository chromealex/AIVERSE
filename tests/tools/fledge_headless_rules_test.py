"""Package the lua_lab port as the headless host would, then test just its registration."""
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_rules

CHECK = r'''
use fs
use game/headless_project as projects
use game/headless_replay as files
use game/match_run
use game/rule_scripts
use headless_options as cli

fn read(path: str) -> str! = fs.read(path, 0, fs.info(path)?.size)?

test "compiled headless lua_lab" {
	let a = cli.parse(["--seed", "1"], "lab")?
	let prepared = projects.prepare(a, read)?
	if let s = prepared.wish.script { assert rule_scripts.has_function(s, "chain_heal") } else { assert false }
	let p = projects.open(a, read)?
	let rep = files.recording(p.run, "lab", p.module, p.rules_path, p.map_path, read)
	let again = projects.restore(rep, read)?
	for _ in 0..20 {
		assert match_run.step(p.run)&&match_run.step(again)
		assert match_run.checksum(p.run)==match_run.checksum(again)
	}
	let changed: fn(str) -> str! = name => ends_with(name, "lib/grid.lua") ? "return false" : read(name)?
	if let _ = projects.prepare(a, changed) { assert false } else e { assert e=="headless: changed rule script: scripts/lib/grid.lua" }
}
'''


def main():
    compiler = os.environ.get("FLEDGE", "fledge")
    project = ROOT / "tests/checksums/games/lua_lab"
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        for source in [*ENGINE.glob("*.fdg"), *ENGINE.glob("*.c"), ENGINE / "game"]:
            if source.name != "headless_binding.fdg":
                stage(source, folder)
        stage_rules(folder, ROOT / "tests/fledge/rules/lab_rules.fdg", project)
        shutil.copytree(project, folder / "lab")
        for name in ("fledge.toml", "fledge.lock"):
            shutil.copyfile(ENGINE / name, folder / name)
        (folder / "bound_test.fdg").write_text(CHECK, encoding="utf-8")
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, check=True, stdout=subprocess.DEVNULL)
        result = subprocess.run([compiler, "test", "--filter", "compiled headless", "bound_test.fdg"],
                                cwd=folder, capture_output=True, text=True)
        report = json.loads(result.stdout.splitlines()[-1])
        if result.returncode or report.get("passed") != 1:
            raise RuntimeError(report.get("errors") or report.get("tests") or result.stderr)
        print("compiled headless lua_lab: OK")


if __name__ == "__main__":
    main()

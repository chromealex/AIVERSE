"""Stage the wizard kit exactly as a project would, with both checkout line endings."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

from fledge_legacy_lab import legacy_bytes

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage_sources


CHECK = r'''
use fs
use game/headless_rules as attached
use game/rule_scripts
use game/tables
use game/wizard_binding as wizard
use game_data as data

fn read(name:str) -> str! = fs.read(name,0,fs.info(name)?.size)?

test "installed wizard rules compose with templates and map entries" {
	for folder in ["lf/","crlf/"] {
		let files:fn(str)->str! = name=>read(folder+name)
		let r = data.parse(@"{""scripts"":[""scripts/raid.lua"",""scripts/wizard/meta_bonus.lua""]}")?
		let m = data.parse(@"{""scripts"":[""scripts/wizard/meta_bonus.lua"",""scripts/wizard/tutorial.lua""]}")?
		let base = data.parse(@"{""scripts"":[""scripts/raid.lua""]}")?
		let empty = data.new_object()
		let only = attached.load(base,empty,files,none)?
		let first = attached.load(r,m,files,none)?
		let second = attached.bind(r,m,none)?
		if let a = first.script {
			if let b = second.script {
				if let c = only.script {
					assert len(a.handlers)>len(c.handlers)+4
					assert len(a.handlers)==len(b.handlers)
					tables.set_whole(a.state,"different",1)
					assert tables.whole(b.state,"different")==0
					assert rule_scripts.has_function(b,"wiz_tutorial_command")
				} else { assert false }
			} else { assert false }
		} else { assert false }
		let src = data.member(r,"$scriptSources")
		assert data.text_in(src,wizard.BONUS,"")==files(wizard.BONUS)?
		data.put(src,"scripts/wizard/meta_config.lua",data.text_of("return require('unknown')"))
		if let _ = attached.bind(r,m,none) { assert false }
		let bench = data.parse(@"{""scripts"":[""scripts/bench.lua""]}")?
		assert attached.load(bench,empty,files,none)?.script!=none
	}
}
'''


def compare(programs, scripts, folder):
    project = folder / "project"
    (project / "scripts/wizard").mkdir(parents=True)
    for name, text in scripts.items():
        if name.startswith("wizard/"):
            (project / "scripts" / name).write_text(text, encoding="utf-8")
    rules = {"resources": {"gold": {"kind": "stock", "start": 7}},
             "types": {"pawn": {"health": {"max": 100}}},
             "victory": {"mode": "survive", "seconds": 600},
             "scripts": ["scripts/wizard/meta_bonus.lua"]}
    scene = {"size": [12, 12], "players": [{"team": 1}, {"team": 2}],
             "initialVars": {"wiz_up_start": 2},
             "entities": [{"type": "pawn", "owner": i, "pos": [i*3, i*3]} for i in [1, 2]]}
    for path, obj in (("game", {"id": "test.wizard", "maps": [{"file": "map.json"}]}), ("rules", rules)):
        (project / (path+".json")).write_text(json.dumps(obj), encoding="utf-8")

    def run(program, *flags):
        cmd = [program, "--project", "project", "--max-seconds", "3", "--quiet", "--seed", "7", *flags]
        proc = subprocess.run(cmd, cwd=folder, capture_output=True, text=True, timeout=90)
        if proc.returncode:
            raise RuntimeError((proc.stderr or proc.stdout)[-300:])
        return proc.stdout.splitlines()

    for mode in ("bonus", "tutorial"):
        if mode == "tutorial":
            scene["scripts"] = ["scripts/wizard/tutorial.lua"]
        (project / "map.json").write_text(json.dumps(scene), encoding="utf-8")
        reports = []
        for i, program in enumerate(programs):
            key = str(i)
            lines = run(program, "--record", key+".rpl", "--save", key+".sav", "--save-at", "1",
                        "--checksum-log", key+".log")
            reports.append([v for v in lines if v.startswith(("Player:", "Events:", "Checksum:"))])
        assert reports[0] == reports[1] and reports[0][-1].startswith("Checksum:"), (mode, reports)
        for suffix in (".log", ".sav", ".sav.ai"):
            a, b = [(folder / (str(i)+suffix)).read_bytes() for i in range(2)]
            assert a and a == b, (mode, suffix, len(a), len(b))
        for i, program in enumerate(programs):
            other = str(1-i)
            assert run(program, "--replay", other+".rpl")[-1].startswith("Replay OK: 60 ticks")
            assert run(program, "--load", other+".sav")[-1] == reports[0][-1]
        print(mode, reports[0][-1], flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("templates", type=Path)
    parser.add_argument("--compare", nargs=2, type=Path, metavar=("NATIVE", "FLEDGE"))
    args = parser.parse_args()
    compiler = os.environ.get("FLEDGE", "fledge")
    kit = ROOT / "tools/wizard/kit/scripts/wizard"
    scripts = {
        "wizard/meta_bonus.lua": (kit / "meta_bonus.lua").read_text(encoding="utf-8"),
        "wizard/tutorial.lua": (kit / "tutorial.lua").read_text(encoding="utf-8"),
        "wizard/meta_config.lua": 'return {player=1,upgrades={{id="start",resource="gold",amount=50}}}\n',
        "wizard/tutorial_steps.lua": 'return {player=1,mode="hard",skippable=true,dim=true,always={"stop"},'
                                     'steps={{id="hello",text="tut.hello",done={next=true}}}}\n',
        "raid.lua": (args.templates / "extraction/scripts/raid.lua").read_text(encoding="utf-8"),
        "bench.lua": legacy_bytes("bench/scripts/bench.lua").decode("utf-8").replace("\r\n", "\n"),
    }
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        if args.compare:
            return compare([p.resolve(strict=True) for p in args.compare], scripts, folder)
        stage_sources(folder)
        for name in ("fledge.toml", "fledge.lock"):
            shutil.copyfile(ENGINE / name, folder / name)
        for variant, newline in (("lf", "\n"), ("crlf", "\r\n")):
            for name, text in scripts.items():
                target = folder / variant / "scripts" / name
                target.parent.mkdir(parents=True, exist_ok=True)
                # The packaged template retains its own pinned bytes.
                target.write_bytes((text if name == "raid.lua" else text.replace("\n", newline)).encode())
        (folder / "installed_test.fdg").write_text(CHECK, encoding="utf-8")
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, check=True)
        run = subprocess.run([compiler, "test", "--filter", "installed wizard", "installed_test.fdg"],
                             cwd=folder, text=True, stdout=subprocess.PIPE)
        print(run.stdout)
        if run.returncode or json.loads(run.stdout.splitlines()[-1]).get("passed") != 1:
            raise SystemExit(1)


if __name__ == "__main__":
    main()

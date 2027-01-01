"""Exercise an installer-specific id through the real interpreted CLI."""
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

CHECK = r'''
use encoding
use game/headless_cli as cli
use game/headless_project as projects
use game/match_run as sim
use game_data as data
use headless_options as options
use map_info

fn _read(name:str) -> [u8]! = encoding.bytes(map_info._read(name)?)

fn _changed(name:str) -> [u8]! {
    if ends_with(name,"clockwork.twin.fdg") { return _read("changed.fdg")? }
    return _read(name)?
}

test "installer supplies a project tick without an engine module name" {
    let setup = projects.open(options.usual("project"),map_info._read)?
    let run = setup.run
    let entries = run.g.core.native.entries
    assert len(entries)==1&&entries[0].id=="clockwork"
    let fields = entries[0].fields
    assert fields["cfg.period"]==20&&fields["cfg.amount"]==98304
    assert fields["cfg.enabled"]==1&&fields["cfg.unit"]==0&&fields["cfg.resource"]==0
    assert fields["clockwork"]==0
    for i in 0..40 {
        assert sim.step(run)
        assert fields["clockwork"]==long(1+i/20)*98304
    }
    let args = ["--project","project","--seed","5","--max-seconds","2"]
    let check = ["--fledge-twin-parity","--require-twins","--twin-ticks","40"]
    let compare = map(args,x=>x)
    for arg in check { push(compare,arg) }
    let parity = cli.run(compare,"","test",_read,(p,b)=>false)
    if parity.code!=0 { fail(parity.error+" "+parity.out) }
    let prefix = "FLEDGE TWIN PARITY "
    assert starts_with(parity.out,prefix)
    let report = data.parse(parity.out[len(prefix)..])?
    assert data.member(report,"twinned").items[0].text=="clockwork"
    assert data.member(report,"firstDivergence").text=="-1"&&data.member(report,"ticks").text=="40"

    // Only the interpreted source changes. The first grant still matches.
    let different = cli.run(compare,"","test",_changed,(p,b)=>false)
    assert different.code==1&&starts_with(different.out,prefix)
    let failed = data.parse(different.out[len(prefix)..])?
    assert data.member(failed,"firstDivergence").text=="21"
    let diff = data.member(failed,"differences").items
    assert len(diff)==1&&data.member(diff[0],"module").text=="clockwork"
    assert data.member(diff[0],"key").text=="clockwork"
    assert data.member(diff[0],"compiled").text=="196608"
    assert data.member(diff[0],"interpreted").text=="294912"

    let reasons = ["period: below 1","enabled: boolean expected","resource: unknown resource"]
    for i in 0..len(reasons) {
        let path = "invalid"+str(i)+".json"
        let bad = cli.run(args,"","test",name=>_read(ends_with(name,"rules.json") ? path : name)?,(p,b)=>false)
        assert bad.code==2&&contains(bad.error,"native module 'clockwork': "+reasons[i])
    }
    for arg in ["--fledge-twin","clockwork","--verify-restore-at","0","--verify-restore-ticks","20"] { push(args,arg) }
    let live = cli.run(args,"","test",_read,(p,b)=>false)
    if live.code!=0 { fail(live.error+" "+live.out) }
    assert contains(live.out,"Restore OK (fresh serialized)")
}
'''


def verify(work, library):
    pulse = ROOT / "tests/fledge/pulse"
    project = work / "project"
    project.mkdir()
    for name in ("game.json", "map.json"):
        stage(pulse / name, project)
    rules = json.loads((pulse / "rules.json").read_bytes())
    rules.pop("nativeModules")
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    config = project / "rules.json"
    config.write_text(json.dumps(rules), encoding="utf-8")
    body = project / "tick.inc"
    body.write_text("if now%second==0 { return state+third }\nreturn state\n", encoding="utf-8")
    command = [sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py", "new", "--fledge",
               "--project", ".", "--id", "clockwork", "--twin-tick", body.name]
    for param in ("period:int=20:1", "amount:fixed=1.5:0", "unit:type=mushroom",
                  "enabled:bool=true", "resource:resource=gold"):
        command.extend(["--param", param])
    subprocess.run(command, cwd=project, check=True, stdout=subprocess.PIPE)
    installer = project / "native/project_native.fdg"
    target = project / "native/clockwork/clockwork.twin.fdg"
    assert installer.is_file() and target.is_file()
    assert not list((project / "native").rglob("*.cpp"))
    assert not list((project / "native").rglob("CMakeLists.txt"))
    assert not list((project / "native").rglob("*.lua"))
    rules = json.loads(config.read_bytes())
    entry, = rules["nativeModules"]
    assert entry["id"] == "clockwork"
    params = entry["config"]
    assert params == {"period": 20, "amount": 1.5, "unit": "mushroom", "enabled": True, "resource": "gold"}
    assert params["enabled"] is True
    for i, patch in enumerate(({"period": 0}, {"enabled": 1}, {"resource": "missing"})):
        bad = dict(rules, nativeModules=[dict(entry, config=dict(params, **patch))])
        (work / f"invalid{i}.json").write_text(json.dumps(bad), encoding="utf-8")
    source = target.read_text(encoding="utf-8")
    assert source.count("return state+third") == 1
    changed = source.replace("return state+third", "return state+third+(now/second)*third")
    (work / "changed.fdg").write_text(changed, encoding="utf-8")
    stage_sources(work, native=installer)
    for item in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", library):
        stage(item, work)
    (work / "project_tick_test.fdg").write_text(CHECK)
    env = dict(os.environ, TMPDIR=str(work), CPATH=str(ROOT))
    for key in ("LIBRARY_PATH", "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"):
        env[key] = str(work) + (os.pathsep + env[key] if env.get(key) else "")
    compiler = os.environ.get("FLEDGE", "fledge")
    subprocess.run([compiler, "fetch", "--locked"], cwd=work, env=env, check=True)
    subprocess.run([compiler, "test", "--feature", "interpreter", "--filter", "installer supplies",
                    "project_tick_test.fdg"], cwd=work, env=env, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp), parser.parse_args().library.resolve())

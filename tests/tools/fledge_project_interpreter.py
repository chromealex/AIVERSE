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
use game/command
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

fn _install(r:sim.Run,source:str) -> ! {
    if sim.apply_data(r,"fledge:clockwork",data.bytes_of(source))!=sim.EditResult.Ok {
        fail("clockwork install: "+r.why)
    }
}

fn _issue(r:sim.Run,kind,player:int,args:[long],expected:long) -> ! {
    let c = command.new_command()
    c.tick = r.g.tick
    c.seq = 100+c.tick
    c.type_ = kind
    c.player = player
    c.param = 7
    c.args_ = args
    sim.inject(r,c)
    if !sim.step(r) { fail(r.why) }
    let fields = r.g.core.native.entries[0].fields
    assert fields["order.clockwork"]==expected
    assert fields["clockwork"]==(1+c.tick/20)*98304
}

test "installer supplies a direct command independent of the tick counter" {
    let compiled = projects.open(options.usual("project"),map_info._read)?.run
    let interpreted = projects.open(options.usual("project"),map_info._read)?.run
    _install(interpreted,map_info._read("project/native/clockwork/clockwork.twin.fdg")?)?
    for r in [compiled,interpreted] {
        let entry = r.g.core.native.entries[0]
        assert entry.command==40000&&has(entry.fields,"order.clockwork")
        assert entry.fields["order.clockwork"]==0&&entry.fields["clockwork"]==0
        _issue(r,40000,1,[35],42)?
        _issue(r,40001,1,[35],42)?
        _issue(r,40000,2,[35],42)?
        _issue(r,40000,1,[],42)?
        _issue(r,40000,1,[5],54)?
    }

    // Distinguish an actual restored command overlay from the compiled fallback.
    _install(interpreted,map_info._read("changed_order.fdg")?)?
    _issue(compiled,40000,1,[3],64)?
    _issue(interpreted,40000,1,[3],164)?
    let fresh = projects.open(options.usual("project"),map_info._read)?.run
    let issue = sim.read(fresh,sim.write(interpreted))
    if issue!="" { fail(issue) }
    assert sim.checksum(fresh)==sim.checksum(interpreted)
    for r in [interpreted,fresh] {
        _issue(r,40000,1,[3],274)?
        _install(r,"static")?
        _issue(r,40000,1,[3],284)?
        for i in 8..20 { assert sim.step(r) }
        assert r.g.tick==20
        _issue(r,40000,1,[3],294)?
    }
    assert sim.checksum(fresh)==sim.checksum(interpreted)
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
        assert fields["order.clockwork"]==0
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

    let reasons = ["period: below 1","enabled: boolean expected","resource: unknown resource",
                   "direct command requires a command number"]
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
    direct = project / "command.inc"
    grant = "return state+word(2)+word(12)"
    direct.write_text("if word(1)==1&&word(11)==1 { " + grant + " }\nreturn state\n", encoding="utf-8")
    command = [sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py", "new", "--fledge",
               "--project", ".", "--id", "clockwork", "--twin-tick", body.name,
               "--command", "40000", "--twin-command", direct.name]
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
    assert entry["id"] == "clockwork" and entry["command"] == 40000
    params = entry["config"]
    assert params == {"period": 20, "amount": 1.5, "unit": "mushroom", "enabled": True, "resource": "gold"}
    assert params["enabled"] is True
    for i, patch in enumerate(({"period": 0}, {"enabled": 1}, {"resource": "missing"})):
        bad = dict(rules, nativeModules=[dict(entry, config=dict(params, **patch))])
        (work / f"invalid{i}.json").write_text(json.dumps(bad), encoding="utf-8")
    missing = dict(entry)
    del missing["command"]
    (work / "invalid3.json").write_text(json.dumps(dict(rules, nativeModules=[missing])), encoding="utf-8")
    source = target.read_text(encoding="utf-8")
    assert source.count("return state+third") == 1
    changed = source.replace("return state+third", "return state+third+(now/second)*third")
    (work / "changed.fdg").write_text(changed, encoding="utf-8")
    assert source.count(grant) == 1
    changed_order = source.replace(grant, "return state+100+word(2)+word(12)")
    (work / "changed_order.fdg").write_text(changed_order, encoding="utf-8")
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

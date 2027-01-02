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
use game/components
use game/num
use game/sides
use game/headless_cli as cli
use game/headless_project as projects
use game/match_run as sim
use game/native_fields as wire
use game/twin_hook
use game/match_setup as setup
use game/project_modules as mods
use game/native_registry as reg
use game/rule_scripts as script
use game/native
use project_native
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

// Native.cpp folds a candidate against a copy of the current NativeState.
// Even a successful adoptState check must not migrate the live store.
fn _probe(x:wire.Projection,seen:[long],permit:[bool]) -> bool {
    push(seen,x.fields["order.clockwork"])
    x.fields["order.clockwork"] = -1
    x.fields["cfg.amount"] = 0
    x.fields["temporary"] = 9
    x.arrays["history"][0] = -1
    x.arrays["temporary"] = [9]
    return permit[0]
}

fn _unchanged(r:sim.Run,expected:long) -> ! {
    let me = r.g.core.native
    let fields = me.entries[0].fields
    let arrays = me.legacy["clockwork"]
    assert fields["order.clockwork"]==expected&&fields["cfg.amount"]==98304
    assert !has(fields,"temporary")&&!has(arrays,"temporary")
    assert arrays["history"][0]==17&&arrays["history"][1]==23
}

fn _initial(x:reg.Context,permit:bool) -> native.Entry! {
    let e = project_native.install(x.r,x.s,x.id,x.config,x.map_,x.placed,x.command)?
    x.r.g.core.native.adopters[x.id] = state=>_decide(state,permit)
    return e
}

fn _decide(state:wire.Projection,permit:bool) -> bool {
    state.fields["order.clockwork"] = -100
    return permit
}

test "installer supplies a state check for initial mod logic" {
    let rules = data.parse(map_info._read("project/rules.json")?)?
    let source = map_info._read("changed_order.fdg")?
    data.put(data.member(rules,"nativeModules").items[0],"modTwin",data.text_of(source))
    for permit in [false,true] {
        let w = setup._small(map_info._read("project/map.json")?)
        w.rules = data.write(rules)
        w.delay = 0
        let log = script.scripts()
        w.script = log
        let d = reg.Definition {id:"clockwork",version:1,create:x=>_initial(x,permit)?}
        let r = setup.begin_with(w,(r,s,doc,level,placed)=>mods.attach_registered(r,s,doc,level,placed,[d]))?.run
        assert sim.data_state(r,"fledge:clockwork")== (permit ? source : "static")
        assert any(log.said,line=>contains(line.text,"the twin refuses the module's state"))==!permit
        _issue(r,40000,1,[3],permit ? 110 : 10)?
    }
}

test "installer supplies detached adoption even for cached live programs" {
    let r = projects.open(options.usual("project"),map_info._read)?.run
    let me = r.g.core.native
    let target = "fledge:clockwork"
    let active = map_info._read("changed_order.fdg")?
    let candidate = map_info._read("changed.fdg")?
    _install(r,active)?
    _issue(r,40000,1,[3],110)?
    me.legacy["clockwork"]["history"] = [17,23]
    let seen:[long] = []
    let permit = [false]
    me.adopters["clockwork"] = x=>_probe(x,seen,permit)
    let before = sim.checksum(r)
    let recorded = len(r.executed)
    for i in 0..2 {
        assert sim.apply_data(r,target,data.bytes_of(candidate))==sim.EditResult.Refused
        assert r.why=="the module refuses the current state"
        assert has(me.bindings["clockwork"].programs,candidate)
        assert len(seen)==i+1&&seen[i]==110
        assert sim.data_state(r,target)==active&&len(r.executed)==recorded
        _unchanged(r,110)?
        assert sim.checksum(r)==before
    }
    // The parity runner installs a prepared program without a live-data fold.
    if let _ = twin_hook.install_program(r,"clockwork",me.bindings["clockwork"].programs[candidate]) {
        assert false
    } else why { assert why=="the module refuses the current state" }
    assert len(seen)==3&&seen[2]==110
    _unchanged(r,110)?
    // A rejected replacement must leave the previous +100 callback installed.
    _issue(r,40000,1,[3],220)?
    permit[0] = true
    _install(r,candidate)?
    assert len(seen)>3&&seen[3]==220
    assert sim.data_state(r,target)==candidate
    _unchanged(r,220)?
    _issue(r,40000,1,[3],230)?
    for i in 3..21 { assert sim.step(r) }
    assert me.entries[0].fields["clockwork"]==294912
    permit[0] = false
    let probes = len(seen)
    _install(r,"static")?
    assert len(seen)==probes&&sim.data_state(r,target)=="static"
    _unchanged(r,230)?
}

fn _buy(r:sim.Run,choice,gold:long) -> ! {
    let c = command.new_command()
    c.tick = r.g.tick
    c.seq = 200+c.tick
    c.type_ = components.CMD_SCRIPT
    c.player = 1
    c.param = 0
    c.args_ = [choice]
    sim.inject(r,c)
    if !sim.step(r) { fail(r.why) }
    assert sides.of(r.g,r.g.player_economy,1).stock[0]==num.of(gold)
    let me = r.g.core.native
    assert me.script_error==""
    assert me.entries[0].fields["clockwork"]==98304
    assert me.entries[0].fields["order.clockwork"]==10
}

test "installer supplies scripted purchases and a built-in command filter" {
    let compiled = projects.open(options.usual("project"),map_info._read)?.run
    let interpreted = projects.open(options.usual("project"),map_info._read)?.run
    _install(interpreted,map_info._read("project/native/clockwork/clockwork.twin.fdg")?)?
    for r in [compiled,interpreted] {
        // Direct orders bypass the built-in filter. Tick zero posts the first grant.
        _issue(r,40000,1,[3],10)?
        _buy(r,1,37)? // filter denies seq 201
        _buy(r,2,37)? // valid argument, but script declines it
        _buy(r,1,27)? // accepted, one debit
    }
    // Change both callbacks. A fresh load must recover the edited pair.
    _install(interpreted,map_info._read("changed_buy.fdg")?)?
    let fresh = projects.open(options.usual("project"),map_info._read)?.run
    let issue = sim.read(fresh,sim.write(interpreted))
    if issue!="" { fail(issue) }
    for r in [interpreted,fresh] {
        _buy(r,2,27)? // edited filter denies seq 204
        _buy(r,1,27)? // edited script declines the former choice
        _buy(r,2,17)?
        _install(r,"static")?
        _buy(r,2,17)?
        _buy(r,1,7)?
        _buy(r,1,7)? // insufficient balance
    }
    assert sim.checksum(fresh)==sim.checksum(interpreted)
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
    let prepared = projects.open(options.usual("project"),map_info._read)?
    let run = prepared.run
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


PAIR = r'''
use encoding
use game/headless_cli as cli
use game/headless_project as projects
use game/match_run as sim
use game_data as data
use headless_options as options
use map_info

fn _read(name:str) -> [u8]! = encoding.bytes(map_info._read(name)?)

fn _edit(r:sim.Run,id,source:str) -> ! {
    if sim.apply_data(r,"fledge:"+id,data.bytes_of(source))!=sim.EditResult.Ok {
        fail(id+": "+r.why)
    }
}

fn _counters(r:sim.Run,a,b:long) -> ! {
    let entries = r.g.core.native.entries
    assert len(entries)==2&&entries[0].id!=entries[1].id
    for e in entries {
        if e.id=="clockwork" {
            assert e.fields["clockwork"]==a&&!has(e.fields,"metronome")
            assert e.fields["order.clockwork"]==0
        } else {
            assert e.id=="metronome"&&e.fields["metronome"]==b&&!has(e.fields,"clockwork")
        }
    }
}

test "installer supplies two independent clocks through the project dispatcher" {
    let args = ["--project","project","--seed","5","--fledge-twin-parity","--require-twins","--twin-ticks","41"]
    let reply = cli.run(args,"","test",_read,(p,b)=>false)
    if reply.code!=0 { fail(reply.error+" "+reply.out) }
    let prefix = "FLEDGE TWIN PARITY "
    assert starts_with(reply.out,prefix)
    let report = data.parse(reply.out[len(prefix)..])?
    let ids = map(data.member(report,"twinned").items,item=>item.text)
    assert len(ids)==2&&contains(ids,"clockwork")&&contains(ids,"metronome")
    assert data.member(report,"firstDivergence").text=="-1"&&data.member(report,"ticks").text=="41"

    let r = projects.open(options.usual("project"),map_info._read)?.run
    _counters(r,0,0)?
    assert sim.step(r)
    _counters(r,98304,7)?
    let a = map_info._read("double.fdg")?
    let b = map_info._read("triple.fdg")?
    _edit(r,"clockwork",a)?
    _edit(r,"metronome",b)?
    // Ticks 1..20 inclusive: one double fixed grant and four triple integer grants.
    for i in 1..21 { assert sim.step(r) }
    _counters(r,294912,91)?
    let fresh = projects.open(options.usual("project"),map_info._read)?.run
    let issue = sim.read(fresh,sim.write(r))
    if issue!="" { fail(issue) }
    assert sim.checksum(fresh)==sim.checksum(r)
    for world in [r,fresh] {
        assert sim.data_state(world,"fledge:clockwork")==a
        assert sim.data_state(world,"fledge:metronome")==b
        _counters(world,294912,91)?
        // Both restored callbacks must execute before reverting only the first.
        for i in 21..41 { assert sim.step(world) }
        _counters(world,491520,175)?
        _edit(world,"clockwork","static")?
        assert sim.data_state(world,"fledge:metronome")==b
        for i in 41..61 { assert sim.step(world) }
        _counters(world,589824,259)?
    }
    assert sim.checksum(fresh)==sim.checksum(r)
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
    rules["resources"] = {"gold": {"kind": "stock", "start": 37}}
    rules["commands"] = {"buy": {"native": "clockwork", "cost": {"gold": 10},
                                 "args": {"choice": {"min": 0, "max": 3}}}}
    config = project / "rules.json"
    config.write_text(json.dumps(rules), encoding="utf-8")
    body = project / "tick.inc"
    body.write_text("if now%second==0 { return state+third }\nreturn state\n", encoding="utf-8")
    direct = project / "command.inc"
    grant = "return state+word(2)+word(12)"
    direct.write_text("if word(1)==1&&word(11)==1 { " + grant + " }\nreturn state\n", encoding="utf-8")
    scripted = project / "script_command.inc"
    choice = "word(12)==1"
    scripted.write_text('return name=="buy"&&now==word(4)&&second==20&&third==98304&&state==third'
                        '&&word(1)==1&&word(11)==1&&' + choice + '\n', encoding="utf-8")
    gate = project / "filter.inc"
    allow = "word(5)!=201"
    gate.write_text('return name==""&&now==word(4)&&second==20&&third==98304&&state==third'
                    '&&' + allow + '\n', encoding="utf-8")
    command = [sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py", "new", "--fledge",
               "--project", ".", "--id", "clockwork", "--twin-tick", body.name,
               "--command", "40000", "--twin-command", direct.name,
               "--twin-script-command", scripted.name, "--twin-filter", gate.name]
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
    assert source.count(choice) == source.count(allow) == 1
    changed_buy = source.replace(choice, "word(12)==2").replace(allow, "word(5)!=204")
    (work / "changed_buy.fdg").write_text(changed_buy, encoding="utf-8")
    run_checks(work, library, installer, CHECK)

    # Reuse the exact single-module project, then promote its installer with a second CLI call.
    second = [sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py", "new", "--fledge",
              "--project", ".", "--id", "metronome", "--twin-tick", body.name,
              "--param", "period:int=5:1", "--param", "amount:int=7:0"]
    subprocess.run(second, cwd=project, check=True, stdout=subprocess.PIPE)
    assert target.read_text(encoding="utf-8") == source
    assert {m["id"] for m in json.loads(config.read_bytes())["nativeModules"]} == {"clockwork", "metronome"}
    dispatcher = installer.read_text(encoding="utf-8")
    for module in ("clockwork", "metronome"):
        name = f"nemi_install_{module}_module"
        assert (project / "fledge" / (name + ".fdg")).is_file()
        assert "use " + name + " " in dispatcher
    paired = work / "paired"
    paired.mkdir()
    stage(project, paired)
    other = (project / "native/metronome/metronome.twin.fdg").read_text(encoding="utf-8")
    assert other.count("return state+third") == 1
    for text, factor, name in ((source, 2, "double"), (other, 3, "triple")):
        edited = text.replace("return state+third", f"return state+{factor}*third")
        (paired / f"{name}.fdg").write_text(edited, encoding="utf-8")
    run_checks(paired, library, installer, PAIR)


def run_checks(work, library, installer, checks):
    stage_sources(work, native=installer, interpreter=True)
    for item in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", library):
        stage(item, work)
    (work / "project_tick_test.fdg").write_text(checks, encoding="utf-8")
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

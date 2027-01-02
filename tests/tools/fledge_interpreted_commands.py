"""Run command-only Fledge overlays with the real library and Income installer."""
import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_sources

CHECK = r'''
use game/command
use game/components
use game/match_run as sim
use game/match_setup as setup
use game/native
use game/num
use game/rule_scripts as script
use game/sides
use game_data as data

const SOURCE = @"fn hooks() -> long = 14
fn command(now,rate,resource,amount:long) -> long {
    if order(0)==40000&&order(1)==1&&order(11)==1&&order(12)==71 {
        give(order(1),resource,65536)
        return amount+65536
    }
    return amount
}
fn script_command(now,rate,resource,amount:long) -> long {
    if order_name()==""buy""&&order(12)==1 { order_accept(true) }
    return amount
}
fn filter_command(now,rate,resource,amount:long) -> long {
    if order(5)==1 { order_accept(false) }
    return amount
}"

fn _match(s:script.Scripts,declare:bool) -> sim.Run! {
    let rules = @"{""resources"":{""gold"":{""kind"":""stock"",""start"":17}},""types"":{""pawn"":{""hp"":40}},""victory"":{""mode"":""survive"",""seconds"":600},""nativeModules"":[{""id"":""income"",""command"":40000}],""commands"":{""buy"":{""native"":""income"",""args"":{""choice"":{""min"":0,""max"":3}},""cost"":{""gold"":10}}}}"
    let m = setup.begin(setup.Wish {
        rules,map_:@"{""size"":[8,8],""players"":[{""team"":1},{""team"":2}],""entities"":[{""type"":""pawn"",""owner"":1,""pos"":[1,1]},{""type"":""pawn"",""owner"":2,""pos"":[6,6]}]}",
        seed:1,rate:20,ways:-1,host:none,script:s,delay:0,record:true,role:sim.Role.Offline
    })?
    // Stock Income does not declare a filter. Opt in only on this fixture.
    if declare {
        let me = m.run.g.core.native
        me.declared["income"] = native.NATIVE_HOOK_COMMAND
        me.hooks |= native.NATIVE_HOOK_COMMAND
    }
    return m.run
}

fn _apply(r:sim.Run,source:str) -> ! {
    if sim.apply_data(r,"fledge:income",data.bytes_of(source))!=sim.EditResult.Ok {
        fail("cannot install order program: "+r.why)
    }
}

fn _direct() -> command.Command {
    let c = command.new_command()
    c.type_ = 40000
    c.player = 1
    c.args_ = [71]
    return c
}

fn _gold(r:sim.Run) -> num.Num = sides.of(r.g,r.g.player_economy,1).stock[0]

test "interpreted command callbacks follow NativeLua defaults and restore static" {
    let s = script.scripts()
    let base:[long] = []
    s.native_orders["income"] = (d,c)=>_base(base,c)
    let r = _match(s,true)?
    let me = r.g.core.native
    let fields = me.entries[0].fields
    _apply(r,SOURCE)?
    // No tick bit. The compiled system must still pay five at tick zero.
    assert sim.step(r)&&_gold(r)==num.of(22)
    let c = _direct()
    c.seq = 1
    assert !native.filter_command(me,c)
    c.seq = 2
    assert native.filter_command(me,c)
    native.command(me,c)
    assert fields["amount"]==6*65536&&_gold(r)==num.of(23)
    let dispatch = s.native_orders["income"]
    c.type_ = components.CMD_SCRIPT
    c.args_[0] = 1
    assert dispatch(s.commands[0],c)
    c.args_[0] = 0
    assert !dispatch(s.commands[0],c)&&len(base)==0
    assert me.script_error==""
    _apply(r,"static")?
    assert !has(me.filters,"income")&&!has(me.commands,"income")
    let original = s.native_orders["income"]
    assert original(s.commands[0],c)&&len(base)==1
    native.command(me,_direct())
    assert fields["amount"]==6*65536&&_gold(r)==num.of(23)
}

fn _base(calls:[long],c:command.Command) -> bool {
    push(calls,c.param)
    return true
}

test "interpreted command filter admission, denial, cost and fresh restore" {
    let ordinary = _match(script.scripts(),false)?
    assert sim.apply_data(ordinary,"fledge:income",data.bytes_of(SOURCE))==sim.EditResult.Refused
    assert !has(ordinary.g.core.native.commands,"income")
    let s = script.scripts()
    let r = _match(s,true)?
    _apply(r,SOURCE)?
    // GameCore filters built-ins only. A 40000 native command bypasses it.
    let denied = _direct()
    denied.type_ = components.CMD_SCRIPT
    denied.args_ = [1]
    denied.seq = 1
    sim.inject(r,denied)
    assert sim.step(r)&&_gold(r)==num.of(22)
    let other = _match(script.scripts(),true)?
    let issue = sim.read(other,sim.write(r))
    if issue!="" { fail(issue) }
    for world in [r,other] {
        let c = _direct()
        c.tick = world.g.tick
        c.seq = 2
        sim.inject(world,c)
        let buy = _direct()
        buy.tick = world.g.tick
        buy.type_ = components.CMD_SCRIPT
        buy.seq = 3
        buy.args_ = [1]
        sim.inject(world,buy)
        assert sim.step(world)&&_gold(world)==num.of(13)
    }
    assert sim.checksum(other)==sim.checksum(r)
}

test "interpreted command traps preserve filter and scripted defaults but stop the match" {
    for filter_ in [false,true] {
        let s = script.scripts()
        let r = _match(s,true)?
        let me = r.g.core.native
        let header = filter_ ? "8\nfn filter_command" : "4\nfn script_command"
        _apply(r,"fn hooks() -> long = "+header+"(now,rate,resource,amount:long) -> long { return order(99) }")?
        let c = _direct()
        if filter_ { assert native.filter_command(me,c) }
        else {
            let handler = s.native_orders["income"]
            assert !handler(s.commands[0],c)
        }
        assert contains(me.script_error,"invalid order index")
        assert !sim.step(r)&&contains(r.why,"invalid order index")
    }
}
'''


def verify(work, library):
    stage_sources(work, interpreter=True)
    for item in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", library):
        stage(item, work)
    case = "interpreted_commands_test.fdg"
    (work / case).write_text(CHECK)
    env = dict(os.environ, TMPDIR=str(work), CPATH=str(ROOT))
    for key in ("LIBRARY_PATH", "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"):
        env[key] = str(work) + (os.pathsep + env[key] if env.get(key) else "")
    compiler = os.environ.get("FLEDGE", "fledge")
    subprocess.run([compiler, "fetch", "--locked"], cwd=work, env=env, check=True)
    for mode in ([], ["--feature", "float"]):
        subprocess.run([compiler, "test", "--feature", "interpreter", *mode,
                        "--filter", "interpreted command", case], cwd=work, env=env, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp), parser.parse_args().library.resolve())

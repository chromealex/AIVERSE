"""Run original and edited Income twins. Native comparison needs createIncomeModule."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
EDIT = r"""--[==[ invalid Lua must stay in the comment ]=] end ]==]
function tick(s)
    local function sum(n)
        if n == 0 then return 0 end
        return n + sum(n - 1)
    end
    if sum(4) ~= 10 then error('recursion') end
    local k = 'am\x6f\117nt'
    if k ~= [=[amount]=] then error('wrong key') end
    local mask = 1 | 2 ~ 3 & 1 << 2 + 1
    if mask ~= 3 or ~0 & 255 ~= 0xFF then error('mask') end
    if (-1 >> 1) ~= 0x7fffffffffffffff or 1 >> -63 ~= 0x8000000000000000 then error('shift') end
    if -7 // 3 ~= -3 or 0x8000000000000000 // -1 ~= 0x8000000000000000 then error('division') end
    local i = 0
    repeat
        i = i + 1
        local done = i == 3
    until done
    while i > 0 do
        i = i - 1
        if i == 1 then break end
    end
    if '\u{20ac}' == '€' and 'go\z
       ld' == 'gold' then s.v[k] = s.v[k] + i end
end
"""


DRAWS = """function tick(s)
    local x=game.random()
    print('draw',fx.rawof(x),x,math.random(7),game.random(-12,19),math.random(1,4294967295))
    game.log('extra',math.random(fx(7,2),fx(17,2),0),game.random(0,0),fx.rawof(math.random()))
    print(true,false,nil,s,{},fx(-1,3))
    game.log(true,false,nil,s,{},fx(-1,3))
end
"""
# Income's native Lua sandbox writes diagnostics to stderr even under --quiet.
DIAGNOSTICS = (b"[lua:income] draw\t14423\t0.2201\t1\t2\t2502330789\n"
               b"[lua:income] extra 6 0 41966\n"
               b"[lua:income] true\tfalse\tnil\ttable\ttable\t-0.3333\n"
               b"[lua:income] boolean boolean nil table table -0.3333\n")


# 40 ticks x 500 operand pairs. Compare per-tick digests from the original
# ScriptIeee Lua bindings, including subnormal operands and infinities.
IEEE_SWEEP = """
    local t=game.tick()
    if t<40 then
        local x,y=12345+t,23456-t
        local hash=0
        for i=1,500 do
            x=x*6364136223846793005+1442695040888963407
            y=y*2862933555777941757+3037000493
            local a,b=x>>32,y>>32
            if i%7==0 then a=a&0x807fffff end
            if i%11==0 then b=0x7f800000 end
            hash=hash*31+f32.add(a,b)
            hash=hash*31+f32.sub(a,b)
            hash=hash*31+f32.mul(a,b)
            hash=hash*31+f32.div(a,b)
            hash=hash*31+f32.sqrt(a)
            hash=hash*31+f64.add(x,y)
            hash=hash*31+f64.sub(x,y)
            hash=hash*31+f64.mul(x,y)
            hash=hash*31+f64.div(x,y)
            hash=hash*31+f64.sqrt(x)
        end
        print(t,hash)
    end
"""


def draws(project, runner, quiet):
    (project / "native/income.twin.lua").write_text(DRAWS, encoding="utf-8")
    run = subprocess.run([runner, "--project", ".", "--lua-twin-parity", "--require-twins",
                          "--seed", "37", "--twin-ticks", "42", *quiet],
                         cwd=project, capture_output=True, timeout=30)
    assert run.stderr == DIAGNOSTICS, run.stderr[:512]
    assert run.returncode == 1 and run.stdout.startswith(b"LUA TWIN PARITY "), run.returncode
    result = json.loads(run.stdout[len(b"LUA TWIN PARITY "):])
    # Drawing from the match RNG changes the world relative to unmodified Income.
    assert result["firstDivergence"] == result["ticks"] == 1 and not result["errors"], result
    return result


def check(project, runner, source, cap, duplicate=False, refusal=None, sweep=False):
    first = project / "native"
    if duplicate:
        other = first / "a.b"
        other.mkdir(exist_ok=True)
        (other / "income.twin.lua").write_text(EDIT, encoding="utf-8")
        first = first / "a"
        first.mkdir(exist_ok=True)
    (first / "income.twin.lua").write_text(source, encoding="utf-8")
    rules = {"types": {"pawn": {"health": {"max": 40}}},
             "victory": {"mode": "survive", "seconds": 600},
             "resources": {"gold": {"kind": "stock", "start": 0, "capped": cap, "storage": 7}},
             "nativeModules": [{"id": "income"}]}
    (project / "rules.json").write_text(json.dumps(rules), encoding="utf-8")
    run = subprocess.run([runner, "--project", ".", "--lua-twin-parity", "--require-twins",
                          "--seed", "37", "--twin-ticks", "42"], cwd=project, timeout=30,
                         capture_output=True, text=True)
    if sweep:
        assert len(run.stderr.splitlines()) == 40, run.stderr[:250]
        digest = hashlib.sha256(run.stderr.encode("utf-8")).hexdigest()
        assert digest == "5de3eafb37cc6766926e3932f21cdda07af64389d6185929dfef2874cae22d3c", digest
    prefix = "LUA TWIN PARITY "
    assert run.stdout.startswith(prefix), (run.returncode, run.stderr)
    report = json.loads(run.stdout[len(prefix):])
    if refusal:
        assert run.returncode == 1 and not report["ok"] and report["ticks"] == 0, report
        assert report["twinned"] == [] and report["refused"] == ["income: " + refusal], report
        return report
    assert report["twinned"] == ["income"] and not report["refused"] and not report["errors"], report
    divergence = 1 if source == EDIT else 21 if cap else -1
    assert report["firstDivergence"] == divergence and report["ok"] == (divergence < 0), report
    assert report["ticks"] == (42 if divergence < 0 else divergence), report
    assert run.returncode == int(divergence > 0), report
    if source == EDIT:
        assert report["differences"] == [{"module": "income", "key": "amount",
                                          "cpp": "327680", "lua": "327681"}], report
    else:
        assert not report["differences"], report
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, nargs="+")
    args = parser.parse_args()
    original = (ROOT / "examples/native/income/income.twin.lua").read_text(encoding="utf-8")
    multiple = """local function payout(player, resource, amount)
    local x,y=amount,resource
    x,y=y,x
    return player,x,y
end
""" + original.replace("game.give(p, resource, amount)", "game.give(payout(p, resource, amount))")
    variadic = """local function payout(...)
    return select(-3, ...)
end
""" + original.replace("game.give(p, resource, amount)", "game.give(payout(0, p, resource, amount))")
    scoped = """local bump <const>, scale <const> = 2, 1
local function payout(player, resource, amount)
    local extract
    do
        local amount <const> = amount * scale + bump
        local function read() return amount - bump end
        extract = read
    end
    return player, resource, extract()
end
""" + original.replace("game.give(p, resource, amount)", "game.give(payout(p, resource, amount))")
    methods = """local HALF <const> = fx('0.5')
local function payout(player, resource, amount)
    local ratio = fx.new(1, 2)
    if not fx.is(amount) or HALF:rawof() ~= ratio:rawof() then error('fx') end
    local one = fx(-4):abs():sqrt():min(1)
    if one:rawof() ~= fx.ONE_RAW then error('unit') end
    return player, resource, fx.lerp(amount - one, amount + one, ratio)
end
""" + original.replace("game.give(p, resource, amount)", "game.give(payout(p, resource, amount))")
    text = methods.replace("    return player, resource, fx.lerp", """
    if 'value=' .. amount ~= 'value=5' or tostring(HALF) ~= '0.5' then error('fx text') end
    return player, resource, fx.lerp""")
    assert text != methods
    assert all("game.give(payout(" in source for source in (multiple, variadic, scoped, methods, text))
    with tempfile.TemporaryDirectory() as temp:
        project = Path(temp)
        (project / "native").mkdir()
        (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}', encoding="utf-8")
        (project / "a.json").write_text(json.dumps({
            "size": [12, 12], "players": [{"name": "Ann"}, {"name": "Bob"}],
            "entities": [{"type": "pawn", "pos": [3, 3], "owner": 1}]}), encoding="utf-8")
        reference = None
        for source, cap in ((original, False), (original, True), (EDIT, False)):
            reports = [check(project, p.resolve(), source, cap) for p in args.runner]
            assert all(row == reports[0] for row in reports), reports
            if source == original:
                for runner in args.runner:
                    for helper in (multiple, variadic, scoped, methods, text):
                        assert check(project, runner.resolve(), helper, cap) == reports[0]
            if reference is None:
                reference = reports[0]
            print("Income", "edited" if source == EDIT else "original", "cap", cap,
                  "first divergence", reports[0]["firstDivergence"], flush=True)
        sweep = original.replace("function tick(s)", "function tick(s)" + IEEE_SWEEP)
        for runner in args.runner:
            assert check(project, runner.resolve(), sweep, False, sweep=True) == reference
        print("Income f32/f64 20000 operand pairs OK", flush=True)
        logged = [draws(project, p.resolve(), flags) for p in args.runner for flags in ([], ["--quiet"])]
        assert all(result == logged[0] for result in logged)
        print("Income sandbox diagnostics and random draws OK", flush=True)
        for source, refusal in (("static", None), ("", "refused"),
                                ("function tick(s) end" + " " * 262145, "payload size")):
            reports = [check(project, p.resolve(), source, False, refusal=refusal) for p in args.runner]
            assert all(row == reports[0] for row in reports), reports
            if not refusal:
                assert reports[0] == reference
        print("Income live reset and payload limits OK", flush=True)
        # Script.cpp rejects floats before the Lua parser or any hook.
        prefix = "--[=[3.5\n]=]\nfunction tick(s)\n local x="
        for literal in ("0x1.Ap-3", ".25", "1e+4", "0XABCP3", "2.", "1..2"):
            refusal = f'lua:income: income.twin.lua:4: float literal {literal} - use fx("{literal}") or an integer'
            for runner in args.runner:
                check(project, runner.resolve(), prefix + literal + "\nend", False, refusal=refusal)
        print("Income decimal and hexadecimal simulation diagnostics OK", flush=True)
        # NativeLua.cpp runs top-level initializers before inspecting globals.
        for source, reason in (
                ("tick=nil", None), ("-- no overrides", None),
                ("tick=false", "tick: must be a function"),
                ("command=42", "command: must be a function"),
                ("function filter_command(s,c) end",
                 "filter_command: the C++ module does not declare this hook in hooks(), the engine never calls it"),
                ("function damage(s) end function unit_speed(s) end",
                 "unit_speed: this hook is gone since 5.0: write SpeedModifier"),
                ("local n=1//0 function damage() end",
                 "top level: income.twin.lua:1: attempt to divide by zero")):
            refusal = "lua:income: " + reason if reason else None
            reports = [check(project, p.resolve(), source, False, refusal=refusal) for p in args.runner]
            assert all(row == reports[0] for row in reports), reports
            if not refusal:
                assert reports[0] == reference
        print("Income hook fallback and admission order OK", flush=True)
        # "a" precedes both "a.b" and the existing file at native's root.
        for runner in args.runner:
            assert check(project, runner.resolve(), original, False, duplicate=True) == reference
        print("Income duplicate twin selection OK", flush=True)


if __name__ == "__main__":
    main()

"""Check the interpreted Income and Pulse twins and context-local C++ bindings.

Pass a Fledge headless with interpreter support for Income. Use --pulse with
a Pulse v1 build and --library with the host library beside fledge.h.
Each part can run independently.
"""
import argparse
import json
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PULSE = ROOT / "tests/fledge/pulse"
SOURCES = ROOT / "tests/livepatch/twins"
INCOME = ROOT / "examples/native/income/income.twin.fdg"
PREFIX = "FLEDGE TWIN PARITY "


def run(exe, project, *args, ticks=42, require=True, status=0):
    command = [exe, "--project", ".", "--fledge-twin-parity", "--seed", "37",
               "--twin-ticks", str(ticks), *args]
    if require:
        command.append("--require-twins")
    result = subprocess.run(command, cwd=project, capture_output=True, text=True, timeout=30)
    assert result.returncode == status, (result.returncode, result.stdout[:512], result.stderr[:256])
    if status == 2:
        assert not result.stdout and result.stderr.strip()
        return result.stderr
    assert result.stdout.startswith(PREFIX), result.stderr[:256]
    report = json.loads(result.stdout[len(PREFIX):])
    assert report["ok"] is (status == 0) and report["seed"] == 37, report
    assert not report["errors"] and not report["refused"], report
    if report["firstDivergence"] == -1:
        assert report["ticks"] == ticks and not report["differences"], report
    else:
        assert status == 1 and report["ticks"] == report["firstDivergence"], report
    return report


def income(exe, project):
    native = project / "native"
    native.mkdir()
    target = native / "income.twin.fdg"
    for name in ("game.json", "map.json"):
        shutil.copyfile(PULSE / name, project / name)
    rules = json.loads((PULSE / "rules.json").read_text(encoding="utf-8"))
    rules["nativeModules"] = [{"id": "income"}]
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    config = project / "rules.json"
    config.write_text(json.dumps(rules), encoding="utf-8")
    # A working Lua implementation cannot stand in for the missing Fledge twin.
    shutil.copyfile(ROOT / "tests/livepatch/twins/income.twin.lua", native / "income.twin.lua")
    missing = run(exe, project, require=False, status=1)
    assert missing["missing"] == ["income"] and not missing["twinned"], missing
    assert missing["firstDivergence"] == -1, missing
    source = INCOME.read_text(encoding="utf-8")
    target.write_text(source, encoding="utf-8")
    ok = run(exe, project)
    assert ok["twinned"] == ["income"] and not ok["missing"], ok
    nested = native / "income" / target.name
    nested.parent.mkdir()
    target.rename(nested)
    assert run(exe, project) == ok
    target.write_bytes(nested.read_bytes())
    assert "ambiguous" in run(exe, project, status=2).lower()
    nested.unlink()
    assert "conflicting" in run(exe, project, "--lua-twin-parity", status=2)
    target.write_bytes(source.encode("utf-8") + b"\0")
    assert "invalid Fledge script source" in run(exe, project, status=2)

    # At tick 20 only the balances differ. No fake module field should appear.
    target.write_text("""fn tick(now,rate,resource,amount:long) -> long {
    if now==0 { for player in live_players() { give(player,resource,amount) } }
    return amount
}
""", encoding="utf-8")
    diff = run(exe, project, status=1)
    assert diff["ticks"] == 21 and not diff["differences"] and "players" in diff["note"], diff
    target.write_text("fn tick(now,rate,resource,amount:long) -> long { return amount+1 }", encoding="utf-8")
    diff = run(exe, project, status=1)
    assert diff["ticks"] == 1 and diff["differences"] == [
        {"module": "income", "key": "amount", "compiled": "327680", "interpreted": "327681"}], diff

    # Reject an invalid grant and a runtime trap, never report parity.
    traps = [
        ("give(999,resource,amount)\nreturn amount", "unknown grant recipient"),
        ("let one=live_players()[0]\ngive(one,resource,amount)\ngive(one,resource,amount)\nreturn amount",
         "duplicate script grant"),
        ("return amount/now", "division by zero"),
        ("var n=0\nwhile n<1000000 { n++ }\nreturn amount", "step limit"),
    ]
    for body, reason in traps:
        target.write_text(f"fn tick(now,rate,resource,amount:long) -> long {{ {body} }}", encoding="utf-8")
        error = run(exe, project, status=2)
        assert "income:" in error and reason in error, error
    target.write_text(source, encoding="utf-8")
    rules["nativeModules"].append({"id": "idle_rules"})
    config.write_text(json.dumps(rules), encoding="utf-8")
    for require in (False, True):
        partial = run(exe, project, require=require, status=int(require))
        assert partial["twinned"] == ["income"] and partial["missing"] == ["idle_rules"], partial
    print("Income parity, missing coverage, traps and both divergence types passed.")


def pulse(exe, project):
    (project / "native").mkdir()
    for name in ("game.json", "rules.json", "map.json"):
        shutil.copyfile(PULSE / name, project / name)
    for version, filename in enumerate(("pulse.twin.fdg", "pulse_v2.twin.fdg"), 1):
        shutil.copyfile(SOURCES / filename, project / "native/pulse.twin.fdg")
        report = run(exe, project, ticks=300, status=version - 1)
        assert report["twinned"] == ["pulse"] and not report["missing"], report
        if version == 2:
            assert report["ticks"] == 1 and report["differences"] == [
                {"module": "pulse", "key": "pulse", "compiled": "98304", "interpreted": "196608"}], report
    print("Pulse v1 parity and v2 first-tick divergence passed.")


CPP = r"""
#include "Interpreter.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <string>
#include <thread>

static fledge_value bonus(void *user, const fledge_value *args, int32_t n) {
    assert(n == 1 && args[0].kind == FLEDGE_INT);
    return fledge_int(args[0].i + *static_cast<int *>(user));
}
static void lifecycle() {
    const char *text = "fn tick(now,rate,resource,amount:long) -> long { return amount }";
    int64_t in[] = {0, 7, 98304, 100}, value = -1;
    auto check = [&](NemiScript *s) {
        assert(s && !*nemi_script_error(s));
        assert(nemi_script_tick(s, in, nullptr, 0, &value, 1) == 0 && value == 100);
    };
    for (const char *id : {"", static_cast<const char *>(nullptr)}) {
        auto invalid = nemi_script_open_module(id, text);
        assert(*nemi_script_error(invalid));
        nemi_script_close(invalid);
    }
    NemiScript *owned[NEMI_SCRIPT_MAX_LIVE];
    for (auto &s : owned) check(s = nemi_script_open_live(text));
    auto full = [&] {
        for (auto error : {nemi_script_open_live(text), nemi_script_open_module("pulse", text)}) {
            assert(error && std::string(nemi_script_error(error)) == "live Fledge script limit reached");
            assert(nemi_script_tick(error, in, nullptr, 0, &value, 1) == -1);
            nemi_script_close(error);
        }
    };
    full();
    auto plain = nemi_script_open(text);
    check(plain);
    std::thread([&] {
        nemi_script_close_live();
        check(nemi_script_open_live(text));
        check(nemi_script_open_module("pulse", text));
        nemi_script_close_live();
    }).join();
    full();
    // Closing a middle slot moves the last handle into its place.
    nemi_script_close(owned[1]);
    check(nemi_script_open_module("pulse", text));
    full();
    check(owned[NEMI_SCRIPT_MAX_LIVE - 1]);
    nemi_script_close(owned[NEMI_SCRIPT_MAX_LIVE - 1]);
    auto bad = nemi_script_open_live("fn broken(");
    assert(bad && *nemi_script_error(bad));
    full();
    nemi_script_close_live();
    nemi_script_close_live();
    check(plain);
    nemi_script_close(plain);
    for (auto &s : owned) check(s = nemi_script_open_live(text));
    full();
    nemi_script_close_live();
}

static void command_boundary() {
    int64_t in[] = {99, 20, 2, 60}, packet[12] = {42}, out[] = {-1, -2, -3};
    int64_t accepted = -1, seats[] = {1};
    for (auto text : {"fn hooks() -> long = 0", "fn hooks() -> long = 16",
                      "fn hooks(x:long) -> long = x", "fn hooks() -> bool = true"}) {
        auto wrong = nemi_script_open(text);
        assert(nemi_script_hooks(wrong) == -1 && *nemi_script_error(wrong));
        nemi_script_close(wrong);
    }
    auto s = nemi_script_open(
        "fn hooks() -> long = 14\n"
        "fn command(t,r,id,a:long) -> long { give(1,id,a)\nreturn a+order(0) }\n"
        "fn script_command(t,r,id,a:long) -> long { order_accept(order_name()==\"buy\")\nreturn a }\n"
        "fn filter_command(t,r,id,a:long) -> long { return a }");
    assert(nemi_script_hooks(s) == 14);
    auto run = [&](int hook, const char* name) {
        return nemi_script_order(s,hook,name,packet,12,in,seats,1,out,3,&accepted);
    };
    assert(run(2, "") == 1 && out[0] == 102 && out[1] == 1 && out[2] == 60);
    assert(run(4, "buy") == 0 && accepted == 1);
    assert(run(4, "sell") == 0 && accepted == 0);
    assert(run(8, "") == 0 && accepted == 1);
    nemi_script_close(s);
    s = nemi_script_open(
        "fn hooks() -> long = 2\n"
        "fn command(t,r,id,a:long) -> long { give(1,id,a)\norder_accept(true)\nreturn order(12) }");
    accepted = -1;
    out[0] = out[1] = out[2] = -1;
    assert(run(2, "") < 0 && accepted == -1 && out[0] == -1 && out[1] == -1 && out[2] == -1);
    assert(std::string(nemi_script_error(s)).find("invalid order index") != std::string::npos);
    nemi_script_close(s);
}

int main(int argc, char **argv) {
    command_boundary();
    assert(argc == 3);
    int delta = 9;
    const NemiScriptBinding method{"fn bonus(amount:long) -> long", bonus, &delta};
    const char *code = "fn tick(now,rate,resource,amount:long) -> long { return bonus(amount) }";
    for (auto signature : {"fn order(i:long) -> long", "fn order_name() -> str",
                           "fn order_accept(value:bool)", "fn  live_players() -> [long]",
                           "  fn   give(x:long) -> long"}) {
        const NemiScriptBinding invalid{signature, bonus, &delta};
        auto shadow = nemi_script_compile(code, &invalid, 1);
        assert(std::string(nemi_script_error(shadow)) == "reserved Fledge script binding");
        nemi_script_close(shadow);
    }
    auto custom = nemi_script_compile(code, &method, 1);
    assert(custom && !*nemi_script_error(custom) && nemi_script_hooks(custom) == 1);
    int64_t in[] = {0, 7, 98304, 100}, value = -1;
    assert(nemi_script_tick(custom, in, nullptr, 0, &value, 1) == 0 && value == 109);
    auto plain = nemi_script_open(code);
    assert(plain && *nemi_script_error(plain));
    nemi_script_close(plain);
    lifecycle();
    delta = 20;
    assert(nemi_script_tick(custom, in, nullptr, 0, &value, 1) == 0 && value == 120);
    nemi_script_close(custom);
    // The second grant fails. No partial balance update reaches the host.
    auto duplicate = nemi_script_open(
        "fn tick(now,rate,resource,amount:long) -> long { let p=live_players()[0]\n"
        "give(p,resource,amount)\ngive(p,resource,amount)\nreturn amount }");
    assert(duplicate && !*nemi_script_error(duplicate));
    int64_t players[] = {1, 2}, output[] = {10, 20, 30, 40, 50};
    assert(nemi_script_tick(duplicate, in, players, 2, output, 5) < 0);
    assert(std::string(nemi_script_error(duplicate)).find("duplicate script grant") != std::string::npos);
    for (int i = 0; i < 5; ++i) assert(output[i] == 10 * (i+1));
    nemi_script_close(duplicate);
    for (int version = 1; version <= 2; ++version) {
        std::ifstream file(argv[version]);
        std::string text((std::istreambuf_iterator<char>(file)), {});
        auto pulse = nemi_script_open(text.c_str());
        assert(pulse && !*nemi_script_error(pulse));
        int64_t prior = 0;
        for (int t = 0; t < 300; ++t) {
            in[0] = t;
            in[3] = prior;
            assert(nemi_script_tick(pulse, in, nullptr, 0, &value, 1) == 0);
            if (t % 7 == 0) prior += version * in[2];
            assert(value == prior);
        }
        nemi_script_close(pulse);
    }
}
"""


def extension(library, work, include=None):
    probe = work / "probe.cpp"
    probe.write_text(CPP, encoding="utf-8")
    exe = work / "probe"
    subprocess.run([*shlex.split(os.environ.get("CXX", "c++")), "-std=c++17", "-pthread",
                    "-I", ROOT / "engine/fledge/scripts", "-I", include or library.parent, probe,
                    library, "-o", exe], cwd=work, check=True, timeout=60)
    key = "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"
    subprocess.run([exe, SOURCES / "pulse.twin.fdg", SOURCES / "pulse_v2.twin.fdg"],
                   env={**os.environ, key: str(library.parent)}, cwd=work, check=True, timeout=30)
    print("Thread-local script cleanup, C++ context-local extension and both 300-tick Pulse scripts passed.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("headless", nargs="?", type=Path)
    parser.add_argument("--pulse", type=Path)
    parser.add_argument("--library", type=Path)
    parser.add_argument("--include", type=Path, help="directory containing fledge.h if separate from --library")
    args = parser.parse_args()
    if args.include and not args.library:
        parser.error("--include requires --library")
    if not any(vars(args).values()):
        parser.error("pass headless, --pulse or --library")
    if args.library:
        with tempfile.TemporaryDirectory() as temp:
            extension(args.library.resolve(), Path(temp), args.include.resolve() if args.include else None)
    for path, case in ((args.headless, income), (args.pulse, pulse)):
        if path:
            with tempfile.TemporaryDirectory() as temp:
                case(path.resolve(), Path(temp))

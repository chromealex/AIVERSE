"""Generate module twins via the public CLI and run their actual interpreter ABI."""
import argparse
import ctypes as c
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools/agent_bridge/native_module.py"
GOLDEN = ROOT / "tests/livepatch/generated"
WORD = c.c_int64


def generate(project, module, body=None, pulse=0, *, mode=None, logic=False):
    project.mkdir()
    (project / "rules.json").write_text('{"types":{}}\n')
    args = [sys.executable, "-B", str(GENERATOR), "new", "--project", ".", "--id", module]
    if mode:
        args.append(mode)
    if pulse:
        args += ["--title", "Pulse (LivePatch Stage 34 golden)"]
        for param in ("period:int=20:1", "amount:fixed=1.5:0", "unit:type=mushroom"):
            args += ["--param", param]
    if logic:
        golden = GOLDEN / ("v2" if pulse == 2 else "") / "PulseModule.cpp"
        original = golden.read_text(encoding="utf-8")
        for stage in ("SETUP", "TICK"):
            region = original.split("// LOGIC-" + stage + "-BEGIN")[1].split("\n", 1)[1]
            region = region.split("// LOGIC-" + stage + "-END")[0]
            filename = stage + ".inc"
            (project / filename).write_text("\n".join(line.strip() for line in region.strip().splitlines()))
            args += ["--logic-" + stage.lower(), filename]
    if body is not None:
        (project / "body.fdg").write_text(body, encoding="utf-8")
        args += ["--twin-tick", "body.fdg"]
    result = subprocess.run(args, cwd=project, check=True, stdout=subprocess.PIPE, text=True)
    twin = f"native/{module}/{module}.twin.fdg"
    assert twin in json.loads(result.stdout)["files"]
    assert not list(project.rglob("*.lua"))
    if logic:
        assert (project / "native/pulse/PulseModule.cpp").read_text(encoding="utf-8") == original
    elif mode == "--cpp":
        assert (project / f"native/{module}/CMakeLists.txt").is_file()
        assert not (project / "native/project_native.fdg").exists()
    else:
        assert (project / "native/project_native.fdg").is_file()
        assert not list(project.rglob("*.cpp")) and not list(project.rglob("CMakeLists.txt"))
    return (project / twin).read_bytes()


def host(library):
    lib = c.CDLL(str(library))
    pointer = c.c_void_p
    words = c.POINTER(WORD)
    for symbol, result, params in (
        ("open", pointer, [c.c_char_p]),
        ("error", c.c_char_p, [pointer]),
        ("tick", c.c_int32, [pointer, words, words, c.c_int32, words, c.c_int32]),
        ("close", None, [pointer]),
    ):
        fn = getattr(lib, "nemi_script_" + symbol)
        fn.restype = result
        fn.argtypes = params
    return lib


def trace(lib, source, second, third, initial, players=()):
    handle = lib.nemi_script_open(source)
    try:
        assert handle and not lib.nemi_script_error(handle), lib.nemi_script_error(handle)
        seats = (WORD * len(players))(*players)
        out = (WORD * (1 + 2 * len(players)))()
        state = initial
        rows = []
        for tick in range(300):
            inputs = (WORD * 4)(tick, second, third, state)
            n = lib.nemi_script_tick(handle, inputs, seats, len(players), out, len(out))
            assert 0 <= n <= len(players), lib.nemi_script_error(handle)
            state = out[0]
            rows.append((state, tuple(out[1:1 + 2*n])))
        return rows
    finally:
        lib.nemi_script_close(handle)


def verify(work, lib):
    default = generate(work / "empty", "weather")
    assert trace(lib, default, 0, 0, -19) == [(-19, ())] * 300
    for v in (1, 2):
        add = "third" if v == 1 else "2*third"
        body = "if now%second==0 { return state+" + add + " }\nreturn state\n"
        source = generate(work / f"pulse{v}", "pulse", body, v, logic=True)
        standalone = work / f"default{v}"
        explicit = work / f"explicit{v}"
        implicit = generate(standalone, "pulse", body, v)
        assert implicit == generate(explicit, "pulse", body, v, mode="--fledge")
        for path in ("native/project_native.fdg", "rules.json"):
            assert (standalone / path).read_bytes() == (explicit / path).read_bytes()
        legacy = ROOT / "tests/livepatch/twins" / ("pulse.twin.fdg" if v == 1 else "pulse_v2.twin.fdg")
        # Generated PulseModule.cpp and its Lua twin accumulate at tick zero too.
        for period in (7, 20):
            rows = trace(lib, source, period, 98304, 0)
            assert rows == trace(lib, implicit, period, 98304, 0)
            assert rows == trace(lib, legacy.read_bytes(), period, 98304, 0)
            assert rows == [((t // period + 1) * v * 98304, ()) for t in range(300)]
    # Income calls interpreter host functions, unlike a standalone counter.
    # Preserve the C++ module plus editable twin exercised by this fixture.
    income = generate(work / "income", "income", """if now%second==0 {
    for slot in live_players() { give(slot,third,state) }
}
return state
""", mode="--cpp")
    rows = trace(lib, income, 20, 1, 163840, (2, 5))
    assert rows == trace(lib, (ROOT / "examples/native/income/income.twin.fdg").read_bytes(), 20, 1, 163840, (2, 5))
    assert rows == [(163840, (2, 163840, 5, 163840) if t % 20 == 0 else ()) for t in range(300)]
    print("Generated no-op, Pulse v1/v2 and Income passed 300 ticks per trace.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        verify(Path(work), host(args.library.resolve()))

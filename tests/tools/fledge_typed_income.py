"""Exercise the static Income owner and compare the optional original runner."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile


def check(root, programs, mode):
    project = root / "typed"
    repo = Path(__file__).resolve().parents[2]
    # The typed owner is tested with the legacy twin, then without any twin.
    shutil.copytree(repo / "examples/native/income", project / "native",
                    ignore=shutil.ignore_patterns("income.twin.fdg"))
    shutil.copyfile(repo / "tests/livepatch/twins/income.twin.lua", project / "native/income.twin.lua")
    cmake = project / "native/CMakeLists.txt"
    cmake.write_text(cmake.read_text().replace("createIncomeModule", "createTypedIncomeModule"))
    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    (project / "a.json").write_text(json.dumps({
        "size": [12, 12], "players": [{"name": "Ann"}, {"name": "Bob"}],
        "entities": [{"type": "pawn", "pos": [3, 3], "owner": 1}]}))
    (project / "rules.json").write_text(json.dumps({
        "types": {"pawn": {"health": {"max": 40}}},
        "victory": {"mode": "survive", "seconds": 600},
        "resources": {"gold": {"kind": "stock", "start": 0}},
        "nativeModules": [{"id": "income", "config": {"amount": 9}}]}))

    def run(exe, *args, status=0):
        p = subprocess.run([exe, "--project", "typed", "--seed", "7", "--quiet",
                            "--max-seconds", "10", *args], cwd=root, capture_output=True,
                           timeout=90, text=True)
        assert p.returncode == status, (args, p.returncode, p.stderr[-300:])
        return p.stdout

    def checksum(text):
        return re.search(r"^Checksum: ([a-f0-9]{16})$", text, re.M)[1]

    sums = set()
    for name, exe in programs.items():
        parity = json.loads(run(exe, "--lua-twin-parity", status=1).removeprefix("LUA TWIN PARITY "))
        assert parity["refused"] == ["income: refused"] and parity["ticks"] == 0 and not parity["twinned"]
        sums.add(checksum(run(exe, "--record", name + ".rpl", "--save-at", "5",
                              "--save", name + ".sav", "--checksum-log", name + ".log")))
    for name, exe in programs.items():
        for other in programs:
            for suffix in (".log", ".sav", ".sav.ai"):
                assert (root / (name + suffix)).read_bytes() == (root / (other + suffix)).read_bytes(), suffix
            sums.add(checksum(run(exe, "--load", other + ".sav")))
            if mode != "float" or other == name:
                assert "Replay OK: 200 ticks" in run(exe, "--replay", other + ".rpl")
    assert len(sums) == 1 and (mode != "deterministic" or sums == {"e3bc4c0d6b1da5e9"}), sums
    (project / "native/income.twin.lua").unlink()
    for exe in programs.values():
        reply = json.loads(run(exe, "--lua-twin-parity", "--twin-ticks", "21", status=1).removeprefix("LUA TWIN PARITY "))
        assert not reply["ok"] and reply["missing"] == ["income"] and not reply["refused"] and reply["ticks"] == 21
    print("Typed Income save, replay and twin selection OK", mode, sums.pop())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("original", nargs="?", type=Path)
    parser.add_argument("--numeric-mode", default="deterministic", choices=("deterministic", "float"))
    args = parser.parse_args()
    binaries = {"typed": args.runner.resolve()}
    if args.original:
        binaries["native"] = args.original.resolve()
    with tempfile.TemporaryDirectory() as work:
        check(Path(work), binaries, args.numeric_mode)

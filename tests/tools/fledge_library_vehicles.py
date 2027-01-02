#!/usr/bin/env python3
"""Compare the complete startup records of a library consumer with its C++ entry."""
import argparse
import json
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

DRIVER = r"""
#include "examples/native/libraries/CONSUMER.cpp"
#include <iostream>
int main() {
    std::string text;
    while (std::getline(std::cin,text)) {
        auto cfg=nemi::lib::gameplay::readGameplaySettings(nemi::Json::parse(text));
        nemi::game::NativeState state;
        if (!cfg.value || !ENTRY(state,*cfg.value)) { std::cout << "refused\n"; continue; }
        for (auto& [k,v] : state.values) std::cout << k << " " << v << "\n";
        for (auto& [k,row] : state.arrays) {
            std::cout << k;
            for (auto x : row) std::cout << " " << x;
            std::cout << "\n";
        }
    }
}
"""

PROBE = r'''
use fs
use game/MODULE as consumer
use game/native_fields as saved
fn main() {
    for doc in split(fs.read("cases",0,2000000)?,"\n") {
        let x=saved.empty()
        if let _=consumer.initialize(x,doc) {} else e { print("refused"); continue }
        let fields=keys(x.fields)
        sort(fields)
        for k in fields { print(k+" "+str(x.fields[k])) }
        let arrays=keys(x.arrays)
        sort(arrays)
        for k in arrays {
            var line=k
            for n in x.arrays[k] { line+=" "+str(n) }
            print(line)
        }
    }
}
'''


def compare(consumer, entry, module, cases):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--native-only", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    arch = subprocess.check_output(["lipo", "-archs", build / "libnemi_engine.a"], text=True).split()
    with tempfile.TemporaryDirectory(dir=build, prefix="library-consumer-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        (d / "run.cpp").write_text(DRIVER.replace("CONSUMER", consumer).replace("ENTRY", entry))
        (d / "probe.fdg").write_text(PROBE.replace("MODULE", module))
        text = "\n".join(json.dumps(dict(schemaVersion=1, **case)) for case in cases)
        (d / "cases").write_text(text)
        for p in (ROOT / "engine/fledge").iterdir():
            if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock", "gpu.c"):
                (d / p.name).symlink_to(p)
        link = shlex.split((build / "CMakeFiles/nemi_headless.dir/link.txt").read_text())
        libraries = list(dict.fromkeys(build / arg for arg in link if arg.endswith(".a")))
        subprocess.run(["clang++", "-arch", arch[0], "-std=c++20", "-O2", "-DNDEBUG",
                        f"-DNEMI_NUMERIC_FLOAT={int(floating)}", "-I", ROOT, "-I", ROOT / "libraries/include",
                        "run.cpp", "-Wl,-dead_strip", *libraries, "-framework", "Foundation", "-o", "native"],
                       cwd=d, env=env, check=True)
        reference = subprocess.check_output(["./native"], cwd=d, env=env, input=text.encode())
        if args.native_only:
            print(reference.decode(), end="")
            return
        cmd = [os.environ.get("FLEDGE", "fledge"), "run"]
        if floating:
            cmd.extend(["--feature", "float"])
        result = subprocess.run([*cmd, "probe.fdg"], cwd=d, env=env, stdout=subprocess.PIPE)
        if result.returncode:
            raise SystemExit(result.stdout.decode())
        if reference != result.stdout:
            old, new = reference.splitlines(), result.stdout.splitlines()
            for i, (a, b) in enumerate(zip(old, new)):
                if a != b:
                    raise SystemExit(f"row {i}: native={a!r} Fledge={b!r}")
            raise SystemExit(f"row counts differ {len(old)} vs {len(new)}")
        print(module, "float" if floating else "fixed", len(cases), "cases", len(reference.splitlines()), "matching rows")


if __name__ == "__main__":
    compare("VehiclesSportsConsumer", "vehiclesSportsConsumerExample", "library_vehicles", [
        {}, {"vehicles": {"raceLaps": 3, "botSkillMilli": 700, "botSteerGainMilli": 1700},
             "sports": {"restartDelayTicks": 30, "botDecisionTicks": 4, "passSpeedMaxMilli": 14000}},
        {"vehicles": {"respawnWrongWayTicks": 1}},
        {"vehicles": {"stuckTicks": 1, "stuckSpeedMilli": 0}},
        {"sports": {"clockMode": 2, "maxStoppageTicks": 0}},
        {"sports": {"periodTicks": 15, "possessionLockTicks": 16}},
    ])

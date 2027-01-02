"""Run apps/city's original load loop and the Fledge loop on the same local game."""
import argparse
import json
import os
from pathlib import Path
import statistics
import tempfile

from fledge_city_server import ROOT, pair

# Only the load command is under test. Avoid starting listeners or opening accounts.
CPP = r"""
}
int main() {
    for (int repeat=0;repeat<6;++repeat) for (int n : {1,4,12}) {
        Args a;
        a.project=".";
        a.churn=1;
        a.players=n;
        a.seconds=4;
        a.seed=17;
        a.seats=n==4 ? 6 : 0;
        a.replicate=n==4 ? "involved" : "all";
        a.rate=n==1 ? 7 : 10;
        a.radius=n==12 ? 5 : 40;
        a.rulesPatch=R"({"types":{"pilot":{"move":{"speed":3}}}})";
        if (n==4) a.map="second.json";
        if (runLoad(a)) return 1;
    }
}
"""

FDG = r'''
use fs
use game/city_load_run as city

fn read(file:str) -> str! {
    let path="./"+file
    return fs.read(path,0,fs.info(path)?.size)?
}

fn main() {
    for repeat in 0..6 {
        for n in [1,4,12] {
            let a=city.defaults()
            a.churn=1
            a.players=n
            a.seconds=4
            a.seed=17
            a.seats=n==4 ? 6 : 0
            a.replicate=n==4 ? "involved" : "all"
            a.options.snapshot_rate=n==1 ? 7 : 10
            a.options.radius=n==12 ? 5 : 40
            a.patch=@"{""types"":{""pilot"":{""move"":{""speed"":3}}}}"
            if n==4 { a.map_file="second.json" }
            let result=city.load(a,read,none,()=>0.0)?

            if result.rejoined>0 { print($"rejoined {result.rejoined} times") }
            print(result.json)
            print(result.top)
        }
    }
}
'''


def comparable(raw):
    rows = []
    times = {}
    for line in raw.decode().splitlines():
        if line.startswith("{"):
            row = json.loads(line)
            times.setdefault(row["players"], []).append((row["stepAvgMs"],row["broadcastAvgMs"]))
            for name in ("setupMs", "stepAvgMs", "stepP99Ms", "stepMaxMs", "broadcastAvgMs", "cpuShare"):
                assert row.pop(name) >= 0
            rows.append(row)
        else:
            rows.append(line)
    assert len(rows) == 48 and rows.count("rejoined 3 times") == 6 and rows.count("rejoined 1 times") == 6
    return rows, {n: tuple(statistics.median(col) for col in zip(*v[1:])) for n, v in times.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    with tempfile.TemporaryDirectory(dir=build, prefix="city-load-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 1, "radius": 0.4}}},
                 "directControl": {"heroes": ["pilot"]}, "victory": {"mode": "survive", "seconds": 600}}
        level = {"size": [24, 24], "terrain": ["."*24]*24,
                 "city": {"junctions": [{"x": 3+5*(i%4), "z": 3+5*(i//4)} for i in range(12)]},
                 "players": [{"team": 1}], "entities": [{"type": "pilot", "pos": [3, 3], "owner": 1}]}
        (d / "game.json").write_text('{"rules":"patch.json","maps":[{"file":"first.json"}]}')
        (d / "patch.json").write_text('{"include":"base.json"}')
        (d / "base.json").write_text(json.dumps(rules))
        (d / "first.json").write_text(json.dumps(level))
        level["entities"][0]["pos"] = [15, 15]
        (d / "second.json").write_text(json.dumps(level))
        source = (ROOT / "apps/city/main.cpp").read_text()
        # Merge the two output streams in call order. The Linux-only memory
        # reading is always zero in this macOS comparison.
        driver = source[:source.index("uint64_t nowMs()")].replace("std::fprintf(stderr,", "std::fprintf(stdout,")
        driver = driver[:driver.index("double rssMb()")] + "double rssMb() { return 0; }\n" + driver[driver.index("bool wander("):]
        (d / "run.cpp").write_text(driver + CPP)
        (d / "probe.fdg").write_text(FDG)
        old, new, _ = pair(build, cache, floating, d, env, release=args.release)
        expected, native_ms = comparable(old)
        actual, fledge_ms = comparable(new)
        for i, (a, b) in enumerate(zip(expected, actual)):
            assert a == b, (i, a, b)
        print("float" if floating else "deterministic", len(expected), "matching city load rows")
        print("median (step, broadcast) ms for 1, 4 and 12 players, native", native_ms, "Fledge", fledge_ms)


if __name__ == "__main__":
    main()

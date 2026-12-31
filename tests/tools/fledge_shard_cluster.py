"""Compare the Fledge trial cluster with the original C++ WorldShard and ShardTrial."""
import argparse
import os
from pathlib import Path
import statistics
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine/fledge"

CPP = r"""
#include "engine/net/shard/ShardTrial.h"
#include <iostream>
#include <chrono>
using namespace nemi::net::shard;
int main() {
    for(int id=0;id<3;++id) {
        TrialOptions opt;
        opt.crowd=CrowdOptions{60,1,12,9};
        opt.servers=3;
        opt.ticks=70;
        if(id==0) {opt.network={}; opt.stops=0;}
        if(id==1) opt.network={20,20,100};
        if(id==2) {opt.crowd.gather=true;opt.crowd.balanceEvery=5;opt.crowd.seed=2;}
        for(int repeat=0; repeat<4; ++repeat) {
            auto start=std::chrono::steady_clock::now();
            auto r=shardTrial(opt);
            auto elapsed=std::chrono::steady_clock::now()-start;
            if(!r.same) {std::cerr<<r.why<<"\n";return 1;}
            std::cout<<id<<" "<<r.ticks<<" "<<r.checksum<<" "<<r.entities<<" "<<r.moved<<" "<<r.copies<<" "<<r.resent
                     <<" "<<r.regionsMoved<<" "<<r.bytes<<" "<<r.stops<<" "
                     <<std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()<<"\n";
        }
    }
}
"""

FDG = r'''
use game/shard_trial as trial
use game/pairs
use time
fn main() {
    for id in 0..3 {
        let o=trial.defaults()
        o.crowd.people=60
        o.crowd.reach=1
        o.crowd.cell_size=12
        o.crowd.seed=9
        o.servers=3
        o.ticks=70
        if id==0 { o.network=trial.clear(); o.stops=0 }
        if id==1 { o.network=trial.Network {loss:20,repeat:20,delay:100} }
        if id==2 { o.crowd.gather=true; o.crowd.balance_every=5; o.crowd.seed=2 }
        for repeat in 0..4 {
            let start=time.monotonic()
            let r=trial.trial(o)
            let ns=time.monotonic()-start
            if !r.same { pairs.stop(r.why) }
            print($"{id} {r.ticks} {r.checksum} {r.entities} {r.moved} {r.copies} {r.resent} {r.regions_moved} {r.bytes} {r.stops} {ns}")
        }
    }
}
'''


def native(d, build, env, floating):
    (d / "run.cpp").write_text(CPP)
    source = ROOT / "engine/net/shard"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-ffp-contract=off", "-DNDEBUG",
                    "-DNEMI_NUMERIC_FLOAT="+str(int(floating)), "-I", ROOT, "run.cpp",
                    source / "ShardTrial.cpp", source / "WorldShard.cpp", build/"libnemi_engine.a",
                    build/"libnemi_fledge.a", "-Wl,-dead_strip", "-o", "native"], cwd=d, env=env, check=True)
    return subprocess.check_output(["./native"], cwd=d, env=env)


def result(raw):
    rows = [list(map(int, line.split())) for line in raw.splitlines()]
    assert len(rows) == 12
    return [r[:-1] for r in rows], [statistics.median(r[-1] for r in rows[i+1:i+4])/1e6 for i in range(0,12,4)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    opt = parser.parse_args()
    build = opt.build.resolve()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in (build/"CMakeCache.txt").read_text()
    with tempfile.TemporaryDirectory(dir=build, prefix="shard-trial-") as work:
        d=Path(work)
        env=dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d/"modules"))
        old, before = result(native(d, build, env, floating))
        for p in ENGINE.iterdir():
            if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock"):
                (d/p.name).symlink_to(p)
        (d/"probe.fdg").write_text(FDG)
        opts = ["--feature", "float"] if floating else []
        subprocess.run([os.environ.get("FLEDGE","fledge"),"build","--release",*opts,"probe.fdg","-o","trial"],
                       cwd=d, env=env, check=True)
        new, after = result(subprocess.check_output(["./trial"], cwd=d, env=env, timeout=90))
        for a,b in zip(old,new):
            assert a==b, (a,b)
        print("12 matching trials, median ms native",before,"Fledge",after)


if __name__=="__main__":
    main()

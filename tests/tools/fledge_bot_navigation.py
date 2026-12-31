"""Compare the Navigation.h and standalone sweeps and waypoints on identical worlds."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FLEDGE = """
use game/bot_navigation as nav
use game/num
use game/vec
use world_solids as world

fn at(x,y,z:int) -> vec.V3 = vec.V3 {x:num.of(long(x)),y:num.of(long(y)),z:num.of(long(z))}

@export(nav_probe_run) fn run(seed:int,cached:bool,out:[int]) {
    let w = world.solids(32,num.zero())
    let radius = num.ratio(3,10)
    let height = num.ratio(18,10)
    for i in 0..4 {
        let x = (seed*7+i*13)%17-8
        let z = (seed*3+i*5)%11+1
        let bounds = world.Sides {low:world.point(num.of(long(x)),num.zero(),num.of(long(z))),
            high:world.point(num.of(long(x+3)),num.of(3),num.of(long(z+2)))}
        assert world.put(w,long(i+1),bounds,u64(i+1))
    }
    let count = seed%13
    let nodes:[nav.Waypoint]=[]
    for i in 0..count {
        let next = long((i+1)%count)
        let other = seed%11==0 ? long(count) : long((i+5)%count)
        push(nodes,nav.Waypoint {point:at((seed+i*3)%19-9,0,i+1),cover:i%2==1,links:[other,next,next]})
    }
    let graph = nav.prepare(nodes)
    out[0] = graph!=none ? 1 : 0
    for j in 0..64 {
        let from = at(j%17-8,0,0)
        let goal = at((seed+j*5)%17-8,0,14)
        let budget = j%2==0 ? nav.DEFAULT_BUDGET : long(j/2)
        let k = 1+4*j
        out[k] = nav.clear_path(w,from,goal,radius,height) ? 1 : 0
        var found:vec.V3? = none
        if cached&&graph!=none {
            if let g = graph { found = nav.step(w,g,from,goal,radius,height,budget) }
        } else {
            found = nav.waypoint_step(w,nodes,from,goal,radius,height,budget)
        }
        if let p = found {
            out[k+1] = int(num.steps(p.x))
            out[k+2] = int(num.steps(p.y))
            out[k+3] = int(num.steps(p.z))
        } else {
            out[k+1] = 9999
            out[k+2] = 9999
            out[k+3] = 9999
        }
    }
}
"""

CPP = r"""
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <iostream>
bool cached = false;
using Row = std::array<int32_t,257>;
#ifdef STANDALONE
#include "nav_probe.h"
void sample(int seed, Row& out) {
    nav_probe_run(seed,cached,{out.data(),int64_t(out.size())});
    nav_probe_thread_end();
}
#else
#include "engine/bots/Navigation.h"
using namespace nemi;
using namespace nemi::lib::bots;
Vec3 at(int x,int y,int z) { return {Real::fromInt(x),Real::fromInt(y),Real::fromInt(z)}; }
void sample(int seed, Row& out) {
    world::SpatialWorld w;
    const auto radius=Real::fromRatio(3,10), height=Real::fromRatio(18,10);
    for(int i=0;i<4;i++) {
        const int x=(seed*7+i*13)%17-8, z=(seed*3+i*5)%11+1;
        assert(w.add({uint32_t(i+1),{at(x,0,z),at(x+3,3,z+2)}}));
    }
    const int count=seed%13;
    Waypoints nodes;
    for(int i=0;i<count;i++) {
        const size_t next=(i+1)%count, other=seed%11==0?count:(i+5)%count;
        nodes.push_back({at((seed+i*3)%19-9,0,i+1),i%2==1,{other,next,next}});
    }
    out[0]=valid(nodes);
    for(int j=0;j<64;j++) {
        const auto from=at(j%17-8,0,0), goal=at((seed+j*5)%17-8,0,14);
        const int budget=j%2==0?2048:j/2, k=1+4*j;
        out[k]=clearPath(w,from,goal,radius,height);
        const auto p=waypointStep(w,nodes,from,goal,radius,height,budget);
        out[k+1]=p?q16(p->x):9999;
        out[k+2]=p?q16(p->y):9999;
        out[k+3]=p?q16(p->z):9999;
    }
}
#endif
int main(int argc,char**) {
    cached=argc>1;
    using namespace std::chrono;
    std::array<Row,128> result{};
    std::array<double,7> times;
    for(auto& t:times) {
        const auto start=steady_clock::now();
        for(int i=0;i<128;i++) sample(i,result[i]);
        t=duration<double,std::milli>(steady_clock::now()-start).count();
    }
    std::sort(times.begin(),times.end());
    std::cerr << times[3] << " ms median\n";
    for(auto& row:result) {
        for(auto n:row) std::cout << n << ' ';
        std::cout << '\n';
    }
}
"""


def stage(folder):
    # Link only top-level modules reached by this probe. Packages come from the pinned lock.
    src = ROOT / "engine/fledge"
    for name in ("game", "fledge.toml", "fledge.lock"):
        (folder / name).symlink_to(src / name)
    seen = set()

    def imports(text):
        for module in re.findall(r"^use ([\w/]+)", text, re.M):
            file = src / (module + ".fdg")
            if module in seen or not file.is_file():
                continue
            seen.add(module)
            if "/" not in module:
                (folder / file.name).symlink_to(file)
            imports(file.read_text())

    imports(FLEDGE)
    (folder / "nav_probe.fdg").write_text(FLEDGE)
    (folder / "compare.cpp").write_text(CPP)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="CMake tree with libnemi_engine and libnemi_fledge")
    parser.add_argument("--float", action="store_true", help="use a float build of both libraries")
    args = parser.parse_args()
    build = args.build.resolve()
    mode = "float" if args.float else "deterministic"
    cache = (build / "CMakeCache.txt").read_text().splitlines()
    if f"NEMI_NUMERIC_MODE:STRING={mode}" not in cache:
        parser.error(f"the native CMake build must use {mode} mode")
    with tempfile.TemporaryDirectory(prefix="bot-navigation-") as work:
        root = Path(work)
        stage(root)
        feature = ["--feature", "float"] if args.float else []
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", "--lib", "static",
                        *feature, "nav_probe.fdg", "-o", "libnav_probe.a"], cwd=root, check=True)
        results = []
        for label, flags in (("native", ["-I", ROOT, f"-DNEMI_NUMERIC_FLOAT={int(args.float)}",
                                         build / "libnemi_engine.a", build / "libnemi_fledge.a"]),
                             ("standalone", ["-DSTANDALONE", "libnav_probe.a"])):
            subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O3", "compare.cpp", *flags,
                            "-lm", "-lpthread", "-o", label], cwd=root, check=True)
            result = subprocess.run([root / label], cwd=root, capture_output=True, text=True, check=True)
            print(label, result.stderr.strip())
            results.append(result.stdout.splitlines())
            if label == "standalone":
                prepared = subprocess.run([root / label, "prepared"], cwd=root, capture_output=True, text=True, check=True)
                print("prepared", prepared.stderr.strip())
                if prepared.stdout != result.stdout:
                    raise RuntimeError("prepared route differs from one-shot query")
        for seed in range(128):
            a, b = [rows[seed].split() for rows in results]
            if len(a) != 257 or a != b:
                raise RuntimeError(f"mismatch for seed {seed}: {a} versus {b}")
        print("128 graphs, 8192 sweeps and 8192 waypoint results matched")


if __name__ == "__main__":
    main()

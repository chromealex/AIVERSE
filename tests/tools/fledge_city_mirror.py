"""Compare live mirrored positions and measure repeated render updates."""
import argparse
import json
import os
from pathlib import Path
from statistics import median
import tempfile

import fledge_city_server as host

CPP = host.DRIVER.split("struct Tap")[0] + r"""
#include "engine/net/city/CityMirror.h"
#include "engine/game/GameCore.h"
int main() {
    auto rules=Json::parseFile("rules.json"), world=Json::parseFile("map.json");
    city::Options opt;
    opt.radius=8; opt.emptySeats=false;
    city::Server s(rules,world,1,opt);
    auto [server,peer]=makeLoopbackPair();
    if (!s.attach(1,std::move(server),"")) return 1;
    city::Client c(std::move(peer),s.content());
    Simulation local(SimConfig{},std::make_unique<game::GameCore>());
    local.setup(rules,world);
    city::Mirror m(local,c);
    auto pos=[&](){return m.hero().valid()?local.world().get<Transform>(m.hero()).pos:Vec3{};};
    for (int i=1;i<=120;++i) {
        if (i==51 || i==91) local.submit(heroInputCommand(1,{16384,i==51?1000:0,0,false,false}));
        if (i==100) m.setPrediction(false);
        c.poll(i*50); s.poll(i*50); s.step(); c.poll(i*50);
        m.update(.05);
        std::cout<<m.shown()<<" "<<local.tick()<<" "<<q16(pos().x)<<" "<<q16(pos().z)
                 <<" "<<int(m.alpha()*65536)<<" "<<s.stats().commands<<"\n";
    }
    for (int j=0;j<7;++j) {
        auto start=std::chrono::steady_clock::now();
        for (int i=0;i<20000;++i) m.update(.01);
        auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
        std::cout<<q16(pos().x)<<" "<<ns<<"\n";
    }
}
"""

FDG = host.FLEDGE.split("fn view(")[0] + r"""
use game/city_mirror as mirror
use game/city_load_run as load
use game/headless_rules
use game/num
use game/pools
use game/vec
fn pos(m:mirror.Mirror) -> vec.V3 =
    m.hero==pools.nobody() ? vec.new_v3() : pools.get(m.r.g.transform,m.hero).pos

fn main() {
    let rules=data.parse(fs.read("rules.json",0,65536)?)?
    let world=data.parse(fs.read("map.json",0,65536)?)?
    let opt=server.defaults()
    opt.radius=8; opt.empty_seats=false
    let s=server.start(rules,world,1,opt,none)?
    let a=net.pair(net.usual_pair())
    assert server.attach(s,1,a[0],"")?
    let c=client.open(a[1],s.content,"",[])
    let p=load.Prepared {rules,world,selection:headless_rules.Selection {script:none}}
    let m=mirror.open(p,c,1)?
    for i in 1..121 {
        if i==51||i==91 {
            let cmd=command.new_command()
            cmd.player=1; cmd.type_=components.CMD_DIRECT_CONTROL
            cmd.param=16384|(i==51 ? long(1000)<<16 : long(0))
            run.submit(m.r,cmd)
        }
        if i==100 { m.predict=false }
        client.poll(c,i*50); server.poll(s,i*50)?; broadcast.step(s)?; client.poll(c,i*50)
        mirror.update(m,0.05)
        print($"{len(m.units)} {m.r.g.tick} {num.steps(pos(m).x)} {num.steps(pos(m).z)} {int(m.alpha*65536.0)} {s.stats.commands}")
    }
    for j in 0..7 {
        let start=time.monotonic()
        for i in 0..20000 { mirror.update(m,0.01) }
        let ns=time.monotonic()-start
        print($"{num.steps(pos(m).x)} {ns}")
    }
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    rules = {"types": {"hero": {"health": {"max": 100}, "move": {"speed": 4, "radius": 0.3}}},
             "directControl": {"heroes": ["hero"]}}
    level = {"size": [32, 16], "players": [{"team": 1}, {"team": 2}],
             "entities": [{"type": "hero", "owner": 1, "pos": [4, 4]},
                          {"type": "hero", "owner": 2, "pos": [28, 12]}]}
    with tempfile.TemporaryDirectory(dir=build, prefix="city-mirror-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        for name, value in (("rules.json", rules), ("map.json", level)):
            (d / name).write_text(json.dumps(value))
        (d / "run.cpp").write_text(CPP)
        (d / "probe.fdg").write_text(FDG)
        old, new, _ = host.pair(build, cache, floating, d, env, [Path("engine/net/city/CityMirror.cpp")],
                                release=args.release)
        a, b = old.splitlines(), new.splitlines()
        assert len(a) == len(b) == 127
        for i, (x, y) in enumerate(zip(a[:120], b)):
            assert x == y, (i+1, x, y)
        assert a[119].split()[-1] == b"2" and a[119].split()[:2] == [b"1", b"0"]
        assert [x.split()[0] for x in a[120:]] == [x.split()[0] for x in b[120:]]
        print("float" if floating else "deterministic", "120 matching frames")
        if args.release:
            for label, rows in (("C++", a), ("Fledge", b)):
                print(label, median(int(x.split()[1]) for x in rows[120:])/20000, "ns/update")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Compare the C++ and Fledge city authorities before the first snapshot."""
import argparse
import json
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

DRIVER = r"""
#include "engine/net/city/CityNet.h"
#include "engine/net/HeroInput.h"
#include <iostream>

using namespace nemi;
using namespace nemi::net;
int main() {
    auto rules = Json::parseFile("rules.json"), map = Json::parseFile("map.json");
    for (bool empty : {false,true}) {
        city::Options options;
        options.emptySeats = empty;
        options.snapshotRate = 1;
        city::Server s(rules,map,7,options);
        auto [first,one] = makeLoopbackPair();
        auto [second,two] = makeLoopbackPair();
        if (!s.attach(1,std::move(first),"host")) return 1;
        s.admit(std::move(second));
        city::Client a(std::move(one),s.content()), b(std::move(two),s.content(),"guest");
        a.poll(0);
        b.poll(0);
        s.poll(0);
        a.poll(0);
        b.poll(0);
        std::cout << s.content() << " " << int(a.slot()) << " " << a.hero() << " " << int(b.slot()) << " " << b.hero() << "\n";
        for (int i=1;i<20;++i) {
            if (i==12) b.close();
            for (int j=0;j<(i==4 ? 21 : 1);++j) {
                auto c = heroInputCommand(2,{(i*1711+j)%65536,1000,0,false,false});
                c.tick=4242; c.seq=i*100+j;
                if (!a.submit(c)) return 2;
            }
            if (i<12) b.submit(heroInputCommand(1,{32768,1000,0,false,false}));
            s.poll(i*50);
            s.step();
            auto& m=s.simulation();
            auto& stats=s.stats();
            std::cout << m.tick() << " " << s.clients() << " " << int(s.freeSeat()) << " "
                      << stats.commands << " " << stats.rejected << " " << stats.reliableBytes
                      << " " << m.checksum() << "\n";
        }
    }
}
"""

FLEDGE = r'''
use fs
use city
use game/city_project as project
use game/city_server as server
use game/archive
use game/command
use game/components
use game/match_run as run
use game_data as data
use net_conn as net

fn hello(s:server.Server,c:net.Conn,name:str) {
    let b:[u8]=array(64,0)
    let n=city.hello(project.PROTOCOL,unchecked(long(s.content)),name,[],b)
    net.say(c,b[..n])
}

fn welcome(c:net.Conn) -> str {
    let v:[long]=array(6,0)
    if let b=net.hear(c) {
        assert b[0]==city.WELCOME&&city.read_small(b,v)
        return $"{v[0]} {v[1]}"
    }
    return "absent"
}

fn submit(c:net.Conn,slot,angle,tick,seq:int) {
    let x=command.new_command()
    x.player=slot; x.tick=tick; x.seq=seq; x.type_=components.CMD_DIRECT_CONTROL
    x.param=long(angle)|(long(1000)<<16)
    let a=archive.writer()
    run._command(a,x)
    let b:[u8]=[2]
    for v in a.data { push(b,v) }
    net.say(c,b)
}

fn too_early(s:server.Server) { assert s.r.g.tick>=20 }
fn main() {
    let rules=data.parse(fs.read("rules.json",0,65536)?)?
    let map_=data.parse(fs.read("map.json",0,65536)?)?
    for empty in [false,true] {
        let options=server.defaults()
        options.empty_seats=empty
        options.snapshot_rate=1
        let s=server.start(rules,map_,7,options,none)?
        let a=net.pair(net.usual_pair())
        let b=net.pair(net.usual_pair())
        assert server.attach(s,1,a[0],"host")?
        server.admit(s,b[0])
        hello(s,a[1],"")
        hello(s,b[1],"guest")
        server.poll(s,0)?
        print(str(s.content)+" "+welcome(a[1])+" "+welcome(b[1]))
        let ticks:[long]=[]
        for i in 1..20 {
            if i==12 { b[1].close() }
            for j in 0..(i==4 ? 21 : 1) { submit(a[1],2,(i*1711+j)%65536,4242,i*100+j) }
            if i<12 { submit(b[1],1,32768,0,0) }
            server.poll(s,i*50)?
            server.step(s,x=>push(ticks,x.r.g.tick),too_early)?
            assert len(ticks)==i
            let sum=unchecked(u64(run.checksum(s.r)))
            print($"{s.r.g.tick} {len(s.peers)} {server.free_seat(s)} {s.stats.commands} {s.stats.rejected} {s.stats.reliable_bytes} {sum}")
        }
    }
}
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    opt = parser.parse_args()
    build = opt.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    mode = "float" if floating else "deterministic"
    arch = subprocess.check_output(["lipo", "-archs", build / "libnemi_engine.a"], text=True).split()
    with tempfile.TemporaryDirectory(dir=build, prefix="city-server-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        (d / "run.cpp").write_text(DRIVER)
        (d / "probe.fdg").write_text(FLEDGE)
        rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 3, "radius": 0.4}}},
                 "directControl": {"heroes": ["pilot"]}}
        world = {"size": [12, 12], "terrain": ["."*12]*12,
                 "players": [{"team": 1}, {"team": 2}],
                 "entities": [{"type": "pilot", "pos": [3, 3], "owner": 1},
                              {"type": "pilot", "pos": [9, 3], "owner": 2}]}
        (d / "rules.json").write_text(json.dumps(rules))
        (d / "map.json").write_text(json.dumps(world))
        for p in (ROOT / "engine/fledge").iterdir():
            if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock", "gpu.c"):
                (d / p.name).symlink_to(p)
        native = Path(next(line.partition("=")[2] for line in cache.splitlines()
                           if line.startswith("CMAKE_HOME_DIRECTORY:INTERNAL=")))
        for file in ("CityNet.cpp", "CityNet.h"):
            src = Path("engine/net/city") / file
            if (native / src).read_text() != (ROOT / src).read_text():
                raise SystemExit(f"reference uses another {file}")
        link = shlex.split((build / "CMakeFiles/nemi_headless.dir/link.txt").read_text())
        libraries = list(dict.fromkeys(build / arg for arg in link if arg.endswith(".a")))
        subprocess.run(["clang++", "-arch", arch[0], "-std=c++20", "-O2", "-DNDEBUG",
                        f"-DNEMI_NUMERIC_FLOAT={int(floating)}", "-iquote", native, "run.cpp",
                        native / "engine/net/city/CityNet.cpp", "-Wl,-dead_strip",
                        *libraries,
                        "-framework", "Foundation", "-o", "native"], cwd=d, env=env, check=True)
        reference = subprocess.check_output(["./native"], cwd=d, env=env)
        cmd = [os.environ.get("FLEDGE", "fledge"), "run"]
        if floating:
            cmd.extend(["--feature", "float"])
        result = subprocess.run([*cmd, "probe.fdg"], cwd=d, env=env, stdout=subprocess.PIPE)
        current = result.stdout
        if result.returncode:
            raise SystemExit(current.decode())
        if reference != current:
            old, new = reference.splitlines(), current.splitlines()
            for i, (a, b) in enumerate(zip(old, new)):
                if a != b:
                    raise SystemExit(f"row {i}: native={a!r} Fledge={b!r}")
            raise SystemExit(f"output lengths differ {len(reference)} vs {len(current)}")
        print(f"{mode}: both seat policies, {len(reference.splitlines())} matching rows")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Compare the C++ and Fledge city authorities including every emitted packet."""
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
struct Tap final : Conn {
    std::unique_ptr<Conn> c;
    int slot;
    Tap(std::unique_ptr<Conn> conn, int seat) : c(std::move(conn)), slot(seat) {}
    void send(const Bytes& b) override {
        std::cout << slot << "R " << city::toHex(b) << "\n";
        c->send(b);
    }
    void sendLatest(const Bytes& b) override {
        std::cout << slot << "L " << city::toHex(b) << "\n";
        c->sendLatest(b);
    }
    bool recv(Bytes& b) override { return c->recv(b); }
    void update(uint64_t t) override { c->update(t); }
    ConnState state() const override { return c->state(); }
    void close() override { c->close(); }
    std::string describe() const override { return c->describe(); }
};
int main() {
    auto rules = Json::parseFile("rules.json"), map = Json::parseFile("map.json");
    for (bool empty : {false,true}) {
        city::Options options;
        options.emptySeats = empty;
        options.snapshotRate = 7;
        options.restMs = 100;
        city::Server s(rules,map,7,options);
        auto [first,one] = makeLoopbackPair();
        auto [second,two] = makeLoopbackPair();
        if (!s.attach(1,std::make_unique<Tap>(std::move(first),1),"host")) return 1;
        s.admit(std::make_unique<Tap>(std::move(second),2));
        city::Client a(std::move(one),s.content()), b(std::move(two),s.content(),"guest");
        a.poll(0);
        b.poll(0);
        s.poll(0);
        a.poll(0);
        b.poll(0);
        std::cout << s.content() << " " << int(a.slot()) << " " << a.hero() << " " << int(b.slot()) << " " << b.hero() << "\n";
        for (int i=1;i<=80;++i) {
            if (i==12) b.close();
            for (int j=0;j<(i==4 ? 21 : 1);++j) {
                auto c = heroInputCommand(2,{(i*1711+j)%65536,i<=40 ? 1000 : 0,0,false,false});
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
                      << " " << stats.snapshots << " " << stats.entities << " " << stats.snapshotBytes
                      << " " << stats.fixedTold << " " << stats.simEvents << " " << stats.premisesTold
                      << " " << m.checksum() << "\n";
        }
    }
}
"""

FLEDGE = r'''
use fs
use city
use game/city_broadcast as broadcast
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

fn submit(c:net.Conn,slot,angle,mag,tick,seq:int) {
    let x=command.new_command()
    x.player=slot; x.tick=tick; x.seq=seq; x.type_=components.CMD_DIRECT_CONTROL
    x.param=long(angle)|(long(mag)<<16)
    let a=archive.writer()
    run._command(a,x)
    let b:[u8]=[2]
    for v in a.data { push(b,v) }
    net.say(c,b)
}

fn trace(tag:str,call:fn(ptr,int),p:ptr,n:int) {
    print(tag+city.hex(net._taken(p,n)))
    call(p,n)
}
fn tap(c:net.Conn,id:str) {
    let reliable=c.say
    let latest=c.show
    c.say=(p,n)=>trace(id+"R ",reliable,p,n)
    c.show=(p,n)=>trace(id+"L ",latest,p,n)
}
fn main() {
    let rules=data.parse(fs.read("rules.json",0,65536)?)?
    let map_=data.parse(fs.read("map.json",0,65536)?)?
    for empty in [false,true] {
        let options=server.defaults()
        options.empty_seats=empty
        options.snapshot_rate=7
        options.rest_ms=100
        let s=server.start(rules,map_,7,options,none)?
        let a=net.pair(net.usual_pair())
        let b=net.pair(net.usual_pair())
        tap(a[0],"1")
        tap(b[0],"2")
        assert server.attach(s,1,a[0],"host")?
        server.admit(s,b[0])
        hello(s,a[1],"")
        hello(s,b[1],"guest")
        server.poll(s,0)?
        print(str(s.content)+" "+welcome(a[1])+" "+welcome(b[1]))
        for i in 1..81 {
            if i==12 { b[1].close() }
            for j in 0..(i==4 ? 21 : 1) { submit(a[1],2,(i*1711+j)%65536,i<=40 ? 1000 : 0,4242,i*100+j) }
            if i<12 { submit(b[1],1,32768,1000,0,0) }
            server.poll(s,i*50)?
            broadcast.step(s)?
            let sum=unchecked(u64(run.checksum(s.r)))
            print($"{s.r.g.tick} {len(s.peers)} {server.free_seat(s)} {s.stats.commands} {s.stats.rejected} {s.stats.reliable_bytes} {s.stats.snapshots} {s.stats.entities} {s.stats.snapshot_bytes} {s.stats.fixed_told} {s.stats.sim_events} {s.stats.premises_told} {sum}")
        }
    }
}
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--continuous", action="store_true", help="keep moving through tick 80 to probe long float trajectories")
    opt = parser.parse_args()
    build = opt.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    mode = "float" if floating else "deterministic"
    arch = subprocess.check_output(["lipo", "-archs", build / "libnemi_engine.a"], text=True).split()
    with tempfile.TemporaryDirectory(dir=build, prefix="city-server-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        def scenario(code):
            # A stopped stick exercises the transition from moving snapshots to fixed updates.
            return code.replace("i<=40 ? 1000 : 0", "1000") if opt.continuous else code
        (d / "run.cpp").write_text(scenario(DRIVER))
        (d / "probe.fdg").write_text(scenario(FLEDGE))
        rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 3, "radius": 0.4}}},
                 "directControl": {"heroes": ["pilot"]},
                 "resources": {"cash": {"start": 1000}},
                 "commerce": {"currency": "cash", "dayMinutes": 5}}
        world = {"size": [12, 12], "terrain": ["."*12]*12,
                 "premises": [{"id": f"shop{i}", "at": [5, 6], "price": 25, "owner": i%2+1}
                              for i in range(25)],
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
            differs = [i for i, (a, b) in enumerate(zip(old, new)) if a != b]
            print(f"{len(differs)} differences, {len(old)} vs {len(new)} rows")
            for i in differs:
                if old[i].split()[:-1] != new[i].split()[:-1] or old[i][:2] in (b"1L", b"2L", b"1R", b"2R"):
                    print(f"first non-checksum difference at row {i}")
                    break
            for i, (a, b) in enumerate(zip(old, new)):
                if a != b:
                    raise SystemExit(f"row {i}: native={a!r} Fledge={b!r}")
            raise SystemExit(f"output lengths differ {len(reference)} vs {len(current)}")
        print(f"{mode}: both seat policies, {len(reference.splitlines())} matching rows")


if __name__ == "__main__":
    main()

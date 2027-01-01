#!/usr/bin/env python3
"""Compare the C++ and Fledge city authorities including every emitted packet."""
import argparse
import json
import os
from pathlib import Path
import shlex
import statistics
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

DRIVER = r"""
#include "engine/net/city/CityNet.h"
#include "engine/net/HeroInput.h"
#include <iostream>
#include <chrono>
#include <algorithm>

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
void view(city::Client& c) {
    std::cout << "V " << int(c.slot()) << " " << c.hero() << " " << c.tick() << " " << c.tickRate()
              << " " << c.bytesIn() << " " << c.bytesOut() << " " << c.snapshots()
              << " " << c.account().cash << " " << c.account().debt << " " << c.account().day
              << " " << c.premisesVersion() << " " << c.shots().size() << " " << c.takeEvents().size();
    for (auto& e : c.takeSimEvents()) std::cout << " E" << e.type << ":" << int(e.player) << ":" << e.value;
    for (auto& p : c.premises()) std::cout << " P" << p.owner << ":" << p.tenant << ":" << p.attendance;
    std::vector<uint32_t> ids;
    for (auto& [id, _] : c.entities()) ids.push_back(id);
    std::sort(ids.begin(),ids.end());
    for (auto id : ids) {
        auto& seen=c.entities().at(id);
        auto& u=seen.state;
        std::cout << " U" << id << ":" << u.type << ":" << u.owner << ":" << u.x << ":" << u.z
                  << ":" << u.yaw << ":" << u.hp << ":" << u.flags << ":" << seen.tick << ":" << seen.fixed;
    }
    std::cout << "\n";
}

void bench() {
    auto [s,p] = makeLoopbackPair();
    city::Client c(std::move(p),0);
    Bytes packet(12+250*14);
    packet[0]=4; packet[9]=250;
    for (int i=0;i<250;++i) packet[11+i*14]=uint8_t(i);
    auto start=std::chrono::steady_clock::now();
    for (int i=1;i<=2048;++i) {
        packet[1]=uint8_t(i); packet[2]=uint8_t(i>>8);
        s->sendLatest(packet);
        c.poll(i);
    }
    auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
    std::cout << "bench " << c.snapshots() << " " << c.entities().size() << " " << c.bytesIn() << " " << ns << "\n";
}

int main() {
    for (int repeat=0;repeat<7;++repeat) bench();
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
            a.poll(i*50);
            view(a);
            if (i<12) { b.poll(i*50); view(b); }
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
use game/city_client as client
use time
use game/city_server as server
use game/command
use game/components
use game/match_run as run
use game_data as data
use net_conn as net

fn view(c:client.Client) {
    let a=c.account
    var line=$"V {c.slot} {c.hero} {c.tick} {c.tick_rate} {c.bytes_in} {c.bytes_out} {c.snapshots} {a.cash} {a.debt} {a.day} {c.premises_version} {len(c.shots)} {len(client.take_events(c))}"
    for e in client.take_sim_events(c) { line+=$" E{e.data.kind}:{e.data.player}:{e.data.value}" }
    for p in c.premises { line+=$" P{p.owner}:{p.tenant}:{p.attendance}" }
    let ids=keys(c.entities)
    sort(ids)
    for id in ids {
        let seen=c.entities[id]
        let u=seen.state
        let fixed_=seen.fixed ? 1 : 0
        line+=$" U{id}:{u.kind}:{u.owner}:{u.x}:{u.z}:{u.yaw}:{u.hp}:{u.flags}:{seen.tick}:{fixed_}"
    }
    print(line)
}

fn bench() {
    let pair=net.pair(net.usual_pair())
    let c=client.open(pair[1],0,"",[])
    let b:[u8]=array(12+250*14,0)
    b[0]=4; b[9]=250
    for i in 0..250 { b[11+i*14]=i }
    let start=time.monotonic()
    for i in 1..2049 {
        b[1]=i&255; b[2]=i>>8
        net.show(pair[0],b)
        client.poll(c,i)
    }
    let ns=time.monotonic()-start
    print($"bench {c.snapshots} {len(c.entities)} {c.bytes_in} {ns}")
}

fn submit(c:client.Client,slot,angle,mag,tick,seq:int) {
    let x=command.new_command()
    x.player=slot; x.tick=tick; x.seq=seq; x.type_=components.CMD_DIRECT_CONTROL
    x.param=long(angle)|(long(mag)<<16)
    assert client.submit(c,x)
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
    for repeat in 0..7 { bench() }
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
        let x=client.open(a[1],s.content,"",[])
        let y=client.open(b[1],s.content,"guest",[])
        client.poll(x,0); client.poll(y,0)
        server.poll(s,0)?
        client.poll(x,0); client.poll(y,0)
        print($"{s.content} {x.slot} {x.hero} {y.slot} {y.hero}")
        for i in 1..81 {
            if i==12 { client.close(y) }
            for j in 0..(i==4 ? 21 : 1) { submit(x,2,(i*1711+j)%65536,i<=40 ? 1000 : 0,4242,i*100+j) }
            if i<12 { submit(y,1,32768,1000,0,0) }
            server.poll(s,i*50)?
            broadcast.step(s)?
            client.poll(x,i*50)
            view(x)
            if i<12 { client.poll(y,i*50); view(y) }
            let sum=unchecked(u64(run.checksum(s.r)))
            print($"{s.r.g.tick} {len(s.peers)} {server.free_seat(s)} {s.stats.commands} {s.stats.rejected} {s.stats.reliable_bytes} {s.stats.snapshots} {s.stats.entities} {s.stats.snapshot_bytes} {s.stats.fixed_told} {s.stats.sim_events} {s.stats.premises_told} {sum}")
        }
    }
}
'''


def pair(build, cache, floating, d, env, extra=(), *, release=False):
    arch = subprocess.check_output(["lipo", "-archs", build / "libnemi_engine.a"], text=True).split()
    for p in (ROOT / "engine/fledge").iterdir():
        if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock", "gpu.c"):
            (d / p.name).symlink_to(p)
    native = Path(next(line.partition("=")[2] for line in cache.splitlines()
                       if line.startswith("CMAKE_HOME_DIRECTORY:INTERNAL=")))
    sources = [Path("engine/net/city/CityNet.cpp"), *extra]
    for src in [*sources, *(src.with_suffix(".h") for src in sources)]:
        if (native / src).read_text() != (ROOT / src).read_text():
            raise SystemExit(f"reference uses another {src}")
    link = shlex.split((build / "CMakeFiles/nemi_headless.dir/link.txt").read_text())
    libraries = list(dict.fromkeys(build / arg for arg in link if arg.endswith(".a")))
    subprocess.run(["clang++", "-arch", arch[0], "-std=c++20", "-O2", "-DNDEBUG",
                    f"-DNEMI_NUMERIC_FLOAT={int(floating)}", "-iquote", native, "run.cpp",
                    *(native / src for src in sources), "-Wl,-dead_strip",
                    *libraries,
                    "-framework", "Foundation", "-o", "native"], cwd=d, env=env, check=True)
    reference = subprocess.check_output(["./native"], cwd=d, env=env)
    cmd = [os.environ.get("FLEDGE", "fledge"), "run"]
    if floating:
        cmd.extend(["--feature", "float"])
    probe = [*cmd, "probe.fdg"]
    if release:
        subprocess.run([cmd[0], "build", "--release", *cmd[2:], "probe.fdg", "-o", "city-probe"],
                       cwd=d, env=env, check=True)
        probe = ["./city-probe"]
    result = subprocess.run(probe, cwd=d, env=env, stdout=subprocess.PIPE)
    current = result.stdout
    if result.returncode:
        raise SystemExit(current.decode())
    return reference, current, cmd


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--release", action="store_true", help="compare the complete compiled authority and client")
    parser.add_argument("--continuous", action="store_true", help="keep moving through tick 80 to probe long float trajectories")
    parser.add_argument("--release-bench", action="store_true", help="time the client snapshot loop with an optimized standalone build")
    opt = parser.parse_args()
    build = opt.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    mode = "float" if floating else "deterministic"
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
        reference, current, cmd = pair(build, cache, floating, d, env, release=opt.release)

        def bench(result, runtime):
            samples = []
            for _ in range(7):
                line, _, result = result.partition(b"\n")
                tag, count, units, size, ns = line.split()
                if (tag, count, units, size) != (b"bench", b"2048", b"250", b"7192576"):
                    raise SystemExit(f"unexpected benchmark result {line!r}")
                samples.append(int(ns) / 2048 / 1000)
            print(f"{mode} {runtime}: median {statistics.median(samples):.2f} us per 250-entity "
                  f"loopback snapshot, range {min(samples):.2f}..{max(samples):.2f}, 7 repeats")
            return result

        reference = bench(reference, "C++")
        current = bench(current, "Fledge Release" if opt.release else "Fledge JIT")
        if opt.release_bench:
            entry = "use game/city_client as client\nuse net_conn as net\nuse time\n"
            loop = FLEDGE[FLEDGE.index("fn bench()"):FLEDGE.index("fn submit(")]
            (d / "timing.fdg").write_text(entry + loop + "fn main() { for repeat in 0..7 { bench() } }\n")
            subprocess.run([cmd[0], "build", "--release", *cmd[2:], "timing.fdg", "-o", "timing"],
                           cwd=d, env=env, check=True)
            bench(subprocess.check_output(["./timing"], cwd=d, env=env), "Fledge Release")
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

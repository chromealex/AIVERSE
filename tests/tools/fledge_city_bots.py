"""Compare runBots clients against identical CityNet streams and timed host calls."""
import argparse
import json
import os
from pathlib import Path
import statistics
import tempfile

from fledge_city_server import ROOT, pair


HOST = r"""
std::vector<std::unique_ptr<net::Conn>> peers;
uint64_t clockMs;
std::vector<std::string> logRows;
std::unique_ptr<net::Conn> dial(const std::string &host, uint16_t port) {
    if (host!="::1" || port!=47800) std::abort();
    auto [s,p]=net::makeLoopbackPair();
    peers.push_back(std::move(s));
    return std::move(p);
}
void advance(int delay) {
    if (delay!=5) std::abort();
    clockMs+=delay;
    for (size_t i=0;i<peers.size();++i) {
        auto &c=peers[i];
        net::Bytes buf;
        while (c->recv(buf)) {
            logRows.push_back(std::to_string(clockMs)+" "+std::to_string(i)+" "+city::toHex(buf));
        }
        if (peers.size()==4 && i==3) continue;
        if (clockMs==1005) c->send({3,uint8_t(i+1),42,0,0,0,40,0,0,0,30,0,232,3,0,0});
        if (clockMs%50==0) {
            net::Bytes b(26);
            b[0]=4; b[1]=uint8_t(clockMs/50); b[9]=1; b[11]=uint8_t(i+1);
            c->sendLatest(b);
        }
    }
}
"""

CPP = r"""
int main() {
    for (int repeat=0;repeat<6;++repeat) for (int n : {1,4,12}) {
        Args a;
        a.project=".";
        a.connect="::1: +113336tail";
        a.players=n;
        a.seconds=3;
        a.seed=17;
        a.seats=n==1 ? 0 : n;
        a.key=n==1 ? "" : n==4 ? "invalid" : std::string(64,'a');
        clockMs=1000;
        peers.clear();
        logRows.clear();
        const auto start=std::chrono::steady_clock::now();
        const int result=runBots(a);
        auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
        std::printf("bench %d %d %lld\n", n, result, (long long)ns);
        for (auto& s : logRows) std::puts(s.c_str());
    }
}
"""

FDG = r'''
use city
use fs
use game/city_bots as bots
use game/city_load_run as load
use net_conn as net
use time

struct Host {ms:long,peers:[net.Conn],rows:[str]}

fn dial(h:Host,name:str,port:int) -> net.Conn? {
    assert name=="::1"&&port==47800
    let wire=net.pair(net.usual_pair())
    push(h.peers,wire[0])
    return wire[1]
}

fn advance(h:Host,delay:int) {
    assert delay==5
    h.ms+=delay
    for i in 0..len(h.peers) {
        let c=h.peers[i]
        while true {
            if let b=net.hear(c) { push(h.rows,$"{h.ms} {i} {city.hex(b)}") } else { break }
        }
        if len(h.peers)==4&&i==3 { continue }
        if h.ms==1005 { net.say(c,[3,i+1,42,0,0,0,40,0,0,0,30,0,232,3,0,0]) }
        if h.ms%50==0 {
            let b:[u8]=array(26,0)
            b[0]=4
            b[1]=int(h.ms/50)
            b[9]=1
            b[11]=i+1
            net.show(c,b)
        }
    }
}

fn read(file:str) -> str! {
    let path="./"+file
    return fs.read(path,0,fs.info(path)?.size)?
}

fn main() {
    for repeat in 0..6 {
        for n in [1,4,12] {
            let a=load.defaults()
            a.players=n
            a.seconds=3
            a.seed=17
            a.seats=n==1 ? 0 : n
            let key=n==1 ? "" : n==4 ? "invalid" : "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
            let h=Host {ms:1000,peers:[],rows:[]}
            let host=bots.Host {connect:(name,port)=>dial(h,name,port),now:()=>h.ms,unix:()=>1700000000,
                sleep:delay=>advance(h,delay),mirror:none}
            let start=time.monotonic()
            let result=bots.bots(a,"::1: +113336tail",key,read,none,host)?
            print(result.out)
            let ns=time.monotonic()-start
            print($"bench {n} {result.code} {ns}")
            for row in h.rows { print(row) }
        }
    }
}
'''


def comparable(raw, reports):
    rows = []
    times = {}
    for line in raw.decode().splitlines():
        if line.startswith("bench "):
            _, n, status, ns = line.split()
            assert int(status) == (2 if n == "4" else 0)
            times.setdefault(n, []).append(int(ns))
        else:
            rows.append(line)
    assert len(times) == 3 and all(len(v) == 6 for v in times.values())
    assert sum(line.startswith("{") for line in rows) == reports
    assert sum(line.startswith("1005 ") for line in rows) == 102
    return rows, [statistics.median(v[1:]) / 1e6 for v in times.values()]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--release", action="store_true")
    parser.add_argument("--mirror", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    with tempfile.TemporaryDirectory(dir=build, prefix="city-bots-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 1, "radius": 0.4}}},
                 "directControl": {"heroes": ["pilot"]}, "victory": {"mode": "survive", "seconds": 600}}
        level = {"size": [24, 24], "terrain": ["."*24]*24,
                 "city": {"junctions": [{"x": 3+5*(i%4), "z": 3+5*(i//4)} for i in range(12)]},
                 "players": [{"team": 1}], "entities": [{"type": "pilot", "pos": [3, 3], "owner": 1}]}
        (d / "game.json").write_text('{"maps":[{"file":"first.json"}]}')
        (d / "rules.json").write_text(json.dumps(rules))
        (d / "first.json").write_text(json.dumps(level))
        source = (ROOT / "apps/city/main.cpp").read_text()
        # Keep the actual client, load, wander and reporting code. Inject only
        # transport, deterministic clocks and sleep. Optionally attach the full mirror.
        driver = source[:source.index("double rssMb()")] + source[source.index("bool wander("):source.index("double ms(")]
        bots = source[source.index("int runBots("):source.index("int main(")]
        for old, new in (("net::connectUdp(host, port)", "dial(host, port)"),
                         ("std::time(nullptr)", "1700000000"), ("nowMs()", "clockMs"),
                         ("std::this_thread::sleep_for(std::chrono::milliseconds(5));", "advance(5);")):
            assert old in bots
            bots = bots.replace(old, new)
        main_cpp, main_fdg = CPP, FDG
        if args.mirror:
            main_cpp = CPP.replace("Args a;", "Args a; a.mirror=true;")
            main_fdg = "use game/city_mirror as view\n" + FDG.replace("mirror:none", "mirror:view.bot_view")
        (d / "run.cpp").write_text(driver + HOST + bots + main_cpp)
        (d / "probe.fdg").write_text(main_fdg)
        old, new, _ = pair(build, cache, floating, d, env, [Path("engine/net/city/CityMirror.cpp")],
                           release=args.release)
        reports = 36 if args.mirror else 18
        expected, native_ms = comparable(old, reports)
        actual, fledge_ms = comparable(new, reports)
        assert len(expected) == len(actual)
        for i, (a, b) in enumerate(zip(expected, actual)):
            assert a == b, (i, a, b)
        print("float" if floating else "deterministic", len(expected)-reports, "matching packets and", reports, "reports")
        print("median ms for 1, 4 and 12 players, native", native_ms, "Fledge", fledge_ms)


if __name__ == "__main__":
    main()

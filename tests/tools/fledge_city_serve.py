"""Run native runServe and Fledge with a virtual listener and exchange durable saves."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile

from fledge_city_server import ROOT, pair


HOST = r"""
uint64_t clockMs;
uint64_t nowMs() { return clockMs; }
int64_t epoch() { return 1700000000+clockMs/1000; }
void sleepOne() { clockMs+=clockMs==1000 ? 151 : 1; }
std::unique_ptr<city::Client> peer;
uint64_t content;
struct Door {
    bool open(uint16_t port,bool dual) { return port==7 && dual; }
    uint16_t port() const { return 45678; }
    std::vector<std::unique_ptr<net::Conn>> poll(uint64_t now) {
        std::vector<std::unique_ptr<net::Conn>> out;
        if (!peer) {
            auto [s,p]=net::makeLoopbackPair();
            peer=std::make_unique<city::Client>(std::move(p),content,"ann");
            out.push_back(std::move(s));
        }
        peer->poll(now);
        return out;
    }
};
"""

CPP = r"""
}
int main(int argc, char **argv) {
    for (auto file : {"none", "accounts", "world"}) {
        const std::string kind(file);
        if (argc>1 && kind=="none") continue;
        Args a;
        a.project=".";
        a.port=65543;
        a.seats=2;
        a.seconds=10;
        a.sweepSeconds=2;
        if (kind=="world") {
            a.metaConfig="service.json";
            a.metaState=kind+(argc>1 ? "-native-cross" : "-native");
            a.accounts="must-not-open";
        } else if (kind=="accounts") a.accounts=kind+(argc>1 ? "-native-cross" : "-native");
        Json rules, map;
        load(a,rules,map);
        content=city::contentId(rules,map);
        const int repeats=kind=="none" ? 6 : 1;
        for (int i=0;i<repeats;++i) {
            peer.reset();
            clockMs=1000;
            auto start=std::chrono::steady_clock::now();
            if (runServe(a)!=0) return 1;
            auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
            std::printf("bench %s %lld\n",file,(long long)ns);
            peer->poll(clockMs);
            std::printf("peer %d %u %llu %llu\n",int(peer->slot()),peer->tick(),
                        (unsigned long long)peer->bytesIn(),(unsigned long long)peer->snapshots());
        }
    }
}
"""

FDG = r'''
use fs
use game/city_serve as live
use game/city_load_run as load
use game/city_project as project
use game/city_client as client
use net_conn as net
use time

struct Host {ms:long,wire:[net.Conn],c:client.Client,opened:bool}

fn poll(h:Host,now:long) -> [net.Conn] {
    client.poll(h.c,now)
    if h.opened { return [] }
    h.opened=true
    return [h.wire[0]]
}

fn listen(h:Host,port:int) -> live.Listener? {
    assert port==7
    return live.Listener {port:45678,poll:now=>poll(h,now),close:()=>stop(h)}
}
fn stop(h:Host) { assert h.opened }

fn sleep(h:Host,n:int) {
    assert n==1
    h.ms+=h.ms==1000 ? 151 : 1
}

fn read(file:str) -> str! {
    let path="./"+file
    return fs.read(path,0,fs.info(path)?.size)?
}

fn main() {
    for cross in [false,true] {
        for kind in ["none","accounts","world"] {
            if cross&&kind=="none" { continue }
            let a=load.defaults()
            a.seats=2
            a.seconds=10
            let opt=live.defaults()
            opt.port=65543
            opt.sweep_seconds=2
            if cross { fs.write(kind+"-fdg-cross",read(kind+"-native")?)? }
            let file=kind+(cross ? "-fdg-cross" : "-fdg")
            if kind=="world" {
                opt.meta_config="service.json"
                opt.meta_state=file
                opt.accounts="must-not-open"
            } else if kind=="accounts" { opt.accounts=file }
            let p=load.prepare(read,"","",a.seats,none)?
            let content=project.content_id(p.rules,p.world)
            let repeats=kind=="none" ? 6 : 1
            for i in 0..repeats {
                let wire=net.pair(net.usual_pair())
                let c=client.open(wire[1],content,"ann",[])
                let h=Host {ms:1000,wire,c,opened:false}
                a.options.clock=()=>1700000000+h.ms/1000
                let api=live.Host {listen:port=>listen(h,port),now:()=>h.ms,sleep:n=>sleep(h,n),emit:s=>print(s),rss_mb:()=>0.0}
                let start=time.monotonic()
                let result=live.serve(a,opt,read,none,api)?
                assert result.code==0
                let ns=time.monotonic()-start
                print($"bench {kind} {ns}")
                client.poll(c,h.ms)
                print($"peer {c.slot} {c.tick} {c.bytes_in} {c.snapshots}")
            }
        }
    }
}
'''


def comparable(raw):
    rows, times = [], []
    for line in raw.decode().splitlines():
        if line.startswith("bench "):
            if line.startswith("bench none "):
                times.append(int(line.split()[2]) / 1e6)
        else:
            rows.append(re.sub(r"step avg [0-9.]+ ms max [0-9.]+ ms", "step", line))
    assert len(rows) == 40 and len(times) == 6
    assert sum(line.startswith("peer 1 ") for line in rows) == 10
    return rows, statistics.median(times[1:])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    with tempfile.TemporaryDirectory(dir=build, prefix="city-serve-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 1, "radius": 0.4}}},
                 "resources": {"cash": {"start": 1000}}, "commerce": {"currency": "cash", "dayMinutes": 5},
                 "directControl": {"heroes": ["pilot"]}, "victory": {"mode": "survive", "seconds": 600}}
        level = {"size": [12, 12], "terrain": ["."*12]*12,
                 "city": {"junctions": [{"x": 3, "z": 3}, {"x": 8, "z": 8}]},
                 "players": [{"team": 1}], "entities": [{"type": "pilot", "pos": [3, 3], "owner": 1}]}
        (d / "game.json").write_text('{"maps":[{"file":"first.json"}]}')
        (d / "rules.json").write_text(json.dumps(rules))
        (d / "first.json").write_text(json.dumps(level))
        (d / "service.json").write_text('{"version":1,"economy":{"version":1}}')
        source = (ROOT / "apps/city/main.cpp").read_text()
        driver = source[:source.index("int runLoad(")]
        serve = source[source.index("int runServe("):source.index("int runBots(")]
        for old, new in (("net::UdpListener listener", "Door listener"),
                         ("city::MetaAccounts>(*metaService)", "city::MetaAccounts>(*metaService,epoch)"),
                         ("city::FileAccounts>(a.accounts)", "city::FileAccounts>(a.accounts,epoch)"),
                         ("std::this_thread::sleep_for(std::chrono::milliseconds(1));", "sleepOne();"),
                         ("rssMb()", "0.0")):
            assert old in serve
            serve = serve.replace(old, new)
        (d / "run.cpp").write_text(driver + HOST + serve + CPP)
        (d / "probe.fdg").write_text(FDG)
        old, new, _ = pair(build, cache, floating, d, env, [Path("engine/net/city/CityMeta.cpp"),
                                                           Path("engine/meta/Service.cpp")], release=args.release)
        for kind in ("accounts", "world"):
            shutil.copyfile(d / (kind+"-fdg"), d / (kind+"-native-cross"))
        old += subprocess.check_output(["./native", "cross"], cwd=d, env=env)
        expected, native_ms = comparable(old)
        actual, fledge_ms = comparable(new)
        for i, (a, b) in enumerate(zip(expected, actual)):
            assert a == b, (i, a, b)
        assert not (d / "must-not-open").exists()
        for kind in ("accounts", "world"):
            for extra in ("", "-cross"):
                a, b = [json.loads((d / (kind+"-"+impl+extra)).read_text()) for impl in ("native", "fdg")]
                assert a == b and "guest-ann" in json.dumps(a), (kind, extra, a, b)
        print("float" if floating else "deterministic", len(expected), "matching rows and 4 snapshots")
        print("median ms for 10 virtual seconds, native", native_ms, "Fledge", fledge_ms)


if __name__ == "__main__":
    main()

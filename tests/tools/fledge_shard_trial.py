"""Compare the Fledge crowd step with the original C++ WorldShard and ShardTrial."""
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
#include "engine/core/HashPrimitives.h"
#include <iostream>
#include <chrono>
using namespace nemi;
using namespace nemi::net::shard;
int main() {
    for(int id=0;id<3;++id) {
        CrowdOptions o{id==2 ? 3013 : 200, id==2 ? 8 : 1, 12, 9};
        o.gather=id==1;
        auto r=crowdRules(o);
        const auto step=r.step;
        long long ns;
        r.step=[&](ShardTick& t){
            auto start=std::chrono::steady_clock::now();
            step(t);
            ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
        };
        for(int repeat=0;repeat<4;++repeat){
            ShardCluster group(r,1,RegionMap::split(1,o.reach));
            auto* s=group.server(0);
            std::string goal;
            Archive order(&goal);
            Vec3 v{2_fx,0_fx,2_fx};
            io(order,v);
            if(!s->order({5,900,0,kCallEffect,goal})||!group.run(1))return 1;
            std::string bytes;
            Archive a(&bytes);
            for(auto [key,e]:s->owned()){
                auto actor=*s->world().tryGetConst<Walker>(e);
                auto purse=*s->world().tryGetConst<Purse>(e);
                auto number=key;io(a,number);io(a,actor);io(a,purse);
            }
            for(auto e:s->effects()){
                io(a,e.target);io(a,e.source);io(a,e.order);io(a,e.kind);io(a,e.value);
            }
            std::cout<<id<<" "<<s->owned().size()<<" "<<s->effects().size()<<" "<<group.coins()
                     <<" "<<fnv1a64(bytes)<<" "<<ns<<"\n";
        }
    }
}
"""

FDG = r'''
use ecs
use ecs_world as ew
use game/archive as ar
use game/world_shard as w
use game/shard_trial as trial
use game/vec
use game/num
use game/pairs
use hashes
use time

fn place(c:trial.Crowd,entities:{u64:ecs.Entity},id:u64) -> ecs.Entity {
    let e=ew.create(c.ecs.entities)
    entities[id]=e
    return e
}

fn main() {
    for id in 0..3 {
        let o=trial.crowd()
        o.people=id==2 ? 3013 : 200
        o.reach=id==2 ? 8 : 1
        o.cell_size=12
        o.seed=9
        o.gather=id==1
        let r=trial.rules(o)
        for repeat in 0..4 {
            let c=r.world()
            let seen=r.world()
            let owned:{u64:ecs.Entity}={}
            r.populate(c,n=>place(c,owned,n))
            let ids=keys(owned)
            sort(ids)
            let list:[w.Neighbour]=[]
            for key in ids {
                let e=ew.create(seen.ecs.entities)
                let actor=r.components[0]
                assert actor.read(seen,e,pairs.the(actor.write(c,owned[key])))
                push(list,w.Neighbour {id:key,at:r.position(c,owned[key]),entity:e})
            }
            let t=w.begin(0,c,seen,c.ecs.entities,owned,ids,list,r.halo)
            let order=ar.writer()
            ar.point(order,vec.V3 {x:num.of(2),y:num.zero(),z:num.of(2)})
            r.apply(t,5,owned[5],w.Effect {target:5,source:900,order:0,kind:trial.CALL,value:order.data})
            let start=time.monotonic()
            r.step(t)
            let ns=time.monotonic()-start
            assert t.fault==""&&len(t.removed)==0
            let a=ar.writer()
            for key in keys(t.fresh) { owned[key]=t.fresh[key] }
            let final=keys(owned)
            sort(final)
            var coins:long=0
            for key in final {
                ar.unsigned(a,key)
                for part in r.components { pairs.append(a.data,pairs.the(part.write(c,owned[key]))) }
                coins+=c.purses.data[ew.row(c.purses,owned[key])].coins
            }
            for e in t.effects {
                ar.unsigned(a,e.target)
                ar.unsigned(a,e.source)
                ar.half(a,e.order)
                ar.half(a,e.kind)
                ar.text(a,str(e.value))
                coins+=trial._value(e)
            }
            let hash=hashes.fnv64_bytes(hashes.FNV64,a.data)
            print($"{id} {len(final)} {len(t.effects)} {coins} {hash} {ns}")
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
        print("12 matching crowd steps, median ms native",before,"Fledge",after)


if __name__=="__main__":
    main()

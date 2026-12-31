#!/usr/bin/env python3
"""Compare CityMeta.cpp and city_meta.fdg through the real world service."""
import argparse
import json
import os
from pathlib import Path
import tempfile

from fledge_city_server import ROOT, pair


DRIVER = r"""
#include "engine/net/city/CityMeta.h"
#include "engine/meta/Modules.h"
#include <iostream>

using namespace nemi;
namespace city = nemi::net::city;

int main() {
    auto modules = meta::modules::all();
    meta::modules::world(modules);
    auto config = meta::ServiceConfig::parse(Json::parseFile("service.json"));
    meta::Service service(modules,config);
    int64_t now=5000;
    city::MetaAccounts store(service,[&] { return now; });
    for (int i=0;i<32;++i) {
        auto player="user-"+std::to_string((i*13)%32);
        std::cout << store.enter(player).dump(-1) << "\n";
        Json account=Json::parse(R"({"commerce":{"premises":[]},"career":{}})");
        account.find("commerce")->set("wallet",Json::number(int64_t(i)*9876));
        store.save(player,account,false);
        if (i%2==0) store.save(player,account,true);
        now+=5;
    }
    for (auto& [player,account] : store.known())
        std::cout << player << " " << account["commerce"].getInt("wallet") << "\n";
    for (auto& player : store.absent(50)) std::cout << "away " << player << "\n";
    std::cout << store.enter("user-0").dump(-1) << "\n";
    store.save("user-0",Json::array(),true);
    store.absent(-1);
    std::cout << store.failed() << "\n";
    std::cout << service.save()["extras"].dump(-1) << "\n";
    meta::Service resumed(modules,config,service.save());
    city::MetaAccounts next(resumed,[&] { return now; });
    std::cout << next.enter("user-13").dump(-1) << "\n";
    std::cout << next.failed() << "\n";
    std::cout << resumed.save()["extras"].dump(-1) << "\n";
}
"""

FLEDGE = r'''
use fs
use game/city_meta as meta
use game_data as data
use json
use meta_data as base
use meta_service as service

fn backend(config,state:json.Value) -> service.Service! {
    if let s=service.service(config,service.parts(),state,(rev,rows)=>true,n=>1) { return s }
    else e { fail(base.why_of(e)) }
}

fn main() {
    let config=base.read(fs.read("service.json",0,2000000)?)?
    let s=backend(config,json.Null)?
    let now=[long(5000)]
    let store=meta.open_at(s,()=>now[0])
    for i in 0..32 {
        let player="user-"+str((i*13)%32)
        print(data.write(meta.enter(store,player)?))
        let account=data.parse(@"{""commerce"":{""premises"":[]},""career"":{}}")?
        data.put(data.member(account,"commerce"),"wallet",data.number_of(i*9876))
        meta.save(store,player,account,false)?
        if i%2==0 { meta.save(store,player,account,true)? }
        now[0]+=5
    }
    for entry in meta.known(store)? {
        print(entry.player+" "+data.member(data.member(entry.value,"commerce"),"wallet").text)
    }
    for player in meta.absent(store,50) { print("away "+player) }
    print(data.write(meta.enter(store,"user-0")?))
    meta.save(store,"user-0",data.new_list(),true)?
    let _=meta.absent(store,-1)
    print(str(store.failed))
    print(json.write(s.state["extras"]))
    let resumed=backend(config,base.copy_of(s.state))?
    let next=meta.open_at(resumed,()=>now[0])
    print(data.write(meta.enter(next,"user-13")?))
    print(str(next.failed))
    print(json.write(resumed.state["extras"]))
}
'''


def rows(output):
    return [json.loads(row) if row.startswith(b"{") else row for row in output.splitlines()]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    opt = parser.parse_args()
    build = opt.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    with tempfile.TemporaryDirectory(dir=build, prefix="city-meta-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        (d / "run.cpp").write_text(DRIVER)
        (d / "probe.fdg").write_text(FLEDGE)
        (d / "service.json").symlink_to(ROOT / "examples/meta/service.json")
        reference, current, _ = pair(build, cache, floating, d, env, (
            Path("engine/net/city/CityMeta.cpp"), Path("engine/meta/Service.cpp")))
        old, new = rows(reference), rows(current)
        if old != new:
            for i, (a, b) in enumerate(zip(old, new)):
                if a != b:
                    raise SystemExit(f"row {i}: native={str(a)[:160]} Fledge={str(b)[:160]}")
            raise SystemExit(f"row counts differ {len(old)} vs {len(new)}")
        print(f"CityMeta: {len(old)} matching rows over 32 accounts, leave, absence, refusal and restart")


if __name__ == "__main__":
    main()

"""Compare CityNet's live vehicle, incident and projectile snapshots with Fledge."""
import argparse
import json
import os
from pathlib import Path
import tempfile

import fledge_city_server as host

CPP = host.DRIVER.split("void bench()")[0] + r"""
#include "engine/game/Driving.h"
#include "engine/game/GameCore.h"
#include "engine/game/DirectControl.h"
#include "engine/game/Traffic.h"
int main() {
    for (bool involved : {false,true}) {
        city::Options opt;
        opt.emptySeats=false;
        opt.radius=4;
        opt.replicate=involved ? city::Replicate::Involved : city::Replicate::All;
        city::Server s(Json::parseFile("rules.json"),Json::parseFile("map.json"),7,opt);
        auto [server,peer]=makeLoopbackPair();
        if (!s.attach(1,std::make_unique<Tap>(std::move(server),1),"driver")) return 1;
        city::Client c(std::move(peer),s.content());
        c.poll(0); s.poll(0); c.poll(0);
        auto& m=s.simulation();
        auto& w=m.world();
        auto hero=game::directControlHeroOf(m,1);
        auto cars=vehicles::vehicleEntities(w);
        auto* traffic=game::trafficStore(m);
        if (!traffic || cars.size()!=3 || !hero.valid()) return 2;
        auto& car=*vehicles::driveOf(w,cars[0]);
        vehicles::seatDriver(w,cars[0],car,hero,1,0);
        auto pos=w.get<Transform>(hero).pos;
        auto add=[&](int id,int distance,Entity subject) {
            game::TrafficIncident i;
            i.id=id; i.kind=game::kIncidentWreck; i.subject=subject;
            i.pos={pos.x+Real::fromInt(distance),pos.z};
            traffic->incidents.push_back(i);
        };
        add(1,4,cars[1]); add(2,5,kNullEntity);
        for (int j=0;j<3;++j) {
            Entity shot=w.create();
            Vec3 at=pos+Vec3{Real::fromInt(j==2 ? 6 : j),Real::fromInt(j+1),Real{}};
            w.add<Transform>(shot,Transform{at,at,Real{}});
            game::Projectile p;
            if (j==0) p.source=hero;
            w.add<game::Projectile>(shot,p);
        }
        for (int n=0;n<3;++n) {
            if (n==1) { vehicles::unseatDriver(w,&car,hero,0); add(3,0,kNullEntity); }
            if (n==2) { traffic->incidents.clear(); add(2,0,cars[2]); }
            s.broadcast();
            c.poll(n+1);
            for (auto e:c.takeEvents()) std::cout<<"I "<<e.id<<" "<<int(e.kind)<<" "<<e.subject<<" "<<e.x<<" "<<e.z<<"\n";
            for (auto p:c.shots()) std::cout<<"S "<<p.id<<" "<<p.source<<" "<<p.x<<" "<<p.y<<" "<<p.z<<"\n";
            view(c);
        }
    }
}
"""

FDG = r"""
use game/vehicles
use game/game
use game/direct_control as direct
use game/num
use game/vec
use game/common_components as common
use game/pairs
use game/pools
use game/traffic
""" + host.FLEDGE.split("fn bench()")[0] + host.FLEDGE[host.FLEDGE.index("fn trace("):host.FLEDGE.index("fn main()")] + r"""
fn add(store:traffic.TrafficStore,pos:vec.V3,id,distance:int,subject:pools.Entity) {
    let i=traffic.new_traffic_incident()
    i.id=id; i.kind=traffic.INCIDENT_WRECK; i.subject=subject
    i.pos=vec.V2 {x:pos.x+num.of(distance),y:pos.z}
    push(store.incidents,i)
}
fn main() {
    for involved in [false,true] {
        let options=server.defaults()
        options.empty_seats=false; options.radius=4; options.involved=involved
        let rules=data.parse(fs.read("rules.json",0,65536)?)?
        let level=data.parse(fs.read("map.json",0,65536)?)?
        let s=server.start(rules,level,7,options,none)?
        let a=net.pair(net.usual_pair())
        tap(a[0],"1")
        assert server.attach(s,1,a[0],"driver")?
        let c=client.open(a[1],s.content,"",[])
        client.poll(c,0); server.poll(s,0)?; client.poll(c,0)
        let g=s.r.g
        let hero=direct.direct_control_hero_of(g,1)
        let cars=vehicles.vehicle_entities(g)
        let store=pairs.the(traffic.traffic_store(g))
        assert len(cars)==3&&pools.alive(g.living,hero)
        let car=pairs.the(vehicles.drive_of(g,cars[0]))
        vehicles.seat_driver(g,cars[0],car,hero,1,0)
        let pos=pools.get(g.transform,hero).pos
        add(store,pos,1,4,cars[1]); add(store,pos,2,5,pools.nobody())
        for j in 0..3 {
            let shot=game.create(g)
            var t=common.new_transform()
            t.pos=pos+vec.V3 {x:num.of(j==2 ? 6 : j),y:num.of(j+1),z:num.zero()}
            t.prev_pos=t.pos
            pools.put(g.transform,shot,t)
            let p=components.new_projectile()
            if j==0 { p.source=hero }
            pools.put(g.projectile,shot,p)
        }
        for n in 0..3 {
            if n==1 { vehicles.unseat_driver(g,car,hero,0); add(store,pos,3,0,pools.nobody()) }
            if n==2 { pairs.clear(store.incidents); add(store,pos,2,0,cars[2]) }
            broadcast.broadcast(s)
            client.poll(c,n+1)
            for e in client.take_events(c) { print($"I {e.id} {e.kind} {e.subject} {e.x} {e.z}") }
            for p in c.shots { print($"S {p.id} {long(p.source)&0xffffffff} {p.x} {p.y} {p.z}") }
            view(c)
        }
    }
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    build = parser.parse_args().build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    rules = {"types": {"hero": {"health": {"max": 100}, "move": {"speed": 4, "radius": 0.3}},
                       "sedan": {"health": {"max": 400}, "move": {"speed": 0, "radius": 0.5}}},
             "directControl": {"heroes": ["hero"]},
             "driving": {"metersPerCell": 4, "vehicles": {"sedan": {"length": 1.1, "width": 0.5}}},
             "traffic": {"roads": {"tiles": "R"}, "cars": {"types": ["sedan"], "max": 2}}}
    level = {"size": [16, 16], "players": [{"team": 1}, {"team": 2}],
             "tiles": {"rows": ["R"*16 if i in (7, 8) else ".......RR......." for i in range(16)]},
             "entities": [{"type": "hero", "owner": 1, "pos": [6, 6]},
                          {"type": "hero", "owner": 2, "pos": [13, 13]}] +
                         [{"type": "sedan", "owner": 0, "pos": pos} for pos in ([6, 7], [6, 5], [5, 6])]}
    with tempfile.TemporaryDirectory(dir=build, prefix="city-traffic-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        for name, value in (("rules.json", rules), ("map.json", level)):
            (d / name).write_text(json.dumps(value))
        (d / "run.cpp").write_text(CPP)
        (d / "probe.fdg").write_text(FDG)
        old, new, _ = host.pair(build, cache, floating, d, env)
        if old != new:
            from difflib import unified_diff
            raise SystemExit("\n".join(unified_diff(old.decode().splitlines(), new.decode().splitlines())))
        rows = old.splitlines()
        assert [x.split()[1] for x in rows if x.startswith(b"I ")] == [b"1", b"3"] * 2, rows
        assert sum(x.startswith(b"S ") for x in rows) == 12, rows
        views = [x for x in rows if x.startswith(b"V ")]
        assert len(views) == 6 and views[0].count(b" U") == 4 and views[3].count(b" U") == 3, views
        print("float" if floating else "deterministic", len(rows), "matching city traffic rows")


if __name__ == "__main__":
    main()

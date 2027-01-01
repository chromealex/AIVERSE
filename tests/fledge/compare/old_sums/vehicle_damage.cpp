// Use the same source with the old headers or the public post-port API.
#include "engine/mechanics/VehicleData.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi;
using namespace nemi::lib::mechanics;
static uint64_t sum = 14695981039346656037ull;
static void word(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
static void number(Real x) { word(x.bits()); }
static void point(Vec3 p) { number(p.x); number(p.y); number(p.z); }
static Vec3 xyz(int x,int y,int z) { return {Real::fromInt(x),Real::fromInt(y),Real::fromInt(z)}; }

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const auto base = defaultVehicleSurfaces();
    const auto overlay = readVehicleSurfaces(Json::parse(
        R"({"zebra":{},"asphalt":{"gripMilli":250},"brick":{"rollingMilli":3000}})"), "ground", base);
    const auto areas = Json::parse(R"([{"surface":"brick","min":[-1.25,2],"max":[3,4]}])");
    const auto zones = readVehicleSurfaceZones(areas,overlay,"area");
    if (base.surfaces.size()!=11 || base.surfaces[1].grip!=Real::fromInt(1)
        || overlay.surfaces[1].grip!=Real::fromRatio(1,4) || vehicleSurfaceId(overlay,"brick")!=12
        || vehicleSurfaceId(overlay,"zebra")!=11 || zones.at(0).surface!=12 || zones[0].minX!=Real::fromRatio(-5,4)) return 3;
    try { readVehicleSurfaceZones(areas,base,"area"); return 4; }
    catch (const JsonError& e) { if (std::string(e.what())!="area[0].surface: unknown surface 'brick'") return 5; }
    const auto defs = readVehicleDefinitions(Json::parseFile(std::string(argv[1])+
        "/examples/libraries/mechanics/vehicles-sports/vehicles.json"));
    const auto& track = defs.tracks.at(1);
    word(track.course.laps);
    for (const auto& c:track.course.checkpoints) {
        word(c.gate.id); point(c.gate.center); point(c.gate.normal); number(c.gate.radius);
        point(c.respawn); number(c.respawnYaw);
    }
    for (const auto& g:track.course.grid) { point(g.position); number(g.yaw); }
    for (auto v:track.line) point(v);
    const auto& car = defs.vehicles.at(1);
    word(valid(car));
    const auto& d = car.damage;
    for (const auto& z:d.zones) {
        word(z.id); point(z.center); point(z.half); word(z.health); number(z.armor); word(z.critical);
        for (auto p:z.penalties) { word(int(p.stat)); number(p.atZero); }
    }
    auto s = makeVehicleDamage(d);
    const auto v = makeVehicleState(car.controller, xyz(5,-3,8), {});
    for (int i=-4;i<=4;++i) {
        auto p = vehicleWorldPoint(v,xyz(0,1,i));
        point(p);
        auto local = vehicleLocalPoint(v,p);
        point(local); word(vehicleZoneAt(d,local));
    }
    auto step = [&](uint32_t t, std::vector<VehicleDamageInput> inputs) {
        const auto report=stepVehicleDamage(d,s,t,inputs);
        word(bool(report));
        if (report) for (auto e:*report) { word(int(e.kind)); word(e.subject); word(e.actor); word(e.value); }
        word(valid(s)); word(vehicleDamageMatches(d,s));
        for (auto [id,z]:s.zones) { word(id); word(z.health); word(z.destroyed); }
        word(s.disabled); word(s.lastInput); word(s.lastTick); word(s.initialized);
        const auto perf=vehiclePerformance(d,s);
        for (auto x:{perf.engine,perf.grip,perf.steering,perf.brakes,perf.lift}) number(x);
    };
    step(1,{{2,0,xyz(0,0,-2),1300},{1,0,{},500}});
    step(1,{{3,1,{},10}});
    step(2,{{3,1,{},20},{3,2,{},-100}});
    step(2,{{4,2,{},-300},{2,2,{},15},{3,99,{},5}});
    step(3,{{5,1,{},-600}});
    step(4,{});
    std::printf("%llu\n",(unsigned long long)sum);
}

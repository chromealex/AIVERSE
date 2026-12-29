#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: the data of a race, one format for every project and host (docs/races.md): rules "race"
// (readRaceRules: countdown, grace, timeout, laps, bot knobs) and map "race" (readRaceTrack: checkpoints, grid, line).
// Missing keys keep the defaults (countdown 3 s, grace 10 s at the tick rate). Errors name `path`.
#include "engine/mechanics/RaceSession.h"
#include "engine/mechanics/VehicleConfigured.h"
#include "engine/gameplay/Configuration.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
// Race knobs of a project (rules "race", the same block for every host):
//   {"countdownTicks": 180, "finishGraceTicks": 600, "timeoutTicks": 0, "laps": 3, "crashDamage": false,
//    "vehicles": { generated `vehicles` settings section: wrong way, stuck respawn, race bot knobs }}
// laps: overrides the track's laps (0 = keep); crashDamage: hard crashes damage the racing cars (host rule).
struct RaceRules{RaceSessionConfig session;uint32_t laps=0;bool crashDamage=false;};
inline RaceRules readRaceRules(const Json& j,const std::string& path,uint32_t tickRate){
    fledge::RuleRows in(j,fledge::RuleFile::Race,path);RaceRules r;auto& c=r.session;
    c.countdownTicks=3*tickRate;c.finishGraceTicks=10*tickRate;c.timeoutTicks=0;in(c.countdownTicks,c.finishGraceTicks,c.timeoutTicks,r.laps,r.crashDamage);
    if(j.has("vehicles")){
        Json root=Json::object();root.set("schemaVersion",Json::number(int64_t(1)));root.set("vehicles",j["vehicles"]);
        auto settings=gameplay::readGameplaySettings(root);
        if(!settings.value)throw JsonError(path+"."+(settings.errors.empty()?std::string("vehicles: invalid"):settings.errors.front()));
        auto errors=vehicleSettingsErrors(*settings.value);if(!errors.empty())throw JsonError(path+"."+errors.front());
        c.race=vehicleRaceConfig(*settings.value);c.bot=bots::raceBotConfig(*settings.value);
        if(!r.laps&&j["vehicles"].has("raceLaps"))r.laps=vehicleRaceLaps(*settings.value);
    }
    if(!valid(c))throw JsonError(path+": invalid race settings");
    return r;
}
// The track of a race in the project's own map units, the same block for every host (map "race"):
//   {"laps": 3,
//    "checkpoints": [{"x": 30, "z": 20, "yaw": 0, "width": 16, "respawn": [x, z]}],   // in driving order; last = finish
//    "grid": [{"x": 28, "z": -12, "yaw": 0}],                                           // optional: else the cars' poses
//    "line": [[x, z], ...]}                                                             // closed racing line (race bots)
// yaw: direction of travel in turns (0 = +z, 0.25 = +x); width: gate width. metresPerUnit converts map units (cells in
// a grid map, metres in a metre map) to the metres of the vehicle controllers.
struct RaceTrack{RaceCourse course;std::vector<Vec3> line;bool grid=false;};
inline RaceTrack readRaceTrack(const Json& j,const std::string& path,Real metresPerUnit){
    fledge::RuleRows in(j,fledge::RuleFile::RaceTrack,path);RaceTrack t;in(t.course.laps);
    auto where=[&](const char* what,std::size_t i){return path+"."+what+"["+std::to_string(i)+"]";};
    auto spot=[&](Vec3& p){in.real(p.x,p.z);p.x=p.x*metresPerUnit;p.z=p.z*metresPerUnit;};
    auto place=[&](Vec3& p,const char* what,std::size_t i){spot(p);if(!vehicleDetail::vehicleBounded(p,kVehicleCoordLimit))throw JsonError(where(what,i)+": outside the world");};
    auto& gates=t.course.checkpoints;
    in.list(gates,[&](RaceCheckpoint& c){
        const auto i=std::size_t(&c-gates.data());auto& g=c.gate;g.id=int64_t(i+1);place(g.center,"checkpoints",i);
        in.real(c.respawnYaw);g.normal={fxSinTurns(c.respawnYaw),Real{},fxCosTurns(c.respawnYaw)};
        in.real(g.radius);g.radius=g.radius*metresPerUnit/2;if(g.radius<=Real{})throw JsonError(where("checkpoints",i)+".width: must be positive");
        c.respawn=g.center;if(in.next())spot(c.respawn);
    });
    if(!in.skip()){in.list(t.course.grid,[&](RaceGridSlot& g){place(g.position,"grid",std::size_t(&g-t.course.grid.data()));in.real(g.yaw);});t.grid=true;}
    if(!in.skip()){
        in.list(t.line,[&](Vec3& p){spot(p);});
        if(!bots::makeRaceLine(t.line))throw JsonError(path+".line: a closed loop of at least 3 distinct points inside the world");
    }
    if(!valid(t.course))throw JsonError(path+": invalid track");
    return t;
}
}

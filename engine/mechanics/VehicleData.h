#pragma once
#include "engine/mechanics/Namespace.h"
// JSON definitions for vehicle-controllers (example: examples/libraries/mechanics/vehicles-sports/vehicles.json).
// Top level: "vehicles" (id, kind wheeled|tracked|hover|flight, the kind's parameter object, zones, seats) and
// "tracks" (id, laps, checkpoints, grid, racing line). Lengths/speeds/forces/masses are integer milli-units
// (metres, m/s, N, kg), angles milli-turns, rpm and ticks literal integers. Omitted parameters keep the C++
// defaults. Unknown keys, wrong types, out-of-range values, duplicate/unsorted ids and invalid combinations throw
// JsonError("vehicles.<array>[<index>].<field>: ...").
#include "engine/mechanics/Vehicles.h"
#include "engine/mechanics/VehicleSurfaces.h"
#include <map>
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
struct VehicleTrackDef{int64_t id=0;RaceCourse course;std::vector<Vec3> line;};
struct VehicleDefinitions{std::map<int64_t,VehicleDefinition> vehicles;std::map<int64_t,VehicleTrackDef> tracks;VehicleSurfaceTable surfaces=defaultVehicleSurfaces();};
namespace vehicleDataDetail {
// [x, y] pairs in parts of `x` and `y`: 1 for whole numbers, 1000 for thousandths.
inline void curve(fledge::RuleRows& in,VehicleCurve& to,int64_t x,int64_t y){in.list_if(to,[&](VehicleCurvePoint& p){in.part(x,p.x);in.part(y,p.y);});}
template<class... T> void whole(fledge::RuleRows& in,T&... to){(in.part(1,to),...);}
inline void wheeled(fledge::RuleRows& in,const std::string& path,VehicleWheeledConfig& c){
    in.milli(c.mass,c.cgHeight);curve(in,c.torque,1,1);whole(in,c.idleRpm,c.redlineRpm,c.shiftUpRpm,c.shiftDownRpm);
    in.list_if(c.gears,[&](Real& g){in.milli(g);});in.milli(c.reverseGear,c.finalDrive,c.efficiency);in(c.shiftTicks,c.automatic);
    whole(in,c.brakeForce,c.handbrakeForce);in.milli(c.handbrakeGrip,c.maxSteer,c.steerRate,c.steerFalloffSpeed,c.friction);
    curve(in,c.longitudinalGrip,1000,1000);curve(in,c.lateralGrip,1000,1000);
    in.milli(c.drag,c.rolling,c.driftEnter,c.driftExit,c.driftMinSpeed);
    in.list_if(c.wheels,[&](VehicleWheelDef& w){in.milli(w.offset,w.radius);in(w.driven,w.steered,w.braked,w.handbrake);});
    auto& s=c.suspension;whole(in,s.stiffness);in.milli(s.damping,s.travel,s.bumpStop);whole(in,s.antiRoll);
    if(!valid(c))throw JsonError(path+": inconsistent wheeled parameters (rpm order idle <= shiftDown < shiftUp <= redline)");
}
// The "wheeled" object of a vehicle alone, for rules that keep their own list of vehicles; `c` has the usual values.
inline void wheeled(const Json& j,const std::string& path,VehicleWheeledConfig& c){fledge::RuleRows in(j,fledge::RuleFile::Wheeled,path);wheeled(in,path,c);}
inline VehicleDefinition vehicle(fledge::RuleRows& in,const std::string& path){
    VehicleDefinition d;auto& c=d.controller;in(d.id,c.kind);
    if(in.next())switch(c.kind){
        case VehicleKind::Wheeled:wheeled(in,path+".wheeled",c.wheeled);break;
        case VehicleKind::Tracked:{auto& t=c.tracked;in.milli(t.mass,t.maxSpeed,t.reverseSpeed,t.acceleration,t.braking,t.trackWidth,t.lateralGrip,t.drag,t.pivotSpeed);break;}
        case VehicleKind::Hover:{auto& h=c.hover;in.milli(h.mass,h.height,h.stiffness,h.damping);whole(in,h.thrust,h.reverseThrust);in.milli(h.drag,h.lateralDamping,h.turnRate,h.yawResponse);break;}
        case VehicleKind::Flight:{auto& f=c.flight;in.milli(f.mass);whole(in,f.thrust);in.milli(f.drag,f.stallSpeed,f.recoverSpeed,f.pitchRate,f.rollRate,f.yawRate,f.maxPitch,f.maxRoll,
            f.bankTurnRate,f.levelRate,f.stallAuthority,f.stallPitchDrop,f.sinkRecovery,f.groundFriction);break;}
    }
    in.list(d.damage.zones,[&](VehicleZoneDef& z){in(z.id);in.milli(z.center,z.half);in(z.health);in.milli(z.armor);in(z.critical);
        in.list(z.penalties,[&](VehiclePenalty& p){in(p.stat);in.milli(p.atZero);});});
    in.milli(d.seats.maxEnterSpeed,d.seats.maxExitSpeed);
    in.list(d.seats.seats,[&](VehicleSeatDef& s){in(s.id,s.role);in.milli(s.entry,s.enterRadius);in.list(s.exits,[&](Vec3& e){in.milli(e);});});
    if(!valid(d))throw JsonError(path+": invalid vehicle definition");
    return d;
}
inline VehicleTrackDef track(fledge::RuleRows& in,const std::string& path){
    VehicleTrackDef t;in(t.id,t.course.laps);
    in.list(t.course.checkpoints,[&](RaceCheckpoint& c){
        const auto i=std::size_t(&c-t.course.checkpoints.data());
        c.gate.id=int64_t(i+1);Vec3 normal;in.milli(c.gate.center,normal);c.gate.normal=fxNormalize(normal);
        if(c.gate.normal==Vec3{})throw JsonError(path+".checkpoints["+std::to_string(i)+"].normalMilli: must not be zero");
        in.milli(c.gate.radius);c.respawn=c.gate.center;in.milli(c.respawn);
        if(in.given())in.milli(c.respawnYaw);else{in.next();c.respawnYaw=fxAtan2Turns(c.gate.normal.x,c.gate.normal.z);}
    });
    in.list(t.course.grid,[&](RaceGridSlot& g){in.milli(g.position,g.yaw);});
    if(!in.skip()){
        in.list(t.line,[&](Vec3& p){in.milli(p);});
        if(!bots::makeRaceLine(t.line))throw JsonError(path+".line: expected a closed loop of at least 3 points without repeats");
    }
    if(!valid(t.course))throw JsonError(path+": invalid course");
    return t;
}
}
// Surface table: {"<name>": {"gripMilli": 0..4000, "rollingMilli": 0..16000}, ...} over defaultVehicleSurfaces();
// a built-in name overrides it, a new name gets the next id (names in key order). path: the error prefix.
inline VehicleSurfaceTable readVehicleSurfaces(const Json& j,const std::string& path,VehicleSurfaceTable base=defaultVehicleSurfaces()){
    fledge::RuleRows in(j,fledge::RuleFile::VehicleSurfaces,path);
    in.each([&]{
        const auto name=in.text();auto id=vehicleSurfaceId(base,name);
        if(id<0){if(base.surfaces.size()>=kVehicleMaxSurfaces)throw JsonError(path+"."+name+": at most "+std::to_string(kVehicleMaxSurfaces)+" surfaces");
            base.surfaces.push_back({base.surfaces.back().id+1,name,1_fx,1_fx});id=base.surfaces.back().id;}
        auto& s=*std::find_if(base.surfaces.begin(),base.surfaces.end(),[&](const VehicleSurfaceDef& x){return x.id==id;});
        in.milli(s.grip,s.rolling);
    });
    if(!valid(base))throw JsonError(path+": invalid surface table");
    return base;
}
// Map surface zones (decimal map units): [{"surface": "<name>", "min": [x, z], "max": [x, z]}, ...]; later zones win.
inline std::vector<VehicleSurfaceZone> readVehicleSurfaceZones(const Json& j,const VehicleSurfaceTable& t,const std::string& path){
    fledge::RuleRows in(j,fledge::RuleFile::VehicleZones,path);std::vector<VehicleSurfaceZone> out;
    in.list(out,[&](VehicleSurfaceZone& z){
        const auto name=in.text();z.surface=vehicleSurfaceId(t,name);
        if(z.surface<0)throw JsonError(path+"["+std::to_string(&z-out.data())+"].surface: unknown surface '"+name+"'");
        in.real(z.minX,z.minZ,z.maxX,z.maxZ);
    });
    return out;
}
inline VehicleDefinitions readVehicleDefinitions(const Json& root){
    fledge::RuleRows in(root,fledge::RuleFile::Vehicles);VehicleDefinitions out;
    if(root.has("surfaces"))out.surfaces=readVehicleSurfaces(root["surfaces"],"vehicles.surfaces");
    auto place=[](const char* what,int i){return std::string("vehicles.")+what+"["+std::to_string(i)+"]";};
    int i=0;in.each([&]{auto d=vehicleDataDetail::vehicle(in,place("vehicles",i++));out.vehicles[d.id]=std::move(d);});
    i=0;in.each([&]{auto t=vehicleDataDetail::track(in,place("tracks",i++));out.tracks[t.id]=std::move(t);});
    return out;
}
}

#pragma once
#include "engine/mechanics/Namespace.h"
// Objective layout JSON (immutable per map; bind its version in the save envelope):
// {"zones":[{"id":1,"kind":"capture","center":[0,0,0],"radiusMilli":4000,"heightMilli":3000}],
//  "payload":{"path":[[0,0,0],[20000,0,0],[20000,0,30000]],"checkpointsMilli":[20000]},
//  "route":{"gates":[{"id":1,"center":[0,0,10000],"normal":[0,0,1000],"radiusMilli":6000}]}}
// Coordinates are milli-metres. Zone kinds: capture, hill, extraction, bombSite. Gates are passed in
// array order (gate index = position); IDs must ascend. Errors: JsonError("objectives.<path>: ...").
#include "engine/mechanics/MatchObjectives.h"
#include "engine/core/FixedMath.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
enum class ObjectiveZoneKind:uint8_t{Capture,Hill,Extraction,BombSite};
struct ObjectiveZone{int64_t id=0;ObjectiveZoneKind kind=ObjectiveZoneKind::Capture;Vec3 center;Real radius,height;};
struct ObjectiveLayout{std::vector<ObjectiveZone> zones;std::optional<PayloadTrack> payload;std::vector<RouteGate> gates;};
// Vertical cylinder centred on the zone centre; touching the boundary counts as inside.
inline bool insideZone(const ObjectiveZone& z,Vec3 p){auto d=p-z.center;return fxAbs(d.y)*2<=z.height&&d.x*d.x+d.z*d.z<=z.radius*z.radius;}
inline ObjectiveLayout readObjectiveLayout(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Objectives);ObjectiveLayout out;
    in.list(out.zones,[&](ObjectiveZone& z){in(z.id,z.kind);in.milli(z.center,z.radius,z.height);});
    if(in.next()){
        std::vector<Vec3> points;std::vector<Real> checkpoints;
        in.list(points,[&](Vec3& p){in.milli(p);});in.list(checkpoints,[&](Real& c){in.milli(c);});
        out.payload=makePayloadTrack(points,checkpoints);
        if(!out.payload)throw JsonError("objectives.payload.checkpointsMilli: checkpoints must ascend strictly inside the path length");
    }
    in.list(out.gates,[&](RouteGate& g){in(g.id);in.milli(g.center,g.normal);g.normal=fxNormalize(g.normal);in.milli(g.radius);});
    return out;
}
}

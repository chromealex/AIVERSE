#pragma once
#include "engine/mechanics/Namespace.h"
// JSON definitions for physical-interactions (example: examples/libraries/mechanics/interactables.json).
// Top-level arrays: carryables, pushables, ropes, doors, platforms, breakables (all optional). Distances,
// masses, speeds and forces are integer milli-units (metres, kg, m/s, N), angles milli-turns, compliance
// micro-m/N, durations ticks. Unknown keys, wrong types, out-of-range values, duplicate ids and broken
// relations throw JsonError("interaction.<array>[<index>].<field>: ...").
#include "PhysicalInteractions.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
inline InteractionDefinitions readInteractionDefinitions(const Json& root){
    fledge::RuleRows in(root,fledge::RuleFile::Interactions);InteractionDefinitions out;
    in.each([&]{CarryableDef d;in(d.id,d.collider);in.milli(d.mass,d.half);in(d.throwable);out.carryables.emplace(d.id,d);});
    in.each([&]{PushableDef d;in(d.id,d.collider);in.milli(d.mass,d.half);in(d.frictionMilli,d.grid,d.pullable);in.milli(d.cell);out.pushables.emplace(d.id,d);});
    in.each([&]{
        RopeDef d;in(d.id);in.milli(d.length);in(d.segments);in.milli(d.particleMass);in.part(1000000,d.compliance);in.milli(d.breakForce);
        for(auto* e:{&d.a,&d.b}){in(e->anchor);in.milli(e->point);in(e->body);in.milli(e->mass);}
        out.ropes.emplace(d.id,d);
    });
    in.each([&]{
        DoorDef d;in(d.id,d.collider,d.kind);in.milli(d.panelMin,d.panelMax,d.pivot,d.slide,d.openAngle);
        in(d.openTicks,d.closeTicks,d.autoCloseTicks,d.locked,d.autoReverse,d.key,d.oneWay);out.doors.emplace(d.id,d);
    });
    in.each([&]{
        PlatformDef d;in(d.id,d.collider);in.milli(d.half);in.list(d.waypoints,[&](Vec3& p){in.milli(p);});in(d.mode);in.milli(d.speed);
        in.list_if(d.waits,[&](uint32_t& w){in(w);});in(d.startActive);out.platforms.emplace(d.id,std::move(d));
    });
    in.each([&]{
        auto debris=[&](std::vector<DebrisSpec>& to){in.list(to,[&](DebrisSpec& x){in(x.kind,x.count);});};
        BreakableDef d;in(d.id,d.health,d.defaultScaleMilli);in.list(d.damage,[&](DamageRule& r){in(r.type,r.scaleMilli,r.threshold);});
        std::sort(d.damage.begin(),d.damage.end(),[](const auto& a,const auto& b){return a.type<b.type;});
        in.list(d.stages,[&](BreakStage& s){in(s.stage,s.health);debris(s.debris);});debris(d.brokenDebris);out.breakables.emplace(d.id,std::move(d));
    });
    if(!valid(out))throw JsonError("interaction: invalid definitions");
    return out;
}
}

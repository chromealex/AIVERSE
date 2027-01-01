#pragma once
#include "engine/mechanics/Namespace.h"
// JSON for survival-ecology (example: examples/libraries/mechanics/production-survival/ecology.json):
// {"ecology":{"periodTicks":1200,"noiseMilli":0,
//    "species":[{"id":1,"growthMilli":250,"mortalityMilli":10},
//               {"id":2,"growthMilli":40,"mortalityMilli":30,"foodNeedMilli":800,"starvationMilli":150,"migrateMilli":200,
//                "diet":[{"prey":1,"attackMilli":900,"halfSaturation":20,"conversionMilli":150}]}],
//    "regions":[{"id":1,"capacity":[[1,120],[2,8]],"neighbors":[2]}]},
//  "animals":{"ticksPerHour":50,"bounds":[[-200000,-200000],[200000,200000]],
//    "species":[{"species":1,"fears":[0,2],"walkMilli":40,"runMilli":220,"fleeMilli":15000,"grazeGain":6,"sleepFrom":22,"sleepTo":5}]},
//  "resources":[{"id":1,"resource":1,"region":1,"amount":40,"capacity":40,"regrowPerPeriod":4,"periodTicks":600,"regrowDelayTicks":1200}]}
// Distances/speeds are milli-metres (per tick for speeds). Errors: JsonError("ecology.<path>: ...") / "animals." / "resources".
#include "Ecology.h"
#include "EcologyAnimals.h"
#include "EcologyResources.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
inline EcologyDefs readEcologyDefinitions(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Ecology);EcologyDefs d;in(d.periodTicks,d.noiseMilli);
    in.each([&]{
        EcologySpeciesDef s;in(s.id,s.growthMilli,s.mortalityMilli,s.foodNeedMilli,s.starvationMilli,s.migrateMilli);
        in.list(s.diet,[&](auto& x){in(x.prey,x.attackMilli,x.halfSaturation,x.conversionMilli);});d.species.emplace(s.id,std::move(s));
    });
    in.each([&]{
        EcologyRegionDef r;in(r.id);in.each([&]{const auto kind=in.next();r.capacity.emplace(kind,in.next());});in(r.neighbors);d.regions.emplace(r.id,std::move(r));
    });
    if(auto e=ecologyDefsError(d);!e.empty())throw JsonError(e);
    return d;
}
inline EcologyAnimalDefs readEcologyAnimals(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Animals);EcologyAnimalDefs d;in(d.ticksPerHour);in.milli(d.boundsMin,d.boundsMax);
    in.each([&]{
        EcologyAnimalDef a;in(a.species,a.prey,a.fears);in.milli(a.walkSpeed,a.runSpeed,a.fleeDistance,a.huntRange,a.catchDistance,a.wanderRadius);
        in(a.hungerPerTick,a.grazeGain,a.huntGain,a.grazeBelow,a.huntBelow,a.fullAt,a.energyPerTick,a.sleepGain,a.sleepBelow,a.sleepFrom,a.sleepTo);
        in(a.wanderTicks,a.huntGiveUpTicks,a.fleeCalmTicks,a.huntCooldownTicks,a.fleeFrom,a.huntFrom);d.species.emplace(a.species,std::move(a));
    });
    if(auto e=ecologyAnimalDefsError(d);!e.empty())throw JsonError(e);
    return d;
}
inline EcologyResourceState readEcologyResources(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Growths);EcologyResourceState s;int i=0;
    in.each([&]{
        EcologyResourceNode n;in(n.id,n.resource,n.region,n.capacity,n.amount,n.regrowPerPeriod,n.periodTicks,n.regrowDelayTicks);
        if(!ecologyAddResource(s,n))throw JsonError("resources["+std::to_string(i)+"].id: duplicate id "+std::to_string(n.id));
        ++i;
    });
    return s;
}
}

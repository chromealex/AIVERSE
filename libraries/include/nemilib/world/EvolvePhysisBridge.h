// EVOLVE consumes canonical PHYSIS climate/surface ECS samples.
// This is an opt-in bridge, not another weather or ecosystem simulator.
#pragma once
#include "EvolveEcs.h"
#include "engine/fledge/InPlace.h"
#include "engine/physis/Physis.h"
#include "engine/world/ProcessRules.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace nemi::evolve {
inline constexpr std::size_t kMaxClimateLinks=8192;
// One climate link writes ONE EvolvePressure component on the same
// generation-safe Entity. The existing PHYSIS world owns Atmosphere/Surface.
struct ClimateLink {
    Entity region=kNullEntity;
    Entity weatherCell=kNullEntity;
    I baseWear=0,temperatureWear=0;
    I rainEnrichment=0,droughtConsumption=0;
    I rainPurification=0,stormPollution=0;
    I warmGrowth=0,frostRegression=0;
    bool enabled=true;
};
namespace detail {
// The rates follow each other, and so do the numbers of a pressure: climate_links.fdg reads and writes them in place.
static_assert(offsetof(ClimateLink,frostRegression)-offsetof(ClimateLink,baseWear)==7*sizeof(I)&&offsetof(Pressure,regression)-offsetof(Pressure,wear)==7*sizeof(I));
inline std::span<const I,8> rates(const ClimateLink& v){return fledge::inPlace<const I,8>(v.baseWear);}
}
inline bool valid(const ClimateLink& v){
    return fledge::soundClimateLink(detail::rates(v));
}
inline void io(Archive& a,ClimateLink& v){
    a(v.region,v.weatherCell,v.baseWear,v.temperatureWear,
      v.rainEnrichment,v.droughtConsumption,v.rainPurification,
      v.stormPollution,v.warmGrowth,v.frostRegression,v.enabled);
    if(!a.writing()&&!valid(v))a.fail();
}
// All rates come from a host-authored climate coupling. The PHYSIS Fixed
// inputs are read-only and sampled only at the ECS owner tick barrier.
// Only the dedicated Pressure on this link entity is modified.
inline bool applyClimate(World& world){
    const World& read=world;
    if(read.countExisting<ClimateLink>()>kMaxClimateLinks)return false;
    std::vector<std::pair<Entity,Pressure>> staged;
    std::size_t activeLinks=0;
    read.eachExistingConst<ClimateLink>([&](Entity e,const ClimateLink& v){
        if(!read.alive(e))return;
        ++activeLinks;
        if(!valid(v))return;
        const auto* pressure=read.tryGetConst<Pressure>(e);
        if(!pressure)return;
        staged.push_back({e,*pressure});
    });
    if(staged.size()!=activeLinks)return false;
    std::sort(staged.begin(),staged.end(),
        [](const auto& a,const auto& b){return a.first.packed()<b.first.packed();});
    // Validate all sources before touching persistent fields.
    for(auto& [entity,p]:staged){
        const auto* link=read.tryGetConst<ClimateLink>(entity);
        if(!link||!valid(*link)||!valid(p))return false;
        if(!link->enabled){p.enabled=false;continue;}
        if(!read.alive(link->region)||!read.has<Region>(link->region)||
           !read.alive(link->weatherCell))return false;
        const auto* air=read.tryGetConst<physis::Atmosphere>(link->weatherCell);
        const auto* ground=read.tryGetConst<physis::Surface>(link->weatherCell);
        if(!air||!ground)return false;
        fledge::pressByClimate(detail::rates(*link),q16(air->rain),q16(ground->wetness),q16(air->temperature),fledge::inPlace<I,8>(p.wear));
        p.region=link->region;
        p.enabled=true;
    }
    if(!staged.empty()&&!world.prepareExistingWrite<Pressure>())return false;
    for(const auto& [e,p]:staged)world.get<Pressure>(e)=p;
    return true;
}
inline void registerClimatePersistence(Simulation& sim){
    sim.registerPersistentComponent<ClimateLink>("evolve.climate_link",1);
}
inline void installClimateBridge(Simulation& sim){
    sim.addSystem(SystemAccess::named("evolve.physis_climate")
        .read<ClimateLink, Region, physis::Atmosphere, physis::Surface>()
        .write<Pressure>().stage("evolve.climate"), [](Simulation& s){
        (void)applyClimate(s.world());
    });
}
} // namespace nemi::evolve

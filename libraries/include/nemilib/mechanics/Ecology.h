#pragma once
#include "engine/mechanics/Namespace.h"
// survival-ecology: population model per species per region. Every `periodTicks` each population changes by
// logistic growth r*N*(K-N)/K (negative above the carrying capacity K), base mortality, predation with a
// saturating functional response attack*Npred*Nprey/(Nprey+half) (prey shared by predators in id order),
// predator births from converted prey, starvation when predators eat less than they need, then migration of
// a share of the excess over K to neighbour regions. All rates are milli per period; fractional individuals
// are carried in per-population milli accumulators, so small populations still grow deterministically.
// Harvests (hunting, kills by animal agents) apply on the tick they arrive. The only randomness is optional
// birth noise drawn from the passed-in engine Random.
#include "engine/core/Random.h"
#include "engine/mechanics/fledge/Life.h"
#include <array>
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr int64_t kEcologyPopulationLimit=1000000000;
inline constexpr std::size_t kEcologyMaxDefs=4096;
struct EcologyPredation {int64_t prey=0,attackMilli=0,halfSaturation=1,conversionMilli=0;};
struct EcologySpeciesDef {
    int64_t id=0,growthMilli=0,mortalityMilli=0;
    int64_t foodNeedMilli=0,starvationMilli=0;   // predators: prey needed per individual per period (milli) and deaths when unfed
    int64_t migrateMilli=0;                      // share of the excess over K that leaves to neighbours per period
    std::vector<EcologyPredation> diet;          // sorted by prey id
};
struct EcologyRegionDef {int64_t id=0;std::map<int64_t,int64_t> capacity;std::vector<int64_t> neighbors;}; // species -> K; neighbours sorted
struct EcologyDefs {int64_t periodTicks=60,noiseMilli=0;std::map<int64_t,EcologySpeciesDef> species;std::map<int64_t,EcologyRegionDef> regions;};
struct EcologyPopulation {int64_t count=0,carry=0;bool operator==(const EcologyPopulation&)const=default;}; // carry: milli individuals, |carry| < 1000
struct EcologyState {std::map<std::pair<int64_t,int64_t>,EcologyPopulation> populations;int64_t lastTick=0;bool initialized=false;}; // (region, species); record kind 107
struct EcologyHarvest {int64_t region=0,species=0,count=0;};
struct EcologyInput {
    std::vector<EcologyHarvest> harvests;        // applied in order, clamped to the population
    std::map<int64_t,int64_t> capacityMilli;     // region -> K factor (vegetation, season), default 1000
    int64_t growthMilli=1000;                    // weather growth factor for species without a diet (SurvivalWeatherEffects::growthMilli)
};
enum class EcologyEventKind:uint8_t {Harvested,Extinct,Arrived}; // Harvested value = taken; Arrived: first individuals in a region
struct EcologyEvent {EcologyEventKind kind=EcologyEventKind::Harvested;int64_t region=0,species=0,value=0;};
struct EcologyChange {int64_t region=0,species=0,before=0,after=0,births=0,deaths=0,eaten=0,migrated=0;}; // births..migrated in milli
struct EcologyReport {bool period=false;std::vector<EcologyChange> changes;std::vector<EcologyEvent> events;};

// Fledge reads food and harvests in place.
static_assert(sizeof(EcologyPredation)==4*sizeof(int64_t)&&sizeof(EcologyHarvest)==3*sizeof(int64_t));
namespace detail_ecology {
inline void rows(fledge::EcologyRows& to,const EcologyDefs& d){
    to.kinds.reserve(9*d.species.size());
    for(const auto& [id,s]:d.species){
        const auto from=int64_t(to.diets.size()/4);
        if(!s.diet.empty())to.diets.insert(to.diets.end(),&s.diet.front().prey,&s.diet.front().prey+4*s.diet.size());
        to.kinds.insert(to.kinds.end(),{id,s.growthMilli,s.mortalityMilli,s.foodNeedMilli,s.starvationMilli,s.migrateMilli,from,int64_t(to.diets.size()/4),int64_t(s.id!=id)});
    }
    for(const auto& [id,r]:d.regions){
        const auto rooms=int64_t(to.rooms.size()/2),near=int64_t(to.near.size());
        for(const auto& [sp,k]:r.capacity)to.rooms.insert(to.rooms.end(),{sp,k});
        to.near.insert(to.near.end(),r.neighbors.begin(),r.neighbors.end());
        to.places.insert(to.places.end(),{id,rooms,int64_t(to.rooms.size()/2),near,int64_t(to.near.size()),int64_t(r.id!=id)});
    }
}
inline bool rows(fledge::LifeRow& to,const EcologyState& s){
    if(s.populations.size()>kEcologyMaxDefs*16||s.lastTick<0)return false;
    to.reserve(4*s.populations.size());
    for(const auto& [k,p]:s.populations)to.insert(to.end(),{k.first,k.second,p.count,p.carry});
    return true;
}
}
inline std::string ecologyDefsError(const EcologyDefs& d){
    if(d.species.size()>kEcologyMaxDefs||d.regions.size()>kEcologyMaxDefs){
        if(d.periodTicks>=1&&d.periodTicks<=100000000&&d.noiseMilli>=0&&d.noiseMilli<=1000)return "ecology: too many definitions";
        fledge::LifeRoom room;return fledge::ecologyFault({room,d.periodTicks,d.noiseMilli});
    }
    fledge::LifeRoom room;fledge::EcologyRows laws(room,d.periodTicks,d.noiseMilli);
    detail_ecology::rows(laws,d);return fledge::ecologyFault(laws);
}
inline bool valid(const EcologyDefs& d){return ecologyDefsError(d).empty();}
inline bool valid(const EcologyState& s){fledge::LifeRoom room;auto& rows=room.row();return detail_ecology::rows(rows,s)&&fledge::soundEcology(rows);}
inline int64_t ecologyCount(const EcologyState& s,int64_t region,int64_t species){auto it=s.populations.find({region,species});return it==s.populations.end()?0:it->second.count;}
inline bool ecologySetPopulation(const EcologyDefs& d,EcologyState& s,int64_t region,int64_t species,int64_t count){
    if(!d.regions.contains(region)||!d.species.contains(species)||count<0||count>kEcologyPopulationLimit)return false;
    s.populations[{region,species}]={count,0};return true;
}
// The rules are in engine/fledge/ecology.fdg.
inline std::optional<EcologyReport> stepEcology(const EcologyDefs& d,EcologyState& state,int64_t tick,const EcologyInput& in,Random& rng){
    std::optional<EcologyReport> out;
    if(tick<0||(state.initialized&&tick<=state.lastTick)||in.harvests.size()>65536||d.species.size()>kEcologyMaxDefs||d.regions.size()>kEcologyMaxDefs)return out;
    fledge::LifeRoom room;fledge::EcologyRows laws(room,d.periodTicks,d.noiseMilli);auto &groups=room.row(),&factors=room.row(),&events=room.row(),&changes=room.row();
    detail_ecology::rows(laws,d);if(!detail_ecology::rows(groups,state))return out;
    for(const auto& [r,f]:in.capacityMilli)factors.insert(factors.end(),{r,f});
    const int64_t* wants=in.harvests.empty()?nullptr:&in.harvests.front().region;
    std::array<int64_t,2> dice{int64_t(rng.state()),int64_t(rng.inc())};
    if(!fledge::stepEcologyRows(laws,groups,tick,{wants,3*in.harvests.size()},factors,in.growthMilli,dice,events,changes))return out;
    rng.restore(uint64_t(dice[0]),rng.inc());
    auto it=state.populations.begin();
    for(std::size_t i=0;i<groups.size();i+=4){
        const std::pair key{groups[i],groups[i+1]};
        if(it==state.populations.end()||it->first!=key)it=state.populations.emplace_hint(it,key,EcologyPopulation{});
        it->second={groups[i+2],groups[i+3]};++it;
    }
    auto& r=out.emplace();r.period=tick%d.periodTicks==0;r.events.reserve(events.size()/4);r.changes.reserve(changes.size()/8);
    for(std::size_t i=0;i<events.size();i+=4)r.events.push_back({EcologyEventKind(events[i]),events[i+1],events[i+2],events[i+3]});
    for(std::size_t i=0;i<changes.size();i+=8)r.changes.push_back({changes[i],changes[i+1],changes[i+2],changes[i+3],changes[i+4],changes[i+5],changes[i+6],changes[i+7]});
    state.lastTick=tick;state.initialized=true;return out;
}
}

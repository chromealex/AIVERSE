#pragma once
#include "engine/mechanics/Namespace.h"
// survival-ecology: animal behavior states (Wander / Graze / Flee / Hunt / Sleep) for individual animals.
// Decisions come only from senses-like inputs: mechanics::PerceivedTarget records (stealth-senses, observer = animal
// id) plus owner facts about each perceived target (species, current position). Priority per tick: flee a feared
// target within fleeDistance (and keep fleeing for fleeCalmTicks) > sleep window / exhaustion > hunt visible prey
// when hungry > graze while hungry and vegetation is available > wander around home. Wander goals use the passed-in
// engine Random. Movement is kinematic on the XZ plane (Fixed); the owner may correct positions through `poses`.
// Kills and grazing are events: the owner applies them to ecology populations / renewal nodes.
#include "engine/mechanics/Senses.h"
#include "engine/core/Random.h"
#include "engine/mechanics/fledge/Life.h"
#include <array>
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kEcologyMaxAnimals=65536;
inline constexpr int64_t kEcologyMeterMax=1000;
enum class EcologyBehavior:uint8_t {Wander,Graze,Flee,Hunt,Sleep};
struct EcologyAnimalDef {
    int64_t species=0;
    std::vector<int64_t> prey,fears;            // sorted species ids; species 0 = humans / unaffiliated owner targets
    Real walkSpeed=Real::fromRatio(1,20),runSpeed=Real::fromRatio(1,5); // metres per tick
    Real fleeDistance=12_fx,huntRange=25_fx,catchDistance=1_fx,wanderRadius=10_fx;
    int64_t hungerPerTick=1,grazeGain=4,huntGain=600,grazeBelow=500,huntBelow=400,fullAt=950; // meters 0..1000
    int64_t energyPerTick=1,sleepGain=3,sleepBelow=150;
    int64_t sleepFrom=-1,sleepTo=-1;             // hours [from, to) of the owner day; -1 = no fixed window
    int64_t wanderTicks=120,huntGiveUpTicks=300,fleeCalmTicks=90,huntCooldownTicks=240;
    Awareness fleeFrom=Awareness::Suspicious,huntFrom=Awareness::Alert;
};
struct EcologyAnimalDefs {int64_t ticksPerHour=60;Vec2 boundsMin{-1000_fx,-1000_fx},boundsMax{1000_fx,1000_fx};std::map<int64_t,EcologyAnimalDef> species;};
struct EcologyAnimal {
    int64_t id=0,species=0,region=0;Vec2 position{},home{},goal{};
    EcologyBehavior behavior=EcologyBehavior::Wander;int64_t hunger=kEcologyMeterMax,energy=kEcologyMeterMax;
    int64_t target=0,since=0,nextWander=0,calmUntil=0,huntReadyAt=0;bool alive=true;
    bool operator==(const EcologyAnimal&)const=default;
};
struct EcologyAnimalState {std::map<int64_t,EcologyAnimal> animals;int64_t lastTick=0;bool initialized=false;}; // record kind 108
struct EcologyTargetFacts {int64_t species=0;Vec2 position{};};   // what the animal can observe of a perceived target
struct EcologyAnimalInput {
    std::vector<PerceivedTarget> perceived;       // stealth-senses records; only observer == animal id are used
    std::map<int64_t,EcologyTargetFacts> facts;   // target id -> facts; animals of this state are known implicitly
    std::map<int64_t,int64_t> vegetation;         // region -> grazing units available this tick
    std::map<int64_t,Vec2> poses;                 // owner-corrected positions (collision)
    std::vector<int64_t> removed;                 // animals killed/removed by other owners
    int64_t activityMilli=1000;                   // weather factor on walking speed (SurvivalWeatherEffects::activityMilli)
};
enum class EcologyAnimalEventKind:uint8_t {Behavior,Killed,Grazed,Starved}; // Behavior value = new state; Killed target = prey; Grazed value = region
struct EcologyAnimalEvent {EcologyAnimalEventKind kind=EcologyAnimalEventKind::Behavior;int64_t animal=0,target=0,value=0;};
struct EcologyAnimalReport {std::vector<EcologyAnimalEvent> events;std::map<int64_t,int64_t> grazed;}; // grazed: region -> units eaten

namespace detail_ecology_animals {
// The species as rows for Fledge.
struct Laws {
    fledge::LifeRoom room;fledge::LifePlaces<Real> places;fledge::AnimalRows<Real> rows;
    explicit Laws(const EcologyAnimalDefs& d):rows{d.ticksPerHour,{d.boundsMin.x,d.boundsMin.y,d.boundsMax.x,d.boundsMax.y},room.row(),room.row(),places.row()}{
        rows.kinds.reserve(21*d.species.size());
        for(const auto& [id,a]:d.species){
            rows.ids.insert(rows.ids.end(),a.prey.begin(),a.prey.end());const auto prey=int64_t(rows.ids.size());rows.ids.insert(rows.ids.end(),a.fears.begin(),a.fears.end());
            rows.kinds.insert(rows.kinds.end(),{id,a.hungerPerTick,a.grazeGain,a.huntGain,a.grazeBelow,a.huntBelow,a.fullAt,a.energyPerTick,a.sleepGain,a.sleepBelow,a.sleepFrom,a.sleepTo,
                a.wanderTicks,a.huntGiveUpTicks,a.fleeCalmTicks,a.huntCooldownTicks,int64_t(a.fleeFrom),int64_t(a.huntFrom),prey,int64_t(rows.ids.size()),int64_t(id!=a.species)});
            rows.reach.insert(rows.reach.end(),{a.walkSpeed,a.runSpeed,a.fleeDistance,a.huntRange,a.catchDistance,a.wanderRadius});
        }
    }
};
inline bool put(fledge::LifeRow& to,const EcologyAnimalState& s){
    if(s.animals.size()>kEcologyMaxAnimals||s.lastTick<0)return false;
    to.reserve(11*s.animals.size());
    for(const auto& [id,a]:s.animals){
        if(id!=a.id||!a.alive)return false;
        to.insert(to.end(),{id,a.species,a.region,int64_t(a.behavior),a.hunger,a.energy,a.target,a.since,a.nextWander,a.calmUntil,a.huntReadyAt});
    }
    return true;
}
}
inline std::string ecologyAnimalDefsError(const EcologyAnimalDefs& d){
    const detail_ecology_animals::Laws laws(d);return fledge::animalFault(laws.rows);
}
inline bool valid(const EcologyAnimalDefs& d){return ecologyAnimalDefsError(d).empty();}
inline bool valid(const EcologyAnimalState& s){fledge::LifeRoom room;auto& rows=room.row();return detail_ecology_animals::put(rows,s)&&fledge::soundAnimals(rows);}
inline bool ecologyAddAnimal(const EcologyAnimalDefs& d,EcologyAnimalState& s,int64_t id,int64_t species,int64_t region,Vec2 position){
    if(id<=0||s.animals.contains(id)||!d.species.contains(species)||region<0||s.animals.size()>=kEcologyMaxAnimals)return false;
    EcologyAnimal a;a.id=id;a.species=species;a.region=region;a.position=a.home=a.goal=position;s.animals.emplace(id,a);return true;
}
// The rules are in engine/fledge/animals.fdg.
inline std::optional<EcologyAnimalReport> stepEcologyAnimals(const EcologyAnimalDefs& d,EcologyAnimalState& state,int64_t tick,const EcologyAnimalInput& in,Random& rng){
    std::optional<EcologyAnimalReport> out;
    if(tick<0||(state.initialized&&tick<=state.lastTick)||in.perceived.size()>1000000)return out;
    const detail_ecology_animals::Laws laws(d);
    fledge::LifeRoom room;fledge::LifePlaces<Real> places;auto &all=room.row(),&events=room.row();auto& spots=places.row();
    const fledge::AnimalSight<Real> sight{room.row(),room.row(),room.row(),places.row(),places.row()};
    // Those who are gone may also be told a place; what is wrong with them counts too.
    const EcologyAnimalState* now=&state;EcologyAnimalState less;
    if(!in.removed.empty()){
        if(!detail_ecology_animals::put(all,state)||!fledge::soundAnimals(all))return out;
        for(const auto& [id,a]:state.animals){(void)id;if(!d.species.contains(a.species))return out;}
        less=state;for(auto id:in.removed)less.animals.erase(id);
        now=&less;all.clear();
    }
    if(!detail_ecology_animals::put(all,*now))return out;
    static thread_local std::vector<int32_t> moved,dead;moved.clear();dead.assign(now->animals.size(),0);
    spots.reserve(6*now->animals.size());
    auto pose=in.poses.begin();int32_t row=0;
    for(const auto& [id,a]:now->animals){
        while(pose!=in.poses.end()&&pose->first<id){if(!state.animals.contains(pose->first))return out;++pose;}
        Vec2 at=a.position;if(pose!=in.poses.end()&&pose->first==id){at=pose->second;moved.push_back(row);++pose;}
        spots.insert(spots.end(),{at.x,at.y,a.home.x,a.home.y,a.goal.x,a.goal.y});++row;
    }
    for(;pose!=in.poses.end();++pose)if(!state.animals.contains(pose->first))return out;
    sight.seen.reserve(4*in.perceived.size());
    for(const auto& p:in.perceived)if(p.target>0){sight.seen.insert(sight.seen.end(),{p.observer,p.target,int64_t(p.level),int64_t(p.visibleNow)});sight.at.insert(sight.at.end(),{p.lastKnown.x,p.lastKnown.z});}
    for(const auto& [id,f]:in.facts){sight.facts.insert(sight.facts.end(),{id,f.species});sight.factAt.insert(sight.factAt.end(),{f.position.x,f.position.y});}
    for(auto [r,v]:in.vegetation)sight.green.insert(sight.green.end(),{r,v,0});
    std::array<int64_t,2> dice{int64_t(rng.state()),int64_t(rng.inc())};
    if(!fledge::stepAnimals(laws.rows,all,spots,moved,tick,sight,in.activityMilli,dice,dead,events))return out;
    rng.restore(uint64_t(dice[0]),rng.inc());
    if(!in.removed.empty())state.animals=std::move(less.animals);
    auto& r=out.emplace();const int64_t* n=all.data();const Real* s=spots.data();row=0;
    for(auto it=state.animals.begin();it!=state.animals.end();n+=11,s+=6){
        if(dead[std::size_t(row++)]){it=state.animals.erase(it);continue;}
        auto& a=it->second;a.behavior=EcologyBehavior(n[3]);a.hunger=n[4];a.energy=n[5];a.target=n[6];a.since=n[7];a.nextWander=n[8];a.calmUntil=n[9];a.huntReadyAt=n[10];
        a.position={s[0],s[1]};a.goal={s[4],s[5]};++it;
    }
    for(std::size_t i=0;i<sight.green.size();i+=3)if(sight.green[i+2])r.grazed.emplace_hint(r.grazed.end(),sight.green[i],sight.green[i+2]);
    r.events.reserve(events.size()/4);
    for(std::size_t i=0;i<events.size();i+=4)r.events.push_back({EcologyAnimalEventKind(events[i]),events[i+1],events[i+2],events[i+3]});
    state.lastTick=tick;state.initialized=true;return out;
}
}

#pragma once
#include "engine/mechanics/Namespace.h"
// wounds-disease: injuries and illnesses for survival-ecology bodies. Wounds of data types (cut, burn, bite, fracture...)
// on body parts with severity, bleeding, pain, natural healing, infection risk while untreated and treatments that stop
// bleeding / allow healing / prevent infection (bandage, splint, disinfect as bits). Diseases with incubation, a sick
// phase with symptom penalties and damage, recovery with immunity, cures, and contagion between bodies the owner reports
// as in contact this tick. Integer math in milli units; per-body seeded rolls derived from (seed, tick, body, id), so
// results do not depend on iteration order. Outputs: blood loss, pain, speed/work penalty, death and events.
// Survival.h's body model stays the owner of temperature and food; feed `bloodMilli`/`painMilli` into it. Record kind 208.
#include "engine/mechanics/PolicyCommon.h"
#include "engine/fledge/Harm.h"
#include "engine/fledge/Perks.h"
#include <bit>
#include <cstddef>
namespace nemi::lib::mechanics {
enum TreatmentBits:uint32_t {TreatBandage=1,TreatSplint=2,TreatDisinfect=4,TreatSurgery=8};
struct WoundTypeDef {int64_t id=0;int64_t bleedPerTickMilli=0,painPerSeverity=1;uint32_t healTicksPerSeverity=60;uint32_t stopsBleeding=TreatBandage,needsToHeal=0;
    int64_t infectionPerTickMicro=0;uint32_t preventsInfection=TreatDisinfect;int64_t disease=0;};   // infection starts `disease` (0 = none)
struct DiseaseDef {int64_t id=0;uint32_t incubationTicks=600,sickTicks=3000,immunityTicks=30000;int64_t contagionPerContactMicro=0,damagePerTickMilli=0,
    penaltyMilli=300,painMilli=200;uint32_t curedBy=0;};
struct HealthData {std::map<int64_t,WoundTypeDef> wounds;std::map<int64_t,DiseaseDef> diseases;uint64_t seed=1;};
struct Wound {int64_t type=0,part=0;int64_t severity=100;uint32_t treated=0,since=0;bool bleeding=true,infected=false;};   // severity 0..1000
enum class DiseasePhase:uint8_t {Incubating,Sick};
struct DiseaseCase {DiseasePhase phase=DiseasePhase::Incubating;uint32_t since=0;};
struct BodyHealth {std::map<int64_t,Wound> wounds;std::map<int64_t,DiseaseCase> diseases;std::map<int64_t,uint32_t> immuneUntil;int64_t bloodMilli=1000000,nextWound=1;bool dead=false;};
struct HealthState {std::map<int64_t,BodyHealth> bodies;uint32_t lastTick=0;bool initialized=false;};
struct NewWound {int64_t body=0,type=0,part=0,severity=100;};
struct Treatment {int64_t body=0,wound=0;uint32_t bits=0;int64_t cure=0;};   // wound 0 = all wounds; cure: disease id cured when bits match curedBy
struct Contact {int64_t a=0,b=0;};
enum class HealthEventKind:uint8_t {Wounded,Healed,Infected,Contracted,FellSick,Recovered,Cured,Died};
struct HealthEvent {HealthEventKind kind{};int64_t body=0,id=0;};
struct BodyStatus {int64_t body=0,bloodMilli=0,painMilli=0,penaltyMilli=0;bool bleeding=false,dead=false;};
struct HealthReport {std::vector<BodyStatus> bodies;std::vector<HealthEvent> events;};

// Fledge reads these in place.
static_assert(sizeof(NewWound)==32&&offsetof(NewWound,severity)==24&&sizeof(Contact)==16);
namespace healthDetail {
// Kinds of wounds and illnesses as wounds.fdg takes them.
struct Rules {
    std::vector<int64_t> &kinds,&illnesses;uint64_t seed;bool named=true;
    Rules(fledge::PerkRoom& room,const HealthData& d):kinds(room.row()),illnesses(room.row()),seed(d.seed){
        for(const auto& [id,w]:d.wounds){named&=id==w.id;fledge::put(kinds,id,w.bleedPerTickMilli,w.painPerSeverity,w.healTicksPerSeverity,w.stopsBleeding,w.needsToHeal,w.infectionPerTickMicro,w.preventsInfection,w.disease);}
        for(const auto& [id,x]:d.diseases){named&=id==x.id;fledge::put(illnesses,id,x.incubationTicks,x.sickTicks,x.immunityTicks,x.contagionPerContactMicro,x.damagePerTickMilli,x.penaltyMilli,x.painMilli,x.curedBy);}
    }
    operator fledge::WoundRules()const{return {kinds,illnesses,seed};}
};
inline void write(std::vector<int64_t>& to,const std::map<int64_t,BodyHealth>& bodies){
    for(const auto& [id,b]:bodies){
        fledge::put(to,id,b.bloodMilli,b.nextWound,b.dead,b.wounds.size(),b.diseases.size(),b.immuneUntil.size());
        for(const auto& [k,w]:b.wounds)fledge::put(to,k,w.type,w.part,w.severity,w.treated,w.since,w.bleeding,w.infected);
        for(const auto& [k,c]:b.diseases)fledge::put(to,k,c.phase,c.since);
        for(const auto& [k,until]:b.immuneUntil)fledge::put(to,k,until);
    }
}
// Puts `n` items from a row that rises by id into a map: those that are there are changed, others come or go.
template<class V,class Make> const int64_t* read(std::map<int64_t,V>& to,const int64_t* at,int64_t n,int step,Make make){
    auto it=to.begin();
    for(;n>0;--n,at+=step){
        while(it!=to.end()&&it->first<at[0])it=to.erase(it);
        if(it==to.end()||it->first!=at[0])it=to.emplace_hint(it,at[0],V{});
        make(it->second,at);++it;
    }
    to.erase(it,to.end());return at;
}
}
inline bool valid(const HealthData& d){fledge::PerkRoom room;const healthDetail::Rules rules(room,d);return rules.named&&fledge::soundWounds(rules);}
inline bool roll(const HealthData& d,uint32_t tick,int64_t body,int64_t what,int64_t chanceMicro){return fledge::healthChance(d.seed,tick,body,what,chanceMicro);}

inline std::optional<HealthReport> stepHealth(const HealthData& d,HealthState& state,uint32_t tick,std::span<const NewWound> wounds,std::span<const Treatment> treatments,
    std::span<const Contact> contacts){
    std::optional<HealthReport> out;
    if(!policyTickOk(state.initialized,state.lastTick,tick))return out;
    fledge::PerkRoom room;const healthDetail::Rules rules(room,d);if(!rules.named)return out;
    auto &bodies=room.row(),&helps=room.row(),&told=room.row();healthDetail::write(bodies,state.bodies);
    for(const auto& t:treatments)fledge::put(helps,t.body,t.wound,t.bits,t.cure);
    fledge::stepWounds(rules,bodies,tick,fledge::memoryOf(wounds),helps,fledge::memoryOf(contacts),told);
    if(told.empty())return out;
    auto& r=out.emplace();const int64_t* at=told.data()+2;
    r.bodies.reserve(std::size_t(told[0]));r.events.reserve(std::size_t(told[1]));
    for(auto n=told[0];n>0;--n,at+=6)r.bodies.push_back({at[0],at[1],at[2],at[3],at[4]!=0,at[5]!=0});
    for(auto n=told[1];n>0;--n,at+=3)r.events.push_back({HealthEventKind(at[0]),at[1],at[2]});
    // the bodies that are there stay, new ones come between them
    auto it=state.bodies.begin();
    for(auto n=told[0];n>0;--n,++it){
        const int64_t* b=at;
        while(it!=state.bodies.end()&&it->first<b[0])++it;
        if(it==state.bodies.end()||it->first!=b[0])it=state.bodies.emplace_hint(it,b[0],BodyHealth{});
        auto& to=it->second;to.bloodMilli=b[1];to.nextWound=b[2];to.dead=b[3]!=0;
        at=healthDetail::read(to.wounds,b+7,b[4],8,[](Wound& w,const int64_t* v){w={v[1],v[2],v[3],uint32_t(v[4]),uint32_t(v[5]),v[6]!=0,v[7]!=0};});
        at=healthDetail::read(to.diseases,at,b[5],3,[](DiseaseCase& c,const int64_t* v){c={DiseasePhase(v[1]),uint32_t(v[2])};});
        at=healthDetail::read(to.immuneUntil,at,b[6],2,[](uint32_t& until,const int64_t* v){until=uint32_t(v[1]);});
    }
    state.initialized=true;state.lastTick=tick;return out;
}
inline void io(Archive& a,Wound& w){a(w.type,w.part,w.severity,w.treated,w.since,w.bleeding,w.infected);}
inline void io(Archive& a,DiseaseCase& c){a(c.phase,c.since);}
inline void io(Archive& a,BodyHealth& b){a(b.wounds,b.diseases,b.immuneUntil,b.bloodMilli,b.nextWound,b.dead);}
inline void io(Archive& a,HealthState& s){a(s.bodies,s.lastTick,s.initialized);}
inline uint16_t stateKind(const HealthState&){return 208;}
inline bool valid(const HealthState& s){if(!policyPositiveKeys(s.bodies))return false;for(auto& [id,b]:s.bodies){if(b.bloodMilli<0||b.nextWound<1)return false;
    for(auto& [w,x]:b.wounds)if(w<=0||w>=b.nextWound||x.severity<=0||x.severity>1000)return false;for(auto& [k,c]:b.diseases)if(k<=0||uint8_t(c.phase)>1)return false;}return true;}
}

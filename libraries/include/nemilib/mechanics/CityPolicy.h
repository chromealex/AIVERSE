#pragma once
#include "engine/mechanics/Namespace.h"
// city-policy: city-builder economy and politics.
// - Zoning: lots with zone type (residential, commercial, industrial, office) and density; demand per zone from jobs,
//   workers and goods; lots grow or shrink one level per review when demand and land value allow, empty lots get built.
// - Households and businesses on lots (aggregated counts, not individual agents): residents, workers, income class.
// - Budget: taxes per zone and class, service upkeep (police, fire, health, education, transit...), loans with interest,
//   a balance that can go negative, bankruptcy flag.
// - Services: coverage per lot from service buildings (radius, capacity) lowers crime/fire/sickness and raises value.
// - Factions and elections: approval per faction from their policy preferences, taxes and service levels; an election
//   every N days returns the winner by weighted approval; policies (edicts) toggle effects and upkeep.
// Integer math (money in cents, rates in milli), ascending ids; record kind 214 (CityState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Society.h"
namespace nemi::lib::mechanics {
enum class ZoneType:uint8_t {None,Residential,Commercial,Industrial,Office};
inline constexpr int kZoneTypes=5,kIncomeClasses=3;
struct Lot {int64_t id=0;ZoneType zone=ZoneType::None;int32_t level=0,maxLevel=3;Vec3 position{};int64_t landValue=500;};   // landValue milli
struct ServiceBuilding {int64_t id=0,service=0;Vec3 position{};Real radius=30_fx;int64_t capacity=1000,upkeep=10000;};    // capacity: residents served
struct Policy {int64_t id=0,upkeep=0;std::map<int64_t,int64_t> factionDelta;int64_t demandDelta[kZoneTypes]{};int64_t crimeDelta=0;};   // per-faction approval change (milli)
struct Faction {int64_t id=0;int64_t weight=1000;std::map<int64_t,int64_t> serviceWeight{};int64_t taxSensitivity=500;};   // weight: share of voters (milli)
struct CityConfig {int64_t residentsPerLevel=20,jobsPerLevel=15,taxBaseCents=500;uint32_t ticksPerDay=1440,reviewDays=1,electionDays=365;int64_t interestMilliPerDay=1;
    int64_t growThreshold=100,shrinkThreshold=-200;};
struct CityData {std::map<int64_t,ServiceBuilding> services;std::map<int64_t,Policy> policies;std::map<int64_t,Faction> factions;};
struct CityState {std::map<int64_t,Lot> lots;std::set<int64_t> activePolicies;int64_t taxMilli[kZoneTypes]{0,90,90,90,90};int64_t balance=0,loan=0;
    int64_t demand[kZoneTypes]{};std::map<int64_t,int64_t> coverage,approval;int64_t lastWinner=0;uint32_t lastTick=0;bool bankrupt=false,initialized=false;};
enum class CityEventKind:uint8_t {LotGrew,LotShrank,LotAbandoned,Budget,Election,Bankrupt};
struct CityEvent {CityEventKind kind{};int64_t id=0,value=0;};
struct CityCommand {enum Kind:uint8_t {Zone,SetTax,EnablePolicy,DisablePolicy,TakeLoan,RepayLoan} kind=Zone;int64_t id=0;ZoneType zone=ZoneType::None;int64_t value=0;Vec3 position{};};   // Zone: a new lot takes `position`
struct CityReport {std::vector<CityEvent> events;int64_t residents=0,jobs=0,income=0,expenses=0;int64_t demand[kZoneTypes]{};};

namespace detail_city {
inline std::array<int64_t,9> laws(const CityConfig& c){return {c.residentsPerLevel,c.jobsPerLevel,c.taxBaseCents,c.ticksPerDay,c.reviewDays,c.electionDays,c.interestMilliPerDay,c.growThreshold,c.shrinkThreshold};}
using Places=fledge::LifePlaces<Real>;
inline fledge::CityBook<Real> book(fledge::LifeRoom& room,Places& places,const CityData& d){
    fledge::CityBook<Real> out(room,places);auto* w=fledge::rowEnd(out.services,5*d.services.size());auto* n=fledge::rowEnd(out.reach,4*d.services.size());
    for(const auto& [id,s]:d.services){fledge::rowWrite(w,id,s.service,s.capacity,s.upkeep,id!=s.id);fledge::rowWrite(n,s.position.x,s.position.y,s.position.z,s.radius);}
    w=fledge::rowEnd(out.edicts,10*d.policies.size());
    for(const auto& [id,p]:d.policies){const auto from=int64_t(out.shifts.size()/2);auto* to=fledge::rowEnd(out.shifts,2*p.factionDelta.size());for(const auto& [who,much]:p.factionDelta)fledge::rowWrite(to,who,much);
        fledge::rowWrite(w,id,p.upkeep,id!=p.id,p.demandDelta[0],p.demandDelta[1],p.demandDelta[2],p.demandDelta[3],p.demandDelta[4],from,int64_t(out.shifts.size()/2));}
    w=fledge::rowEnd(out.factions,6*d.factions.size());
    for(const auto& [id,f]:d.factions){const auto from=int64_t(out.cares.size()/2);auto* to=fledge::rowEnd(out.cares,2*f.serviceWeight.size());for(const auto& [which,much]:f.serviceWeight)fledge::rowWrite(to,which,much);
        fledge::rowWrite(w,id,f.weight,f.taxSensitivity,id!=f.id,from,int64_t(out.cares.size()/2));}
    return out;
}
// Sums by id back into their map; ids seldom change.
inline void sums(std::map<int64_t,int64_t>& to,const int64_t* w,std::size_t many){
    auto it=to.begin();
    for(std::size_t i=0;i<many;++i,w+=2){while(it!=to.end()&&it->first<w[0])it=to.erase(it);if(it!=to.end()&&it->first==w[0]){it->second=w[1];++it;}else to.emplace_hint(it,w[0],w[1]);}
    to.erase(it,to.end());
}
}
inline int64_t residentsOf(const CityConfig& c,const Lot& l){return l.zone==ZoneType::Residential?l.level*c.residentsPerLevel:0;}
inline int64_t jobsOf(const CityConfig& c,const Lot& l){return l.zone==ZoneType::Residential||l.zone==ZoneType::None?0:l.level*c.jobsPerLevel;}
inline bool valid(const CityConfig& c){return fledge::soundCitySettings(detail_city::laws(c));}
inline bool valid(const CityData& d){fledge::LifeRoom room;detail_city::Places places;return fledge::soundCityBook(detail_city::book(room,places,d));}
// The rules are in engine/fledge/city_politics.fdg.
inline std::optional<CityReport> stepCity(const CityConfig& c,const CityData& d,CityState& state,uint32_t tick,std::span<const CityCommand> commands){
    std::optional<CityReport> report;
    if(!policyTickOk(state.initialized,state.lastTick,tick)||commands.size()>kPolicyMaxCommands)return report;
    fledge::LifeRoom room;detail_city::Places numbers;const auto book=detail_city::book(room,numbers,d);fledge::CityRows<Real> now(room,numbers);auto &orders=room.row(),&events=room.row();auto& at=numbers.row();
    std::size_t cares=d.services.size();for(const auto& [id,f]:d.factions){(void)id;cares+=f.serviceWeight.size();}
    for(int z=0;z<kZoneTypes;++z)now.purse[z]=state.taxMilli[z];now.purse[10]=state.balance;now.purse[11]=state.loan;now.purse[12]=state.lastWinner;now.purse[13]=state.bankrupt;
    auto* w=fledge::rowEnd(now.lots,5*(state.lots.size()+commands.size()));auto* n=fledge::rowEnd(now.places,3*(state.lots.size()+commands.size()));
    for(const auto& [id,l]:state.lots){fledge::rowWrite(w,id,int64_t(l.zone),l.level,l.maxLevel,l.landValue);fledge::rowWrite(n,l.position.x,l.position.y,l.position.z);}
    w=fledge::rowEnd(now.active,state.activePolicies.size()+commands.size());for(const auto id:state.activePolicies)*w++=id;
    now.cover.resize(2*cares);w=fledge::rowEnd(now.approval,2*(state.approval.size()+d.factions.size()));for(const auto& [id,x]:state.approval)fledge::rowWrite(w,id,x);
    now.many={int32_t(state.lots.size()),int32_t(state.activePolicies.size()),0,int32_t(state.approval.size())};
    w=fledge::rowEnd(orders,4*commands.size());n=fledge::rowEnd(at,3*commands.size());
    for(const auto& x:commands){fledge::rowWrite(w,int64_t(x.kind),x.id,int64_t(x.zone),x.value);fledge::rowWrite(n,x.position.x,x.position.y,x.position.z);}
    std::array<int64_t,4> told{};
    if(!fledge::stepCityRows<Real>(detail_city::laws(c),book,now,tick,orders,at,told,events))return report;
    auto& r=report.emplace();r.residents=told[0];r.jobs=told[1];r.income=told[2];r.expenses=told[3];
    for(int z=0;z<kZoneTypes;++z){state.taxMilli[z]=now.purse[z];r.demand[z]=state.demand[z]=now.purse[5+z];}
    state.balance=now.purse[10];state.loan=now.purse[11];state.lastWinner=now.purse[12];state.bankrupt=now.purse[13]!=0;
    auto it=state.lots.begin();w=now.lots.data();n=now.places.data();
    for(int i=0;i<now.many[0];++i,w+=5,n+=3){if(it==state.lots.end()||it->first!=w[0]){it=state.lots.emplace_hint(it,w[0],Lot{w[0]});it->second.position={n[0],n[1],n[2]};}it->second.zone=ZoneType(w[1]);it->second.level=int32_t(w[2]);++it;}
    if(!std::equal(state.activePolicies.begin(),state.activePolicies.end(),now.active.begin(),now.active.begin()+now.many[1]))state.activePolicies=std::set<int64_t>(now.active.begin(),now.active.begin()+now.many[1]);
    detail_city::sums(state.coverage,now.cover.data(),std::size_t(now.many[2]));detail_city::sums(state.approval,now.approval.data(),std::size_t(now.many[3]));
    r.events.reserve(events.size()/3);for(std::size_t i=0;i<events.size();i+=3)r.events.push_back({CityEventKind(events[i]),events[i+1],events[i+2]});
    state.lastTick=tick;state.initialized=true;return report;
}
inline void io(Archive& a,Lot& l){a(l.id,l.zone,l.level,l.maxLevel,l.position,l.landValue);}
inline void io(Archive& a,CityState& s){std::vector<int64_t> pol(s.activePolicies.begin(),s.activePolicies.end());a(s.lots,pol);for(auto& t:s.taxMilli)a(t);a(s.balance,s.loan);
    for(auto& x:s.demand)a(x);a(s.coverage,s.approval,s.lastWinner,s.lastTick,s.bankrupt,s.initialized);s.activePolicies=std::set<int64_t>(pol.begin(),pol.end());}
inline uint16_t stateKind(const CityState&){return 214;}
inline bool valid(const CityState& s){for(auto& [id,l]:s.lots)if(id!=l.id||id<=0||uint8_t(l.zone)>4||l.level<0||l.level>l.maxLevel)return false;return s.loan>=0;}
}

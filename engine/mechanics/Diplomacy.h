#pragma once
#include "engine/mechanics/Namespace.h"
// diplomacy: relations, treaties, trade deals and diplomatic AI for campaign maps.
// - Relations between faction pairs (-1000..1000) as a sum of decaying modifiers (gifts, insults, border friction,
//   broken treaties, shared enemies).
// - Treaties: war, peace with a truce timer, non-aggression, open borders, trade pact, defensive alliance, vassalage;
//   each with minimum relation, duration and a break penalty that hits relations with everyone (reputation).
// - Deals: offers of resources per turn or at once plus treaties, evaluated by the receiving AI with a utility that
//   weighs relation, relative power, threats (common enemies) and the value of what changes hands.
// - Strategy AI: per AI faction a stance (Expand, Develop, Arm, Attack, Trade) chosen from scores of power, economy
//   and threats, and a list of suggested diplomatic actions; the owner executes them as normal commands.
// Integer math, ascending ids, one step per turn (strictly increasing); record kind 217 (DiplomacyState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/fledge/Diplomacy.h"
#include "engine/fledge/Perks.h"
namespace nemi::lib::mechanics {
enum class Treaty:uint8_t {War,Peace,NonAggression,OpenBorders,TradePact,Alliance,Vassal};
struct TreatyRule {int64_t minRelation=-1000,breakPenalty=0;uint32_t minTurns=0;};
struct DiplomacyConfig {std::map<Treaty,TreatyRule> rules{{Treaty::Peace,{-1000,0,10}},{Treaty::NonAggression,{0,150,10}},{Treaty::OpenBorders,{100,50,0}},
    {Treaty::TradePact,{50,100,10}},{Treaty::Alliance,{400,300,20}},{Treaty::Vassal,{-1000,400,0}}};uint32_t truceTurns=10;int64_t sharedEnemyBonus=150,warRelation=-300;};
struct Modifier {int64_t key=0,value=0;uint32_t expires=0;int64_t decayPerTurn=0;};             // value moves toward 0 by decayPerTurn
struct PairState {std::vector<Modifier> modifiers;std::map<Treaty,uint32_t> treaties;uint32_t truceUntil=0;};   // treaty -> signed turn
struct DiplomacyState {std::map<std::pair<int64_t,int64_t>,PairState> pairs;std::set<int64_t> factions;uint32_t turn=0;bool initialized=false;};   // key (low, high)
struct FactionFacts {int64_t id=0,military=0,economy=0,territory=0;bool ai=true;};              // owner-reported each turn
struct DealItem {int64_t giver=0,resource=0,amount=0,perTurn=0;};
struct Deal {int64_t from=0,to=0;std::vector<DealItem> items;std::vector<Treaty> treaties;bool declareWar=false;};
enum class DiploEventKind:uint8_t {Signed,Broken,WarDeclared,PeaceMade,Rejected,Accepted};
struct DiploEvent {DiploEventKind kind{};int64_t a=0,b=0;Treaty treaty=Treaty::War;int64_t value=0;};
enum class Stance:uint8_t {Expand,Develop,Arm,Attack,Trade};
struct StrategyAdvice {int64_t faction=0;Stance stance=Stance::Develop;std::vector<Deal> proposals;int64_t target=0;};

inline std::pair<int64_t,int64_t> pairKey(int64_t a,int64_t b){return a<b?std::pair{a,b}:std::pair{b,a};}
namespace diplomacyDetail {
// Rules, pairs and facts as diplomacy.fdg takes them. `useful`: which pairs are needed.
struct Rows {
    std::vector<int64_t> &rules,&pairs,&factions,&facts;const DiplomacyConfig& c;
    template<class Useful> Rows(fledge::PerkRoom& room,const DiplomacyState& s,const DiplomacyConfig& config,Useful useful):rules(room.row()),pairs(room.row()),factions(room.row()),facts(room.row()),c(config){
        for(const auto& [t,r]:c.rules)fledge::put(rules,t,r.minRelation,r.breakPenalty);
        factions.assign(s.factions.begin(),s.factions.end());
        for(const auto& [k,p]:s.pairs)if(useful(k)){
            fledge::put(pairs,k.first,k.second,p.truceUntil,p.modifiers.size(),p.treaties.size());
            for(const auto& m:p.modifiers)fledge::put(pairs,m.key,m.value,m.expires,m.decayPerTurn);
            for(const auto& [t,since]:p.treaties)fledge::put(pairs,t,since);
        }
    }
    void tell(const std::map<int64_t,FactionFacts>& of){for(const auto& [id,f]:of)fledge::put(facts,id,f.military,f.economy,f.territory,f.ai);}
    fledge::TreatyWorld world()const{return {pairs,factions};}
    operator fledge::TreatyRules()const{return {rules,c.truceTurns,c.sharedEnemyBonus,c.warRelation};}
};
inline auto pairsOf(int64_t a,int64_t b){return [=](const std::pair<int64_t,int64_t>& k){return k.first==a||k.first==b||k.second==a||k.second==b;};}
inline void items(std::vector<int64_t>& to,const Deal& d,const std::map<int64_t,int64_t>& values){
    for(const auto& it:d.items){const auto v=values.find(it.resource);fledge::put(to,it.giver,it.amount,it.perTurn,v==values.end()?1:v->second);}
}
}
inline int64_t relation(const DiplomacyState& s,const DiplomacyConfig& c,int64_t a,int64_t b){
    fledge::PerkRoom room;const diplomacyDetail::Rows rows(room,s,c,diplomacyDetail::pairsOf(a,b));return fledge::factionRelation(rows.world(),rows,a,b);
}
inline bool atWar(const DiplomacyState& s,int64_t a,int64_t b){auto it=s.pairs.find(pairKey(a,b));return it!=s.pairs.end()&&it->second.treaties.contains(Treaty::War);}
inline bool addModifier(DiplomacyState& s,int64_t a,int64_t b,Modifier m){if(a==b||!s.factions.contains(a)||!s.factions.contains(b))return false;auto& p=s.pairs[pairKey(a,b)];
    for(auto& x:p.modifiers)if(m.key&&x.key==m.key){x=m;return true;}p.modifiers.push_back(m);return true;}
// Utility of a deal for `to` (positive = acceptable). values: resource id -> value per unit for that faction.
inline int64_t dealUtility(const DiplomacyState& s,const DiplomacyConfig& c,const Deal& d,const std::map<int64_t,FactionFacts>& facts,const std::map<int64_t,int64_t>& values,uint32_t horizon=10){
    fledge::PerkRoom room;diplomacyDetail::Rows rows(room,s,c,diplomacyDetail::pairsOf(d.from,d.to));rows.tell(facts);
    auto &items=room.row(),&treaties=room.row();diplomacyDetail::items(items,d,values);for(const auto t:d.treaties)treaties.push_back(int64_t(t));
    return fledge::dealWorth(rows.world(),rows,rows.facts,d.from,d.to,items,treaties,horizon);
}
struct DiploCommand {enum Kind:uint8_t {AddFaction,Propose,Break,DeclareWar,Modify} kind=Propose;int64_t a=0,b=0;Deal deal{};Treaty treaty=Treaty::War;Modifier modifier{};bool forceAccept=false;};
// One diplomatic turn: apply commands (proposals to AI factions are accepted when their utility is >= 0), decay modifiers.
inline std::optional<std::vector<DiploEvent>> stepDiplomacy(const DiplomacyConfig& c,DiplomacyState& state,uint32_t turn,std::span<const DiploCommand> commands,
    const std::map<int64_t,FactionFacts>& facts,const std::map<int64_t,std::map<int64_t,int64_t>>& values){
    std::optional<std::vector<DiploEvent>> out;
    if(!policyTickOk(state.initialized,state.turn,turn)||commands.size()>kPolicyMaxCommands)return out;
    fledge::PerkRoom room;diplomacyDetail::Rows rows(room,state,c,[](const auto&){return true;});rows.tell(facts);auto &asks=room.row(),&told=room.row();
    static const std::map<int64_t,int64_t> none;
    for(const auto& x:commands){
        const auto& d=x.deal;fledge::put(asks,x.kind,x.a,x.b,x.treaty,x.modifier.key,x.modifier.value,x.modifier.expires,x.modifier.decayPerTurn,x.forceAccept,d.from,d.to,d.items.size(),d.treaties.size());
        const auto v=values.find(d.to);diplomacyDetail::items(asks,d,v==values.end()?none:v->second);for(const auto t:d.treaties)asks.push_back(int64_t(t));
    }
    fledge::stepTreaties(rows.world(),rows,rows.facts,asks,turn,told);
    if(told.empty())return out;
    auto& events=out.emplace();const int64_t* at=told.data()+4;events.reserve(std::size_t(told[1]));
    for(auto n=told[1];n>0;--n,at+=5)events.push_back({DiploEventKind(at[0]),at[1],at[2],Treaty(at[3]),at[4]});
    if(std::size_t(told[2])!=state.factions.size())state.factions=std::set<int64_t>(at,at+told[2]);
    at+=told[2];
    // pairs come but never go
    auto it=state.pairs.begin();
    for(auto n=told[3];n>0;--n,++it){
        const std::pair key{at[0],at[1]};if(it==state.pairs.end()||it->first!=key)it=state.pairs.emplace_hint(it,key,PairState{});
        auto& p=it->second;p.truceUntil=uint32_t(at[2]);p.modifiers.resize(std::size_t(at[3]));const auto treaties=std::size_t(at[4]);at+=5;
        for(auto& m:p.modifiers){m={at[0],at[1],uint32_t(at[2]),at[3]};at+=4;}
        auto t=p.treaties.begin();
        for(std::size_t i=0;i<treaties;++i,at+=2){
            while(t!=p.treaties.end()&&t->first<Treaty(at[0]))t=p.treaties.erase(t);
            if(t==p.treaties.end()||t->first!=Treaty(at[0]))t=p.treaties.emplace_hint(t,Treaty(at[0]),0u);
            t->second=uint32_t(at[1]);++t;
        }
        p.treaties.erase(t,p.treaties.end());
    }
    state.initialized=true;state.turn=turn;return out;
}
// Strategy advice for one AI faction (deterministic): stance by scores, a peace offer to the strongest enemy when losing,
// alliances with friends who share an enemy, trade pacts with friendly factions, and a war target when much stronger.
inline StrategyAdvice adviseStrategy(const DiplomacyState& s,const DiplomacyConfig& c,const std::map<int64_t,FactionFacts>& facts,int64_t self){
    fledge::PerkRoom room;diplomacyDetail::Rows rows(room,s,c,[](const auto&){return true;});rows.tell(facts);auto& told=room.row();
    fledge::adviseFaction(rows.world(),rows,rows.facts,self,told);
    StrategyAdvice a;a.faction=self;if(told.empty())return a;
    a.stance=Stance(told[0]);a.target=told[1];for(std::size_t i=2;i<told.size();i+=2)a.proposals.push_back({self,told[i],{},{Treaty(told[i+1])}});return a;
}
inline void io(Archive& a,Modifier& m){a(m.key,m.value,m.expires,m.decayPerTurn);}
inline void io(Archive& a,PairState& p){a(p.modifiers,p.treaties,p.truceUntil);}
inline void io(Archive& a,DiplomacyState& s){std::vector<int64_t> f(s.factions.begin(),s.factions.end());a(s.pairs,f,s.turn,s.initialized);s.factions=std::set<int64_t>(f.begin(),f.end());}
inline uint16_t stateKind(const DiplomacyState&){return 217;}
inline bool valid(const DiplomacyState& s){for(auto& [k,p]:s.pairs)if(k.first>=k.second||!s.factions.contains(k.first)||!s.factions.contains(k.second))return false;return s.factions.empty()||*s.factions.begin()>0;}
}

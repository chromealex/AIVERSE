#pragma once
#include "engine/mechanics/Namespace.h"
// JSON for match-progression definitions, summon points and the battle deck payload.
// Definitions: {"stats":[{"id":1,"name":"incomingDamage","min":0,"max":100000}],
//   "perks":[{"id":1,"key":"damage_boost","scope":"slot","effects":[{"stat":"outgoingDamage","op":"multiply","value":1150}],
//     "maxSelections":3,"requires":[],"excludes":[],"units":[],"upgrades":0,"hook":"on_damage_boost","aiPriority":3}],
//   "units":[{"id":1,"hero":true,"cost":0,"perks":[]}],"deck":{"maxSlots":8,"choices":[{"minTech":0,"count":2},{"minTech":5,"count":3}]},
//   "xp":{"toNext":[10,20],"curve":[[0,10],[20,200]],"kill":[{"kind":1,"xp":3}]},
//   "offers":{"default":["recruit","slotPerk"],"levels":[{"level":1,"variants":["recruit",{"type":"playerPerk","perk":7}]}]}}
// Stats may be named (incomingDamage, outgoingDamage, moveSpeed, fireInterval, fireCount, attackRange, maxHealth,
// splashRadius, pickupRadius, pickupXp, critChance, critDamage, summonCharges, summonCooldown, healthRegen) or
// numbered. Multiply values are milli (1150 = x1.15). Errors are JsonError("perks.<path>: ...").
#include "engine/mechanics/Perks.h"
#include "engine/mechanics/Summons.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
namespace detail {
inline int64_t statId(const Json& j,const std::string& path){return fledge::RuleRows(j,fledge::RuleFile::PerkStat,path).next();}
inline void readVariants(fledge::RuleRows& in,std::vector<VariantDef>& out){in.list(out,[&](VariantDef& v){in(v.type,v.perk);});}
}
inline PerkDefinitions readPerkDefinitions(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Perks);PerkDefinitions d;
    in.each([&]{StatDef s;in(s.id,s.name,s.minimum,s.maximum);d.stats.emplace(s.id,s);});
    in.each([&]{DeckUnitDef u;in(u.id,u.cost,u.hero,u.perks);d.units.emplace(u.id,std::move(u));});
    in.each([&]{
        PerkDef p;in(p.id,p.key,p.hook,p.scope,p.bearer);
        in.list(p.effects,[&](ModEffect& e){in(e.stat,e.op,e.value,e.stage,e.bearer);});
        in(p.maxSelections,p.minLevel,p.weight,p.upgrades,p.offerable,p.aiPriority,p.aiPriorityLowHealth,p.needs,p.excludes,p.units,p.tags);
        d.perks.emplace(p.id,std::move(p));
    });
    if(in.next()){
        auto& k=d.deck;in(k.maxSlots,k.maxSameUnit,k.budget,k.heroSlot0);
        in.list(k.choices,[&](auto& c){in(c.minTech,c.count);});
    }
    if(in.next()){
        in(d.xpToNext);in.list(d.xpCurve,[&](auto& c){in(c.x,c.y);});
        in.each([&]{const auto kind=in.next();d.killXp[kind]=in.next();});
    }
    if(in.next()){
        detail::readVariants(in,d.defaultVariants);
        in.each([&]{const auto level=uint32_t(in.next());detail::readVariants(in,d.levels[level]);});
        in(d.preferNewRecruitAtLevel,d.recruitWeight,d.recruitAiPriority);
    }
    if(auto e=perkDefinitionsError(d);!e.empty())throw JsonError("perks: "+e);
    return d;
}
// Summon circles from the same file (key "summonPoints"); sorted by id.
inline std::vector<SummonPointDef> readSummonPoints(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Summons);std::vector<SummonPointDef> out;
    in.list(out,[&](SummonPointDef& p){in(p.id,p.team);in.milli(p.position,p.radius);in(p.progressTicks,p.cooldownTicks,p.singleUse,p.action);});
    std::sort(out.begin(),out.end(),[](const SummonPointDef& a,const SummonPointDef& b){return a.id<b.id;});
    for(std::size_t i=0;i<out.size();++i){if(i&&out[i].id==out[i-1].id)throw JsonError("perks.summonPoints: duplicate id "+std::to_string(out[i].id));
        if(auto e=summonPointError(out[i]);!e.empty())throw JsonError("perks."+e);}
    return out;
}
// Match start payload for one player: {"player":1,"techLevel":5,"choiceCount":0,"enforceUnlocks":true,
//   "slots":[{"slot":0,"unit":1,"level":3,"opened":true,"inTeam":true,"perks":[]}]}. Rules are checked by
// battleDeckError / addPlayer against the definitions.
inline BattleDeck readBattleDeck(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::BattleDeck);BattleDeck d;
    in(d.player,d.techLevel,d.choiceCount,d.enforceUnlocks);
    in.list(d.slots,[&](DeckSlot& s){in(s.slot,s.unit,s.level,s.opened,s.inTeam,s.perks);});
    return d;
}
}

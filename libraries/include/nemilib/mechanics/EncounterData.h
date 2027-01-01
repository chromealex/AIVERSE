#pragma once
#include "engine/mechanics/Namespace.h"
// JSON encounter data (boss-encounters). Integers only: lengths in milli-metres ("radiusMilli"), angles in
// milli-turns ("halfAngleMilli": 167 = 60 degrees each side), times in ticks, multipliers in milli (1000 = x1).
// {"ticksPerSecond":20,"statuses":[...],"attacks":[...],"bosses":[...],"schedule":{...},"mob":{...}}; see
// examples/libraries/mechanics/boss-encounter.json and docs/mechanics-packages.md (boss-encounters). Errors name the path.
#include "engine/mechanics/BossEncounter.h"
#include "engine/mechanics/BossSchedule.h"
#include "CombatData.h"
#include "engine/mechanics/MobBehaviour.h"
#include "engine/mechanics/StatusEffects.h"
#include "engine/mechanics/Telegraphs.h"
#include "engine/core/Hash.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
struct EncounterData {uint32_t ticksPerSecond=20;StatusSet statuses;TelegraphSet attacks;BossSet bosses;ScheduleDef schedule;MobBehaviourConfig mob;};
inline StatusSet readStatusEffects(const Json& list){
    fledge::RuleRows in(list,fledge::RuleFile::Statuses);StatusSet out;
    in.each([&]{
        StatusEffectDef d;in(d.id,d.kind,d.stacking,d.anchor,d.duration,d.tickInterval,d.maxStacks,d.speedMilli,d.damagePerTick);
        if(!valid(d))throw JsonError("status "+std::to_string(d.id)+": invalid status");
        out[d.id]=d;
    });
    return out;
}
inline TelegraphSet readTelegraphs(const Json& list,const StatusSet& statuses){
    std::vector<int64_t> known;for(const auto& [id,d]:statuses){(void)d;known.push_back(id);}
    fledge::RuleRows in(list,fledge::RuleFile::Attacks,{},known);TelegraphSet out;
    in.each([&]{
        TelegraphDef d;auto& a=d.area;in(d.id,a.shape);in.milli(a.radius,a.inner,a.halfAngle,a.length,a.halfWidth);in(d.anchor);in.milli(d.offset);
        in(d.windup,d.active,d.recovery,d.interval,d.cooldown,d.damage,d.damageMin,d.falloff,d.oncePerTarget,d.trackAim,d.sweep,d.cancelOnSourceDeath,d.friendlyFire);
        in.milli(d.minRange,d.maxRange);in(d.statuses);
        if(!valid(d))throw JsonError("attack "+std::to_string(d.id)+": invalid attack");
        out[d.id]=std::move(d);
    });
    return out;
}
inline BossSet readBosses(const Json& list,const TelegraphSet& attacks){
    std::vector<int64_t> known;for(const auto& [id,d]:attacks){(void)d;known.push_back(id);}
    fledge::RuleRows in(list,fledge::RuleFile::Bosses,{},known);BossSet out;
    in.each([&]{
        BossDef b;in(b.id,b.archetype);
        in.list(b.phases,[&](BossPhaseDef& p){
            in(p.id,p.hpBelowMilli,p.afterTicks,p.damageMilli,p.speedMilli,p.cooldownMilli,p.globalCooldown,p.transitionTicks,p.mode);
            in.list(p.pattern,[&](BossPatternEntry& e){in(e.attack,e.alternate);in.milli(e.minRange,e.maxRange);in(e.weight);});
            in.list(p.adds,[&](AddWaveDef& w){in(w.unit,w.count,w.maxAlive,w.every);in.milli(w.minRadius,w.maxRadius);});
        });
        auto& e=b.enrage;in(e.afterTicks,e.hpBelowMilli,e.damageMilli,e.speedMilli,e.cooldownMilli);
        if(!valid(b,attacks))throw JsonError("boss "+std::to_string(b.id)+": invalid boss");
        out[b.id]=std::move(b);
    });
    return out;
}
inline ScheduleDef readSchedule(const Json& j,const BossSet& bosses){
    ScheduleDef d;if(j.isNull())return d;
    std::vector<int64_t> known;for(const auto& [id,b]:bosses)known.insert(known.end(),{id,b.archetype});
    fledge::RuleRows in(j,fledge::RuleFile::Schedule,{},known);in(d.personal,d.rotation,d.archetypes);
    in.list(d.windows,[&](EncounterWindowDef& w){
        in(w.id,w.start,w.end,w.breather,w.excludePrevious,w.pauseWaves);
        in.list(w.variants,[&](BossVariant& v){in(v.boss,v.weight,v.archetype);});
    });
    if(!valid(d))throw JsonError("schedule: invalid schedule");
    return d;
}
inline MobBehaviourConfig readMobBehaviour(const Json& j){
    MobBehaviourConfig c;if(j.isNull())return c;
    fledge::RuleRows in(j,fledge::RuleFile::Mob);
    in.milli(c.aggroRange,c.loseRange,c.stopDistance,c.switchMargin,c.wanderMin,c.wanderMax,c.arriveRadius,c.leashRadius);
    in(c.wanderDelay,c.wanderLegTicks,c.wanderAttempts,c.fleeBelowMilli,c.fleeRecoverMilli);in.milli(c.fleeRange);
    in(c.fleeTicks,c.wander,c.spacingMilli,c.correctionMilli);in.milli(c.lookAhead);in(c.maxNeighbours);
    if(!valid(c))throw JsonError("mob: invalid behaviour");
    return c;
}
inline EncounterData readEncounterData(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Encounter);EncounterData d;in(d.ticksPerSecond);
    d.statuses=readStatusEffects(j["statuses"]);d.attacks=readTelegraphs(j["attacks"],d.statuses);d.bosses=readBosses(j["bosses"],d.attacks);
    d.schedule=readSchedule(j["schedule"],d.bosses);d.mob=readMobBehaviour(j["mob"]);return d;
}
// Definition hash to bind in save envelopes: the canonical compact dump of the source document.
inline uint64_t encounterDataHash(const Json& source){Hasher h;h.str(source.dump(-1));return h.value();}
}

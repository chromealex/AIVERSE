#pragma once
#include "engine/mechanics/Namespace.h"
// The rules of the fight are in engine/fledge/boss_fight.fdg.
// Headless reference fight (boss-encounters): one scripted hero against one boss of an EncounterData file,
// wiring every policy the way an owner would: stepBoss chooses attacks and add waves, beginTelegraph/stepTelegraph
// resolve them on exact ticks, StatusEffects slow/stun/burn the hero, adds hunt with MobBehaviour + swarm
// pressure. The hero kites, steps out of windups it can see after `reaction` ticks and shoots. Deterministic:
// same data + config + seed -> same report and checksum. Used by tests and `nemi_encounter simulate`.
#include "EncounterData.h"
#include "engine/mechanics/EncounterPersistence.h"
#include "engine/fledge/BossFight.h"
#include <cstdint>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
struct ScenarioConfig {
    int64_t boss=0;                       // 0: the first boss of the data
    uint32_t maxTicks=6000,reaction=4,heroAttackEvery=10;
    int64_t heroHp=1000,heroDamage=40,bossMaxHp=6000,addHp=60,addAttack=0;   // addAttack 0: adds deal no damage
    Real heroSpeed=Real::fromRatio(1,4),heroRadius=Real::fromRatio(1,2),heroRange=9_fx,heroIdeal=6_fx;  // per tick / metres
    Real bossSpeed=Real::fromRatio(1,10),bossRadius=Real::fromRatio(3,2),bossReach=Real::fromRatio(5,2),addSpeed=Real::fromRatio(3,20),addRadius=Real::fromRatio(2,5);
    uint32_t bossStatusImmunity=statusKindBit(StatusKind::Stun)|statusKindBit(StatusKind::Root);
    bool log=true;
};
struct ScenarioReport {
    bool bossDefeated=false,heroDefeated=false,timedOut=false,enraged=false;
    uint32_t ticks=0,phases=0,attacks=0,strikes=0,heroHits=0,dodged=0,addsSpawned=0,addsKilled=0,statusesApplied=0,burnTicks=0;
    int64_t heroHp=0,bossHp=0;uint64_t hash=0;std::vector<std::string> log;
};
inline ScenarioReport runBossScenario(const EncounterData& data,const ScenarioConfig& cfg,uint64_t seed){
    const auto it=cfg.boss?data.bosses.find(cfg.boss):data.bosses.begin();const bool there=it!=data.bosses.end();
    fledge::PerkRoom room;auto &heads=room.row(),&blows=room.row(),&burdens=room.row(),&statuses=room.row();std::vector<Real> areas;
    for(const auto& [key,d]:data.attacks){
        const mechanics::detail::AttackRows rows(d);
        fledge::put(heads,key,int64_t(d.area.shape),int64_t(burdens.size()),int64_t(d.statuses.size()));
        areas.insert(areas.end(),rows.numbers.begin(),rows.numbers.end());blows.insert(blows.end(),rows.words.begin(),rows.words.end());burdens.insert(burdens.end(),d.statuses.begin(),d.statuses.end());
    }
    for(const auto& [key,d]:data.statuses){statusDetail::add(statuses,d);if(key!=d.id)statuses[statuses.size()-9]=0;} // not sound
    bossDetail::Book book(room,there?it->first:0);
    if(there){for(const auto& p:it->second.phases)book.add(p,data.attacks);book.enraged(it->second.enrage);}
    const mobDetail::Rules helpers(data.mob);
    fledge::BossFight<Real> fight{book,there,heads,areas,blows,burdens,statuses,helpers,
        {cfg.maxTicks,cfg.reaction,cfg.heroAttackEvery,cfg.heroHp,cfg.heroDamage,cfg.bossMaxHp,cfg.addHp,cfg.addAttack,cfg.log},
        {cfg.heroSpeed,cfg.heroRadius,cfg.heroRange,cfg.heroIdeal,cfg.bossSpeed,cfg.bossReach,cfg.addSpeed,cfg.addRadius},seed};
    fledge::BossFightReport r;ScenarioReport rep;rep.log=fledge::runBossFight(fight,r);
    rep.bossDefeated=r[0];rep.heroDefeated=r[1];rep.timedOut=r[2];rep.enraged=r[3];
    uint32_t* const counts[]{&rep.ticks,&rep.phases,&rep.attacks,&rep.strikes,&rep.heroHits,&rep.dodged,&rep.addsSpawned,&rep.addsKilled,&rep.statusesApplied,&rep.burnTicks};
    for(std::size_t i=0;i<10;++i)*counts[i]=uint32_t(r[4+i]);
    rep.heroHp=r[14];rep.bossHp=r[15];rep.hash=uint64_t(r[16]);return rep;
}
}

#pragma once
#include "engine/mechanics/Namespace.h"
// Boss brain (boss-encounters): ordered phases entered by HP threshold or encounter time, an attack pattern per
// phase (range bands such as a cone <= 3 m / alternating slams <= 7 m / a thrown rock <= 15 m, a fixed
// sequence or a weighted draw), per-attack and shared cooldowns that start when the running attack ends, phase
// transition pauses, enrage (timer or HP) multipliers and add waves. Decisions only: the owner begins the chosen
// telegraph (Telegraphs.h), moves the boss, spawns adds and applies damage.
#include "engine/mechanics/Telegraphs.h"
#include "engine/core/Random.h"
#include "engine/fledge/Encounters.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/Perks.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kBossMaxPhases=16,kBossMaxPattern=32,kBossMaxAdds=8;
enum class PatternMode:uint8_t {ByRange,Sequence,Weighted};
// Range band [minRange, maxRange] on the XZ distance to the combat target (maxRange 0: any distance). `alternate`:
// every second use of this entry starts that attack instead (left / right fist). weight is used by Weighted.
struct BossPatternEntry {int64_t attack=0,alternate=0;Real minRange{},maxRange{};uint32_t weight=1;};
// every 0: one wave when the phase starts; otherwise a wave every `every` ticks while the phase lasts. maxAlive caps
// the wave by the adds of this entry still alive (0: no cap). Radii are the spawn ring around the boss.
struct AddWaveDef {int64_t unit=0;uint32_t count=1,maxAlive=0,every=0;Real minRadius=2_fx,maxRadius=6_fx;};
// Phase 0 starts the encounter. Phase i > 0 starts when hp <= hpBelowMilli/1000 of max, or (afterTicks > 0) when
// the encounter is that old, whichever is first. Multipliers are milli (1000 = unchanged) and stack with enrage.
struct BossPhaseDef {int64_t id=0,hpBelowMilli=1000,damageMilli=1000,speedMilli=1000,cooldownMilli=1000;uint32_t afterTicks=0,globalCooldown=0,transitionTicks=0;
    PatternMode mode=PatternMode::ByRange;std::vector<BossPatternEntry> pattern;std::vector<AddWaveDef> adds;};
struct EnrageDef {uint32_t afterTicks=0;int64_t hpBelowMilli=0,damageMilli=1000,speedMilli=1000,cooldownMilli=1000;}; // both 0: never
struct BossDef {int64_t id=0;uint8_t archetype=0;std::vector<BossPhaseDef> phases;EnrageDef enrage;};
using BossSet=std::map<int64_t,BossDef>;
namespace bossDetail {
// Phases, their attacks and their waves as boss_brain.fdg takes them.
struct Book {
    int64_t id;std::vector<int64_t> &phases,&attacks,&waves;std::vector<Real> &ranges,&rings;std::array<int64_t,5> rage{};
    Book(fledge::PerkRoom& room,int64_t boss):id(boss),phases(room.row()),attacks(room.row()),waves(room.row()),ranges(numbers(0)),rings(numbers(1)){ranges.clear();rings.clear();}
    template<class Ready,class Used> void add(const BossPhaseDef& p,const TelegraphSet& known,std::span<const uint32_t> alive,Ready ready,Used used){
        fledge::put(phases,p.id,p.hpBelowMilli,p.damageMilli,p.speedMilli,p.cooldownMilli,p.afterTicks,p.globalCooldown,p.transitionTicks,int64_t(p.mode),
            int64_t(attacks.size()/6),int64_t(p.pattern.size()),int64_t(waves.size()/5),int64_t(p.adds.size()));
        for(const auto& e:p.pattern){
            fledge::put(attacks,e.attack,e.alternate,e.weight,known.contains(e.attack)&&(!e.alternate||known.contains(e.alternate)),ready(e.attack),used(e.attack));
            ranges.push_back(e.minRange);ranges.push_back(e.maxRange);
        }
        for(std::size_t i=0;i<p.adds.size();++i){
            const auto& a=p.adds[i];fledge::put(waves,a.unit,a.count,a.maxAlive,a.every,i<alive.size()?alive[i]:0);rings.push_back(a.minRadius);rings.push_back(a.maxRadius);
        }
    }
    void add(const BossPhaseDef& p,const TelegraphSet& known){auto none=[](int64_t){return int64_t(0);};add(p,known,{},none,none);}
    void enraged(const EnrageDef& e){rage={e.afterTicks,e.hpBelowMilli,e.damageMilli,e.speedMilli,e.cooldownMilli};}
    operator fledge::BossBook<Real>()const{return {id,phases,attacks,ranges,waves,rings,rage};}
private:
    static std::vector<Real>& numbers(std::size_t i){static thread_local std::array<std::vector<Real>,2> rows;return rows[i];}
};
}
inline bool valid(const BossPhaseDef& p,const TelegraphSet& attacks,bool first){
    fledge::PerkRoom room;bossDetail::Book book(room,0);book.add(p,attacks);return fledge::soundBossPhase<Real>(book,first);
}
inline bool valid(const BossDef& b,const TelegraphSet& attacks){
    if(b.phases.size()>kBossMaxPhases||!valid(attacks))return false;
    fledge::PerkRoom room;bossDetail::Book book(room,b.id);for(const auto& p:b.phases)book.add(p,attacks);
    book.enraged(b.enrage);return fledge::soundBoss<Real>(book);
}
inline bool valid(const BossSet& bosses,const TelegraphSet& attacks){
    if(bosses.size()>1024)return false;
    for(const auto& [id,b]:bosses)if(id!=b.id||!valid(b,attacks))return false;
    return true;
}
struct BossState {
    int64_t boss=0;uint32_t phase=0,started=0,phaseStarted=0,readyAt=0,lastTick=0,cursor=0;
    std::map<int64_t,uint32_t> attackReady;   // attack id -> tick it may start again
    std::map<int64_t,uint32_t> uses;          // pattern attack id -> uses (alternation)
    std::vector<uint32_t> addNext;            // per add wave of the current phase: next wave tick (UINT32_MAX: done)
    int64_t pendingAttack=0,pendingKey=0;     // chosen attack + its pattern entry; cooldowns start when it finished
    bool busy=false,enraged=false,defeated=false,initialized=false;
};
// hp/maxHp from the health owner; targetDistance: XZ distance to the boss's combat target (nullopt: none);
// busy: an own telegraph or stagger is still running; aliveAdds[i]: living adds of wave i of the current phase.
struct BossInput {int64_t hp=1,maxHp=1;std::optional<Real> targetDistance;bool busy=false;std::span<const uint32_t> aliveAdds;};
enum class BossEventKind:uint8_t {Engaged,PhaseEntered,Enraged,Attack,SpawnAdds,Defeated};
struct BossEvent {BossEventKind kind=BossEventKind::Engaged;int64_t value=0,unit=0;uint32_t count=0;Real minRadius{},maxRadius{};};
struct BossStep {std::vector<BossEvent> events;int64_t attack=0,damageMilli=1000,speedMilli=1000,cooldownMilli=1000;uint32_t phase=0;bool transitioning=false;};
inline const BossPhaseDef* bossPhase(const BossSet& bosses,const BossState& s){
    auto it=bosses.find(s.boss);if(it==bosses.end()||s.phase>=it->second.phases.size())return nullptr;return &it->second.phases[s.phase];
}
// Once per boss per tick. RNG (sim.rng() or one saved with the sim) is drawn only by Weighted phases with two or
// more eligible entries. Invalid input or a repeated/backwards tick returns nullopt with the state unchanged.
inline std::optional<BossStep> stepBoss(const BossSet& bosses,const TelegraphSet& attacks,BossState& state,uint32_t tick,const BossInput& in,Random& rng){
    auto it=bosses.find(state.boss);if(it==bosses.end()||it->second.phases.size()>kBossMaxPhases||!valid(attacks))return std::nullopt;
    const auto& b=it->second;auto& s=state;fledge::PerkRoom room;bossDetail::Book book(room,b.id);
    auto of=[](const std::map<int64_t,uint32_t>& list,int64_t id){auto x=list.find(id);return x==list.end()?int64_t(0):int64_t(x->second);};
    for(std::size_t i=0;i<b.phases.size();++i)
        book.add(b.phases[i],attacks,in.aliveAdds,[&](int64_t id){return of(s.attackReady,id);},[&](int64_t id){return of(s.uses,id);});
    book.enraged(b.enrage);
    // The state and the ticks of the next waves behind it.
    std::array<int64_t,12+kBossMaxAdds> words{s.phase,s.started,s.phaseStarted,s.readyAt,s.lastTick,s.cursor,s.pendingAttack,s.pendingKey,s.busy,s.enraged,s.defeated,s.initialized};
    std::copy_n(s.addNext.begin(),std::min(s.addNext.size(),kBossMaxAdds),words.begin()+12);
    std::array<int64_t,2> chance{std::bit_cast<int64_t>(rng.state()),std::bit_cast<int64_t>(rng.inc())};
    const auto running=s.busy&&!in.busy?attacks.find(s.pendingAttack):attacks.end();auto& told=room.row();
    fledge::stepBoss<Real>(book,words,{tick,in.hp,in.maxHp,in.targetDistance.has_value(),in.busy,running==attacks.end()?0:int64_t(running->second.cooldown)},in.targetDistance.value_or(Real{}),chance,told);
    if(told.empty())return std::nullopt;
    rng.restore(std::bit_cast<uint64_t>(chance[0]),rng.inc());
    s.phase=uint32_t(words[0]);s.started=uint32_t(words[1]);s.phaseStarted=uint32_t(words[2]);s.readyAt=uint32_t(words[3]);s.lastTick=uint32_t(words[4]);s.cursor=uint32_t(words[5]);
    s.pendingAttack=words[6];s.pendingKey=words[7];s.busy=words[8];s.enraged=words[9];s.defeated=words[10];s.initialized=words[11];
    if(told[5])s.attackReady[told[5]]=uint32_t(told[6]);
    if(told[0])++s.uses[s.pendingKey];
    const auto& p=b.phases[s.phase];
    std::optional<BossStep> result(std::in_place);auto& out=*result;out.attack=told[0];out.damageMilli=told[1];out.speedMilli=told[2];out.cooldownMilli=told[3];out.transitioning=told[4];out.phase=s.phase;
    out.events.reserve((told.size()-7)/4);
    for(std::size_t i=7;i<told.size();i+=4){
        BossEvent e{BossEventKind(told[i]),told[i+1],told[i+2],uint32_t(told[i+3])};
        if(e.kind==BossEventKind::PhaseEntered)s.addNext.resize(b.phases[s.phase].adds.size());
        else if(e.kind==BossEventKind::SpawnAdds){const auto& a=p.adds[std::size_t(e.value)];e.minRadius=a.minRadius;e.maxRadius=a.maxRadius;}
        out.events.push_back(e);
    }
    for(std::size_t i=0;i<s.addNext.size()&&i<kBossMaxAdds;++i)s.addNext[i]=uint32_t(words[12+i]);
    return result;
}
// Telegraph damage scaled by the phase / enrage multiplier of this step.
inline int64_t bossDamage(const BossStep& step,int64_t damage){return fledge::bossShare(damage,step.damageMilli);}
}

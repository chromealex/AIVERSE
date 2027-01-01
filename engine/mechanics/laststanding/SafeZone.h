#pragma once
#include "engine/mechanics/Namespace.h"
// Phased safe zone ("the circle"): a sequence of phases, each one announces the next circle, waits, then
// shrinks the current circle into it linearly. The next centre is seeded inside the current circle (so the
// new circle is fully inside the old one unless the phase pins an authored centre), scaled by `centerPull`
// (0 = concentric, 1 = anywhere that still fits) and clamped to the playable bounds. Outside the circle the
// owner applies the phase's damage every `damageInterval` ticks. Not tied to any
// game: any shrinking play space uses the same stepper.
// stepSafeZone is called once per strictly increasing tick, returns the phase events of that tick, and returns
// std::nullopt without touching the state for invalid definitions, states or repeated / backward ticks.
#include "engine/mechanics/laststanding/Common.h"
namespace nemi::lib::mechanics {

struct SafeZonePhase{
    uint32_t waitTicks=0,shrinkTicks=1;   // wait after the announcement, then shrink; shrinkTicks 0 = jump
    Real radius;                         // target radius of this phase
    int32_t damage=1;uint32_t damageInterval=30;   // per hit while outside during this phase (0 = no damage)
    std::optional<Vec2> center;           // authored target centre (skips seeding)
    bool operator==(const SafeZonePhase&)const=default;
};
struct SafeZoneDef{
    LastStandingBounds bounds;LastStandingCircle initial;uint32_t startTick=0;
    Real centerPull=1_fx;std::vector<SafeZonePhase> phases;
    int32_t preDamage=0;uint32_t preDamageInterval=0;   // damage before the first phase starts (usually 0)
};
enum class SafeZoneStage:uint8_t{Idle,Waiting,Shrinking,Closed};
struct SafeZoneState{
    SafeZoneStage stage=SafeZoneStage::Idle;uint32_t phase=0,stageStart=0,lastTick=0;
    LastStandingCircle from,to;LastStandingRng rng;bool initialized=false;
    bool operator==(const SafeZoneState&)const=default;
};
enum class SafeZoneEventKind:uint8_t{Announced,ShrinkStarted,ShrinkEnded,Closed};
struct SafeZoneEvent{SafeZoneEventKind kind{};uint32_t phase=0;LastStandingCircle circle;bool operator==(const SafeZoneEvent&)const=default;};
using SafeZoneEvents=std::vector<SafeZoneEvent>;

bool valid(const SafeZoneDef& d);
bool valid(const SafeZoneState& s);

// Fresh zone state seeded for this match (a default SafeZoneState has no stream and is rejected). Phase 0 is
// announced by the first stepSafeZone at or after def.startTick.
inline SafeZoneState beginSafeZone(uint64_t seed){SafeZoneState s;s.rng=lastStandingDetail::seeded(seed,0x5a0e);return s;}

std::optional<SafeZoneEvents> stepSafeZone(const SafeZoneDef& d,SafeZoneState& state,uint32_t tick);
// The safe circle at `tick` (interpolated while shrinking). Valid for any tick >= the state's last step.
LastStandingCircle safeZoneCircle(const SafeZoneDef& d,const SafeZoneState& s,uint32_t tick);
// The announced target circle (equals safeZoneCircle once closed or before the start).
inline LastStandingCircle safeZoneTarget(const SafeZoneDef& d,const SafeZoneState& s){return s.stage==SafeZoneStage::Idle?d.initial:s.to;}
// Ticks until the current stage ends (0 when idle-before-start is unknown or closed): HUD countdowns.
inline uint32_t safeZoneTicksLeft(const SafeZoneDef& d,const SafeZoneState& s,uint32_t tick){
    if(s.phase>=d.phases.size())return 0;
    if(s.stage==SafeZoneStage::Idle)return tick<d.startTick?d.startTick-tick:0;
    if(s.stage==SafeZoneStage::Closed)return 0;
    const auto& p=d.phases[s.phase];auto end=s.stageStart+(s.stage==SafeZoneStage::Waiting?p.waitTicks:p.shrinkTicks);
    return end>tick?end-tick:0;
}
// Damage the owner applies this tick to an actor outside safeZoneCircle (0 = none this tick).
inline int32_t safeZoneDamage(const SafeZoneDef& d,const SafeZoneState& s,uint32_t tick){
    if(s.stage==SafeZoneStage::Idle)return d.preDamage&&d.preDamageInterval&&tick%d.preDamageInterval==0?d.preDamage:0;
    if(s.phase>=d.phases.size())return 0;
    const auto& p=d.phases[s.phase];
    if(!p.damage||!p.damageInterval||tick<d.startTick)return 0;
    return (tick-d.startTick)%p.damageInterval==0?p.damage:0;
}
inline bool outsideSafeZone(const SafeZoneDef& d,const SafeZoneState& s,uint32_t tick,Vec3 p){return !insideCircle(safeZoneCircle(d,s,tick),p);}
}

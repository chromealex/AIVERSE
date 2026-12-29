#pragma once
#include "engine/mechanics/Namespace.h"
// Telegraphed area attacks (boss-encounters): windup -> active -> recovery on integer ticks, ground areas
// (circle, cone, line, ring) with fixed-point hit tests against target circles, one or periodic strikes with
// damage falloff and status ids reported on the exact strike tick, and view records for progress telegraphs.
// Outcomes only: health, statuses and movement stay with the owner (StatusEffects.h is an optional custom owner).
#include "engine/mechanics/CombatActions.h"
#include "engine/fledge/Telegraph.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kTelegraphMaxTargets=4096,kTelegraphMaxStatuses=16;
inline constexpr uint32_t kTelegraphMaxTicks=36000;

// ---- Ground areas. XZ plane stored as Vec2 {x, z}; yaw in turns, yaw 0 faces +Z, +X is right (CombatActions.h).
enum class AreaShape:uint8_t {Circle,Cone,Line,Ring};
// Circle/Ring: centre = origin, radius (Ring: inner..radius). Cone: apex = origin, radius, half angle in turns.
// Line: rectangle from origin forward over length, halfWidth to each side (charges, beams, waves).
struct AreaDef {AreaShape shape=AreaShape::Circle;Real radius=1_fx,inner{},halfAngle=Real::fromRatio(1,8),length=1_fx,halfWidth=Real::fromRatio(1,2);};
struct AreaPose {Vec2 origin{};Real yaw{};};
inline Vec2 areaForward(Real yaw){return {fxSinTurns(yaw),fxCosTurns(yaw)};}
inline Vec2 areaRight(Real yaw){return {fxCosTurns(yaw),-fxSinTurns(yaw)};}
inline Real yawTowards(Vec2 d,Real fallback){return d.x == Real{}&&d.y == Real{}?fallback:fxAtan2Turns(d.x,d.y);}
inline bool areaBounded(Vec2 p){return combatBounded(Vec3{p.x,{},p.y},kCombatCoordLimit);}
namespace detail {
static_assert(sizeof(AreaDef)==6*sizeof(Real)&&offsetof(AreaDef,radius)==sizeof(Real)&&sizeof(AreaPose)==3*sizeof(Real));
inline std::span<const Real,6> numbers(const AreaDef& a){return fledge::inPlace<const Real,6>(a);} // the first one holds the shape
inline std::span<const Real,3> numbers(const AreaPose& p){return fledge::inPlace<const Real,3>(p.origin);}
}
inline bool valid(const AreaDef& a){return fledge::soundArea<Real>(int32_t(a.shape),detail::numbers(a));}
inline bool valid(const AreaPose& p){return areaBounded(p.origin)&&p.yaw>= -1_fx&&p.yaw<=1_fx;}
// Does a target circle (centre p, radius r >= 0) touch the area? Touching counts. `reach` scales a Line's length
// (sweeps grow with the active window); 1 = full length. Invalid data never hits.
inline bool areaHits(const AreaDef& a,const AreaPose& pose,Vec2 p,Real r,Real reach=1_fx){
    return fledge::areaTouches<Real>(int32_t(a.shape),detail::numbers(a),detail::numbers(pose),p.x,p.y,r,reach);
}
// 0 at the centre / apex / line start .. 1000 at the outer edge (Ring: always 0). Used for damage falloff.
inline int64_t areaFalloffMilli(const AreaDef& a,const AreaPose& pose,Vec2 p){
    return fledge::areaEdge<Real>(int32_t(a.shape),detail::numbers(a),detail::numbers(pose),p.x,p.y);
}

// ---- Telegraphed attacks.
// Source: the area sits at the caster (+ caster-local offset: x right, y forward), facing the aim (cones, lines,
// rings, slams from a fist). Aim: the area centre is the aimed point, clamped to [minRange, maxRange] from the
// caster (maxRange 0: unclamped) along the aim direction (circle slams, thrown rocks, mortar marks).
enum class AreaAnchor:uint8_t {Source,Aim};
struct TelegraphDef {
    int64_t id=0;AreaDef area;AreaAnchor anchor=AreaAnchor::Source;Vec2 offset{};
    uint32_t windup=10,active=1,recovery=10;   // ticks; the first active tick is the release
    uint32_t interval=0;                       // 0: one strike at release; >0: strike every interval ticks while active
    uint32_t cooldown=0;                       // own cooldown after the attack ends (BossEncounter.h reads it)
    int64_t damage=0,damageMin=0;              // damageMin applies at the edge when falloff is on
    bool falloff=false,oncePerTarget=true,trackAim=false,sweep=false,cancelOnSourceDeath=true,friendlyFire=false;
    Real minRange{},maxRange{};
    std::vector<int64_t> statuses;             // status ids reported with every hit (StatusEffects.h or the engine's)
};
using TelegraphSet=std::map<int64_t,TelegraphDef>;
inline uint32_t telegraphLength(const TelegraphDef& d){return d.windup+d.active+d.recovery;}
namespace detail {
struct AttackRows {
    std::array<Real,10> numbers;std::array<int64_t,15> words;fledge::AttackRows<Real> view;
    explicit AttackRows(const TelegraphDef& d):numbers{Real{},d.area.radius,d.area.inner,d.area.halfAngle,d.area.length,d.area.halfWidth,d.offset.x,d.offset.y,d.minRange,d.maxRange},
        words{d.id,d.damage,d.damageMin,d.windup,d.active,d.recovery,d.interval,d.cooldown,
            d.anchor==AreaAnchor::Aim,d.falloff,d.oncePerTarget,d.trackAim,d.sweep,d.cancelOnSourceDeath,d.friendlyFire},
        view{int32_t(d.area.shape),numbers,words,d.statuses}{}
    AttackRows(const AttackRows&)=delete;
};
}
inline bool valid(const TelegraphDef& d){return fledge::soundAttack(detail::AttackRows(d).view);}
inline bool valid(const TelegraphSet& defs){
    if(defs.empty()||defs.size()>4096)return false;
    for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;
    return true;
}
struct CasterPose {Vec2 position{};Real yaw{};bool alive=true;};
struct TelegraphTarget {int64_t id=0,team=0;Vec2 position{};Real radius{};bool targetable=true;}; // team 0 = unaffiliated
// One running attack. Keep a vector of these per caster when attacks overlap (rocks in flight + a new swing).
struct TelegraphInstance {
    int64_t id=0,attack=0,source=0,team=0,target=0;
    uint32_t started=0,lastTick=0,lastStrike=0;
    AreaPose pose;Vec2 caster{};
    bool live=false,stepped=false,released=false,struck=false;
    std::vector<int64_t> hit;                  // sorted target ids already struck (oncePerTarget)
};
enum class TelegraphEvent:uint8_t {Started,Released,Strike,Ended,Cancelled};
struct TelegraphHit {int64_t target=0,damage=0,falloffMilli=0;std::vector<int64_t> statuses;};
// Presentation record: draw `shape` at `pose`; `progressMilli` fills the warning during windup (1000 from release).
struct TelegraphView {
    int64_t instance=0,attack=0,source=0,team=0;AreaShape shape=AreaShape::Circle;AreaPose pose;
    Real radius{},inner{},halfAngle{},length{},halfWidth{};AttackPhase phase=AttackPhase::Idle;
    int64_t progressMilli=0,activeMilli=0;bool live=false;
};
struct TelegraphStep {AttackPhase phase=AttackPhase::Idle;std::vector<TelegraphEvent> events;std::vector<TelegraphHit> hits;TelegraphView view;};

namespace detail {
static_assert(sizeof(TelegraphTarget)==48&&offsetof(TelegraphTarget,position)==16&&offsetof(TelegraphTarget,targetable)==40);
}
// Starts an attack at `tick` toward `aim` (frozen unless trackAim). The first stepTelegraph call may use this tick.
inline std::optional<TelegraphInstance> beginTelegraph(const TelegraphSet& defs,int64_t attack,int64_t instance,uint32_t tick,int64_t source,int64_t team,
    const CasterPose& caster,Vec2 aim,int64_t target=0){
    auto it=defs.find(attack);
    if(it==defs.end()||instance<=0||source<=0||team<0||target<0||!caster.alive)return std::nullopt;
    TelegraphInstance s;s.id=instance;s.attack=attack;s.source=source;s.team=team;s.target=target;s.started=tick;s.lastTick=tick;s.live=true;s.caster=caster.position;
    const std::array<Real,3> who{caster.position.x,caster.position.y,caster.yaw};const std::array<Real,2> to{aim.x,aim.y};
    if(!fledge::beginAttack<Real>(detail::AttackRows(it->second).view,tick,who,to,fledge::inPlace<Real,3>(s.pose.origin)))return std::nullopt;
    return s;
}
namespace detail {
inline TelegraphView viewOf(const TelegraphDef& d,const TelegraphInstance& s,AttackPhase phase,int64_t progress,int64_t active){
    TelegraphView v;v.instance=s.id;v.attack=s.attack;v.source=s.source;v.team=s.team;v.shape=d.area.shape;v.pose=s.pose;v.radius=d.area.radius;v.inner=d.area.inner;
    v.halfAngle=d.area.halfAngle;v.length=d.area.length;v.halfWidth=d.area.halfWidth;v.phase=phase;v.progressMilli=progress;v.activeMilli=active;v.live=s.live&&phase!=AttackPhase::Idle;
    return v;
}
}
inline TelegraphView telegraphView(const TelegraphSet& defs,const TelegraphInstance& s,uint32_t tick){
    auto it=defs.find(s.attack);if(it==defs.end()||tick<s.started)return {};const auto& d=it->second;
    std::array<int64_t,2> shown;const auto phase=fledge::telegraphShown(d.windup,d.active,d.recovery,int64_t(tick-s.started),shown);
    return detail::viewOf(d,s,AttackPhase(phase),shown[0],shown[1]);
}
// Once per tick per instance. `aim` (optional) re-aims a trackAim attack during windup; `targets` are the hittable
// bodies this tick (any order; ids unique). Strikes are reported in ascending target id. A step that jumps past the
// active window still strikes once (late release) so no strike is lost. Returns nullopt (state unchanged) on invalid
// input or a repeated/backwards tick. After Ended/Cancelled the instance is no longer live.
inline std::optional<TelegraphStep> stepTelegraph(const TelegraphSet& defs,TelegraphInstance& state,uint32_t tick,const CasterPose& caster,
    std::optional<Vec2> aim,std::span<const TelegraphTarget> targets){
    auto it=defs.find(state.attack);
    if(it==defs.end()||targets.size()>kTelegraphMaxTargets)return std::nullopt;
    const auto& d=it->second;
    // The state changes only if all of it is sound.
    std::array<Real,5> place{state.pose.origin.x,state.pose.origin.y,state.pose.yaw,state.caster.x,state.caster.y};
    std::array<int64_t,7> now{state.started,state.lastTick,state.lastStrike,state.live,state.stepped,state.released,state.struck};
    const auto to=aim.value_or(Vec2{});const std::array<Real,5> who{caster.position.x,caster.position.y,caster.yaw,to.x,to.y};
    static thread_local std::vector<int64_t> room;auto& found=room;if(found.size()<targets.size()*4)found.resize(targets.size()*4);
    std::array<int64_t,4> view;
    const auto told=fledge::stepAttack<Real>(detail::AttackRows(d).view,{place,now,state.source,state.team},tick,
        {who,caster.alive,aim.has_value(),targets.data(),targets.size(),state.hit},found,view);
    if(told<0)return std::nullopt;
    state.pose={{place[0],place[1]},place[2]};state.caster={place[3],place[4]};state.lastTick=uint32_t(now[1]);state.lastStrike=uint32_t(now[2]);
    state.live=now[3]!=0;state.stepped=now[4]!=0;state.released=now[5]!=0;state.struck=now[6]!=0;
    const auto many=view[0];
    TelegraphStep out;
    for(int e=0;e<5;++e)if(told&1<<e)out.events.push_back(TelegraphEvent(e));
    out.hits.reserve(std::size_t(many));
    for(std::size_t i=0;i<std::size_t(many);++i){
        const auto* h=&found[4*i];const auto id=targets[std::size_t(h[0])].id;
        out.hits.push_back({id,h[1],h[2],d.statuses});
        if(h[3])state.hit.insert(state.hit.begin()+fledge::risingSlot(state.hit,id),id);
    }
    out.view=detail::viewOf(d,state,AttackPhase(view[1]),view[2],view[3]);
    if(told&fledge::kTelegraphCancelled)out.view.live=false;else out.phase=out.view.phase;
    return out;
}
// Charge helper: how far along the line a sweeping caster should be at this tick (0..length); the owner moves it.
inline Real sweepReach(const TelegraphSet& defs,const TelegraphInstance& s,uint32_t tick){
    auto it=defs.find(s.attack);if(it==defs.end()||!it->second.sweep||tick<s.started+it->second.windup)return {};
    const auto& d=it->second;return d.area.length*int64_t(std::min(tick-s.started-d.windup+1,d.active))/int64_t(d.active);
}
// Should the caster stand still? Windup and recovery freeze the pose (attack pose lock); a sweep moves.
inline bool telegraphLocksMovement(const TelegraphSet& defs,const TelegraphInstance& s,uint32_t tick){
    auto it=defs.find(s.attack);if(it==defs.end()||!s.live||tick<s.started)return false;
    auto age=tick-s.started;const auto& d=it->second;return age<telegraphLength(d)&&!(d.sweep&&age>=d.windup&&age<d.windup+d.active);
}
}

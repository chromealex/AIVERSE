#pragma once
#include "engine/mechanics/Namespace.h"
// Combat actions composed over Melee.h: frame-keyed hitboxes/hurtboxes, dodge invulnerability,
// directional guard with a perfect-parry window, poise/stagger and lock-on target selection.
// Policies return outcomes; damage, stamina, health and statuses stay with the existing combat owner.
#include "engine/mechanics/Melee.h"
#include "engine/core/Archive.h"
#include "engine/core/FixedMath.h"
#include "engine/core/Hash.h"
#include "engine/fledge/InPlace.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr Real kCombatCoordLimit=Real::fromInt(100000);
inline constexpr Real kCombatSizeLimit=Real::fromInt(1000);
inline constexpr std::size_t kCombatMaxShapes=64,kCombatMaxBodies=4096;

// ---- Shapes. Positions are Fixed metres; yaw is in turns around +Y, yaw 0 faces +Z, +X is right.
enum class ShapeKind:uint8_t {Sphere,Capsule,Box};
// Sphere: centre a. Capsule: segment a..b plus radius. Box: centre a, half extents, rotated by yaw only (radius 0).
struct CombatShape {ShapeKind kind=ShapeKind::Sphere;Vec3 a{},b{},half{};Real radius{},yaw{};};
struct CombatPose {Vec3 position{};Real yaw{};};
inline Real wrapTurns(Real t){int64_t r=q16(t)%kQ16One;if(r>kQ16One/2)r-=kQ16One;else if(r<= -kQ16One/2)r+=kQ16One;return fromQ16(r);}
inline Real yawOf(Vec3 d){return fxAtan2Turns(d.x,d.z);}
inline Vec3 rotateYaw(Vec3 v,Real yaw){auto c=fxCosTurns(yaw),s=fxSinTurns(yaw);return {v.x*c+v.z*s,v.y,v.z*c-v.x*s};}
inline bool combatBounded(Vec3 p,Real m){return p.x>= -m&&p.x<=m&&p.y>= -m&&p.y<=m&&p.z>= -m&&p.z<=m;}
namespace detail {
static_assert(sizeof(CombatShape)==12*sizeof(Real)&&offsetof(CombatShape,a)==sizeof(Real)&&offsetof(CombatShape,yaw)==11*sizeof(Real)&&sizeof(CombatPose)==4*sizeof(Real));
inline std::span<const Real,12> numbers(const CombatShape& s){return fledge::inPlace<const Real,12>(s);} // the first one holds the kind
inline std::span<const Real,4> numbers(const CombatPose& p){return fledge::inPlace<const Real,4>(p.position);}
}
inline bool valid(const CombatShape& s){return fledge::soundShape<Real>(detail::numbers(s),int32_t(s.kind));}
inline bool valid(const CombatPose& p){return combatBounded(p.position,kCombatCoordLimit)&&p.yaw>= -1_fx&&p.yaw<=1_fx;}
inline CombatShape toWorld(const CombatShape& s,const CombatPose& p){
    auto w=s;fledge::placeShape<Real>(detail::numbers(s),detail::numbers(p),fledge::inPlace<Real,12>(w));return w;
}
// World-space overlap test; touching counts as overlapping. Invalid shapes never overlap.
inline bool overlaps(const CombatShape& x,const CombatShape& y){
    return fledge::shapesOverlap<Real>(detail::numbers(x),int32_t(x.kind),detail::numbers(y),int32_t(y.kind));
}

// ---- Hitboxes keyed to attack frames (age since attack start), hurtboxes per body.
struct HitboxDef {int64_t id=0;uint32_t from=0,to=0;CombatShape shape;}; // active during [from,to)
using HitboxSet=std::map<int64_t,std::vector<HitboxDef>>;              // attack id -> hitboxes by ascending id
struct Hurtbox {int64_t id=0;CombatShape shape;};
struct CombatBody {int64_t id=0,team=0;CombatPose pose;std::vector<Hurtbox> hurtboxes;}; // team 0 = unaffiliated
struct HitContact {int64_t target=0,hitbox=0,hurtbox=0;};
namespace detail {
static_assert(sizeof(Real)==8&&sizeof(Hurtbox)==8*fledge::kStruckShapeWords&&offsetof(Hurtbox,shape)==8);
static_assert(sizeof(HitboxDef)==8*fledge::kStrikingShapeWords&&offsetof(HitboxDef,from)==8&&offsetof(HitboxDef,to)==12&&offsetof(HitboxDef,shape)==16);
static_assert(offsetof(CombatBody,team)==8&&offsetof(CombatBody,pose)==16&&sizeof(CombatBody)%8==0);
// The shapes go one after another as they lie, so that Fledge reads them without taking them apart.
template<class Shape> void addShapes(std::vector<int64_t>& to,const std::vector<Shape>& from){
    const auto* first=reinterpret_cast<const int64_t*>(from.data());to.insert(to.end(),first,first+from.size()*sizeof(Shape)/8);
}
inline const fledge::StrikerRows& strikerRows(const AttackSet& defs,const HitboxSet& boxes){
    static thread_local fledge::StrikerRows r;
    blowRows(defs,r.blows);r.groups.clear();r.starts.assign(1,0);r.shapes.clear();
    for(const auto& [attack,all]:boxes){r.groups.push_back(attack);addShapes(r.shapes,all);r.starts.push_back(int32_t(r.shapes.size()/fledge::kStrikingShapeWords));}
    return r;
}
}
inline bool valid(const AttackSet& defs,const HitboxSet& boxes){return fledge::soundStrikes<Real>(detail::strikerRows(defs,boxes));}
// World shapes of the hitboxes live on this tick; empty outside the active phase.
inline std::vector<std::pair<int64_t,CombatShape>> activeHitboxes(const AttackSet& defs,const HitboxSet& boxes,const MeleeState& s,uint32_t tick,const CombatPose& pose){
    std::vector<std::pair<int64_t,CombatShape>> out;auto it=boxes.find(s.attack);
    if(it==boxes.end()||attackPhase(defs,s,tick)!=AttackPhase::Active)return out;
    auto age=tick-s.started;
    for(const auto& h:it->second)if(age>=h.from&&age<h.to)out.emplace_back(h.id,toWorld(h.shape,pose));
    return out;
}
// Overlap + self/team filter + once-per-swing bookkeeping through recordMeleeHit. Contacts are sorted by
// target ID; each names the first overlapping hitbox/hurtbox pair by ascending IDs. Invalid input -> nullopt,
// state unchanged. Feed each contact to resolveCombatContact and the existing damage owner.
inline std::optional<std::vector<HitContact>> collectMeleeHits(const AttackSet& defs,const HitboxSet& boxes,MeleeState& state,uint32_t tick,
    const CombatBody& attacker,std::span<const CombatBody> targets,bool friendlyFire=false){
    if(targets.size()>kCombatMaxBodies)return std::nullopt;
    struct Hurt {std::vector<int32_t> starts;std::vector<int64_t> shapes;std::vector<int32_t> found;};
    static thread_local Hurt hurt;auto& [starts,shapes,found]=hurt;
    starts.assign(1,0);shapes.clear();
    for(const auto& t:targets){detail::addShapes(shapes,t.hurtboxes);starts.push_back(int32_t(shapes.size()/fledge::kStruckShapeWords));}
    const auto& striker=detail::strikerRows(defs,boxes);
    fledge::strikeBodies<Real>(striker,{state.attack,int64_t(tick)-int64_t(state.started),&attacker,attacker.hurtboxes.data(),attacker.hurtboxes.size(),
        targets.data(),sizeof(CombatBody)/8,targets.size(),starts,shapes,state.hitTargets,friendlyFire},found);
    if(found.size()==1)return std::nullopt;
    std::vector<HitContact> out;out.reserve(found.size()/3);
    for(std::size_t i=0;i+2<found.size();i+=3){
        const auto id=targets[std::size_t(found[i])].id;
        out.push_back({id,striker.shapes[std::size_t(found[i+1])*fledge::kStrikingShapeWords],shapes[std::size_t(found[i+2])*fledge::kStruckShapeWords]});
        state.hitTargets.insert(state.hitTargets.begin()+fledge::risingSlot(state.hitTargets,id),id);
    }
    return out;
}

// ---- Dodge: invulnerability window [invulnFrom,invulnTo) relative to start; cooldown counts from the dodge end.
struct DodgeConfig {uint32_t duration=12,invulnFrom=2,invulnTo=8,cooldown=20;};
struct DodgeState {uint32_t started=0,readyAt=0,lastTick=0;bool dodged=false,initialized=false;};
inline bool valid(const DodgeConfig& c){return c.duration>0&&c.duration<=3600&&c.invulnFrom<=c.invulnTo&&c.invulnTo<=c.duration&&c.cooldown<=36000;}
inline bool dodging(const DodgeConfig& c,const DodgeState& s,uint32_t tick){return s.dodged&&tick>=s.started&&tick-s.started<c.duration;}
inline bool dodgeInvulnerable(const DodgeConfig& c,const DodgeState& s,uint32_t tick){
    if(!s.dodged||tick<s.started)return false;
    auto age=tick-s.started;return age>=c.invulnFrom&&age<c.invulnTo;
}
// nullopt: invalid config or repeated/backwards tick. true: a dodge started this tick. Authorization
// (stamina, stagger, attack phase) runs only when a start is possible; spend atomically inside it.
template<class Authorize>
std::optional<bool> stepDodge(const DodgeConfig& c,DodgeState& s,uint32_t tick,bool requested,Authorize authorize){
    auto run=[&](int32_t asked){
        return fledge::dodge(fledge::inPlace<const uint32_t,4>(c.duration),fledge::inPlace<uint32_t,3>(s.started),fledge::inPlace<uint8_t,2>(s.dodged),tick,requested,asked);
    };
    auto done=run(0);
    if(done==fledge::kCombatAsks){const bool allowed=authorize();done=run(allowed?1:2);}
    if(done<0)return std::nullopt;
    return done==1;
}

// ---- Guard: directional block arc (half angle in turns) and a perfect-parry window opened by raising the guard.
// A re-raise sooner than rearmTicks after the previous raise blocks but cannot parry (no parry spam).
struct GuardConfig {Real halfArc=Real::fromRatio(1,8);uint32_t parryTicks=6,rearmTicks=20;};
struct GuardState {uint32_t raisedAt=0,lastTick=0;bool raised=false,parryArmed=false,everRaised=false,initialized=false;};
inline bool valid(const GuardConfig& c){return c.halfArc>=Real{}&&c.halfArc<=Real::fromRatio(1,2)&&c.parryTicks<=3600&&c.rearmTicks<=36000;}
inline bool stepGuard(const GuardConfig& c,GuardState& s,uint32_t tick,bool held){
    return fledge::stepGuard(c.halfArc,fledge::inPlace<const uint32_t,2>(c.parryTicks),fledge::inPlace<uint32_t,2>(s.raisedAt),fledge::inPlace<uint8_t,4>(s.raised),tick,held);
}
inline bool insideGuardArc(const GuardConfig& c,const CombatPose& defender,Vec3 attacker){
    const auto d=attacker-defender.position;return fledge::guardCovers(c.halfArc,d.x,d.z,defender.yaw);
}
inline bool parryActive(const GuardConfig& c,const GuardState& s,uint32_t tick){return s.raised&&s.parryArmed&&tick>=s.raisedAt&&tick-s.raisedAt<c.parryTicks;}
// Step dodge/guard for this tick first. Priority (from Melee.h): invulnerable > parry > block > hit.
inline MeleeContact resolveCombatContact(const DodgeConfig& dc,const DodgeState& ds,const GuardConfig& gc,const GuardState& gs,
    const CombatPose& defender,Vec3 attackerPosition,uint32_t tick,bool unblockable=false){
    bool inside=!unblockable&&gs.raised&&insideGuardArc(gc,defender,attackerPosition);
    return resolveMeleeContact(dodgeInvulnerable(dc,ds,tick),parryActive(gc,gs,tick),gs.raised,inside);
}

// ---- Poise (integer milli-units): hits/blocks drain poise, reaching zero breaks it (long stagger), then it refills.
struct PoiseConfig {int64_t maximum=100000,recoveryPerTick=1000,blockScaleMilli=500;uint32_t recoveryDelay=30,hitStunTicks=8,blockStunTicks=4,breakStunTicks=45,parryStunTicks=40;};
struct PoiseState {int64_t poise=0;uint32_t lastDamage=0,stunUntil=0,lastTick=0;bool broken=false,damaged=false,initialized=false;};
struct PoiseResult {int64_t poiseDamage=0;bool broke=false;uint32_t stunUntil=0;};
inline bool valid(const PoiseConfig& c){
    return c.maximum>0&&c.maximum<=1000000000&&c.recoveryPerTick>=0&&c.recoveryPerTick<=1000000000&&c.blockScaleMilli>=0&&c.blockScaleMilli<=1000
        &&c.recoveryDelay<=36000&&c.hitStunTicks<=3600&&c.blockStunTicks<=3600&&c.breakStunTicks<=3600&&c.parryStunTicks<=3600;
}
inline bool staggered(const PoiseState& s,uint32_t tick){return tick<s.stunUntil;}
namespace detail {
inline fledge::PoiseRows poiseRows(const PoiseConfig& c,PoiseState& s){
    return {fledge::inPlace<const int64_t,3>(c.maximum),fledge::inPlace<const uint32_t,5>(c.recoveryDelay),fledge::inPlace<int64_t,1>(s.poise),fledge::inPlace<uint32_t,3>(s.lastDamage),fledge::inPlace<uint8_t,3>(s.broken)};
}
}
// Once per tick before contacts; recovery is exact regardless of how many ticks were skipped.
inline bool stepPoise(const PoiseConfig& c,PoiseState& s,uint32_t tick){return fledge::steadyPoise(detail::poiseRows(c,s),tick);}
// Apply one resolved contact to the defender on the tick stepPoise ran. Parried/Evaded deal no poise damage;
// apply the parry stagger to the attacker with applyParryStagger. damage is the owner's poise damage (milli).
inline std::optional<PoiseResult> applyPoiseHit(const PoiseConfig& c,PoiseState& s,uint32_t tick,int64_t damage,MeleeContact contact){
    const auto done=fledge::shakePoise(detail::poiseRows(c,s),tick,damage,int32_t(contact));if(done<0)return std::nullopt;
    return PoiseResult{done/2,(done&1)!=0,s.stunUntil};
}
inline bool applyParryStagger(const PoiseConfig& c,PoiseState& attacker,uint32_t tick){return fledge::parryStun(detail::poiseRows(c,attacker),tick);}
// Stagger interrupts the current swing and its buffered follow-up; hit bookkeeping restarts with the next attack.
inline void interruptMelee(MeleeState& s){s.attack=0;s.queued=0;s.hitTargets.clear();}

// ---- Lock-on: score = distance/range*distanceWeight + |angle|/halfAngle*angleWeight (lower wins, then smaller ID).
struct LockOnConfig {Real range=15_fx,breakRange=20_fx,halfAngle=Real::fromRatio(1,4);int64_t distanceWeight=1000,angleWeight=1000;};
struct LockCandidate {int64_t id=0;Vec3 position{};bool targetable=true;}; // targetable = visibility/alive from the owner
struct LockOnState {int64_t target=0;uint32_t lastTick=0;bool initialized=false;};
struct LockCommand {bool toggle=false;int switchDirection=0;}; // -1 left, +1 right
struct LockOnResult {int64_t target=0;bool changed=false,broken=false;};
inline bool valid(const LockOnConfig& c){
    return c.range>Real{}&&c.range<=c.breakRange&&c.breakRange<=kCombatCoordLimit&&c.halfAngle>Real{}&&c.halfAngle<=Real::fromRatio(1,2)
        &&c.distanceWeight>=0&&c.distanceWeight<=1000000&&c.angleWeight>=0&&c.angleWeight<=1000000;
}
namespace detail {
static_assert(sizeof(LockCandidate)==40&&offsetof(LockCandidate,position)==8&&offsetof(LockCandidate,targetable)==32);
inline fledge::LockRows<Real> lockRows(const LockOnConfig& c,const CombatPose& viewer,std::span<const LockCandidate> candidates){
    return {fledge::inPlace<const Real,3>(c.range),fledge::inPlace<const int64_t,2>(c.distanceWeight),numbers(viewer),candidates.data(),candidates.size()};
}
}
inline std::optional<Real> lockScore(const LockOnConfig& c,const CombatPose& viewer,const LockCandidate& x){
    const auto s=fledge::lockScore(detail::lockRows(c,viewer,{&x,1}));if(s<Real{})return std::nullopt;return s;
}
inline int64_t selectLockTarget(const LockOnConfig& c,const CombatPose& viewer,std::span<const LockCandidate> candidates){return fledge::bestTarget(detail::lockRows(c,viewer,candidates));}
// Once per tick. Break: target missing, untargetable or beyond breakRange. Toggle releases a held target or
// acquires the best one. Switch picks the nearest angular neighbour on that side among scorable candidates
// (no wrap-around), tie-broken by distance then ID; with no neighbour the lock is kept.
inline std::optional<LockOnResult> stepLockOn(const LockOnConfig& c,LockOnState& s,uint32_t tick,const CombatPose& viewer,
    std::span<const LockCandidate> candidates,LockCommand cmd){
    if(candidates.size()>kCombatMaxBodies)return std::nullopt;
    const auto done=fledge::holdTarget(detail::lockRows(c,viewer,candidates),fledge::inPlace<int64_t,1>(s.target),fledge::inPlace<uint32_t,1>(s.lastTick),fledge::inPlace<uint8_t,1>(s.initialized),tick,cmd.toggle,cmd.switchDirection);
    if(done<0)return std::nullopt;
    return LockOnResult{s.target,(done&1)!=0,(done&2)!=0};
}

// ---- Persistence (records for mechanics::save/load in Persistence.h; kinds 32..36 are reserved for combat-actions).
struct CombatActorState {DodgeState dodge;GuardState guard;PoiseState poise;LockOnState lock;};
inline void io(Archive& a,DodgeState& s){a(s.started,s.readyAt,s.lastTick,s.dodged,s.initialized);}
inline void io(Archive& a,GuardState& s){a(s.raisedAt,s.lastTick,s.raised,s.parryArmed,s.everRaised,s.initialized);}
inline void io(Archive& a,PoiseState& s){a(s.poise,s.lastDamage,s.stunUntil,s.lastTick,s.broken,s.damaged,s.initialized);}
inline void io(Archive& a,LockOnState& s){a(s.target,s.lastTick,s.initialized);}
inline void io(Archive& a,CombatActorState& s){a(s.dodge,s.guard,s.poise,s.lock);}
inline bool valid(const DodgeState& s){return s.initialized?(!s.dodged||(s.started<=s.lastTick&&s.readyAt>=s.started)):(!s.dodged&&s.lastTick==0);}
inline bool valid(const GuardState& s){return (s.initialized||(!s.raised&&!s.everRaised&&s.lastTick==0))&&(!s.raised||s.everRaised)&&(!s.everRaised||s.raisedAt<=s.lastTick)&&(!s.parryArmed||s.everRaised);}
inline bool valid(const PoiseState& s){return s.poise>=0&&s.poise<=1000000000&&(!s.broken||s.poise==0)&&(!s.damaged||s.lastDamage<=s.lastTick)&&(s.initialized||(s.poise==0&&!s.broken&&!s.damaged&&s.lastTick==0));}
inline bool valid(const LockOnState& s){return s.target>=0&&(s.initialized||(s.target==0&&s.lastTick==0));}
inline bool valid(const CombatActorState& s){return valid(s.dodge)&&valid(s.guard)&&valid(s.poise)&&valid(s.lock);}
inline uint16_t stateKind(const CombatActorState&){return 32;}
inline uint16_t stateKind(const DodgeState&){return 33;}
inline uint16_t stateKind(const GuardState&){return 34;}
inline uint16_t stateKind(const PoiseState&){return 35;}
inline uint16_t stateKind(const LockOnState&){return 36;}
// Feed the canonical record bytes into the simulation checksum (e.g. GameCore/NativeState hashing).
template<class State> requires requires(Archive& a,State& s){stateKind(s);io(a,s);}
void hashCombatState(Hasher& h,const State& s){std::string bytes;Archive a(&bytes);auto copy=s;uint16_t kind=stateKind(copy);a(kind,copy);h.str(bytes);}
template<class State> requires requires(Archive& a,State& s){stateKind(s);io(a,s);}
uint64_t combatHash(const State& s){Hasher h;hashCombatState(h,s);return h.value();}
}

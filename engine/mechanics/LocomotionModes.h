#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/mechanics/Locomotion.h"
#include "engine/gameplay/Configuration.h"
#include "engine/core/Archive.h"
#include "engine/core/Hash.h"
#include <cstdint>
#include <array>
#include <cstddef>
#include <optional>
#include <string>
// Deterministic locomotion mode machine: Ground/Air (stepMotion + slopes), Ledge, Ladder, Swim,
// Climb, timed Mantle/Vault and (0.3.0) Dash, WallSlide, WallRun, Grapple and one-way drop-through. The collision owner reports the environment every tick and moves
// the body with the returned velocity; this policy never queries physics or writes positions.
namespace nemi::lib::mechanics {
enum class LocomotionMode:uint8_t{Ground,Air,Ledge,Ladder,Swim,Climb,Mantle,Dash,WallSlide,WallRun,Grapple,Glide};
enum class MantleKind:uint8_t{None,Mantle,Vault,LedgeClimb,LadderExit};
// Event bits reported in LocomotionResult::events for the tick that caused them (64-bit since 0.3.0).
enum LocomotionEvent:uint64_t{
    LocoJumped=1u<<0,LocoLanded=1u<<1,LocoSlideStart=1u<<2,LocoSlideEnd=1u<<3,
    LocoLedgeGrab=1u<<4,LocoLedgeClimb=1u<<5,LocoLedgeRelease=1u<<6,
    LocoLadderAttach=1u<<7,LocoLadderExitTop=1u<<8,LocoLadderExitBottom=1u<<9,LocoLadderDetach=1u<<10,
    LocoWaterEnter=1u<<11,LocoWaterExit=1u<<12,LocoSurfaced=1u<<13,LocoDived=1u<<14,
    LocoClimbStart=1u<<15,LocoClimbEnd=1u<<16,LocoStaminaDepleted=1u<<17,LocoWallJump=1u<<18,
    LocoMantleStart=1u<<19,LocoVaultStart=1u<<20,LocoMantleEnd=1u<<21,LocoMantleAbort=1u<<22,
    LocoDashStart=1u<<23,LocoDashEnd=1u<<24,LocoWallSlideStart=1u<<25,LocoWallSlideEnd=1u<<26,
    LocoWallRunStart=1u<<27,LocoWallRunEnd=1u<<28,LocoGrappleAttach=1u<<29,LocoGrappleRelease=1u<<30,
    LocoDropThrough=1u<<31,LocoGlideStart=1ull<<32,LocoGlideEnd=1ull<<33
};
// Numbers, ticks, yes or no, strength: locomotion.fdg reads each part as a list, so keep the order.
struct LocomotionModeConfig {
    MotionConfig motion{};
    Real maxSlope=Real::fromRatio(45000,360000); // turns; steeper ground slides
    Real slideAcceleration=15_fx,slideSpeed=12_fx;
    Real ledgeMinHeight=Real::fromRatio(1200,1000),ledgeMaxHeight=Real::fromRatio(2200,1000),shimmySpeed=Real::fromRatio(1500,1000),ledgeClimbDepth=Real::fromRatio(500,1000);
    Real ladderSpeed=3_fx,ladderExitRise=1_fx,ladderExitDepth=Real::fromRatio(600,1000),ladderJumpPush=3_fx;
    Real swimExitDepth=1_fx,swimEnterDepth=Real::fromRatio(1200,1000),floatDepth=Real::fromRatio(1400,1000),diveDepth=Real::fromRatio(1800,1000);
    Real swimSpeed=Real::fromRatio(3500,1000),swimVerticalSpeed=Real::fromRatio(2500,1000),swimAcceleration=10_fx,buoyancy=4_fx,waterJumpSpeed=5_fx;
    Real climbSpeed=2_fx,wallJumpPush=4_fx;
    Real mantleMinHeight=Real::fromRatio(300,1000),vaultMaxHeight=1_fx,mantleMaxHeight=Real::fromRatio(1500,1000),vaultMinSpeed=4_fx;
    // 0.3.0 moves. Each needs its own input edge or environment report, so existing callers are unchanged.
    Real dashSpeed=14_fx,dashEndSpeed=6_fx,wallSlideSpeed=Real::fromRatio(2500,1000);
    Real wallRunSpeed=8_fx,wallRunMinSpeed=4_fx,wallRunGravityScale=Real::fromRatio(250,1000);
    Real grappleMaxLength=30_fx,grappleSpeed=18_fx,grappleArrive=1_fx,grappleReelSpeed=4_fx;
    Real glideFallSpeed=Real::fromRatio(1500,1000),glideForwardSpeed=8_fx;
    uint32_t ledgeClimbTicks=24,ledgeRegrabTicks=12,ladderExitTicks=16,vaultTicks=14,mantleTicks=30;
    uint32_t dashTicks=10,dashCooldownTicks=30,airDashes=1,wallRunTicks=90,wallRunCooldownTicks=12,grappleTicks=300,oneWayDropTicks=12;
    uint32_t wallReattachTicks=12;   // the same wall (env.wallId) cannot be run or slid right after jumping off it
    bool autoLedgeGrab=true,climbEnabled=true,dashEnabled=true,wallSlideEnabled=true,wallRunEnabled=true,grappleEnabled=true,grappleSwing=false,glideEnabled=true;
    int64_t staminaMax=300,staminaDrain=1,staminaRegen=2; // staminaMax 0 = unlimited
};
// Environment queries answered by the collision owner for the current tick. Normals point from the
// surface toward the character; wall normals only use their horizontal part. waterDepth is the
// immersion of the feet below the water surface (0 = dry). Heights are relative to the feet.
// The numbers come first: locomotion.fdg reads them as a list, so keep their order.
struct LocomotionEnvironment {
    Vec3 groundNormal{Real{},1_fx,Real{}},ledgeNormal{},ladderNormal{},wallNormal{},obstacleNormal{};
    Vec3 contactNormal{};                        // any wall touching the body's side (wall slide/run), climbable or not
    Vec3 grappleOffset{};                        // anchor minus body position: the aimed hit on grapplePressed, the attached point after
    Real ledgeHeight{},obstacleHeight{},obstacleDepth{},waterDepth{};
    int64_t wallId=0;                            // identity (0 = unknown) of the contact wall
    bool grounded=false,ceiling=false,ledge=false,ladder=false,ladderTop=false,ladderBottom=false,climbable=false,obstacle=false,wallContact=false;
    bool wallRunnable=true;                      // surface tag of the contact wall (false: slide only)
    bool groundOneWay=false;                     // the ground under the feet is a one-way platform (drop-through allowed)
    bool grappleAnchor=false;
};
// wish: x/z plane like MotionInput (wish.x also shimmies along cross(up,normal) on ledges/walls).
// vertical: up/down in [-1,1] for ladders, walls, ledges and swimming. Pressed flags are edges.
// facing: horizontal look direction used by a dash without wish input (zero = no dash then).
struct LocomotionInput {Vec2 wish{};Real vertical{};bool jumpPressed=false,grabPressed=false,dropPressed=false;LocomotionEnvironment env{};
    bool dashPressed=false,grapplePressed=false,grappleReleased=false;Vec2 facing{};
    bool jumpHeld=false;};   // level: glide while held and falling
// locomotion.fdg reads the numbers, the ticks and the marks as lists, so keep their order. Saves have their own (io below).
struct LocomotionState {
    MotionState motion{}; // owns the single velocity and the ground/air jump bookkeeping
    Vec3 mantleRise{},mantleForward{},dashDirection{};Real ropeLength{};
    uint32_t lastTick=0,modeTick=0,releaseTick=0,mantleRiseTicks=0,mantleTicks=0;
    uint32_t dashTick=0,dashReadyTick=0,airDashesUsed=0,wallRunTick=0,wallRunReadyTick=0,grappleTick=0,dropTick=0;
    uint32_t wallBlockedUntil=0;   // UINT32_MAX = until grounded (a timed-out run)
    LocomotionMode mode=LocomotionMode::Ground;MantleKind mantle=MantleKind::None;
    bool initialized=false,sliding=false,submerged=false,released=false,dropping=false;
    int64_t stamina=0,lastWall=0;
};
// ignoreOneWay: the owner's collision must not stand the body on one-way platforms this tick (drop-through).
struct LocomotionResult {Vec3 velocity{};LocomotionMode mode=LocomotionMode::Ground;uint64_t events=0;bool jumped=false,sliding=false,ignoreOneWay=false;};
// Owner-side one-way platform test for the collision sweep: the top supports the body only when the
// feet were at or above it on the previous tick, the body is not rising and drop-through is not active.
inline bool oneWaySupports(Real top,Real previousFeet,Real feet,Real velocityY,bool ignoreOneWay,Real tolerance=Real::fromRatio(1,100)){
    return !ignoreOneWay&&velocityY<=Real{}&&previousFeet>=top-tolerance&&feet<=top+tolerance;
}

namespace locomotionDetail {
using motionDetail::list;
static_assert(offsetof(LocomotionModeConfig,ledgeClimbTicks)-offsetof(LocomotionModeConfig,maxSlope)==38*sizeof(Real)&&offsetof(LocomotionModeConfig,autoLedgeGrab)-offsetof(LocomotionModeConfig,ledgeClimbTicks)==13*4
    &&offsetof(LocomotionState,lastTick)-offsetof(LocomotionState,mantleRise)==10*sizeof(Real)&&offsetof(LocomotionState,mode)-offsetof(LocomotionState,lastTick)==13*4
    &&offsetof(LocomotionEnvironment,wallId)==25*sizeof(Real));
inline fledge::LocomotionRules<Real> rules(const LocomotionModeConfig& c){
    return {motionDetail::rules(c.motion),list<const Real,38>(c.maxSlope),list<const uint32_t,13>(c.ledgeClimbTicks),list<const uint8_t,8>(c.autoLedgeGrab),list<const int64_t,3>(c.staminaMax)};
}
inline fledge::LocomotionBody<Real> body(LocomotionState& s){
    return {motionDetail::body(s.motion),list<Real,10>(s.mantleRise),list<uint32_t,13>(s.lastTick),list<uint8_t,7>(s.mode),list<int64_t,2>(s.stamina)};
}
}
inline std::string locomotionModeError(const LocomotionModeConfig& c){return fledge::locomotionWrong(locomotionDetail::rules(c));}
inline bool valid(const LocomotionModeConfig& c){return locomotionModeError(c).empty();}
// Ground/air core from the generated `locomotion` settings section (milli-units, ticks).
inline MotionConfig motionConfig(const gameplay::GameplaySettings& s){const auto& p=s.locomotion;return {Real::fromRatio(p.groundSpeedMilli,1000),Real::fromRatio(p.airSpeedMilli,1000),Real::fromRatio(p.accelerationMilli,1000),Real::fromRatio(p.brakingMilli,1000),Real::fromRatio(p.gravityMilli,1000),Real::fromRatio(p.jumpSpeedMilli,1000),uint32_t(p.coyoteTicks),uint32_t(p.bufferTicks),uint32_t(p.maxJumps)};}
inline LocomotionModeConfig locomotionModeConfig(const gameplay::GameplaySettings& s){
    const auto& p=s.locomotion;auto m=[](int64_t v){return Real::fromRatio(v,1000);};LocomotionModeConfig c;
    c.motion=motionConfig(s);c.maxSlope=Real::fromRatio(p.maxSlopeMilliDegrees,360000);c.slideAcceleration=m(p.slideAccelerationMilli);c.slideSpeed=m(p.slideSpeedMilli);
    c.ledgeMinHeight=m(p.ledgeMinHeightMilli);c.ledgeMaxHeight=m(p.ledgeMaxHeightMilli);c.shimmySpeed=m(p.ledgeShimmySpeedMilli);c.ledgeClimbDepth=m(p.ledgeClimbDepthMilli);
    c.ledgeClimbTicks=uint32_t(p.ledgeClimbTicks);c.ledgeRegrabTicks=uint32_t(p.ledgeRegrabTicks);c.autoLedgeGrab=p.autoLedgeGrab;
    c.ladderSpeed=m(p.ladderSpeedMilli);c.ladderExitRise=m(p.ladderExitRiseMilli);c.ladderExitDepth=m(p.ladderExitDepthMilli);c.ladderJumpPush=m(p.ladderJumpPushMilli);c.ladderExitTicks=uint32_t(p.ladderExitTicks);
    c.swimExitDepth=m(p.swimExitDepthMilli);c.swimEnterDepth=m(p.swimEnterDepthMilli);c.floatDepth=m(p.swimFloatDepthMilli);c.diveDepth=m(p.swimDiveDepthMilli);
    c.swimSpeed=m(p.swimSpeedMilli);c.swimVerticalSpeed=m(p.swimVerticalSpeedMilli);c.swimAcceleration=m(p.swimAccelerationMilli);c.buoyancy=m(p.buoyancyMilli);c.waterJumpSpeed=m(p.waterJumpSpeedMilli);
    c.climbEnabled=p.climbEnabled;c.climbSpeed=m(p.climbSpeedMilli);c.wallJumpPush=m(p.wallJumpPushMilli);c.staminaMax=p.climbStamina;c.staminaDrain=p.climbStaminaDrain;c.staminaRegen=p.climbStaminaRegen;
    c.mantleMinHeight=m(p.mantleMinHeightMilli);c.vaultMaxHeight=m(p.vaultMaxHeightMilli);c.mantleMaxHeight=m(p.mantleMaxHeightMilli);c.vaultMinSpeed=m(p.vaultMinSpeedMilli);
    c.vaultTicks=uint32_t(p.vaultTicks);c.mantleTicks=uint32_t(p.mantleTicks);
    c.dashEnabled=p.dashEnabled;c.dashSpeed=m(p.dashSpeedMilli);c.dashEndSpeed=m(p.dashEndSpeedMilli);c.dashTicks=uint32_t(p.dashTicks);c.dashCooldownTicks=uint32_t(p.dashCooldownTicks);c.airDashes=uint32_t(p.airDashes);
    c.wallSlideEnabled=p.wallSlideEnabled;c.wallSlideSpeed=m(p.wallSlideSpeedMilli);
    c.wallRunEnabled=p.wallRunEnabled;c.wallRunSpeed=m(p.wallRunSpeedMilli);c.wallRunMinSpeed=m(p.wallRunMinSpeedMilli);c.wallRunGravityScale=m(p.wallRunGravityScaleMilli);c.wallRunTicks=uint32_t(p.wallRunTicks);c.wallRunCooldownTicks=uint32_t(p.wallRunCooldownTicks);
    c.grappleEnabled=p.grappleEnabled;c.grappleSwing=p.grappleSwing;c.grappleMaxLength=m(p.grappleMaxLengthMilli);c.grappleSpeed=m(p.grappleSpeedMilli);c.grappleArrive=m(p.grappleArriveMilli);c.grappleReelSpeed=m(p.grappleReelSpeedMilli);c.grappleTicks=uint32_t(p.grappleTicks);
    c.oneWayDropTicks=uint32_t(p.oneWayDropTicks);c.wallReattachTicks=uint32_t(p.wallReattachTicks);
    c.glideEnabled=p.glideEnabled;c.glideFallSpeed=m(p.glideFallSpeedMilli);c.glideForwardSpeed=m(p.glideForwardSpeedMilli);return c;
}
// Bind the immutable configuration identity in the save envelope next to the state record.
inline uint64_t locomotionConfigHash(const LocomotionModeConfig& c){
    Hasher h;const auto& m=c.motion;
    for(auto v:{m.groundSpeed,m.airSpeed,m.acceleration,m.braking,m.gravity,m.jumpSpeed,c.maxSlope,c.slideAcceleration,c.slideSpeed,c.ledgeMinHeight,c.ledgeMaxHeight,c.shimmySpeed,c.ledgeClimbDepth,
        c.ladderSpeed,c.ladderExitRise,c.ladderExitDepth,c.ladderJumpPush,c.swimExitDepth,c.swimEnterDepth,c.floatDepth,c.diveDepth,c.swimSpeed,c.swimVerticalSpeed,c.swimAcceleration,c.buoyancy,
        c.waterJumpSpeed,c.climbSpeed,c.wallJumpPush,c.mantleMinHeight,c.vaultMaxHeight,c.mantleMaxHeight,c.vaultMinSpeed})h.fx(v);
    for(auto t:{m.coyoteTicks,m.bufferTicks,m.maxJumps,c.ledgeClimbTicks,c.ledgeRegrabTicks,c.ladderExitTicks,c.vaultTicks,c.mantleTicks})h.u32(t);
    for(auto v:{c.staminaMax,c.staminaDrain,c.staminaRegen})h.i64(v);
    for(bool b:{c.autoLedgeGrab,c.climbEnabled})h.u32(b);
    // 0.3.0 moves join the hash only when they differ from the defaults, so 0.2.0 configurations keep
    // their identity and existing save envelopes still match.
    const LocomotionModeConfig d;
    const bool moves=c.dashEnabled!=d.dashEnabled||c.dashSpeed!=d.dashSpeed||c.dashEndSpeed!=d.dashEndSpeed||c.dashTicks!=d.dashTicks||c.dashCooldownTicks!=d.dashCooldownTicks||c.airDashes!=d.airDashes
        ||c.wallSlideEnabled!=d.wallSlideEnabled||c.wallSlideSpeed!=d.wallSlideSpeed||c.wallRunEnabled!=d.wallRunEnabled||c.wallRunSpeed!=d.wallRunSpeed||c.wallRunMinSpeed!=d.wallRunMinSpeed
        ||c.wallRunGravityScale!=d.wallRunGravityScale||c.wallRunTicks!=d.wallRunTicks||c.wallRunCooldownTicks!=d.wallRunCooldownTicks||c.grappleEnabled!=d.grappleEnabled||c.grappleSwing!=d.grappleSwing
        ||c.grappleMaxLength!=d.grappleMaxLength||c.grappleSpeed!=d.grappleSpeed||c.grappleArrive!=d.grappleArrive||c.grappleReelSpeed!=d.grappleReelSpeed||c.grappleTicks!=d.grappleTicks||c.oneWayDropTicks!=d.oneWayDropTicks
        ||c.wallReattachTicks!=d.wallReattachTicks||c.glideEnabled!=d.glideEnabled||c.glideFallSpeed!=d.glideFallSpeed||c.glideForwardSpeed!=d.glideForwardSpeed;
    if(moves){
        h.u32(0x30u);
        for(auto v:{c.dashSpeed,c.dashEndSpeed,c.wallSlideSpeed,c.wallRunSpeed,c.wallRunMinSpeed,c.wallRunGravityScale,c.grappleMaxLength,c.grappleSpeed,c.grappleArrive,c.grappleReelSpeed})h.fx(v);
        for(auto t:{c.dashTicks,c.dashCooldownTicks,c.airDashes,c.wallRunTicks,c.wallRunCooldownTicks,c.grappleTicks,c.oneWayDropTicks})h.u32(t);
        for(bool b:{c.dashEnabled,c.wallSlideEnabled,c.wallRunEnabled,c.grappleEnabled,c.grappleSwing})h.u32(b);
        h.u32(c.wallReattachTicks);h.u32(c.glideEnabled);h.fx(c.glideFallSpeed);h.fx(c.glideForwardSpeed);
    }
    return h.value();
}

// Persistence: mechanics::save/load from Persistence.h find these overloads by argument lookup.
namespace locomotionDetail {
inline void ioLegacy(Archive& a,LocomotionState& s){ // the 0.2.0 layout, state kind 20
    auto& m=s.motion;a(m.velocity,m.lastTick,m.lastGround,m.jumpTick,m.jumps,m.initialized,m.hasGround,m.buffered);
    a(s.mode,s.mantle,s.lastTick,s.modeTick,s.releaseTick,s.mantleRiseTicks,s.mantleTicks,s.mantleRise,s.mantleForward,s.stamina,s.initialized,s.sliding,s.submerged,s.released);
}
}
inline void io(Archive& a,LocomotionState& s){ // state kind 21 = kind 20 + the 0.3.0 move fields
    locomotionDetail::ioLegacy(a,s);
    a(s.dashDirection,s.dashTick,s.dashReadyTick,s.airDashesUsed,s.wallRunTick,s.wallRunReadyTick,s.grappleTick,s.dropTick,s.ropeLength,s.dropping,s.lastWall,s.wallBlockedUntil);
}
inline uint16_t stateKind(const LocomotionState&){return 21;}
inline bool valid(const LocomotionState& s){return fledge::soundLocomotion(locomotionDetail::body(const_cast<LocomotionState&>(s)));} // only reads
// Loads kind 21 records and the 0.2.0 kind 20 records (move fields start at zero). Preferred over the
// generic mechanics::load template; canonical bytes are required for both layouts.
inline bool load(const std::string& bytes,LocomotionState& state){
    if(bytes.size()>1024*1024)return false;
    Archive a(bytes);uint32_t version=0;uint16_t kind=0;LocomotionState copy;a(version,kind);
    if(version!=1||(kind!=20&&kind!=21))return false;
    if(kind==21)io(a,copy);else locomotionDetail::ioLegacy(a,copy);
    if(!a.ok()||a.remaining()||!valid(copy))return false;
    std::string canonical;Archive w(&canonical);uint32_t v=1;w(v,kind);
    if(kind==21)io(w,copy);else locomotionDetail::ioLegacy(w,copy);
    if(canonical!=bytes)return false;
    state=std::move(copy);return true;
}
inline void hashLocomotion(Hasher& h,const LocomotionState& s){
    const auto& m=s.motion;h.v3(m.velocity);for(auto t:{m.lastTick,m.lastGround,m.jumpTick,m.jumps,s.lastTick,s.modeTick,s.releaseTick,s.mantleRiseTicks,s.mantleTicks})h.u32(t);
    h.u32(uint32_t(m.initialized)|uint32_t(m.hasGround)<<1|uint32_t(m.buffered)<<2|uint32_t(s.initialized)<<3|uint32_t(s.sliding)<<4|uint32_t(s.submerged)<<5|uint32_t(s.released)<<6);
    h.u32(uint32_t(s.mode)|uint32_t(s.mantle)<<8);h.v3(s.mantleRise);h.v3(s.mantleForward);h.i64(s.stamina);
    // 0.3.0 fields join only once used, so 0.2.0 trajectories keep their checksums.
    if(s.dashDirection!=Vec3{}||s.dashTick||s.dashReadyTick||s.airDashesUsed||s.wallRunTick||s.wallRunReadyTick||s.grappleTick||s.dropTick||s.ropeLength!=Real{}||s.dropping||s.lastWall||s.wallBlockedUntil){
        h.u32(0x30u);h.v3(s.dashDirection);for(auto t:{s.dashTick,s.dashReadyTick,s.airDashesUsed,s.wallRunTick,s.wallRunReadyTick,s.grappleTick,s.dropTick})h.u32(t);h.fx(s.ropeLength);h.u32(s.dropping);
        h.i64(s.lastWall);h.u32(s.wallBlockedUntil);
    }
}
inline uint64_t locomotionHash(const LocomotionState& s){Hasher h;hashLocomotion(h,s);return h.value();}

// Steps one controller once per simulation tick. Returns nullopt (state unchanged) for invalid
// config/state/input, dt outside (0,1] or a repeated/backwards tick. spend(cost) is the optional
// stamina hook: when supplied, climbing asks the owner's stamina pool instead of state.stamina.
template<class Spend>
std::optional<LocomotionResult> stepLocomotion(const LocomotionModeConfig& c,LocomotionState& state,const LocomotionInput& in,uint32_t tick,Real dt,Spend&& spend,bool externalStamina){
    auto s=state;const auto& e=in.env;
    const std::array<Real,5> wish{in.wish.x,in.wish.y,in.vertical,in.facing.x,in.facing.y};
    int32_t flags=0,bit=1;
    for(bool b:{in.jumpPressed,in.grabPressed,in.dropPressed,in.dashPressed,in.grapplePressed,in.grappleReleased,in.jumpHeld,e.grounded,e.ceiling,e.ledge,e.ladder,e.ladderTop,e.ladderBottom,
        e.climbable,e.obstacle,e.wallContact,e.wallRunnable,e.groundOneWay,e.grappleAnchor}){flags|=b?bit:0;bit<<=1;}
    const auto rules=locomotionDetail::rules(c);const fledge::LocomotionGiven<Real> given{wish,locomotionDetail::list<const Real,25>(e.groundNormal),flags,e.wallId};
    int64_t told=fledge::stepLocomotion(rules,locomotionDetail::body(s),given,tick,dt,externalStamina?1:0);
    if(told==fledge::kLocomotionAsks){s=state;told=fledge::stepLocomotion(rules,locomotionDetail::body(s),given,tick,dt,spend(c.staminaDrain)?2:3);}
    if(told<0)return {};
    state=s;
    return LocomotionResult{s.motion.velocity,s.mode,uint64_t(told)&uint64_t(fledge::kLocomotionJumped-1),(told&fledge::kLocomotionJumped)!=0,s.sliding,(told&fledge::kLocomotionThrough)!=0};
}
inline std::optional<LocomotionResult> stepLocomotion(const LocomotionModeConfig& c,LocomotionState& state,const LocomotionInput& in,uint32_t tick,Real dt){
    return stepLocomotion(c,state,in,tick,dt,[](int64_t){return true;},false);
}
// Owner-managed stamina: spend(cost) must atomically debit the owner's pool and return false when empty.
template<class Spend> std::optional<LocomotionResult> stepLocomotionWithStamina(const LocomotionModeConfig& c,LocomotionState& state,const LocomotionInput& in,uint32_t tick,Real dt,Spend&& spend){
    return stepLocomotion(c,state,in,tick,dt,spend,true);
}
}

#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/core/FixedMath.h"
#include "engine/fledge/Locomotion.h"
#include <optional>
namespace nemi::lib::mechanics {
struct MotionConfig {
    Real groundSpeed=6_fx,airSpeed=6_fx,acceleration=30_fx,braking=40_fx,gravity=20_fx,jumpSpeed=7_fx;
    uint32_t coyoteTicks=6,bufferTicks=6,maxJumps=1;
};
struct MotionState {
    Vec3 velocity{};uint32_t lastTick=0,lastGround=0,jumpTick=0,jumps=0;
    bool initialized=false,hasGround=false,buffered=false;
};
struct MotionInput {Vec2 wish{};bool grounded=false,jumpPressed=false,ceiling=false;};
struct MotionResult {Vec3 velocity{};bool jumped=false;};
// The structs above as the lists that locomotion.fdg reads: keep the order of their fields.
namespace motionDetail {
template<class T,std::size_t N,class M> std::span<T,N> list(M& first){return std::span<T,N>(reinterpret_cast<T*>(&first),N);}
inline fledge::MotionRules<Real> rules(const MotionConfig& c){return {list<const Real,6>(c.groundSpeed),list<const uint32_t,3>(c.coyoteTicks)};}
inline fledge::MotionBody<Real> body(MotionState& s){return {list<Real,3>(s.velocity),list<uint32_t,4>(s.lastTick),list<uint8_t,3>(s.initialized)};}
}
inline bool valid(const MotionConfig& c){return fledge::soundMotion(motionDetail::rules(c));}
inline std::optional<MotionResult> stepMotion(const MotionConfig& c,MotionState& state,MotionInput in,uint32_t tick,Real dt){
    const int32_t done=fledge::stepMotion<Real>(motionDetail::rules(c),motionDetail::body(state),{in.wish.x,in.wish.y,in.grounded,in.jumpPressed,in.ceiling},tick,dt);
    if(done<0)return {};
    return MotionResult{state.velocity,done>0};
}
// The existing character/physics owner performs collision and reports grounded/ceiling next tick.
// This policy never writes positions or bypasses the actor motor/authoritative command path.
}

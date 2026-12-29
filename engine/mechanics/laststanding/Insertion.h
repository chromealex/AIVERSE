#pragma once
#include "engine/mechanics/Namespace.h"
// Air insertion: a carrier (plane, airship, drop pod line) crosses the map on a seeded straight path through
// a random point near the centre; passengers jump while the door is open and are ejected at the end. Each
// dropper then free-falls (steerable, faster when diving), opens a parachute manually above `minDeployHeight`
// or automatically at `autoDeployHeight`, glides and lands. All motion is Fixed kinematics in metres per
// tick; the owner reports the ground height under the dropper each tick (terrain / collision query) and,
// after Landed, hands the actor back to its normal motor at the reported position.
#include "engine/mechanics/laststanding/Common.h"
namespace nemi::lib::mechanics {
struct InsertionFlightDef{
    Real speed=Real::fromRatio(3,1);      // metres per tick along the path
    Real altitude=800_fx,margin=200_fx;    // path height; how far beyond the bounds it starts / ends
    Real crossRadius=0_fx;                 // the path passes within this distance of the bounds centre
    uint32_t doorOpenTicks=150;             // ticks after take-off before jumping is allowed
    Real exitCarry=Real::fromRatio(1,4);  // share of the carrier velocity a jumper keeps
};
struct InsertionFlight{Vec3 start,end;uint32_t startTick=0,durationTicks=0;bool initialized=false;bool operator==(const InsertionFlight&)const=default;};
bool valid(const InsertionFlightDef& d);
bool valid(const InsertionFlight& s);
// Seeded path: heading uniform over the full turn, crossing point uniform in the crossRadius disc.
std::optional<InsertionFlight> planInsertionFlight(const InsertionFlightDef& d,const LastStandingBounds& b,uint64_t seed,uint32_t startTick);
Vec3 insertionPosition(const InsertionFlight& f,uint32_t tick);
Vec3 insertionVelocity(const InsertionFlight& f);
inline bool insertionDoorOpen(const InsertionFlightDef& d,const InsertionFlight& f,uint32_t tick){return f.initialized&&tick>=f.startTick+d.doorOpenTicks;}
inline bool insertionOver(const InsertionFlight& f,uint32_t tick){return f.initialized&&tick>=f.startTick+f.durationTicks;}

struct SkydiveDef{
    Real gravity=Real::fromRatio(1,30);          // m/tick^2
    Real fallSpeed=Real::fromRatio(2,1),diveFallSpeed=Real::fromRatio(3,1);   // terminal, m/tick
    Real glideSpeed=Real::fromRatio(1,1),diveGlideSpeed=Real::fromRatio(3,2);  // horizontal free fall
    Real chuteFallSpeed=Real::fromRatio(1,5),chuteSpeed=Real::fromRatio(2,3),steer=Real::fromRatio(1,20);
    Real autoDeployHeight=150_fx,minDeployHeight=40_fx;   // above the reported ground height
    uint32_t chuteDelayTicks=0;                             // ticks between jump and allowed manual deploy
};
enum class SkydivePhase:uint8_t{Aboard,Freefall,Parachute,Landed};
struct SkydiverState{SkydivePhase phase=SkydivePhase::Aboard;Vec3 position,velocity;uint32_t phaseTick=0,lastTick=0;bool initialized=false;bool operator==(const SkydiverState&)const=default;};
// move: desired horizontal direction in world X/Z, length <= 1 (longer is normalised). Validated by the owner
// to come from the controlling player; values outside [-1,1] are rejected.
struct SkydiveInput{Vec2 move;bool jump=false,deploy=false,dive=false;};
enum class SkydiveEventKind:uint8_t{Jumped,Ejected,ParachuteOpened,Landed};
struct SkydiveEvent{SkydiveEventKind kind{};Vec3 position;bool operator==(const SkydiveEvent&)const=default;};
using SkydiveEvents=std::vector<SkydiveEvent>;
bool valid(const SkydiveDef& d);
bool valid(const SkydiverState& s);
// One tick of one dropper. ground: terrain / roof height under the dropper this tick.
std::optional<SkydiveEvents> stepSkydiver(const SkydiveDef& d,const InsertionFlightDef& fd,const InsertionFlight& f,SkydiverState& state,const SkydiveInput& in,Real ground,uint32_t tick);
}

#pragma once
#include "engine/mechanics/Namespace.h"
// Bombardment ("red zone"): every `intervalTicks` a strike area is chosen uniformly inside the current safe
// circle and announced `warningTicks` ahead; while it is active, volleys of shells land at seeded points
// inside it every `shellInterval` ticks. Each Shell event carries the blast circle and damage; the owner
// applies it to actors it decides are exposed (e.g. not under a roof - that query belongs to the owner's
// collision). Reusable for artillery barrages, meteor showers or any timed random area hazard.
#include "engine/mechanics/laststanding/Common.h"
namespace nemi::lib::mechanics {
struct BombardmentDef{
    uint32_t firstTick=0,intervalTicks=3600,durationTicks=600,maxStrikes=0;   // maxStrikes 0 = unlimited
    Real areaRadius=100_fx;uint32_t warningTicks=150,shellInterval=10,shellsPerVolley=1;
    Real shellRadius=6_fx;int32_t damage=60;
};
enum class BombardmentStage:uint8_t{Waiting,Warned,Active,Done};
struct BombardmentState{
    BombardmentStage stage=BombardmentStage::Waiting;uint32_t strikes=0,activeFrom=0,lastTick=0;bool initialized=false;
    LastStandingCircle area;LastStandingRng rng;bool operator==(const BombardmentState&)const=default;
};
enum class BombardmentEventKind:uint8_t{Warning,Started,Shell,Ended};
struct BombardmentEvent{BombardmentEventKind kind{};uint32_t strike=0;LastStandingCircle circle;int32_t damage=0;bool operator==(const BombardmentEvent&)const=default;};
using BombardmentEvents=std::vector<BombardmentEvent>;
bool valid(const BombardmentDef& d);
bool valid(const BombardmentState& s);
inline BombardmentState beginBombardment(const BombardmentDef& d,uint64_t seed){BombardmentState s;s.rng=lastStandingDetail::seeded(seed,0xb0b);s.activeFrom=d.firstTick;return s;}
// The strike area is active (shells may land) at `tick`.
inline bool bombardmentActive(const BombardmentState& s){return s.stage==BombardmentStage::Active;}
// safe: the current safe circle (safeZoneCircle); areas are kept inside it so the hazard follows the play space.
std::optional<BombardmentEvents> stepBombardment(const BombardmentDef& d,BombardmentState& state,const LastStandingCircle& safe,uint32_t tick);
}

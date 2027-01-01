#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: tuning shared by all interaction policies (see InteractionConfigured.h for the
// generated `interaction` settings section). Units: metres, kilograms, seconds, newtons, ticks.
#include "PhysicalCommon.h"
namespace nemi::lib::mechanics {
struct InteractionConfig {
    Real gravity=Real::fromRatio(981,100),skin=Real::fromRatio(16,1000);
    // Carry: mass limit, pickup reach from the hold anchor (feet + holdHeight), hold point in front of the
    // carrier, follow speed of the held object, drop when held this far from the hold point while blocked.
    Real maxMass=30_fx,reach=2_fx,holdDistance=Real::fromRatio(6,5),holdHeight=Real::fromRatio(6,5),followSpeed=12_fx,breakDistance=1_fx;
    int64_t speedPenaltyMilli=15,minSpeedMilli=300; // carrier speed milli = 1000 - mass(kg)*penalty, at least minSpeedMilli
    // Throw: impulse (N*s) grows linearly from min to max over chargeTicks; flights end after maxFlightTicks.
    Real throwMinImpulse=20_fx,throwMaxImpulse=120_fx;uint32_t chargeTicks=45,maxFlightTicks=600;
    // Push/pull: free-mode speed cap; grid mode moves one cell in gridMoveTicks.
    Real pushMaxSpeed=Real::fromRatio(3,2);uint32_t gridMoveTicks=20;
    // Ropes: fixed XPBD iteration count per tick and per-tick velocity damping (milli).
    uint32_t ropeIterations=8;int64_t ropeDampingMilli=10;
};
inline fledge::HandLaws<Real> interactionLaws(const InteractionConfig& c){
    return {{c.gravity,c.skin,c.maxMass,c.reach,c.holdDistance,c.holdHeight,c.followSpeed,c.breakDistance,c.throwMinImpulse,c.throwMaxImpulse,c.pushMaxSpeed},
        {c.speedPenaltyMilli,c.minSpeedMilli,c.chargeTicks,c.maxFlightTicks,c.gridMoveTicks,c.ropeIterations,c.ropeDampingMilli}};
}
// The first thing that is wrong, or nothing (engine/fledge/handling.fdg).
inline std::string interactionConfigError(const InteractionConfig& c){return fledge::handFault(interactionLaws(c));}
inline bool valid(const InteractionConfig& c){return interactionConfigError(c).empty();}
}

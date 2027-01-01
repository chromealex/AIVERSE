#pragma once
#include "engine/mechanics/Namespace.h"
// Rules in Fledge: last_field.fdg and last_table.fdg, called from engine/mechanics/fledge/LastStanding.cpp.
// Shared helpers of the last-standing package (engine/mechanics/laststanding/): seeded points in discs, circles and bounds.
// Everything is integer / Fixed (simulation-safe). Policies keep their own PCG32 stream in their state, so
// the result depends only on the seed and the reported inputs, never on call order of other systems.
#include "engine/core/Fixed.h"
#include "engine/core/FixedMath.h"
#include "engine/core/Random.h"
#include <cstdint>
#include <optional>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr uint32_t kLastStandingMaxTicks=100000000;      // ~38 days at 30 Hz
inline constexpr int64_t kLastStandingMaxCoord=1000000;          // metres
inline constexpr std::size_t kLastStandingMaxPhases=32;
inline constexpr std::size_t kLastStandingMaxCompetitors=1024;

// A circle on the ground plane (x = world X, y = world Z). Touching the edge counts as inside.
struct LastStandingCircle{Vec2 center;Real radius;bool operator==(const LastStandingCircle&)const=default;};
struct LastStandingBounds{Vec2 min,max;bool operator==(const LastStandingBounds&)const=default;};
struct LastStandingRng{uint64_t state=0,inc=0;bool operator==(const LastStandingRng&)const=default;};

namespace lastStandingDetail {
inline LastStandingRng seeded(uint64_t seed,uint64_t stream){Random g(seed,stream);return {g.state(),g.inc()};}
}
bool valid(const LastStandingBounds& b);
bool valid(const LastStandingCircle& c);
bool insideCircle(const LastStandingCircle& c,Vec2 p);
inline bool insideCircle(const LastStandingCircle& c,Vec3 p){return insideCircle(c,p.xz());}
// Distance from the edge to an outside point (0 inside): HUD arrows, bots, damage falloff.
Real distanceOutside(const LastStandingCircle& c,Vec2 p);
}

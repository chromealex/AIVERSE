// What of the battle goes to the Fledge code of the player (fledge/battle.fdg) and how it is called. For the BwAI*.cpp only.
#pragma once
#include "BwAIInternal.h"
#include "games/bunker-wars/fledge/Call.h"

namespace nemi::game {

#define BW_CALL(name) fledge::detail::pick<Real>(nemi_bunker_wars_c::nemi_bw_##name, nemi_bunker_wars_c::nemi_bw_##name##_float)

template <class T> fledge::detail::Items bwList(const std::vector<T>& list) { return fledge::detail::items(std::span<const T>(list)); }

// The rows: BwSpot, BwPlan, BwGun, BwSide, BwMarch, BwScene there
struct BwRows {
    struct Spot { Real defense, nextDefense, production, screenTime; int32_t kind, owner, role, level, units, room, leaving, onScreen; };
    struct Plan { int32_t upgrading, dominates, hill, nextLevel, toHouse, toTower, toSmithy, upgradeCost, houseCost, towerCost, smithyCost, smithies; };
    struct Gun { Real x, height, z, range, cooldown; int32_t shoots, spare; };
    struct Side { Real damage, speed, morale; int32_t alive, neutral, team, units, room, smithies, moraleLevel, unit; };
    struct March { Real nearest, farthest, length; int32_t id, owner, from, to, outside, inside, fake, spare; };
    struct Scene { Real time, rowDistance, release; int32_t rows, slots, me, spare; };

    Scene scene{};
    std::vector<Spot> spots;
    std::vector<Plan> plans;
    std::vector<Gun> guns;
    std::vector<Side> sides;
    std::vector<March> marches;
    std::vector<uint8_t> allied;
    std::vector<BwRoutes::Corner> units;   // of the groups, filled when a skill looks at them (BwAISkills.cpp)
    std::vector<int32_t> firstUnit;
};
static_assert(sizeof(BwRows::Spot) == 32 + 4 * sizeof(Real) && sizeof(Real) == 8);

// Calls a function that takes the whole battle and then `more`. What it gives stays until BunkerWarsMemory goes.
template <class F, class... More> auto bwAsk(BwAI::Ctx& c, F function, const More&... more) {
    const BwRows& r = c.rows();
    const BwRoutes& rt = c.ai.routes_;
    return function(fledge::detail::value(r.scene), bwList(r.spots), bwList(r.plans), bwList(r.guns), bwList(r.sides), bwList(r.marches), bwList(r.allied),
                    bwList(rt.len), bwList(c.world().open), bwList(rt.at), bwList(rt.corners), bwList(rt.cover), bwList(rt.roadsInRange), more...);
}

} // namespace nemi::game

#pragma once
// A scenario as rows for the functions of tactics_turns.fdg. Only for Tactics.cpp and TacticsFiles.cpp.
#include "Tactics.h"
#include "Call.h"

namespace nemi::lib::mechanics {

static_assert(sizeof(TacticsCell) == sizeof(TacticsGround) && offsetof(TacticsCell, blocksSight) == offsetof(TacticsGround, blocks));
static_assert(sizeof(TacticsFireRules) == sizeof(TacticsFire) && sizeof(TacticsWeapon) == sizeof(TacticsAim));

inline TacticsLaws lawsOf(const TacticsRules& r) { return {fledge::detail::value(r.fire), r.roundLimit, r.attackEndsTurn}; }

struct TacticsScene {
    const TacticsGrid& grid;
    TacticsLaws laws;
    std::vector<TacticsKind>& kinds;

    // The id of a kind is 0 if it is not under its number.
    explicit TacticsScene(const TacticsScenario& s) : grid(s.grid), laws(lawsOf(s.rules)), kinds(row()) {
        kinds.clear();
        for (const auto& [id, d] : s.defs)
            kinds.push_back({d.id == id ? id : 0, d.hp, d.ap, d.mobility, d.aimMilli, d.damage, d.flankDamage, d.optimalRange, d.maxRange, d.sight, d.initiative});
    }

private:
    static std::vector<TacticsKind>& row() {
        static thread_local std::vector<TacticsKind> r;
        return r;
    }
};
#define TACTICS_BOARD(g) (g).shape == TacticsShape::Hex, (g).width, (g).height, items(std::span<const TacticsCell>((g).cells))
#define TACTICS_SCENE(s) TACTICS_BOARD((s).grid), (s).laws, items(std::span<const TacticsKind>((s).kinds))

} // namespace nemi::lib::mechanics

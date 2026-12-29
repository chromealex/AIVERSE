// agent-mech stage 5, TB: turn-based mode on the same simulation.
// Players act one after another; during a turn only the active player's units move (up to their
// move budget = type speed x turns.moveSeconds) and shoot (turns.attacks per weapon); the others stand still and
// don't return fire. kCmdEndTurn (or turns.timeLimit) passes the turn to the next living player.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

uint8_t GameCore::turnPlayer(Simulation& sim) const { return sim.world().resource<GameState>()->mech.turnPlayer; }

namespace {
} // namespace

void GameCore::mechTurnStat(Simulation& sim, Entity e, Stat s, Real& mul) const {
    if (s != Stat::Speed) return;
    World& w = sim.world();
    const MechState& M = w.resource<GameState>()->mech;
    if (w.get<Owner>(e).player != M.turnPlayer) { mul = Real{}; return; }
    const auto* tb = w.tryGet<TurnBudget>(e);
    if (tb && tb->turn == M.turnIndex && tb->move <= Real{}) mul = Real{};
}

} // namespace nemi::game

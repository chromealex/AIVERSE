#include "ComputerPlayerSystem.h"
#include "engine/game/fledge/MatchSession.h"
#include "ComputerPlayerTerrain.h"
#include "Progression.h"
#include <algorithm>
#include <vector>
#include <cstdio>
#include <cstdlib>

namespace nemi::game {

namespace {
} // namespace

void ComputerPlayerSystem::updateBuiltin(Simulation& sim, GameCore& module) {
    const auto* pi = sim.player(player_);
    if (!pi || !pi->alive || sim.result() != 0 || sim.tick() < memory.next) return;
    thinkInMatch(sim, player_);
}


} // namespace nemi::game

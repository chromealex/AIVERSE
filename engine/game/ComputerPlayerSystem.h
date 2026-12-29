#pragma once
#include "ComputerPlayer.h"

namespace nemi::game {

// A single invocation borrows the seat component. Never keep this across
// structural changes, a snapshot boundary or an asynchronous job.
struct ComputerPlayerSystem {
    uint8_t player_;
    ComputerPlayerState& memory;
    using StuckBuild = ComputerPlayerState::StuckBuild;

    void updateBuiltin(Simulation& sim, GameCore& module);
    // agent-ai-terrain (ComputerPlayerTactics.cpp): terrain-aware army control, build spots, stuck builders, planets
    struct SiegeGoal { int kind = 0, index = -1; };   // 1: build structure type, 2: research tech
};

} // namespace nemi::game

#pragma once
// Characters that are far away think less often (attention.fdg).
#include "engine/mechanics/world/SimulationLod.h"
#include <cstdint>
#include <optional>

namespace nemi::lib {

// Optional cadence metadata for the EXISTING shared AI grant scheduler.
// No independent world distance thresholds, clock, work queue or commands.
struct AiDecisionLod {
    world::SimulationLodTier tier{world::SimulationLodTier::Hot};
    std::uint32_t period{1},sampleTick{},lastGrantTick{};
    bool sampled{},granted{},promoted{};
};
bool validAiDecisionLod(const AiDecisionLod& s);
// Host supplies nearest authoritative observer distance in canonical cells,
// and critical status from actual gameplay. Missing distance/identity or
// invalid/disabled config conservatively uses the existing HOT policy.
bool sampleAiDecisionLod(AiDecisionLod& s, const world::SimulationLodConfig& config, std::optional<std::uint64_t> distance, std::uint64_t stableId, std::uint32_t now, bool critical = false);
// Use canonical tier/period, but not one-tick modulo phases: a missed phase
// must remain due under a limited shared budget. Uninitialized actors get an
// initial visit; stale samples fail HOT rather than silently sleeping actors.
bool aiDecisionDue(const AiDecisionLod& s, std::uint32_t now);
// Called exactly once when the existing scheduler reserves credits.
// This is grant cadence, not proof the decision was evaluated or committed.
bool noteAiDecisionGrant(AiDecisionLod& s, std::uint32_t now);

} // namespace nemi::lib

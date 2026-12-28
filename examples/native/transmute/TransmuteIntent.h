#pragma once
#include <nemilib/BehaviorRuntime.h>
#include "engine/game/TransmuteMap.h"
#include "engine/mechanics/EcsTransmuteHost.h"
#include <optional>

namespace transmute_example {
namespace tx = nemi::lib::mechanics::transmute;

// In this project's AI graph fact bit 0 means the plate needs more mass.
// A proposal cannot write the bodies or bypass the authoritative command checks.
inline std::optional<nemi::Command> propose(const nemi::lib::AiPlanningDefinition& tree,
    bool needsMass, uint8_t player, tx::Transfer request, uint32_t duration) {
    const auto result = nemi::lib::evaluateAiDefinition(tree, needsMass ? 1u : 0u, {}, {});
    if (result.status != nemi::lib::AiPlanStatus::Found || result.waiting || result.action != 1)
        return std::nullopt;
    return tx::bodyCommand(nemi::game::kCmdTransmute, player, tx::BodyField::Mass,
                           tx::BodyAction::Transfer, request, duration);
}
}

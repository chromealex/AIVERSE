#pragma once
// anatomy-damage: one step of a body, all or nothing (engine/fledge/anatomy.fdg).
#include "AnatomyBuilder.h"

namespace nemi::lib::mechanics {

class AnatomyDamagePipeline final {
public:
    std::optional<AnatomyStepResult> step(const AnatomyProfileDef& profile, AnatomyBodyState& state, uint32_t tick,
                                          std::span<const AnatomyHitInput> hits, std::span<const AnatomyRepairCommand> repairs = {}) const {
        return stepAnatomy(profile, state, tick, hits, repairs);
    }
};

} // namespace nemi::lib::mechanics

#include "engine/mechanics/fledge/DecisionLod.h"
#include "engine/fledge/RawMemory.h"

namespace nemi::lib {
using fledge::detail::raw;
static_assert(sizeof(AiDecisionLod) == 20 && offsetof(AiDecisionLod, period) == 4 && offsetof(AiDecisionLod, sampleTick) == 8 && offsetof(AiDecisionLod, lastGrantTick) == 12 &&
              offsetof(AiDecisionLod, sampled) == 16 && offsetof(AiDecisionLod, promoted) == 18);

bool validAiDecisionLod(const AiDecisionLod& s) { return nemi_fdg_attention_sound(raw(s)); }
bool sampleAiDecisionLod(AiDecisionLod& s, const world::SimulationLodConfig& config, std::optional<uint64_t> distance, uint64_t stableId, uint32_t now, bool critical) {
    const auto d = distance ? world::simulationLodDecisionForDistance(config, *distance, stableId, now, critical) : world::SimulationLodDecision{};
    return nemi_fdg_attention_look(raw(s), int32_t(d.tier), d.period, now);
}
bool aiDecisionDue(const AiDecisionLod& s, uint32_t now) { return nemi_fdg_attention_due(raw(s), now); }
bool noteAiDecisionGrant(AiDecisionLod& s, uint32_t now) { return nemi_fdg_attention_had_turn(raw(s), now); }

} // namespace nemi::lib

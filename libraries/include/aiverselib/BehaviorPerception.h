#pragma once
#include <aiverselib/BehaviorContext.h>
#include <aiverselib/systems/Perception.h>

namespace aiverse::lib {

// Adapt existing authorized observation memory, never enumerate the hidden
// world. A measurement provider uses the existing navigation/spatial owner.
// Expired observations are excluded; stale-but-known positions remain
// memories, not proof of current visibility.
struct AiPerceptionCandidates {
    AiQueryStatus status{AiQueryStatus::Invalid};
    std::vector<AiQueryCandidate> candidates;
};
template<class Measure>
AiPerceptionCandidates sampleAiPerception(const systems::PerceptionMemory& memory,
    systems::MemoryConfig config,std::uint64_t tick,std::size_t budget,Measure measure) {
    if (!config.capacity || memory.known.size()>config.capacity || !budget || budget>65536)
        return {};
    if (memory.known.size()>budget) return {AiQueryStatus::BudgetExceeded,{}};
    // Validate the entire source before invoking any provider.
    for (const auto& [key,observation]:memory.known)
        if (key<=0 || observation.entity!=key || observation.threat<0 || observation.seenAt>tick)
            return {};
    AiPerceptionCandidates out{AiQueryStatus::Complete,{}};
    for (const auto& [key,observation]:memory.known) {
        if (tick-observation.seenAt>=config.lifetime) continue;
        // nullopt means the owner cannot supply a complete measurement.
        // To exclude an inaccessible candidate return reachable=false.
        const auto candidate=measure(observation);
        if (!candidate || candidate->id!=static_cast<std::uint64_t>(key)) return {};
        out.candidates.push_back(*candidate);
    }
    return out;
}

} // namespace aiverse::lib

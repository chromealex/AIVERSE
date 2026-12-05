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
namespace ai_perception_detail {
template<class Admit,class Measure>
AiPerceptionCandidates sample(const systems::PerceptionMemory& memory,
    systems::MemoryConfig config,std::uint64_t tick,std::size_t budget,Admit admit,Measure measure) {
    if (!config.capacity || memory.known.size()>config.capacity || !budget || budget>65536)
        return {};
    if (memory.known.size()>budget) return {AiQueryStatus::BudgetExceeded,{}};
    // Validate the entire source before invoking any provider.
    for (const auto& [key,observation]:memory.known)
        if (key<=0 || observation.entity!=key || observation.threat<0 || observation.seenAt>tick)
            return {};
    AiPerceptionCandidates out{AiQueryStatus::Complete,{}};
    for (const auto& [key,observation]:memory.known) {
        if (tick-observation.seenAt>=config.lifetime || !admit(observation)) continue;
        // nullopt means the owner cannot supply a complete measurement.
        // To exclude an inaccessible candidate return reachable=false.
        const auto candidate=measure(observation);
        if (!candidate || candidate->id!=static_cast<std::uint64_t>(key)) return {};
        out.candidates.push_back(*candidate);
    }
    return out;
}

} // namespace ai_perception_detail

template<class Measure>
AiPerceptionCandidates sampleAiPerception(const systems::PerceptionMemory& memory,
    systems::MemoryConfig config,std::uint64_t tick,std::size_t budget,Measure measure) {
    return ai_perception_detail::sample(memory,config,tick,budget,
        [](const systems::Observation&){return true;},measure);
}

// For a live interaction/target, old remembered positions are never enough.
// Revalidate the current tick observation against the owner's visibility and
// permissions before measuring it. Invalid or over-budget memory fails closed
// before any callback. This is a query snapshot, not authority to commit.
template<class Authorize,class Measure>
AiPerceptionCandidates sampleCurrentAiPerception(const systems::PerceptionMemory& memory,
    systems::MemoryConfig config,std::uint64_t tick,std::size_t budget,
    Authorize authorize,Measure measure) {
    return ai_perception_detail::sample(memory,config,tick,budget,
        [&](const systems::Observation& o){return o.seenAt==tick && authorize(o);},measure);
}

} // namespace aiverse::lib

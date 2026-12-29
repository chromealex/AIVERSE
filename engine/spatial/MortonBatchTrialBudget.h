#pragma once
// When a trial may start: engine/fledge/morton_routes.fdg.
#include <cstdint>

namespace nemi::spatial {

// Logical admission, not a hard GPU milliseconds guarantee. Count attempts
// before encoding, including failures. The owner retains all pending fences.
struct MortonBatchTrialLimits {
    uint64_t maxNodeVisits=65536;
    uint64_t maxReadbackBytes=512u*1024u;
    uint32_t minFrameGap=8;
    uint32_t maxAttemptsPerWindow=16;
    uint32_t windowFrames=128;
    uint32_t maxInstances=16;
    bool valid()const;
};
class MortonBatchTrialBudget {
public:
    bool reserve(uint64_t frame,uint32_t instances,uint64_t nodes,uint32_t capacity,
                 const MortonBatchTrialLimits& limits);
    void reset(){state_={};}
    uint64_t lastAttempt()const{return state_.last;}

    struct State{uint64_t window=0,last=0;uint32_t tries=0;};
private:
    State state_{};
};

} // namespace nemi::spatial

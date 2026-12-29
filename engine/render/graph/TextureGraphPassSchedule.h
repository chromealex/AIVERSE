// Bounded ordered compute-pass policy. No device ownership or implied GPU fences.
#pragma once
#include <cstddef>
#include <vector>

namespace nemi::render::texture_graph::gpu {
struct ScheduledPass {
    size_t pipeline=0, output=0;
    std::vector<size_t> inputs;
};
struct PassSchedule {
    std::vector<size_t> slotBytes;
    std::vector<size_t> externalReady;
    std::vector<ScheduledPass> passes;
    size_t resultSlot=0;
};
// Preflight the complete sequence before issuing any commands. Slot writes
// replace their previous value; no in-place read/write or implicit input.
bool validPassSchedule(const PassSchedule& schedule,size_t budget); // engine/fledge/graph_plan.fdg
struct PassEncodeResult {bool complete=false;size_t encoded=0;};
// The owner callback must encode in order and establish the backend's
// actual visibility barriers. Completion here is CPU encoding only.
// After failure the owner must retain submitted resources until retirement.
template<class Encode>
PassEncodeResult encodePassSchedule(const PassSchedule& schedule,size_t budget,Encode encode){
    if(!validPassSchedule(schedule,budget))return {};
    PassEncodeResult result;
    for(const auto& pass:schedule.passes){
        if(!encode(pass))return result;
        ++result.encoded;
    }
    result.complete=true;
    return result;
}
} // namespace nemi::render::texture_graph::gpu

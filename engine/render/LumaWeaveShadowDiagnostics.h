// Diagnostic readback is independent of direct lighting completion.
// Never wait for counters or mistake a queue-ordered frame for GPU completion.
// The code is Fledge: engine/fledge/luma_send.fdg.
#pragma once
#include "LumaWeaveShadowGpuUpload.h"
#include <memory>

namespace nemi::render {
struct LumaVsmCounterReport {
    ShadowVisibilityStamp stamp{};
    uint64_t serial=0,maximumEvaluations=0;
    LumaVsmGpuCounters counters{};
    bool available=false;
};
class LumaVsmCounterReadbacks {
public:
    LumaVsmCounterReadbacks();
    ~LumaVsmCounterReadbacks();
    LumaVsmCounterReadbacks(LumaVsmCounterReadbacks&&)noexcept;
    LumaVsmCounterReadbacks& operator=(LumaVsmCounterReadbacks&&)noexcept;
    bool queue(gfx::Device& d,const LumaVsmGpuBinding& binding,uint64_t serial,uint64_t maxEvaluations);
    void collect(const gfx::Device& d);
    const LumaVsmCounterReport& latest()const{return latest_;}
    uint64_t dropped()const{return dropped_;}
    void clear();
private:
    struct Waiting;
    std::unique_ptr<Waiting> waiting_; // from the first question on
    LumaVsmCounterReport latest_{};
    uint64_t dropped_=0;
};
} // namespace nemi::render

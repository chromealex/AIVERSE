// Full-resolution opaque capture policy. Never resize the capture used to
// restore main-scene depth or use a sampled attachment as its own target.
#pragma once
#include "NereidWaveLodPolicy.h"
#include <cstdint>

namespace aiverse::render {
inline constexpr std::array<NereidWaveLodApproval,0> kNereidCaptureApprovals{};
inline NereidWaveLodDecision chooseNereidCaptureForDevice(NereidWaveLodMode mode,
        bool gles,bool diagnostic,const std::string& device) {
    bool accepted=false;
    for(const auto& item:kNereidCaptureApprovals)
        if(!item.device.empty()&&!item.evidence.empty()&&item.device==device)accepted=true;
    return chooseNereidWaveLod(mode,gles,diagnostic,gfx::isWeakMobileGpu(device),accepted);
}
// A demand rejection must be based on the same per-view conservative
// visibility as the color pass. Unknown bounds always keep the capture.
inline bool nereidCaptureRangeDemand(bool cullingEnabled,bool captureOnly,
        bool boundsKnown,bool visible) {
    return !cullingEnabled||captureOnly||!boundsKnown||visible;
}
struct NereidCaptureTransferStats {
    uint32_t rejectedDemandRanges=0;
    bool eligible=false,attempted=false,nativeCopied=false,shaderRestored=false;
    int width=0,height=0;
    bool cacheHit=false,cacheAllocated=false,cacheAllocationFailed=false,cacheOverBudget=false;
    uint32_t cacheEvicted=0,cacheLiveEntries=0;
    uint64_t cacheEstimatedBytes=0,cacheBudgetBytes=0;
};
}

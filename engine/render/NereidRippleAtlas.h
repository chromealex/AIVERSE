// Compact per-view ripple packet storage, independent of graphics backend. The rules are engine/fledge/ripple_plan.fdg (fledge/WaterRules.cpp).
#pragma once
#include "NereidRippleScheduler.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace nemi::render {
struct NereidRippleAtlasRange {uint32_t first=0,count=0;};
struct NereidRippleAtlasStats {
    bool requested=false,prepared=false,active=false,fallback=false;
    uint32_t events=0,uniquePackets=0,draws=0;
    uint64_t textureBytes=0,uniformBytes=0,legacyUniformBytes=0;
    uint64_t residentBytes=0;
    uint32_t allocations=0,reuses=0,unchangedHits=0,uploadRegions=0,poolBusy=0,uploadFailures=0;
    bool gpuCullRequested=false,gpuCullEncoded=false,gpuCullFallback=false;
    uint32_t gpuCullRows=0,gpuCullCertifiedRows=0;
    uint64_t gpuCullInputBytes=0,gpuCullResidentBytes=0;
    bool gpuSelectionRequested=false,gpuSelectionEncoded=false,gpuSelectionFallback=false;
    uint32_t gpuSelectionRows=0,gpuSelectionEvents=0,gpuSelectionDraws=0;
    uint64_t gpuSelectionUploadBytes=0;
    uint32_t cpuDeferredPackets=0,cpuFallbackPackets=0;
    RippleSchedulerMode schedulerMode=RippleSchedulerMode::Auto;
    RippleSchedulerDecision scheduler{};
    uint32_t schedulerUniqueQueries=0,schedulerEligibleRows=0,schedulerDispatchRows=0;
    RippleSchedulerLoad schedulerLoad{};
    bool feedbackEnabled=false;
    uint32_t feedbackCpuSamples=0,feedbackGpuSamples=0,feedbackPending=0;
    double feedbackCpuMs=0,feedbackGpuCostMs=0;
};
class NereidRippleAtlas {
    std::vector<std::array<float,4>> texels_;
    std::vector<NereidRippleAtlasRange> packets_;
    std::vector<int32_t> seats_; // finds a packet by its numbers
    bool put(const float* rings,const float* shapes,NereidRippleAtlasRange& out);
public:
    static constexpr uint32_t width=256,maxEvents=4096,maxDrawItems=4096;
    static constexpr uint32_t legacyUniformBytes=672,compactUniformBytes=176;
    static constexpr uint32_t maxRows=maxEvents*2/width,poolSlots=6;
    // Preserve original active-event order, exact float bits and associated
    // shape. Empty holes disappear; identical ordered packets share ranges.
    template<class V>
    bool append(const std::array<V,16>& rings,const std::array<V,16>& shapes,NereidRippleAtlasRange& out){
        static_assert(sizeof(V)==16);
        return put(&rings[0].x,&shapes[0].x,out);
    }
    uint32_t eventCount()const{return uint32_t(texels_.size()/2);}
    uint32_t uniquePackets()const{return uint32_t(packets_.size());}
    uint32_t height()const{return uint32_t((texels_.size()+width-1)/width);}
    // Upload once, before graphics encoders. Keep actual event count separate
    // from row padding; empty atlas is not submitted by the renderer.
    const std::vector<std::array<float,4>>& texels()const{return texels_;}
    std::vector<std::array<float,4>> padded()const{
        auto data=texels_;data.resize(size_t(width)*height());return data;
    }
};
using NereidRippleTexel=std::array<float,4>;
struct NereidRippleAtlasSpan {uint32_t x=0,y=0,width=0;};
struct NereidRippleAtlasSlotState {
    bool allocated=false,valid=false;
    uint64_t fence=0;
    std::vector<NereidRippleTexel> shadow;
};
bool rippleAtlasIdentical(const NereidRippleAtlasSlotState& slot,const std::vector<NereidRippleTexel>& data);
struct NereidRippleAtlasSelection {size_t slot=std::numeric_limits<size_t>::max();bool unchanged=false;};
// No CPU frame-number heuristic. An identical immutable payload can be
// sampled by another view while still in flight, but never overwritten.
NereidRippleAtlasSelection selectRippleAtlasSlot(std::span<const NereidRippleAtlasSlotState> slots,
        const std::vector<NereidRippleTexel>& data,uint64_t submission,uint64_t completed);
std::vector<NereidRippleAtlasSpan> rippleAtlasDirtySpans(
        const NereidRippleAtlasSlotState& slot,const std::vector<NereidRippleTexel>& data);
}

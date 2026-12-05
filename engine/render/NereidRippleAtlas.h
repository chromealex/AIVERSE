// Compact per-view ripple packet storage, independent of graphics backend.
#pragma once
#include "NereidRippleScheduler.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <cstring>
#include <limits>
#include <utility>
#include <vector>

namespace aiverse::render {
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
    using Key=std::vector<std::array<uint32_t,8>>;
    std::map<Key,NereidRippleAtlasRange> packets_;
    std::vector<std::array<float,4>> texels_;
public:
    static constexpr uint32_t width=256,maxEvents=4096,maxDrawItems=4096;
    static constexpr uint32_t legacyUniformBytes=672,compactUniformBytes=176;
    static constexpr uint32_t maxRows=maxEvents*2/width,poolSlots=6;
    // Preserve original active-event order, exact float bits and associated
    // shape. Empty holes disappear; identical ordered packets share ranges.
    template<class V>
    bool append(const std::array<V,16>& rings,const std::array<V,16>& shapes,NereidRippleAtlasRange& out){
        out={};
        Key key;
        for(size_t i=0;i<rings.size();++i){
            const auto& r=rings[i];const auto& s=shapes[i];
            if(!std::isfinite(r.w))return false;
            if(r.w<=0.f)continue;
            const std::array<float,8> values{r.x,r.y,r.z,r.w,s.x,s.y,s.z,s.w};
            std::array<uint32_t,8> bits{};
            for(size_t j=0;j<8;++j){
                if(!std::isfinite(values[j]))return false;
                bits[j]=std::bit_cast<uint32_t>(values[j]);
            }
            key.push_back(bits);
        }
        if(key.empty())return true;
        if(auto it=packets_.find(key);it!=packets_.end()){out=it->second;return true;}
        if(eventCount()+key.size()>maxEvents)return false;
        out={eventCount(),uint32_t(key.size())};
        for(const auto& row:key){
            std::array<float,4> ring{},shape{};
            for(size_t j=0;j<4;++j){ring[j]=std::bit_cast<float>(row[j]);shape[j]=std::bit_cast<float>(row[j+4]);}
            texels_.push_back(ring);texels_.push_back(shape);
        }
        packets_.emplace(std::move(key),out);
        return true;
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
inline bool rippleAtlasIdentical(const NereidRippleAtlasSlotState& slot,
        const std::vector<NereidRippleTexel>& data){
    return slot.allocated&&slot.valid&&slot.shadow.size()==data.size()&&
        (data.empty()||std::memcmp(slot.shadow.data(),data.data(),data.size()*sizeof(data[0]))==0);
}
inline bool rippleAtlasWritable(const NereidRippleAtlasSlotState& slot,uint64_t completed){
    return !slot.allocated||(!slot.fence||(completed&&slot.fence<=completed));
}
struct NereidRippleAtlasSelection {size_t slot=std::numeric_limits<size_t>::max();bool unchanged=false;};
template<class Slots>
NereidRippleAtlasSelection selectRippleAtlasSlot(const Slots& slots,
        const std::vector<NereidRippleTexel>& data,uint64_t submission,uint64_t completed){
    // No CPU frame-number heuristic. An identical immutable payload can be
    // sampled by another view while still in flight, but never overwritten.
    if(!submission||completed>=submission)return {};
    for(size_t i=0;i<slots.size();++i)
        if(rippleAtlasIdentical(slots[i],data))return {i,true};
    for(size_t i=0;i<slots.size();++i)
        if(slots[i].allocated&&rippleAtlasWritable(slots[i],completed))return {i,false};
    for(size_t i=0;i<slots.size();++i)
        if(!slots[i].allocated)return {i,false};
    return {};
}
inline std::vector<NereidRippleAtlasSpan> rippleAtlasDirtySpans(
        const NereidRippleAtlasSlotState& slot,const std::vector<NereidRippleTexel>& data){
    std::vector<NereidRippleAtlasSpan> spans;
    constexpr size_t width=NereidRippleAtlas::width;
    for(size_t begin=0;begin<data.size();begin+=width){
        const auto end=std::min(begin+width,data.size());
        size_t first=end,last=begin;
        for(size_t i=begin;i<end;++i){
            if(!slot.valid||i>=slot.shadow.size()||
               std::memcmp(&slot.shadow[i],&data[i],sizeof(data[i]))!=0){
                first=std::min(first,i);last=i;
            }
        }
        if(first!=end)spans.push_back({uint32_t(first-begin),uint32_t(begin/width),uint32_t(last-first+1)});
    }
    return spans;
}
}

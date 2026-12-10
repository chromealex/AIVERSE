// Shared opaque scene capture cache policy (NEREID, SSR and other consumers).
// Bounds resident entries, not in-flight GPU allocations or driver overhead.
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>

namespace aiverse::render {
inline constexpr uint64_t kSceneCaptureCacheBudget=128ull*1024*1024;
inline constexpr size_t kSceneCaptureCacheEntries=4;
inline constexpr uint64_t kSceneCaptureCacheMaxAge=120;
inline constexpr size_t kNoSceneCaptureEviction=std::numeric_limits<size_t>::max();

inline constexpr uint64_t sceneCapturePairBytes(int w,int h,bool hdr){
    if(w<=0||h<=0)return 0;
    const uint64_t pixels=uint64_t(w)*uint64_t(h);
    const uint64_t stride=hdr?12u:8u; // RGBA16F/8 + conservative 4-byte depth
    return pixels>UINT64_MAX/stride?UINT64_MAX:pixels*stride;
}
template<class Entries>
uint64_t sceneCaptureCacheBytes(const Entries& entries){
    uint64_t total=0;
    for(const auto& entry:entries){
        const auto bytes=sceneCapturePairBytes(entry.w,entry.h,entry.hdr);
        if(bytes>UINT64_MAX-total)return UINT64_MAX;
        total+=bytes;
    }
    return total;
}
// Called after a successful full-size acquisition and lastUse update.
// Protect that entry even if it alone exceeds the budget. Evict oldest
// expired first, then oldest remaining if over count or byte budget.
template<class Entries>
size_t chooseSceneCaptureEviction(const Entries& entries,uint64_t current,
        uint64_t budget=kSceneCaptureCacheBudget,size_t limit=kSceneCaptureCacheEntries,
        uint64_t maxAge=kSceneCaptureCacheMaxAge){
    const bool pressure=entries.size()>limit||sceneCaptureCacheBytes(entries)>budget;
    size_t oldest=kNoSceneCaptureEviction;
    for(size_t i=0;i<entries.size();++i){
        const auto stamp=entries[i].lastUse;
        if(stamp==current)continue;
        const bool expired=current>=stamp&&current-stamp>maxAge;
        if(!expired&&!pressure)continue;
        if(oldest==kNoSceneCaptureEviction||stamp<entries[oldest].lastUse)oldest=i;
    }
    return oldest;
}
}

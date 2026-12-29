// Shared world-aligned height pages and per-observer toroidal upload batches.
// Presentation-only; the sampler remains the single authoritative height source.
// The pages and batches are engine/fledge/ground_heights.fdg.
#pragma once
#include "engine/render/GeometryClipmap.h"
#include <compare>
#include <functional>
#include <memory>
#include <optional>

namespace nemi::render {

struct GeometryClipmapHeightStamp {
    uint64_t epoch = 0, revision = 0;
    bool operator==(const GeometryClipmapHeightStamp&) const = default;
};

// Inclusive world-centimetre bounds. Caller expands source edits to cover
// every affected interpolated sample; an empty span means no height changes.
struct GeometryClipmapHeightRect {
    int64_t minX=0, minZ=0, maxX=0, maxZ=0;
    bool contains(int64_t x, int64_t z) const noexcept {
        return x>=minX && x<=maxX && z>=minZ && z<=maxZ;
    }
    bool intersects(const GeometryClipmapHeightRect& b) const noexcept {
        return minX<=b.maxX && maxX>=b.minX && minZ<=b.maxZ && maxZ>=b.minZ;
    }
};

inline int64_t geometryClipmapFloorDiv(int64_t a, int64_t b) {
    return a/b-(a%b<0?1:0); // internal callers validate b > 0
}
inline uint32_t geometryClipmapPositiveMod(int64_t a, uint32_t b) {
    const auto r=a%int64_t(b);
    return uint32_t(r<0?r+b:r);
}

struct GeometryClipmapHeightDelta {
    GeometryClipmapHeightStamp from{};
    std::span<const GeometryClipmapHeightRect> dirty;
};

// 16 x 16 heights a page. The page that was not used for the longest time goes first.
class GeometryClipmapHeightPages {
public:
    using Sampler=std::function<int32_t(int64_t,int64_t)>;
    explicit GeometryClipmapHeightPages(Sampler sample, size_t maxPages=4096,
                                       int64_t worldLimitCm=kGeometryClipmapLimitCm,
                                       const void* sourceIdentity=nullptr);
    GeometryClipmapHeightPages(const GeometryClipmapHeightPages&)=delete;
    GeometryClipmapHeightPages& operator=(const GeometryClipmapHeightPages&)=delete;

    // Call once at a stable source barrier. An epoch changes on world/base
    // replacement, rollback/restore (even to the same revision), or unknown
    // edits. Only supply a delta when it covers ALL changes since from.
    void advance(GeometryClipmapHeightStamp next,
                 const GeometryClipmapHeightDelta* delta=nullptr);
    GeometryClipmapHeightStamp stamp() const;
    bool canReuse(GeometryClipmapHeightStamp old) const noexcept {
        return stamp_ && (old==*stamp_ || (previous_ && old==*previous_));
    }
    std::span<const GeometryClipmapHeightRect> dirtySince(GeometryClipmapHeightStamp old) const;
    size_t residentPages() const noexcept {return size_t(pages_[0]);}
    size_t capacity() const noexcept {return capacity_;}
    int64_t worldLimitCm() const noexcept {return worldLimit_;}
    // Non-owning process-local identity; never serialized or dereferenced here.
    const void* sourceIdentity() const noexcept {return sourceIdentity_;}

    int32_t sampleCm(int64_t spacing,int64_t x,int64_t z);
private:
    friend struct GroundMemory; // GroundCalls.h
    Sampler sample_;
    size_t capacity_;
    int64_t worldLimit_;
    const void* sourceIdentity_=nullptr;
    std::optional<GeometryClipmapHeightStamp> stamp_,previous_;
    std::vector<GeometryClipmapHeightRect> dirty_;
    size_t room_=0;
    std::unique_ptr<int32_t[]> pages_; // the first number is how many are in use
};

struct GeometryClipmapHeightWindow {
    GeometryClipmapPlan plan{};
    GeometryClipmapHeightStamp stamp{};
    bool operator==(const GeometryClipmapHeightWindow&) const = default;
};

struct GeometryClipmapHeightUpload {
    uint64_t firstTexel=0; // tightly packed rows in batch.metres
    uint32_t layer=0,x=0,z=0,width=0,height=0;
};

struct GeometryClipmapHeightBatch {
    std::optional<GeometryClipmapHeightWindow> before;
    GeometryClipmapHeightWindow after;
    std::vector<GeometryClipmapHeightUpload> uploads;
    std::vector<float> metres;
};

inline constexpr size_t kGeometryClipmapMaxHeightTexels =
    size_t(kGeometryClipmapMaxLevels)*257*257;

void validateGeometryClipmapHeightPlan(const GeometryClipmapPlan& p,int64_t limit);

// Texels use global sample coordinates modulo (4q+1), not relative camera
// coordinates. Existing overlapping samples therefore stay in the same slot.
uint32_t geometryClipmapHeightTexel(int64_t worldCm,int64_t spacing,uint32_t side);

// Full or incremental batch. Missing revision chain -> refresh all. The
// previous window is not modified until ALL uploads have succeeded. Returning
// nullopt means budget exceeded: no partial publication; keep fallback or
// retry at a larger budget. CPU cache warming is harmless.
std::optional<GeometryClipmapHeightBatch> prepareGeometryClipmapHeights(
    GeometryClipmapHeightPages& pages,const GeometryClipmapPlan& plan,
    const std::optional<GeometryClipmapHeightWindow>& old={},
    size_t maxTexels=kGeometryClipmapMaxHeightTexels);

// Whether a batch can go into a window that shows `window`; throws when the batch is malformed.
bool checkGeometryClipmapHeights(const GeometryClipmapHeightPages& pages,
        const GeometryClipmapHeightBatch& batch,
        const std::optional<GeometryClipmapHeightWindow>& window);

// Publish through a caller-owned upload sink only when its backing storage
// can be mutated exclusively. Any failed/throwing transfer invalidates the
// window: already-written texels may no longer represent the old view.
// The host MUST render its existing terrain fallback until a full refresh.
// Sink receives tightly packed float R32F metres (no implicit mip filtering).
template<class Upload>
bool publishGeometryClipmapHeights(GeometryClipmapHeightPages& pages,
        const GeometryClipmapHeightBatch& batch,
        std::optional<GeometryClipmapHeightWindow>& window,Upload&& upload) {
    if(!checkGeometryClipmapHeights(pages,batch,window)) return false;
    try {
        for(const auto& r:batch.uploads)
            if(!upload(r,std::span<const float>(batch.metres).subspan(r.firstTexel,size_t(r.width)*r.height))) {
                window.reset();return false;
            }
    } catch(...) {window.reset();throw;}
    window=batch.after;
    return true;
}

} // namespace nemi::render

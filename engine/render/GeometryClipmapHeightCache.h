// Shared world-aligned height pages and per-observer toroidal upload batches.
// Presentation-only; the sampler remains the single authoritative height source.
#pragma once
#include "engine/render/GeometryClipmap.h"
#include <algorithm>
#include <bitset>
#include <compare>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <utility>

namespace aiverse::render {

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

class GeometryClipmapHeightPages {
    static constexpr int64_t pageSide=16;
    struct Key {
        int64_t spacing=0,x=0,z=0;
        auto operator<=>(const Key&) const = default;
    };
    struct Page {
        std::array<int32_t,pageSide*pageSide> heights{};
        std::bitset<pageSide*pageSide> valid;
        std::list<Key>::iterator lru;
    };
public:
    using Sampler=std::function<int32_t(int64_t,int64_t)>;
    explicit GeometryClipmapHeightPages(Sampler sample, size_t maxPages=4096,
                                       int64_t worldLimitCm=kGeometryClipmapLimitCm,
                                       const void* sourceIdentity=nullptr)
        : sample_(std::move(sample)), capacity_(maxPages), worldLimit_(worldLimitCm),
          sourceIdentity_(sourceIdentity) {
        if(!sample_ || !capacity_ || capacity_>16384 ||
           worldLimit_<=0 || worldLimit_>kGeometryClipmapLimitCm)
            throw std::invalid_argument("GeometryClipmap height cache configuration");
    }
    GeometryClipmapHeightPages(const GeometryClipmapHeightPages&)=delete;
    GeometryClipmapHeightPages& operator=(const GeometryClipmapHeightPages&)=delete;

    // Call once at a stable source barrier. An epoch changes on world/base
    // replacement, rollback/restore (even to the same revision), or unknown
    // edits. Only supply a delta when it covers ALL changes since from.
    void advance(GeometryClipmapHeightStamp next,
                 const GeometryClipmapHeightDelta* delta=nullptr) {
        if(!next.epoch) throw std::invalid_argument("GeometryClipmap zero source epoch");
        if(stamp_ && *stamp_==next) {
            if(delta && !delta->dirty.empty())
                throw std::invalid_argument("GeometryClipmap edits without new revision");
            return;
        }
        if(stamp_ && next.epoch==stamp_->epoch && next.revision<stamp_->revision)
            throw std::invalid_argument("GeometryClipmap rollback requires a new epoch");
        const bool incremental=stamp_ && delta && delta->from==*stamp_ &&
            next.epoch==stamp_->epoch && next.revision>stamp_->revision &&
            delta->dirty.size()<=256;
        std::vector<GeometryClipmapHeightRect> dirty;
        if(incremental) {
            dirty.assign(delta->dirty.begin(),delta->dirty.end());
            for(const auto& r:dirty)
                if(r.minX>r.maxX || r.minZ>r.maxZ ||
                   r.minX< -kGeometryClipmapLimitCm || r.maxX>kGeometryClipmapLimitCm ||
                   r.minZ< -kGeometryClipmapLimitCm || r.maxZ>kGeometryClipmapLimitCm)
                    throw std::invalid_argument("GeometryClipmap invalid height dirty bounds");
        }
        if(incremental) {
            for(auto it=pages_.begin();it!=pages_.end();) {
                const auto& k=it->first;
                const int64_t x=k.x*pageSide*k.spacing,z=k.z*pageSide*k.spacing;
                const GeometryClipmapHeightRect bounds{x,z,x+(pageSide-1)*k.spacing,
                                                         z+(pageSide-1)*k.spacing};
                if(std::any_of(dirty.begin(),dirty.end(),[&](const auto& r){return r.intersects(bounds);})) {
                    lru_.erase(it->second.lru);it=pages_.erase(it);
                } else ++it;
            }
            previous_=stamp_;
        } else {
            pages_.clear();lru_.clear();previous_.reset();
        }
        dirty_=std::move(dirty);
        stamp_=next;
    }
    GeometryClipmapHeightStamp stamp() const {
        if(!stamp_) throw std::logic_error("GeometryClipmap source not initialized");
        return *stamp_;
    }
    bool canReuse(GeometryClipmapHeightStamp old) const noexcept {
        return stamp_ && (old==*stamp_ || (previous_ && old==*previous_));
    }
    std::span<const GeometryClipmapHeightRect> dirtySince(GeometryClipmapHeightStamp old) const {
        if(!canReuse(old)) throw std::logic_error("GeometryClipmap unknown height delta");
        if(old==*stamp_) return {};
        return dirty_;
    }
    size_t residentPages() const noexcept {return pages_.size();}
    size_t capacity() const noexcept {return capacity_;}
    int64_t worldLimitCm() const noexcept {return worldLimit_;}
    // Non-owning process-local identity; never serialized or dereferenced here.
    const void* sourceIdentity() const noexcept {return sourceIdentity_;}

    int32_t sampleCm(int64_t spacing,int64_t x,int64_t z) {
        (void)stamp();
        if(spacing<=0 || spacing>kGeometryClipmapLimitCm ||
           x< -worldLimit_ || x>worldLimit_ || z< -worldLimit_ || z>worldLimit_ ||
           x%spacing || z%spacing)
            throw std::out_of_range("GeometryClipmap height sample range/alignment");
        const int64_t ix=x/spacing,iz=z/spacing;
        const Key key{spacing,geometryClipmapFloorDiv(ix,pageSide),geometryClipmapFloorDiv(iz,pageSide)};
        auto it=pages_.find(key);
        if(it==pages_.end()) {
            lru_.push_front(key);
            try {
                it=pages_.try_emplace(key).first;
            } catch(...) {lru_.pop_front();throw;}
            it->second.lru=lru_.begin();
            if(pages_.size()>capacity_) {
                pages_.erase(lru_.back());lru_.pop_back();
            }
        } else lru_.splice(lru_.begin(),lru_,it->second.lru);
        auto& p=it->second;
        const auto local=geometryClipmapPositiveMod(iz,uint32_t(pageSide))*pageSide+
                         geometryClipmapPositiveMod(ix,uint32_t(pageSide));
        if(!p.valid.test(size_t(local))) {
            // Lazy per-sample fill avoids querying outside world bounds when
            // an edge page only partially intersects the supported extent.
            p.heights[size_t(local)]=sample_(x,z);
            p.valid.set(size_t(local));
        }
        return p.heights[size_t(local)];
    }
private:
    Sampler sample_;
    size_t capacity_;
    int64_t worldLimit_;
    const void* sourceIdentity_=nullptr;
    std::optional<GeometryClipmapHeightStamp> stamp_,previous_;
    std::vector<GeometryClipmapHeightRect> dirty_;
    std::list<Key> lru_;
    std::map<Key,Page> pages_;
};

struct GeometryClipmapHeightWindow {
    GeometryClipmapPlan plan{};
    GeometryClipmapHeightStamp stamp{};
    bool operator==(const GeometryClipmapHeightWindow&) const = default;
};

struct GeometryClipmapHeightUpload {
    uint32_t layer=0,x=0,z=0,width=0,height=0;
    size_t firstTexel=0; // tightly packed rows in batch.metres
};

struct GeometryClipmapHeightBatch {
    std::optional<GeometryClipmapHeightWindow> before;
    GeometryClipmapHeightWindow after;
    std::vector<GeometryClipmapHeightUpload> uploads;
    std::vector<float> metres;
};

inline constexpr size_t kGeometryClipmapMaxHeightTexels =
    size_t(kGeometryClipmapMaxLevels)*257*257;

inline void validateGeometryClipmapHeightPlan(const GeometryClipmapPlan& p,int64_t limit) {
    validateGeometryClipmapQuarter(p.quarterCells);
    if(!p.count || p.count>kGeometryClipmapMaxLevels)
        throw std::invalid_argument("GeometryClipmap height plan count");
    for(uint32_t i=0;i<p.count;++i) {
        const auto& l=p.levels[i];
        if(l.spacingCm<=0 || l.spacingCm>kGeometryClipmapLimitCm ||
           l.extentCm!=int64_t(4)*p.quarterCells*l.spacingCm ||
           l.originXcm< -limit || l.originZcm< -limit ||
           l.originXcm>limit-l.extentCm || l.originZcm>limit-l.extentCm ||
           l.originXcm%l.spacingCm || l.originZcm%l.spacingCm ||
           (i && l.spacingCm!=2*p.levels[i-1].spacingCm))
            throw std::invalid_argument("GeometryClipmap height plan extent");
    }
}

// Texels use global sample coordinates modulo (4q+1), not relative camera
// coordinates. Existing overlapping samples therefore stay in the same slot.
inline uint32_t geometryClipmapHeightTexel(int64_t worldCm,int64_t spacing,uint32_t side) {
    if(spacing<=0 || !side || worldCm%spacing)
        throw std::invalid_argument("GeometryClipmap height texel alignment");
    return geometryClipmapPositiveMod(worldCm/spacing,side);
}

// Full or incremental batch. Missing revision chain -> refresh all. The
// previous window is not modified until ALL uploads have succeeded. Returning
// nullopt means budget exceeded: no partial publication; keep fallback or
// retry at a larger budget. CPU cache warming is harmless.
inline std::optional<GeometryClipmapHeightBatch> prepareGeometryClipmapHeights(
    GeometryClipmapHeightPages& pages,const GeometryClipmapPlan& plan,
    const std::optional<GeometryClipmapHeightWindow>& old={},
    size_t maxTexels=kGeometryClipmapMaxHeightTexels) {
    validateGeometryClipmapHeightPlan(plan,pages.worldLimitCm());
    if(maxTexels>kGeometryClipmapMaxHeightTexels)
        throw std::invalid_argument("GeometryClipmap height upload budget");
    const auto stamp=pages.stamp();
    GeometryClipmapHeightBatch batch{old,{plan,stamp},{},{}};
    const uint32_t n=4*plan.quarterCells+1;
    const bool reusable=old && old->plan.count==plan.count &&
        old->plan.quarterCells==plan.quarterCells && pages.canReuse(old->stamp);
    if(reusable) validateGeometryClipmapHeightPlan(old->plan,pages.worldLimitCm());
    const auto dirty=reusable?pages.dirtySince(old->stamp):std::span<const GeometryClipmapHeightRect>{};
    std::vector<uint8_t> mask;
    for(uint32_t i=0;i<plan.count;++i) {
        const auto& l=plan.levels[i];
        const auto* prev=reusable?&old->plan.levels[i]:nullptr;
        if(prev && prev->spacingCm!=l.spacingCm) prev=nullptr;
        if(prev && prev->originXcm==l.originXcm && prev->originZcm==l.originZcm && dirty.empty())
            continue;
        mask.assign(size_t(n)*n,0);
        const int64_t sx=l.originXcm/l.spacingCm,sz=l.originZcm/l.spacingCm;
        const auto world=[&](uint32_t x,uint32_t z) {
            const int64_t gx=sx+geometryClipmapPositiveMod(int64_t(x)-sx,n);
            const int64_t gz=sz+geometryClipmapPositiveMod(int64_t(z)-sz,n);
            return std::pair{gx*l.spacingCm,gz*l.spacingCm};
        };
        size_t changed=0;
        for(uint32_t z=0;z<n;++z) for(uint32_t x=0;x<n;++x) {
            const auto [wx,wz]=world(x,z);
            const bool overlap=prev && wx>=prev->originXcm && wz>=prev->originZcm &&
                wx<=prev->originXcm+prev->extentCm && wz<=prev->originZcm+prev->extentCm;
            const bool changedHere=!overlap || std::any_of(dirty.begin(),dirty.end(),
                [&](const auto& r){return r.contains(wx,wz);});
            if(changedHere) {mask[size_t(z)*n+x]=1;++changed;}
        }
        if(changed>maxTexels-batch.metres.size()) return std::nullopt;
        // Decompose the physical dirty mask into non-overlapping rectangles;
        // a wrapped stripe becomes two rectangles rather than a full upload.
        for(uint32_t z=0;z<n;++z) for(uint32_t x=0;x<n;++x) {
            if(!mask[size_t(z)*n+x]) continue;
            uint32_t w=1,h=1;
            while(x+w<n && mask[size_t(z)*n+x+w]) ++w;
            while(z+h<n && std::all_of(mask.begin()+size_t(z+h)*n+x,
                   mask.begin()+size_t(z+h)*n+x+w,[](uint8_t v){return v!=0;})) ++h;
            batch.uploads.push_back({i,x,z,w,h,batch.metres.size()});
            for(uint32_t dz=0;dz<h;++dz) for(uint32_t dx=0;dx<w;++dx) {
                mask[size_t(z+dz)*n+x+dx]=0;
                const auto [wx,wz]=world(x+dx,z+dz);
                batch.metres.push_back(float(pages.sampleCm(l.spacingCm,wx,wz))*0.01f);
            }
        }
    }
    return batch;
}

// Publish through a caller-owned upload sink only when its backing storage
// can be mutated exclusively. Any failed/throwing transfer invalidates the
// window: already-written texels may no longer represent the old view.
// The host MUST render its existing terrain fallback until a full refresh.
// Sink receives tightly packed float R32F metres (no implicit mip filtering).
template<class Upload>
bool publishGeometryClipmapHeights(GeometryClipmapHeightPages& pages,
        const GeometryClipmapHeightBatch& batch,
        std::optional<GeometryClipmapHeightWindow>& window,Upload&& upload) {
    if(window!=batch.before || pages.stamp()!=batch.after.stamp) return false;
    const auto& plan=batch.after.plan;
    validateGeometryClipmapHeightPlan(plan,pages.worldLimitCm());
    const uint32_t n=4*plan.quarterCells+1;
    size_t cursor=0;
    for(const auto& r:batch.uploads) {
        if(r.layer>=plan.count || !r.width || !r.height || r.width>n || r.height>n ||
           r.x>n-r.width || r.z>n-r.height || r.firstTexel!=cursor ||
           size_t(r.width)*r.height>batch.metres.size()-cursor)
            throw std::invalid_argument("GeometryClipmap malformed height batch");
        cursor+=size_t(r.width)*r.height;
    }
    if(cursor!=batch.metres.size())
        throw std::invalid_argument("GeometryClipmap malformed height payload");
    try {
        for(const auto& r:batch.uploads) {
            const size_t count=size_t(r.width)*r.height;
            if(r.firstTexel>batch.metres.size() || count>batch.metres.size()-r.firstTexel ||
               !upload(r,std::span<const float>(batch.metres).subspan(r.firstTexel,count))) {
                window.reset();return false;
            }
        }
    } catch(...) {window.reset();throw;}
    window=batch.after;
    return true;
}

} // namespace aiverse::render

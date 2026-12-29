// Explicit expanded CPU caster publication using the existing BLAS cache and
// paged arena. GPU ownership/upload remains with the receiving renderer.
// Stable 2048-triangle input pages; exact comparison, not a hash certificate.
// Unchanged ordered pages share their original source/BLAS and offsets.
// What a page may hold and which have changed is Fledge: engine/fledge/gi_card.fdg.
#pragma once
#include "GiGpuPagedBvhArena.h"
#include "GiGpuBvhValidator.h"
#include <span>

namespace nemi::render {
class GiGpuPagedCasterPacket {
public:
    static constexpr size_t kPageTriangles=2048;
    static constexpr size_t kMaxTriangles=GiGpuBvh::kMaxPagedTriangles;
    const GiGpuPagedBvhArena::Stats& stats()const noexcept{return stats_;}
    size_t triangleCount()const noexcept{return previous_.size();}
    size_t pageCount()const noexcept{return arena_.pageCount();}
    void clear(){previous_.clear();builder_={};cache_={};arena_.clear();stats_={};}

    // Publication callback must return true only after actual GPU upload
    // acceptance. Refusal/validation failure leaves the committed CPU arena,
    // BLAS identities and exact input unchanged. The callback owns fences.
    template <class Publish> bool publish(std::span<const GiGpuBvhTri> input, Publish&& accept) {
        try {
            Next next;
            if (!prepare(input, next) || !accept(static_cast<const GiGpuBvh&>(next.plan.packet))) return false;
            take(std::move(next));
            return true;
        } catch (const std::exception&) {
            return false;
        }
    }

private:
    struct Next {
        std::vector<GiGpuBvhTri> input;
        GiChunkedGeometryBuilder builder;
        GiGpuChunkBvhCache cache;
        GiGpuPagedBvhArena::Plan plan;
    };
    bool prepare(std::span<const GiGpuBvhTri> input, Next& next) const;
    void take(Next&& next);

    std::vector<GiGpuBvhTri> previous_;
    GiChunkedGeometryBuilder builder_;
    GiGpuChunkBvhCache cache_;
    GiGpuPagedBvhArena arena_{GiGpuPagedBvhArena::kExpandedTriangleLimit,
                              GiGpuPagedBvhArena::kExpandedNodeLimit};
    GiGpuPagedBvhArena::Stats stats_{};
};
} // namespace nemi::render

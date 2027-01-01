// CPU-side per-chunk GPU BVH cache. Rebuilds triangle BLAS only for chunks whose
// immutable source pointer changed; packs a small top-level BVH over chunk roots.
// The returned GiGpuBvh uses the existing Metal 48-byte node/64-byte triangle ABI.
// A publish still uploads the combined buffers; per-chunk persistent GPU pages are
// a later stage and MUST be fenced before relocation or reuse.
// The trees are made in Fledge: engine/fledge/gi_tree.fdg.
#pragma once
#include "GiGpuBvh.h"
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>

namespace nemi::render {

class GiGpuChunkBvhCache {
public:
    struct Stats {
        size_t chunks=0, reused=0, rebuilt=0, removed=0;
        size_t triangles=0, packedNodes=0;
    };

    // If something is refused, all trees stay as they were.
    Stats refresh(const GiChunkedGeometrySnapshot& snapshot,
                  size_t maxTriangles=GiGpuBvh::kMaxTriangles);

    size_t chunkCount() const { return entries_.size(); }
    // Strongly owned source is retained even after the builder and old
    // GiChunkedGeometrySnapshot are destroyed, until the cache entry retires.
    std::shared_ptr<const StaticShadowGeometry> chunkSource(uint64_t id) const {
        auto it=entries_.find(id);
        return it==entries_.end()?nullptr:it->second->source;
    }

    const GiGpuBvh* chunkBvh(uint64_t id) const {
        auto it=entries_.find(id);
        return it==entries_.end()?nullptr:&it->second->blas;
    }

    // Small-scene GPU packet: TLAS internal nodes + single-child chunk references
    // followed by cached BLAS nodes. The Metal shader skips a missing second
    // child marked UINT32_MAX. Top-level root index stays 0.
    GiGpuBvh pack() const;

private:
    struct Entry {
        std::shared_ptr<const StaticShadowGeometry> source;
        GiBounds bounds{};
        GiGpuBvh blas;
    };
    std::map<uint64_t,std::shared_ptr<const Entry>> entries_;
};

} // namespace nemi::render

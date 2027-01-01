// Stable logical GPU BLAS pages for the existing flat Metal/Vulkan SSBO ABI.
//
// The old GiGpuChunkBvhCache::pack() relocates all downstream BLAS offsets
// whenever a preceding chunk changes size, forcing many GPU buffer uploads.
// This planner assigns each resident chunk independent, reusable spans within
// two long-lived GPU storage streams. An unchanged BLAS keeps its exact
// absolute triangle/node addresses; only a small reserved TLAS prefix changes.
// GPU shader still sees the existing GiGpuBvh flat 64B Tri / 48B Node layout.
// No device access here. The caller MUST wait for all submitted GI GPU tickets
// to complete before planning a changed packet, and only COMMIT after the
// RHI accepts the corresponding upload.
// This is SUBALLOCATED page streaming, not independent VkBuffer/MTLBuffer
// allocations per chunk or unbounded virtual memory.
// The code is Fledge: engine/fledge/gi_pages.fdg.
#pragma once
#include "GiGpuChunkBvhCache.h"
#include "GiGpuSparsePatch.h"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::render {

class GiGpuPagedBvhArena {
public:
    // Reserve a fixed TLAS head for <= 2048 local leaf chunks. First-level
    // GPU ray roots always start at node[0] without changing the shader ABI.
    static constexpr uint32_t kTlasCapacity=4096;
    static constexpr uint32_t kTriangleLimit=uint32_t(GiGpuBvh::kMaxTriangles);
    static constexpr uint32_t kNodeLimit=2*kTriangleLimit+4096;
    static constexpr uint32_t kExpandedTriangleLimit=uint32_t(GiGpuBvh::kMaxPagedTriangles);
    static constexpr uint32_t kExpandedNodeLimit=2*kExpandedTriangleLimit+4096;
    static constexpr uint32_t kMaxChunks=(kTlasCapacity+1)/2;

    struct Span {
        uint32_t first=0,capacity=0;
    };
    struct Page {
        Span triangles{},nodes{};
        uint32_t triangleCount=0,nodeCount=0;
        GiBounds bounds{};
        std::shared_ptr<const StaticShadowGeometry> source;
    };
    struct Stats {
        size_t reused=0,rewritten=0,relocated=0,added=0,removed=0;
        size_t relevantTriangles=0,physicalTriangles=0,physicalNodes=0;
        size_t tlasNodes=0,suballocatedPages=0,freeTriangleSlots=0,freeNodeSlots=0;
        bool compacted=false;
    };

private:
    struct State {
        std::vector<std::pair<uint64_t,Page>> pages; // by id
        std::vector<GiGpuBvhTri> triangles;
        std::vector<GiGpuBvhNode> nodes;
        std::vector<Span> freeTriangles,freeNodes;
        uint32_t triangleEnd=0,nodeEnd=kTlasCapacity;
    };
public:
    struct Plan {
        GiGpuBvh packet;
        Stats stats;
        bool accepted=false;
    private:
        friend class GiGpuPagedBvhArena;
        State next;
    };

    // Optional tighter physical address limits permit deterministic small
    // compaction tests without allocating thousands of triangles.
    explicit GiGpuPagedBvhArena(uint32_t triangleLimit=kTriangleLimit,
                                uint32_t nodeLimit=kNodeLimit);

    void clear() { state_=State{}; }
    size_t pageCount() const { return state_.pages.size(); }
    const Page* findPage(uint64_t id) const;

    // Build transactionally. If previous churn fragmented the physical
    // address space, make ONE fresh compact layout after a genuine completed
    // compute fence. The compacted candidate is STILL NOT COMMITTED until the
    // RHI has accepted its complete relocated BVH upload.
    Plan plan(const GiChunkedGeometrySnapshot& snapshot,
              const GiGpuChunkBvhCache& blasCache) const;

    void commit(Plan&& plan) {
        if(!plan.accepted)
            throw std::invalid_argument("unaccepted GI GPU page layout");
        state_=std::move(plan.next);
    }

private:
    State state_;
    uint32_t triangleLimit_=kTriangleLimit;
    uint32_t nodeLimit_=kNodeLimit;
};

} // namespace nemi::render

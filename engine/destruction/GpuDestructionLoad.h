#pragma once
// SHATTER D3: GPU twins of the area damage kernel and the load paths of engine/destruction/Load.h on Metal, Vulkan
// and GLES 3.1 compute (engine/compute/shaders/load_paths.fdg). Pure 32-bit integer arithmetic and integer atomics (order
// independent sums, minimum-index parents), so every output is bit-identical to areaDamageReference and
// loadPathsReference in both numeric modes (catalog check BitExact).
//
//   area:  one thread per chunk, loops the requests (<= 64), writes the saturating sum of hits.
//   load:  init (level 0 for anchors, load = mass) -> one BFS pass per layer (a chunk without a level takes level L+1
//          and the lowest neighbour at level L as parent; a counter records progress) -> one accumulation pass per
//          layer, deepest first (atomicAdd of the chunk's load into its parent's; shared load: split over all its
//          supports, remainder to the lowest, the same integer expressions as loadPathsReference(g, true)); with
//          heights a neighbour above the chunk is never its support (both BFS and shared accumulation), the BFS
//          passes find the longest support chains, every supported neighbour below is a support and a parent pass
//          picks the lowest of them.
//   bend:  one thread per chunk after the accumulation (heights and boxes): the bending stress of bendingStress,
//          64-bit products, sums and divisions in two 32-bit words (wide.fdg), bit-identical.
// Passes beyond the real depth change nothing, so `depth` may be any upper bound (the chunk count is always one).
#include "engine/destruction/Load.h"
#include "engine/compute/shaders/generated/load_paths.h"
#include "engine/spatial/GpuQuery.h"
#include <array>
#include <initializer_list>

namespace nemi::destruction {

struct alignas(16) GpuDestructionParams {
    std::array<std::uint32_t, 4> info{};  // count (chunks), requests, level, adjacency base (n + 1)
};
static_assert(sizeof(GpuDestructionParams) == 16);

// Caller-owned storage buffers, nonaliasing.
struct GpuAreaDamageBuffers {
    gfx::BufferHandle chunks;    // AreaChunk per chunk
    gfx::BufferHandle requests;  // AreaRequest per request
    gfx::BufferHandle hits;      // uint per chunk
};
struct GpuLoadBuffers {
    gfx::BufferHandle massAnchor;  // uint per chunk: mass | anchor << 31
    gfx::BufferHandle graph;       // uint: offsets[n + 1] then adjacency
    gfx::BufferHandle level, parent, load;  // uint per chunk
    gfx::BufferHandle counter;     // one uint (BFS progress, for callers that read it back)
};

class GpuDestructionLoad {
    enum class Pass : std::uint32_t { Area, Init, Bfs, Accumulate, AccumulateShared, Parent, Bend, Total };
    std::array<gfx::ComputeHandle, std::size_t(Pass::Total)> kernels_{};
    gfx::Device* owner_ = nullptr;
    bool encode(gfx::Device& d, Pass pass, std::initializer_list<gfx::BufferHandle> buffers,
                const GpuDestructionParams& p, std::uint32_t threads) {
        if (!d.beginCompute(kernels_[std::size_t(pass)])) return false;
        std::uint32_t slot = 0;
        for (auto h : buffers) d.setComputeBuffer(slot++, h);
        d.setComputeUniforms(&p, sizeof p);
        const bool ok = d.dispatchChecked(threads);
        d.endCompute();
        return ok;
    }
    bool ready(gfx::Device& d) const {
        if (owner_ != &d || !d.frameSerial()) return false;
        for (auto k : kernels_)
            if (!k.valid()) return false;
        return true;
    }

public:
    GpuDestructionLoad() = default;
    GpuDestructionLoad(const GpuDestructionLoad&) = delete;
    GpuDestructionLoad& operator=(const GpuDestructionLoad&) = delete;
    static bool supported(const gfx::Device& d) {
        return spatial::GpuFlatQuery::supported(d) &&
               (d.info().backend != gfx::Backend::GLES3 || d.supportsGlesComputeResources(4, 0));
    }
    bool initialize(gfx::Device& d) {
        if ((owner_ && owner_ != &d) || !supported(d)) return false;
        if (owner_ == &d && kernels_.back().valid()) return true;
        owner_ = &d;
        using namespace compute::load_paths;
        const compute::Kernel kernels[] = {damage(), begin(), nextLayer(), passDown(), shareDown(), findBelow(), compute::load_paths::bending()};
        for (std::size_t i = 0; i < kernels_.size(); ++i) {
            kernels_[i] = spatial::gpu_query_detail::createKernel(d, kernels[i], "SHATTER destruction load");
            if (!kernels_[i].valid()) {
                shutdown(d);
                return false;
            }
        }
        return true;
    }
    // hits[i] = saturating sum of areaHit(chunks[i], requests[r]). Inputs validated as for areaDamageReference.
    bool areaDamage(gfx::Device& d, const GpuAreaDamageBuffers& b, std::uint32_t chunkCount, std::uint32_t requestCount) {
        using spatial::gpu_query_detail::bufferFits;
        if (!ready(d) || !chunkCount || chunkCount > kMaxLoadChunks * 4 || requestCount > kMaxAreaRequests) return false;
        if (b.chunks == b.requests || b.chunks == b.hits || b.requests == b.hits) return false;
        if (!bufferFits(d, b.chunks, std::size_t(chunkCount) * sizeof(AreaChunk)) ||
            !bufferFits(d, b.requests, std::size_t(std::max(requestCount, 1u)) * sizeof(AreaRequest)) ||
            !bufferFits(d, b.hits, std::size_t(chunkCount) * 4))
            return false;
        GpuDestructionParams p{};
        p.info = {chunkCount, requestCount, 0, 0};
        return encode(d, Pass::Area, {b.chunks, b.requests, b.hits}, p, chunkCount);
    }
    // Encodes init, `depth` BFS passes and `depth` accumulation passes (deepest first). `graph` holds the offsets
    // (n + 1) followed by the adjacency of a valid LoadGraph; massAnchor[i] = mass | anchor << 31. With `directed`
    // the heights (n) follow the adjacency and a chunk is supported only from below (LoadGraph::height).
    bool loadPaths(gfx::Device& d, const GpuLoadBuffers& b, std::uint32_t chunkCount, std::uint32_t adjacencyCount,
                   std::uint32_t depth, bool shared = false, bool directed = false) {
        using spatial::gpu_query_detail::bufferFits;
        if (!ready(d) || !chunkCount || chunkCount > kMaxLoadChunks || depth > chunkCount) return false;
        const gfx::BufferHandle all[] = {b.massAnchor, b.graph, b.level, b.parent, b.load, b.counter};
        for (std::size_t i = 0; i < 6; ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (all[i] == all[j]) return false;
        const std::size_t n = chunkCount;
        if (!bufferFits(d, b.massAnchor, n * 4) || !bufferFits(d, b.graph, (n + 1 + adjacencyCount + (directed ? n : 0)) * 4) ||
            !bufferFits(d, b.level, n * 4) || !bufferFits(d, b.parent, n * 4) || !bufferFits(d, b.load, n * 4) ||
            !bufferFits(d, b.counter, 4))
            return false;
        GpuDestructionParams p{};
        p.info = {chunkCount, directed ? 1u : 0u, 0, chunkCount + 1};
        if (!encode(d, Pass::Init, {b.massAnchor, b.level, b.parent, b.load}, p, chunkCount)) return false;
        for (std::uint32_t level = 0; level < depth; ++level) {
            p.info[2] = level;
            if (!encode(d, Pass::Bfs, {b.graph, b.level, b.parent, b.counter}, p, chunkCount)) return false;
        }
        if (directed && !encode(d, Pass::Parent, {b.graph, b.level, b.parent}, p, chunkCount)) return false;
        for (std::uint32_t level = depth; level >= 1; --level) {
            p.info[2] = level;
            if (shared ? !encode(d, Pass::AccumulateShared, {b.graph, b.level, b.load}, p, chunkCount)
                       : !encode(d, Pass::Accumulate, {b.level, b.parent, b.load}, p, chunkCount))
                return false;
        }
        return true;
    }
    // Bending stress per chunk (Load.h bendingStress) from the level and load buffers of a finished loadPaths with
    // heights. `graph` = offsets (n + 1), adjacency, heights (n), boxes (6 n: lo x y z, hi x y z, Q8, int bits).
    bool bending(gfx::Device& d, gfx::BufferHandle graph, gfx::BufferHandle level, gfx::BufferHandle load, gfx::BufferHandle bend,
                 std::uint32_t chunkCount, std::uint32_t adjacencyCount) {
        using spatial::gpu_query_detail::bufferFits;
        if (!ready(d) || !chunkCount || chunkCount > kMaxLoadChunks) return false;
        const gfx::BufferHandle all[] = {graph, level, load, bend};
        for (std::size_t i = 0; i < 4; ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (all[i] == all[j]) return false;
        const std::size_t n = chunkCount;
        if (!bufferFits(d, graph, (n + 1 + adjacencyCount + n * 7) * 4) || !bufferFits(d, level, n * 4) ||
            !bufferFits(d, load, n * 4) || !bufferFits(d, bend, n * 4))
            return false;
        GpuDestructionParams p{};
        p.info = {chunkCount, 1u, 0, chunkCount + 1};
        return encode(d, Pass::Bend, {graph, level, load, bend}, p, chunkCount);
    }
    void shutdown(gfx::Device& d) {
        if (owner_ != &d) return;
        for (auto& k : kernels_) {
            if (k.valid()) d.destroyCompute(k);
            k = {};
        }
        owner_ = nullptr;
    }
};

}  // namespace nemi::destruction

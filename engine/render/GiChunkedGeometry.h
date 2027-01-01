// Immutable GI ray-query snapshot of individually replaceable world chunks.
// StaticShadowGeometry BVHs are built ONLY for changed chunks; publishing a snapshot
// rebuilds the small top-level BVH, sharing untouched chunk allocations.
// Suitable for terrain tiles, fallen-tree proxies, buildings and cave segments.
// This is render-presentation data, not an authoritative ECS state.
// The code is Fledge: engine/fledge/gi_tree.fdg.
#pragma once
#include "GiTraceGeometry.h"
#include "GiUpdateScheduler.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <memory>
#include <utility>
#include <vector>

namespace nemi::render {

class GiChunkedGeometrySnapshot {
public:
    struct Chunk {
        uint64_t id = 0;
        GiBounds bounds{};
        std::shared_ptr<const StaticShadowGeometry> geometry;
        uint32_t triangles = 0;
    };
    struct QueryStats { uint32_t nodes = 0, chunks = 0; };

    GiTraceGeometryView traceView() const { return {this, &queryView}; }
    size_t chunkCount() const { return chunks_.size(); }
    size_t triangleCount() const {
        size_t total = 0;
        for (const auto& c : chunks_) total += c.triangles;
        return total;
    }

    // The boxes of the chunks in the order of their ids.
    const std::vector<GiBounds>& boxes() const { return boxes_; }

    // Stable immutable chunk enumeration; use geometry pointer identity for
    // incremental CPU BVH cache reuse across consecutive scene publications.
    // The callback MUST NOT mutate the borrowed source geometry.
    template<class Fn> void forEachChunk(Fn&& visitor) const {
        for (const auto& chunk : chunks_)
            visitor(chunk.id, chunk.bounds, *chunk.geometry);
    }

    // Strong immutable ownership for asynchronous GPU BLAS caches. The
    // callback receives shared_ptr<const ...> without extending its lifetime
    // past the caller unless it explicitly keeps a copy.
    template<class Fn> void forEachChunkShared(Fn&& visitor) const {
        for (const auto& chunk : chunks_)
            visitor(chunk.id, chunk.bounds, chunk.geometry);
    }

    // Immutable resident subset, reusing the exact cached per-chunk BVH
    // pointers. No triangle regeneration, no source mutation, stable IDs.
    template<class Predicate>
    GiChunkedGeometrySnapshot filteredChunks(Predicate&& admit) const {
        GiChunkedGeometrySnapshot result;
        result.chunks_.reserve(chunks_.size());
        for (const Chunk& chunk:chunks_)
            if (admit(chunk.id,chunk.bounds,chunk.triangles))
                result.chunks_.push_back(chunk);
        result.rebuild();
        return result;
    }

    // Offline/scene-change-only extraction for small GPU reference scenes.
    // Stable chunk-ID order; per-chunk geometry retains original surface/material IDs.
    // Production GPU BVH/clipmap path must NOT flatten large worlds per frame.
    template<class Fn> void forEachTriangle(Fn&& visitor) const {
        for (const auto& chunk : chunks_) {
            for (const auto& t : chunk.geometry->triangles) {
                const auto& albedos = chunk.geometry->albedos;
                const float3 color = t.surface < albedos.size()
                    ? albedos[t.surface] : float3{};
                visitor(t, color);
            }
        }
    }

    // Stable chunk ownership is useful when verifying incremental rebuilds.
    const StaticShadowGeometry* findChunk(uint64_t id) const {
        auto it = std::lower_bound(chunks_.begin(), chunks_.end(), id,
            [](const Chunk& c, uint64_t key) { return c.id < key; });
        return it != chunks_.end() && it->id == id ? it->geometry.get() : nullptr;
    }

    // Closest BVH hit, with surface normal and diffuse albedo from the chosen chunk.
    // This matches StaticShadowGeometry::distance, allowing a single GI tracer to
    // evaluate an immutable full-scene snapshot or this incremental chunk snapshot.
    float distance(float3 origin, float3 direction, float limit,
                   float3* normal = nullptr, float3* albedo = nullptr,
                   QueryStats* stats = nullptr) const;

private:
    friend class GiChunkedGeometryBuilder;
    static float queryView(const void* user, float3 origin, float3 direction,
                           float limit, float3* normal, float3* albedo) {
        return static_cast<const GiChunkedGeometrySnapshot*>(user)->distance(
            origin,direction,limit,normal,albedo);
    }
    // As gi_tree.GiNode: the leaves have up to 4 chunks and name places in order_.
    struct Node { float4 lo{}, hi{}; int32_t left = 0, right = 0, first = 0, count = 0; };
    void rebuild();

    std::vector<Chunk> chunks_; // sorted by stable id
    std::vector<GiBounds> boxes_; // of the chunks
    std::vector<int32_t> order_;
    std::vector<Node> nodes_;
};

class GiChunkedGeometryBuilder {
public:
    // Replacing exactly one chunk rebuilds only that chunk's triangle BVH.
    // Empty triangle input removes the chunk. All source coordinates are world-space.
    void replace(uint64_t id, std::vector<StaticShadowGeometry::Triangle> triangles,
                 std::vector<float3> albedos);

    bool remove(uint64_t id) { return chunks_.erase(id)!=0; }
    size_t chunkCount() const { return chunks_.size(); }

    GiChunkedGeometrySnapshot publish() const {
        GiChunkedGeometrySnapshot snapshot;
        snapshot.chunks_.reserve(chunks_.size());
        for (const auto& [id, chunk]:chunks_) snapshot.chunks_.push_back(chunk);
        snapshot.rebuild();
        return snapshot;
    }

private:
    std::map<uint64_t,GiChunkedGeometrySnapshot::Chunk> chunks_;
};

} // namespace nemi::render

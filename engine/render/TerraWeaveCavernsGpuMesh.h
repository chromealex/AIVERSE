#pragma once
// GPU twins of the TerraWeave Caverns density and marching-tetrahedra mesh (engine/world/TerraWeaveCavernsMesh.h),
// Vulkan / GLES 3.1 / Metal from one kernel body. Both are bit-identical to the CPU.
//  - Density (points and chunk grid): caveFieldCmUnchecked. The field is the signed-centimetre authority, so every
//    hash, floor division, Q16 projection and truncating division gives the CPU's int64 result. Values that provably
//    fit 32 bits take int32 paths (the chance roll, the jitter, floor division of in-range coordinates, the Q16
//    projection as a 16-step division, the final division by 2r); anything else falls back to the int64 emulation
//    of engine/compute/shaders/wide.fdg. The hash mixes of a cell's coordinates are shared by its five salted hashes.
//  - Mesh: one thread per crossing lattice edge (edgeVertices: the exact rational crossing rounded half away from
//    zero, a tie flag, the integer field gradient at +-spacing/2), then one cheap thread per cube (emitTriangles:
//    the CPU's classification, triangle order and orientation, as references to edge vertices). gpuCaveCompact on the
//    CPU turns the references into the CaveMesh with the CPU's formulas: normals from the integer gradients in
//    double, the zero-area cull, and the rare tie vertices (exact x.5, where the CPU's double llround decides)
//    recomputed by caveEdgeVertex in the mesher's own argument order. The result equals generateCaveMesh exactly.
// Flow: gridValues (n+1)^3 samples -> countTriangles per cube and edgeMasks per node -> CPU gpuCavePrefix and
// gpuCaveEdgeTable -> edgeVertices -> emitTriangles -> gpuCaveCompact.
// Mobile GPUs kill long dispatches (Adreno 610: KGSL timestamp timeout). gridValues and edgeVertices take a window
// (first, count) so a chunk can be split over several submissions; kGridPassSamples / kEdgePassVertices are the
// recommended sizes. Per-thread work is bounded: one field evaluation per sample, six per edge vertex, none in emit.
#include "engine/compute/shaders/generated/caves.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/world/TerraWeaveCavernsMesh.h"
#include <algorithm>
#include <array>
#include <optional>
#include <vector>

namespace nemi::terraweave::caverns {

struct alignas(16) GpuCaveParams {
    std::array<uint32_t, 4> info{};    // count (points / samples / cubes), cellCm, tunnelRadiusCm, chamberRadiusCm
    std::array<uint32_t, 4> chance{};  // tunnelChance, chamberChance, seed lo, seed hi
    std::array<uint32_t, 4> band{};    // minYcm lo, hi, maxYcm lo, hi
    std::array<uint32_t, 4> chunk{};   // resolution, spacingCm
    std::array<uint32_t, 4> origin{};  // origin x lo, hi, y lo, hi
    std::array<uint32_t, 4> originZ{}; // origin z lo, hi
};

inline GpuCaveParams gpuCaveParams(const Settings& s, uint32_t count) {
    validate(s);
    GpuCaveParams p;
    p.info = {count, uint32_t(s.cellCm), uint32_t(s.tunnelRadiusCm), uint32_t(s.chamberRadiusCm)};
    p.chance = {s.tunnelChance, s.chamberChance, uint32_t(s.seed), uint32_t(s.seed >> 32)};
    const uint64_t lo = uint64_t(s.minYcm), hi = uint64_t(s.maxYcm);
    p.band = {uint32_t(lo), uint32_t(lo >> 32), uint32_t(hi), uint32_t(hi >> 32)};
    return p;
}
// Chunk lattice as generateCaveMeshSampled lays it out (same validation and extent checks).
inline GpuCaveParams gpuCaveChunkParams(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm) {
    validate(s);
    if (resolution == 0 || resolution > 64 || spacingCm <= 0 || spacingCm > 10000)
        throw std::invalid_argument("TerraWeave Caverns mesh settings");
    const int64_t span = int64_t(resolution) * spacingCm, maxKey = (kLimitCm - span - spacingCm) / span;
    if (key.x < -maxKey || key.x > maxKey || key.y < -maxKey || key.y > maxKey || key.z < -maxKey || key.z > maxKey)
        throw std::out_of_range("TerraWeave Caverns mesh extent");
    GpuCaveParams p = gpuCaveParams(s, 0);
    p.chunk = {resolution, uint32_t(spacingCm), 0, 0};
    const uint64_t ox = uint64_t(key.x * span), oy = uint64_t(key.y * span), oz = uint64_t(key.z * span);
    p.origin = {uint32_t(ox), uint32_t(ox >> 32), uint32_t(oy), uint32_t(oy >> 32)};
    p.originZ = {uint32_t(oz), uint32_t(oz >> 32), 0, 0};
    return p;
}

// Exclusive prefix of the per-cube counts; returns the triangle total.
inline uint32_t gpuCavePrefix(const std::vector<uint32_t>& counts, std::vector<uint32_t>& offsets) {
    offsets.resize(counts.size());
    uint32_t total = 0;
    for (size_t i = 0; i < counts.size(); ++i) { offsets[i] = total; total += counts[i]; }
    return total;
}
// Edge vertex table from the per-node crossing masks (GpuCaveMesh::edgeMasks): table[node] = first edge vertex << 7 |
// mask, ids[e] = node * 8 + direction for each crossing edge in node order. Returns the edge vertex count.
inline uint32_t gpuCaveEdgeTable(const std::vector<uint32_t>& masks, std::vector<uint32_t>& table, std::vector<uint32_t>& ids) {
    table.resize(masks.size());
    ids.clear();
    for (size_t node = 0; node < masks.size(); ++node) {
        const uint32_t mask = masks[node] & 127u;
        table[node] = uint32_t(ids.size()) << 7 | mask;
        for (uint32_t k = 0; k < 7; ++k)
            if (mask >> k & 1u) ids.push_back(uint32_t(node) << 3 | k);
    }
    return uint32_t(ids.size());
}
inline constexpr int kCaveEdgeDirs[7][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {1, 1, 0}, {1, 0, 1}, {0, 1, 1}, {1, 1, 1}};
// Edge vertices (8 ints each, GpuCaveMesh::edgeVertices) and candidate triangles (3 references each,
// emitTriangles) to the CPU mesh: same vertices, normals, culling and layout as generateCaveMeshSampled with field.
// ties (optional) counts triangle vertices that sat on an exact x.5 and were recomputed on the CPU.
template <class Field>
inline CaveMesh gpuCaveCompact(const Field& field, ChunkKey3 key, uint32_t resolution, int32_t spacingCm, const std::vector<int32_t>& edges,
                               const std::vector<int32_t>& tris, uint32_t total, size_t* ties = nullptr) {
    CaveMesh out; out.key = key;
    const int64_t span = int64_t(resolution) * spacingCm;
    const PointCm origin{key.x * span, key.y * span, key.z * span};
    const uint32_t n = resolution + 1;
    size_t tieCount = 0;
    const auto vertex = [&](int32_t ref) -> MeshVertex {
        const int32_t* e = edges.data() + size_t(uint32_t(ref) >> 1) * 8;
        if (!e[7]) return caveMeshVertex({origin.x + e[0], origin.y + e[1], origin.z + e[2]}, origin, double(e[3]), double(e[4]), double(e[5]));
        ++tieCount;
        const uint32_t node = uint32_t(e[6]) >> 3, k = uint32_t(e[6]) & 7u;
        const PointCm lo{origin.x + int64_t(node % n) * spacingCm, origin.y + int64_t(node / n % n) * spacingCm,
                         origin.z + int64_t(node / (n * n)) * spacingCm};
        const PointCm hi{lo.x + kCaveEdgeDirs[k][0] * spacingCm, lo.y + kCaveEdgeDirs[k][1] * spacingCm, lo.z + kCaveEdgeDirs[k][2] * spacingCm};
        const int64_t vlo = field(lo), vhi = field(hi);
        return ref & 1 ? caveEdgeVertex(field, origin, spacingCm, hi, vhi, lo, vlo) : caveEdgeVertex(field, origin, spacingCm, lo, vlo, hi, vhi);
    };
    for (uint32_t t = 0; t < total; ++t) {
        const int32_t* r = tris.data() + size_t(t) * 3;
        const MeshVertex a = vertex(r[0]), b = vertex(r[1]), c = vertex(r[2]);
        if (caveFacetDegenerate(a, b, c)) continue;
        const uint32_t base = uint32_t(out.vertices.size());
        out.vertices.insert(out.vertices.end(), {a, b, c});
        out.indices.insert(out.indices.end(), {base, base + 1, base + 2});
    }
    if (ties) *ties = tieCount;
    return out;
}
inline CaveMesh gpuCaveCompact(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm, const std::vector<int32_t>& edges,
                               const std::vector<int32_t>& tris, uint32_t total, size_t* ties = nullptr) {
    return gpuCaveCompact([&](PointCm p) { return caveFieldCmUnchecked(s, p); }, key, resolution, spacingCm, edges, tris, total, ties);
}

class GpuCaveMesh {
    spatial::GpuKernelSet set_;
    enum K { Points, Grid, Count, EdgeMask, EdgeVerts, Emit };
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    // Chunk mesh kernels. Every per-thread cost is bounded (see the header), so they run on every supported device.
    static bool meshSupported(const gfx::Device& d) { return supported(d); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::caves::atPoints(), compute::caves::onGrid(), compute::caves::count(),
             compute::caves::crossedEdges(), compute::caves::vertices(), compute::caves::triangles()}, "GPU cave density and mesh");
    }
    // points: 3 x int64 per point; values: int64 per point (caveFieldCmUnchecked). p from gpuCaveParams(s, count).
    bool field(gfx::Device& d, gfx::BufferHandle points, gfx::BufferHandle values, const GpuCaveParams& p) {
        const uint32_t n = p.info[0];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries || !spatial::gpuBuffersDistinct({points, values})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, points, size_t(n) * 24) || !bufferFits(d, values, size_t(n) * 8)) return false;
        return set_.encode(d, Points, {points, values}, &p, sizeof p, n);
    }
    // Recommended window sizes for one submission on mobile GPUs (one field evaluation per sample, six per edge
    // vertex). Desktop GPUs can pass 0 (everything in one dispatch).
    static constexpr uint32_t kGridPassSamples = 8192;
    static constexpr uint32_t kEdgePassVertices = 2048;
    static uint32_t sampleCount(const GpuCaveParams& p) { const uint32_t n = p.chunk[0] + 1; return n * n * n; }
    static uint32_t cubeCount(const GpuCaveParams& p) { return p.chunk[0] * p.chunk[0] * p.chunk[0]; }
    static uint32_t passCount(uint32_t total, uint32_t perPass) { return perPass ? (total + perPass - 1) / perPass : (total ? 1u : 0u); }
    // samples: int64 per lattice node ((resolution+1)^3, x fastest). p from gpuCaveChunkParams. Writes samples
    // [first, first + count) (count 0 = to the end).
    bool gridValues(gfx::Device& d, gfx::BufferHandle samples, const GpuCaveParams& p, uint32_t first = 0, uint32_t count = 0) {
        if (!set_.ready(d) || !d.frameSerial() || !p.chunk[0]) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, samples, size_t(sampleCount(p)) * 8)) return false;
        const uint32_t all = sampleCount(p);
        if (first >= all) return false;
        GpuCaveParams q = p;
        q.chunk[2] = first;
        q.chunk[3] = count ? std::min(all, first + count) : all;
        return set_.encode(d, Grid, {samples}, &q, sizeof q, q.chunk[3] - first);
    }
    bool countTriangles(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle counts, const GpuCaveParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.chunk[0] || !spatial::gpuBuffersDistinct({samples, counts})) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, counts, size_t(cubeCount(p)) * 4)) return false;
        return set_.encode(d, Count, {samples, counts}, &p, sizeof p, cubeCount(p));
    }
    // masks: uint per lattice node, input of gpuCaveEdgeTable.
    bool edgeMasks(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle masks, const GpuCaveParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.chunk[0] || !spatial::gpuBuffersDistinct({samples, masks})) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, masks, size_t(sampleCount(p)) * 4)) return false;
        return set_.encode(d, EdgeMask, {samples, masks}, &p, sizeof p, sampleCount(p));
    }
    // ids: gpuCaveEdgeTable's list (edgeCount entries); edges: 8 ints per edge vertex. Writes edge vertices
    // [first, first + count) (count 0 = to the end).
    bool edgeVertices(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle ids, gfx::BufferHandle edges, uint32_t edgeCount,
                      const GpuCaveParams& p, uint32_t first = 0, uint32_t count = 0) {
        if (!set_.ready(d) || !d.frameSerial() || !p.chunk[0] || first >= edgeCount || !spatial::gpuBuffersDistinct({samples, ids, edges})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, ids, size_t(edgeCount) * 4) || !bufferFits(d, edges, size_t(edgeCount) * 32)) return false;
        GpuCaveParams q = p;
        q.chunk[2] = first;
        q.chunk[3] = count ? std::min(edgeCount, first + count) : edgeCount;
        return set_.encode(d, EdgeVerts, {samples, ids, edges}, &q, sizeof q, q.chunk[3] - first);
    }
    // offsets: gpuCavePrefix of the counts; table: gpuCaveEdgeTable; tris: 3 ints per candidate triangle.
    bool emitTriangles(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle offsets, gfx::BufferHandle table,
                       gfx::BufferHandle tris, uint32_t total, const GpuCaveParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.chunk[0] || !total || !spatial::gpuBuffersDistinct({samples, offsets, table, tris})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, table, size_t(sampleCount(p)) * 4) || !bufferFits(d, tris, size_t(total) * 12)) return false;
        return set_.encode(d, Emit, {samples, offsets, table, tris}, &p, sizeof p, cubeCount(p));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::terraweave::caverns

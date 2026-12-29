// Modeling library: GPU twin of volume surface extraction (volumeCsgGeometry in libraries/modeling/VolumeCsg.cpp),
// Vulkan / GLES 3.1 / Metal from one kernel body.
//
// The CPU meshes a volume with the shared Caverns marching tetrahedra (generateCaveMeshSampled, one chunk of up to 64
// cells: the whole volume up to 64 cells, otherwise one 16-cell brick at a time). Its sampler is the float node lattice
// of the volume, trilinearly interpolated and rounded to integer micrometres. This twin runs the Caverns GPU mesh
// pipeline (engine/render/TerraWeaveCavernsGpuMesh.h: per-cube counts and per-node edge masks, CPU prefix and edge
// table, one thread per crossing edge, emission as edge references in the CPU's order, gpuCaveCompact) with two
// modeling kernels in place of the cave field:
//  - quantize: chunk samples llround(double(value) * 1e6) from the lattice, computed exactly in integers from the
//    float bits (mantissa * 10^6, then a rounding shift), so samples are bit-identical to the CPU for the same lattice;
//  - edge vertices: the Caverns edge kernel with its gradient probe on the same trilinear lattice sampler (float,
//    std::lerp's formula, then the exact quantize). Edges whose samples exceed +-2e7 um (20 lattice units, where the
//    kernel's int32 crossing arithmetic would overflow) are flagged like exact ties and recomputed on the CPU.
// gpuVolumeMeshCompact finishes with the CPU sampler, so ties and flagged edges take the CPU's own formula.
// Check: Tolerance (derived visual geometry; GPU float trilinear may differ from the CPU's in the last bit, which moves
// a gradient by a micrometre). Fixture: tests/render/compute_gpu_modeling_fixture.h, which also runs the whole GPU
// volume (GpuSdfField lattice -> this mesh) against the CPU mesh within a geometric tolerance.
#pragma once
#include "engine/compute/shaders/generated/caves.h"
#include "engine/compute/shaders/generated/volume_mesh.h"
#include "GpuSdfField.h"
#include "SdfField.h"
#include "engine/render/TerraWeaveCavernsGpuMesh.h"
#include <cmath>

namespace nemi::modeling {

// Leading fields are the Caverns kernel parameters (GpuCaveParams layout); lattice is the volume node lattice.
struct alignas(16) GpuVolumeMeshParams {
    terraweave::caverns::GpuCaveParams cave{};
    std::array<uint32_t, 4> lattice{};   // n (cells per axis; the lattice has n + 1 nodes per axis), 0, 0, 0
};

// One chunk of a volume with n cells per axis: the whole volume (n <= 64, key 0, resolution n) or a brick
// (key = brick index, resolution 16). Same extent rules as generateCaveMeshSampled with 100 cm per cell.
inline GpuVolumeMeshParams gpuVolumeMeshParams(uint32_t n, terraweave::caverns::ChunkKey3 key, uint32_t resolution) {
    GpuVolumeMeshParams p;
    p.cave = terraweave::caverns::gpuCaveChunkParams({}, key, resolution, 100);
    p.lattice = {n, 0, 0, 0};
    return p;
}

// The CPU sampler of volumeCsgGeometry on a lattice of (n + 1)^3 node values (x fastest).
inline int64_t volumeMeshSample(const std::vector<float>& lattice, int n, terraweave::caverns::PointCm q) {
    return int64_t(std::llround(double(sdf_detail::trilinear(lattice, n + 1, float(q.x) * .01f, float(q.y) * .01f, float(q.z) * .01f)) * 1000000.));
}
// Edge vertices and candidate triangles from GpuVolumeMesh to the CPU mesh layout of generateCaveMeshSampled.
inline terraweave::caverns::CaveMesh gpuVolumeMeshCompact(const std::vector<float>& lattice, int n, terraweave::caverns::ChunkKey3 key,
                                                          uint32_t resolution, const std::vector<int32_t>& edges, const std::vector<int32_t>& tris,
                                                          uint32_t total, size_t* ties = nullptr) {
    if (ties) *ties = terraweave::caverns::gpuCaveTies(edges, tris, total);
    return terraweave::caverns::caveMeshFromEdgesSampled({}, key, resolution, 100, [&](terraweave::caverns::PointCm q) { return volumeMeshSample(lattice, n, q); },
                                                         edges, std::span(tris).first(size_t(total) * 3));
}

// Flow: quantize -> countTriangles + edgeMasks -> CPU gpuCavePrefix + gpuCaveEdgeTable -> edgeVertices ->
// emitTriangles -> gpuVolumeMeshCompact.
class GpuVolumeMesh {
    spatial::GpuKernelSet set_;
    enum K { Quantize, Count, EdgeMask, EdgeVerts, Emit };
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::volume_mesh::samplesOf(), compute::caves::count(), compute::caves::crossedEdges(),
             compute::volume_mesh::vertices(), compute::caves::triangles()}, "GPU modeling volume mesh");
    }
    static constexpr uint32_t kEdgePassVertices = terraweave::caverns::GpuCaveMesh::kEdgePassVertices;
    static uint32_t sampleCount(const GpuVolumeMeshParams& p) { const uint32_t m = p.cave.chunk[0] + 1; return m * m * m; }
    static uint32_t cubeCount(const GpuVolumeMeshParams& p) { return p.cave.chunk[0] * p.cave.chunk[0] * p.cave.chunk[0]; }
    // field: the volume lattice, (n + 1)^3 floats (GpuSdfField values with closeBoundary); samples: int64 per chunk node.
    bool quantize(gfx::Device& d, gfx::BufferHandle field, gfx::BufferHandle samples, const GpuVolumeMeshParams& p) {
        const size_t nodes = size_t(p.lattice[0] + 1) * (p.lattice[0] + 1) * (p.lattice[0] + 1);
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || p.lattice[0] < 1 || !spatial::gpuBuffersDistinct({field, samples})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, field, nodes * 4) || !bufferFits(d, samples, size_t(sampleCount(p)) * 8)) return false;
        return set_.encode(d, Quantize, {field, samples}, &p, sizeof p, sampleCount(p));
    }
    bool countTriangles(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle counts, const GpuVolumeMeshParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || !spatial::gpuBuffersDistinct({samples, counts})) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, counts, size_t(cubeCount(p)) * 4)) return false;
        return set_.encode(d, Count, {samples, counts}, &p, sizeof p, cubeCount(p));
    }
    // masks: uint per chunk node, input of terraweave::caverns::gpuCaveEdgeTable.
    bool edgeMasks(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle masks, const GpuVolumeMeshParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || !spatial::gpuBuffersDistinct({samples, masks})) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, masks, size_t(sampleCount(p)) * 4)) return false;
        return set_.encode(d, EdgeMask, {samples, masks}, &p, sizeof p, sampleCount(p));
    }
    // ids: gpuCaveEdgeTable's list (edgeCount entries); edges: 8 ints per edge vertex. Writes edge vertices
    // [first, first + count) (count 0 = to the end).
    bool edgeVertices(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle ids, gfx::BufferHandle edges, gfx::BufferHandle field,
                      uint32_t edgeCount, const GpuVolumeMeshParams& p, uint32_t first = 0, uint32_t count = 0) {
        const size_t nodes = size_t(p.lattice[0] + 1) * (p.lattice[0] + 1) * (p.lattice[0] + 1);
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || p.lattice[0] < 1 || first >= edgeCount ||
            !spatial::gpuBuffersDistinct({samples, ids, edges, field}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, ids, size_t(edgeCount) * 4) || !bufferFits(d, edges, size_t(edgeCount) * 32) || !bufferFits(d, field, nodes * 4)) return false;
        GpuVolumeMeshParams q = p;
        q.cave.chunk[2] = first;
        q.cave.chunk[3] = count ? std::min(edgeCount, first + count) : edgeCount;
        return set_.encode(d, EdgeVerts, {samples, ids, edges, field}, &q, sizeof q, q.cave.chunk[3] - first);
    }
    // offsets: gpuCavePrefix of the counts; table: gpuCaveEdgeTable; tris: 3 ints per candidate triangle.
    bool emitTriangles(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle offsets, gfx::BufferHandle table,
                       gfx::BufferHandle tris, uint32_t total, const GpuVolumeMeshParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || !total || !spatial::gpuBuffersDistinct({samples, offsets, table, tris})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, table, size_t(sampleCount(p)) * 4) || !bufferFits(d, tris, size_t(total) * 12)) return false;
        return set_.encode(d, Emit, {samples, offsets, table, tris}, &p, sizeof p, cubeCount(p));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

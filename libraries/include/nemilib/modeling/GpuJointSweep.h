// Modeling library: GPU twin of the joint sweep work items (JointSweep.h jointSweepItem), one kernel body for
// Vulkan / GLES 3.1 / Metal. One thread per (sample, point): pose the point (forward transform for moving points,
// inverse for the others), nearest-triangle distance and fixed-ray crossing parity against the opposite triangle set.
// Check: Tolerance (authoring query, not simulation state): |gpu - cpu| <= 1e-5 + 1e-5 d per distance; inside flags
// equal except for at most 0.1% of the items (a ray grazing an edge may count differently under float contraction).
// Fixture: tests/render/compute_gpu_modeling_joints_fixture.h. Catalog: modeling.joint_sweep.
#pragma once
#include "JointSweep.h"
#include "engine/compute/shaders/generated/joint_sweep.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::modeling {

struct alignas(16) GpuJointSweepParams {
    std::array<uint32_t, 4> counts{};   // moving points, other points, moving triangles, other triangles
    std::array<uint32_t, 4> info{};     // samples, total items, 0, 0
    std::array<float, 4> ray{};         // fixed inside-test ray direction
};

class GpuJointSweep {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 5); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::joint_sweep::sweep()}, "GPU modeling joint sweep");
    }
    // Buffers as JointSweepInput: points (vec4), triangles (3 x vec4 each), transforms (6 x vec4 per sample); outputs one
    // float distance and one uint inside flag per item.
    bool sweep(gfx::Device& d, gfx::BufferHandle points, gfx::BufferHandle triangles, gfx::BufferHandle transforms, gfx::BufferHandle distance,
               gfx::BufferHandle inside, const JointSweepInput& shape) {
        const uint64_t total = uint64_t(shape.samples) * (uint64_t(shape.movingPoints) + shape.otherPoints);
        if (!set_.ready(d) || !d.frameSerial() || !total || total > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({points, triangles, transforms, distance, inside}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        const size_t pointCount = size_t(shape.movingPoints) + shape.otherPoints;
        const size_t triangleCount = size_t(shape.movingTriangles) + shape.otherTriangles;
        if (!bufferFits(d, points, pointCount * 16) || !bufferFits(d, triangles, std::max<size_t>(triangleCount, 1) * 48) ||
            !bufferFits(d, transforms, size_t(shape.samples) * 96) || !bufferFits(d, distance, size_t(total) * 4) ||
            !bufferFits(d, inside, size_t(total) * 4))
            return false;
        GpuJointSweepParams p;
        p.counts = {shape.movingPoints, shape.otherPoints, shape.movingTriangles, shape.otherTriangles};
        p.info = {shape.samples, uint32_t(total), 0, 0};
        p.ray = {kJointSweepRay[0], kJointSweepRay[1], kJointSweepRay[2], 0};
        return set_.encode(d, 0, {points, triangles, transforms, distance, inside}, &p, sizeof p, uint32_t(total));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

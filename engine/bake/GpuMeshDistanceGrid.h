// The volume of distances to a mesh on the GPU (Vulkan / GLES 3.1 / Metal): the kernel engine/compute/shaders/mesh_distance.fdg with
// the rows of engine/bake/fledge/MeshField.h.
// GPU-TWIN: exempt — baked output, not sim state; tolerance-verified. The CPU measures in f64 and tells the side by counting crossings;
// GPUs have no portable f64, so the kernel measures in f32 and takes the side from the normal of the nearest face, edge or corner. Each
// value is within 2e-6 of the side of the volume (tests/fledge/kernels/distances.fdg, compute_gpu_* "bake").
//
// Flow: prepare() checks the mesh like bakeMeshField, with the same errors and the same places; upload() makes the buffers; encode()
// records one pass in the current frame; finish() turns what was read back into a MeshField.
#pragma once
#include "engine/compute/shaders/generated/mesh_distance.h"
#include "engine/bake/fledge/MeshField.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace nemi::bake {

struct GpuMeshDistanceJob {
    fledge::MeshField grid;   // the samples come with finish
    fledge::MeshFieldRows rows;
    size_t sampleCount() const { return size_t(grid.dimension) * grid.dimension * grid.dimension; }
};
struct GpuMeshDistanceBuffers {
    gfx::BufferHandle nodes, order, triangles, values;
};

class GpuMeshDistanceGrid {
    struct alignas(16) Params {
        std::array<uint32_t, 4> size{};    // x, y, z; nodes, or places for sample
        std::array<float, 4> origin{};     // xyz, step
        std::array<uint32_t, 4> range{};   // first value, end
    };
    spatial::GpuKernelSet set_;
    static Params params(const fledge::MeshField& g, uint32_t count) {
        return {{g.dimension, g.dimension, g.dimension, count}, {g.origin.x, g.origin.y, g.origin.z, g.spacing}, {}};
    }
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        return supported(d) && set_.initialize(d, {compute::mesh_distance::bake(), compute::mesh_distance::sampleAt()}, "GPU mesh distances");
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }

    static bool prepare(const std::vector<render::float3>& positions, const std::vector<uint32_t>& indices, uint32_t dimension,
                        const render::mat4& transform, GpuMeshDistanceJob& job, std::string& error) {
        return fledge::meshFieldRows(positions, indices, dimension, transform, job.grid, job.rows, error);
    }
    static GpuMeshDistanceBuffers upload(gfx::Device& d, const GpuMeshDistanceJob& job) {
        auto make = [&](size_t bytes, const void* data) {
            gfx::BufferDesc bd{};
            bd.type = gfx::BufferType::Storage; bd.size = std::max<size_t>(bytes, 16); bd.data = data;
            return d.createBuffer(bd);
        };
        const auto& r = job.rows;
        return {make(r.nodes.size() * sizeof(fledge::BoxNode), r.nodes.data()), make(r.order.size() * 4, r.order.data()),
                make(r.triangles.size() * 4, r.triangles.data()), make(job.sampleCount() * 4, nullptr)};
    }
    static void release(gfx::Device& d, GpuMeshDistanceBuffers& b) {
        for (auto* h : {&b.nodes, &b.order, &b.triangles, &b.values}) if (h->valid()) d.destroyBuffer(*h);
        b = {};
    }
    // Submit each pass in its own frame and wait: one long dispatch over a large volume (64^3 x 4096 triangles) runs past the
    // watchdog of Adreno phones and loses the device. The values do not depend on it.
    static constexpr uint32_t kPassSamples = 32768;
    static uint32_t passCount(const GpuMeshDistanceJob& job) {
        return uint32_t((job.sampleCount() + kPassSamples - 1) / kPassSamples);
    }
    bool encode(gfx::Device& d, const GpuMeshDistanceJob& job, const GpuMeshDistanceBuffers& b, uint32_t pass) {
        const uint64_t first = uint64_t(pass) * kPassSamples, end = std::min<uint64_t>(first + kPassSamples, job.sampleCount());
        if (!set_.ready(d) || !d.frameSerial() || first >= end || job.rows.nodes.empty() ||
            !spatial::gpuBuffersDistinct({b.nodes, b.order, b.triangles, b.values})) return false;
        Params p = params(job.grid, uint32_t(job.rows.nodes.size()));
        p.range = {uint32_t(first), uint32_t(end), 0, 0};
        return set_.encode(d, 0, {b.nodes, b.order, b.triangles, b.values}, &p, sizeof p, uint32_t(end - first));
    }
    // What a volume says at `count` places (four floats each, the last unused), between its points too.
    bool sample(gfx::Device& d, const fledge::MeshField& grid, gfx::BufferHandle volume, gfx::BufferHandle places, gfx::BufferHandle out,
                uint32_t count) {
        if (!set_.ready(d) || !d.frameSerial() || !count || !grid.dimension || !spatial::gpuBuffersDistinct({volume, places, out})) return false;
        const Params p = params(grid, count);
        return set_.encode(d, 1, {volume, places, out}, &p, sizeof p, count);
    }
    // `values`: what was read back. On failure `out` stays as it was.
    static bool finish(const GpuMeshDistanceJob& job, std::vector<float> values, fledge::MeshField& out, std::string& error) {
        if (values.size() != job.sampleCount()) { error = "GPU SDF bake read-back size"; return false; }
        const double near = fledge::meshFieldNear(job.grid.spacing);
        for (float& v : values) {
            if (!std::isfinite(v) || std::abs(v) > 100000) { error = "invalid baked distance"; return false; }
            if (std::abs(double(v)) <= near) v = 0;
        }
        out = job.grid;
        out.samples = std::move(values);
        error.clear();
        return true;
    }
};

} // namespace nemi::bake

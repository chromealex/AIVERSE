// Modeling library: GPU twin of the volume field program (SdfField.h), Vulkan / GLES 3.1 / Metal from one kernel body.
// One thread per lattice node evaluates the whole program (every operation kind, frames, Density texels, baked
// MeshDistance grids, integer value noise) and writes the value the CPU's sampleSdfLattice gives for that node.
//
// Check: Tolerance (render / baked geometry, not simulation state). The CPU evaluates in float with the same formulas
// in the same order; differences come from GPU sqrt/sin/cos precision and fused multiply-adds. The noise lattice
// itself is GpuNoise's latticeSample (bit-identical integer value noise); only its input coordinate is rounded from a
// float product on the GPU (the CPU rounds a double product), which moves a noise sample by at most one 1/65536
// lattice unit. Fixture tolerance: |gpu - cpu| <= 2e-4 + 2e-5 |cpu| (tests/render/compute_gpu_modeling_fixture.h).
//
// Layout: operations are packed as kGpuSdfOpVec4 uvec4 each (gpuSdfPackProgram); Density texels (0..255) and
// MeshDistance grids are appended to one float data buffer. Every thread keeps its operation values in a scratch
// buffer row (threads x operations floats) instead of a dynamically indexed private array (Adreno).
// A node whose noise coordinate does not fit the GPU's 32-bit rounding (|c * frequency| >= 32768 m) reports ok = 0;
// the CPU throws for coordinates outside the noise range, so callers fall back to the CPU for such nodes.
#pragma once
#include "engine/compute/shaders/generated/shape_field.h"
#include "SdfField.h"
#include "../algorithms/GpuNoise.h"
#include <cstring>
#include <optional>

namespace nemi::modeling {

inline constexpr uint32_t kGpuSdfOpVec4 = 12;

struct alignas(16) GpuSdfParams {
    std::array<float, 4> origin{};        // lattice origin xyz, 0
    std::array<float, 4> step{};          // node spacing per axis xyz, 0
    std::array<uint32_t, 4> dims{};       // nx, ny, nz, node count
    std::array<uint32_t, 4> program{};    // operation count, first node index (batches), close boundary (0/1), 0
};

struct GpuSdfPacked {
    std::vector<std::array<uint32_t, 4>> ops;
    std::vector<float> data;
};

// Packs a compiled program; nullopt when it is empty or larger than kSdfMaxFields.
inline std::optional<GpuSdfPacked> gpuSdfPackProgram(const SdfProgram& program) {
    if (program.ops.empty() || program.ops.size() > kSdfMaxFields) return std::nullopt;
    GpuSdfPacked out;
    out.ops.resize(program.ops.size() * kGpuSdfOpVec4);
    auto bits = [](float f) { uint32_t u; std::memcpy(&u, &f, 4); return u; };
    for (size_t i = 0; i < program.ops.size(); ++i) {
        const SdfOp& f = program.ops[i];
        auto* v = &out.ops[i * kGpuSdfOpVec4];
        uint32_t offset = uint32_t(out.data.size());
        if (f.kind == SdfKind::Density) for (uint8_t t : f.texels) out.data.push_back(float(t));
        else if (f.kind == SdfKind::MeshDistance) out.data.insert(out.data.end(), f.grid.begin(), f.grid.end());
        else offset = 0;
        const auto& r = f.rotation;
        v[0] = {uint32_t(f.kind), uint32_t(f.left), uint32_t(f.right), uint32_t(f.dimension)};
        v[1] = {uint32_t(f.seed), f.mirror, f.rotated ? 1u : 0u, offset};
        v[2] = {bits(f.center.x), bits(f.center.y), bits(f.center.z), bits(f.radius)};
        v[3] = {bits(f.size.x), bits(f.size.y), bits(f.size.z), bits(f.radius2)};
        v[4] = {bits(f.frequency), bits(f.amplitude), bits(f.threshold), bits(f.k)};
        v[5] = {bits(r[0]), bits(r[1]), bits(r[2]), bits(f.twist)};
        v[6] = {bits(r[3]), bits(r[4]), bits(r[5]), bits(f.bend)};
        v[7] = {bits(r[6]), bits(r[7]), bits(r[8]), bits(f.gridSpacing)};
        v[8] = {bits(f.repeatSpacing.x), bits(f.repeatSpacing.y), bits(f.repeatSpacing.z), 0};
        v[9] = {uint32_t(f.repeatCount[0]), uint32_t(f.repeatCount[1]), uint32_t(f.repeatCount[2]), 0};
        v[10] = {bits(f.gridOrigin.x), bits(f.gridOrigin.y), bits(f.gridOrigin.z), 0};
        v[11] = {};
    }
    if (out.data.empty()) out.data.push_back(0);
    return out;
}

// Dispatch parameters for nodes [first, first + count) of an nx x ny x nz lattice (x fastest).
// closeBoundary: nodes on the lattice faces take min(0, value), as volumeCsgGeometry closes the extraction domain.
inline GpuSdfParams gpuSdfParams(const SdfProgram& program, render::float3 origin, render::float3 step,
                                 std::array<uint32_t, 3> dims, uint32_t first, uint32_t count, bool closeBoundary = false) {
    GpuSdfParams p;
    p.origin = {origin.x, origin.y, origin.z, 0};
    p.step = {step.x, step.y, step.z, 0};
    p.dims = {dims[0], dims[1], dims[2], count};
    p.program = {uint32_t(program.ops.size()), first, closeBoundary ? 1u : 0u, 0};
    return p;
}

class GpuSdfField {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::shape_field::valuesAt()}, "GPU modeling field");
    }
    // ops/data from gpuSdfPackProgram; scratch: count x operations floats; res: count x (value bits, ok).
    bool sample(gfx::Device& d, gfx::BufferHandle ops, gfx::BufferHandle data, gfx::BufferHandle scratch, gfx::BufferHandle res,
                const GpuSdfParams& p) {
        const uint32_t n = p.dims[3], count = p.program[0];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries || !count || count > kSdfMaxFields ||
            !spatial::gpuBuffersDistinct({ops, data, scratch, res}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, ops, size_t(count) * kGpuSdfOpVec4 * 16) || !bufferFits(d, scratch, size_t(n) * count * 4) ||
            !bufferFits(d, res, size_t(n) * 8))
            return false;
        return set_.encode(d, 0, {ops, data, scratch, res}, &p, sizeof p, n);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

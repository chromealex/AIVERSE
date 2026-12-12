#pragma once
#include "compute_gpu_common.h"
#include "libraries/include/aiverselib/modeling/GpuSdfField.h"

// Modeling volume field program (SdfField.h) vs its GPU twin (GpuSdfField.h): every operation kind, frames
// (rotation, mirror, repeat, twist, bend), Density texels, a baked MeshDistance grid and integer value noise.
// Tolerance check (geometry input, not simulation state): |gpu - cpu| <= 2e-4 + 2e-5 |cpu|.
namespace aiverse::computegpu::test {
namespace modeling_sdf {
using namespace aiverse::modeling;
inline SdfOp prim(SdfKind kind, render::float3 c) { SdfOp o; o.kind = kind; o.center = c; return o; }
inline SdfOp bin(SdfKind kind, int l, int r, float k = 0) { SdfOp o; o.kind = kind; o.left = l; o.right = r; o.k = k; return o; }
inline void rotate(SdfOp& o, float yaw, float pitch) {
    const float cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch);
    o.rotated = true;   // R = Ry(yaw) * Rx(pitch), row-major
    o.rotation = {cy, sy * sp, sy * cp, 0, cp, -sp, -sy, cy * sp, cy * cp};
}
// One program per case, each a few operations deep so every kind is reached.
inline std::vector<std::pair<const char*, SdfProgram>> programs() {
    std::vector<std::pair<const char*, SdfProgram>> out;
    {   // legacy kinds and hard booleans
        SdfProgram p;
        auto s = prim(SdfKind::Sphere, {0, 0, 0}); s.radius = .8f; p.ops.push_back(s);
        auto b = prim(SdfKind::Box, {.3f, 0, 0}); b.size = {1, .6f, .7f}; p.ops.push_back(b);
        auto c = prim(SdfKind::Cylinder, {0, .2f, 0}); c.radius = .3f; c.size = {1, 1.4f, 1}; p.ops.push_back(c);
        p.ops.push_back(bin(SdfKind::Union, 0, 1));
        p.ops.push_back(bin(SdfKind::Subtract, 3, 2));
        p.ops.push_back(bin(SdfKind::Intersect, 4, 0));
        out.push_back({"legacy booleans", p});
    }
    {   // exact primitives, smooth booleans, shell, offset
        SdfProgram p;
        auto rb = prim(SdfKind::RoundedBox, {0, 0, 0}); rb.size = {1.2f, .8f, .6f}; rb.radius = .15f; p.ops.push_back(rb);
        auto cap = prim(SdfKind::Capsule, {.4f, .1f, 0}); cap.size = {1, .9f, 1}; cap.radius = .25f; p.ops.push_back(cap);
        auto tor = prim(SdfKind::Torus, {-.3f, 0, .2f}); tor.radius = .45f; tor.radius2 = .12f; p.ops.push_back(tor);
        auto cone = prim(SdfKind::Cone, {0, .5f, -.3f}); cone.size = {1, .8f, 1}; cone.radius = .4f; cone.radius2 = .1f; p.ops.push_back(cone);
        auto ell = prim(SdfKind::Ellipsoid, {.2f, -.3f, .3f}); ell.size = {.9f, .5f, .7f}; p.ops.push_back(ell);
        auto pl = prim(SdfKind::Plane, {0, -.4f, 0}); p.ops.push_back(pl);
        p.ops.push_back(bin(SdfKind::SmoothUnion, 0, 1, .2f));
        p.ops.push_back(bin(SdfKind::SmoothSubtract, 6, 2, .1f));
        p.ops.push_back(bin(SdfKind::SmoothUnion, 7, 3, .15f));
        p.ops.push_back(bin(SdfKind::SmoothIntersect, 8, 5, .05f));
        p.ops.push_back(bin(SdfKind::Union, 9, 4));
        SdfOp sh; sh.kind = SdfKind::Shell; sh.left = 10; sh.radius2 = .08f; p.ops.push_back(sh);
        SdfOp of; of.kind = SdfKind::Offset; of.left = 11; of.radius = .02f; p.ops.push_back(of);
        out.push_back({"exact primitives + smooth", p});
    }
    {   // frames
        SdfProgram p;
        auto rb = prim(SdfKind::RoundedBox, {.5f, .2f, -.1f}); rb.size = {.6f, .3f, .4f}; rb.radius = .05f; rotate(rb, .7f, -.4f);
        rb.mirror = 1; p.ops.push_back(rb);
        auto s = prim(SdfKind::Sphere, {0, -.2f, 0}); s.radius = .12f; s.repeatSpacing = {.35f, 0, .3f}; s.repeatCount = {4, 1, 3};
        p.ops.push_back(s);
        auto b = prim(SdfKind::Box, {0, .4f, 0}); b.size = {.3f, 1.2f, .3f}; b.twist = 1.3f; p.ops.push_back(b);
        auto c = prim(SdfKind::Capsule, {0, 0, .4f}); c.size = {1, 1.4f, 1}; c.radius = .08f; c.bend = .6f; rotate(c, 0, 1.5707964f);
        p.ops.push_back(c);
        auto t = prim(SdfKind::Torus, {0, 0, -.5f}); t.radius = .3f; t.radius2 = .05f; t.mirror = 6; rotate(t, -.3f, .9f); p.ops.push_back(t);
        p.ops.push_back(bin(SdfKind::Union, 0, 1));
        p.ops.push_back(bin(SdfKind::SmoothUnion, 5, 2, .1f));
        p.ops.push_back(bin(SdfKind::Union, 6, 3));
        p.ops.push_back(bin(SdfKind::SmoothSubtract, 7, 4, .04f));
        out.push_back({"frames", p});
    }
    {   // Density texels, MeshDistance grid, noise on top
        SdfProgram p;
        SdfOp d; d.kind = SdfKind::Density; d.center = {0, 0, 0}; d.size = {1.6f, 1.6f, 1.6f}; d.dimension = 9; d.threshold = .45f;
        d.texels.resize(9 * 9 * 9);
        Rng r(77);
        for (int z = 0; z < 9; ++z)
            for (int y = 0; y < 9; ++y)
                for (int x = 0; x < 9; ++x) {
                    const float q = std::sqrt(float((x - 4) * (x - 4) + (y - 4) * (y - 4) + (z - 4) * (z - 4))) / 4.f;
                    d.texels[(z * 9 + y) * 9 + x] = uint8_t(std::clamp(int((1.f - q) * 255.f) + int(r.range(-20, 20)), 0, 255));
                }
        p.ops.push_back(d);
        SdfOp m; m.kind = SdfKind::MeshDistance; m.center = {.3f, 0, 0}; m.dimension = 12; m.gridSpacing = .1f;
        m.gridOrigin = {-.55f, -.55f, -.55f}; rotate(m, .4f, .2f);
        m.grid.resize(12 * 12 * 12);
        for (int z = 0; z < 12; ++z)
            for (int y = 0; y < 12; ++y)
                for (int x = 0; x < 12; ++x) {
                    const render::float3 g{-.55f + .1f * x, -.55f + .1f * y, -.55f + .1f * z};
                    m.grid[(z * 12 + y) * 12 + x] = std::max({std::abs(g.x) - .3f, std::abs(g.y) - .2f, std::abs(g.z) - .35f});
                }
        p.ops.push_back(m);
        p.ops.push_back(bin(SdfKind::SmoothUnion, 0, 1, .1f));
        SdfOp n; n.kind = SdfKind::Noise; n.left = 2; n.center = {.1f, -.2f, .05f}; n.frequency = 3.5f; n.amplitude = .08f; n.seed = -12345;
        p.ops.push_back(n);
        SdfOp n2; n2.kind = SdfKind::Noise; n2.left = -1; n2.frequency = 11; n2.amplitude = .02f; n2.seed = 991; p.ops.push_back(n2);
        p.ops.push_back(bin(SdfKind::Union, 3, 4));
        out.push_back({"density + mesh + noise", p});
    }
    return out;
}
} // namespace modeling_sdf

inline void runModelingSdf(gfx::Device& d) {
    using namespace aiverse::modeling;
    if (!GpuSdfField::supported(d)) { std::cout << "COMPUTE GPU modeling field SKIP\n"; return; }
    GpuSdfField gpu;
    require(gpu.initialize(d), "compile modeling field kernel", d);
    size_t total = 0;
    float worst = 0;
    for (const auto& [name, program] : modeling_sdf::programs()) {
        const auto packed = gpuSdfPackProgram(program);
        require(packed.has_value(), std::string("pack ") + name, d);
        const std::array<uint32_t, 3> dims{41, 37, 43};
        const render::float3 origin{-1.03f, -0.97f, -1.07f};
        const float spacing = .05f;
        const uint32_t nodes = dims[0] * dims[1] * dims[2];
        const uint32_t batch = 16384;   // short submissions (mobile GPUs)
        Buffers b(d);
        const auto ob = b.upload(packed->ops), db = b.upload(packed->data);
        const auto sb = b.make(size_t(batch) * program.ops.size() * 4), rb = b.make(size_t(batch) * 8);
        for (uint32_t first = 0; first < nodes; first += batch) {
            const uint32_t count = std::min(batch, nodes - first);
            const auto params = gpuSdfParams(program, origin, spacing, dims, first, count);
            submit(d, [&] { return gpu.sample(d, ob, db, sb, rb, params); });
            const auto got = b.read<uint32_t>(rb, size_t(count) * 2);
            const auto want = sampleSdfLattice(program, origin, spacing, dims, first, count);
            for (uint32_t k = 0; k < count; ++k) {
                float g;
                std::memcpy(&g, &got[k * 2], 4);
                const float err = std::abs(g - want[k]);
                worst = std::max(worst, err);
                if (got[k * 2 + 1] != 1u || !(err <= 2e-4f + 2e-5f * std::abs(want[k])))
                    require(false, std::string("GPU modeling field ") + name + " node " + std::to_string(first + k) + " gpu " +
                                       std::to_string(g) + " ok " + std::to_string(got[k * 2 + 1]) + " cpu " + std::to_string(want[k]), d);
            }
        }
        total += nodes;
        std::cout << "  modeling field " << name << ": " << nodes << " nodes within tolerance\n";
    }
    // Rejected before dispatch: empty programs.
    require(!gpuSdfPackProgram(SdfProgram{}).has_value(), "empty program rejected", d);
    gpu.shutdown(d);
    std::cout << "COMPUTE GPU modeling field parity PASS (" << total << " nodes, max error " << worst << ")\n";
}
} // namespace aiverse::computegpu::test

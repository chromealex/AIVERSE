#pragma once
#include "compute_gpu_common.h"
#include "engine/world/ground/GpuGround.h"

// world.ground_slide (engine/world/ground/GpuGround.h) against GroundField::step, bit for bit: rough fields of every material, seven moves.
namespace aiverse::computegpu::test {
inline void runGround(gfx::Device& d) {
    using namespace aiverse::ground;
    GpuGround gpu;
    if (!gpu.initialize(d)) { std::cout << "  soft ground: GPU kernels unsupported, skipped\n"; return; }
    Rng r(11);
    int fields = 0;
    for (const auto& m : materials()) for (const std::array<int, 2> size : {std::array{1, 1}, std::array{33, 7}, std::array{128, 96}}) {
        GroundField f({.size = size, .cell = .05f, .material = m.name, .depth = .3f});
        for (int i = 0; i < 40; ++i) f.heap(float(r.range(0, size[0])) * .05f, float(r.range(0, size[1])) * .05f, float(r.range(5, 90)) * .01f, float(r.range(-200, 200)) * .01f);
        Buffers b(d);
        const auto ints = [](std::span<const int32_t> v) { return std::vector<int32_t>(v.begin(), v.end()); };
        const GpuGround::Buffers in{b.upload(ints(f.heights())), b.upload(ints(f.tops())), b.make(f.cells() * 4)};
        submit(d, [&] { return gpu.encode(d, in, f, 7); });
        for (int i = 0; i < 7 * m.lazy; ++i) f.step(simd::SimdBackend::Scalar);
        const auto h = b.read<int32_t>(in.next, f.cells()), t = b.read<int32_t>(in.top, f.cells());
        for (size_t i = 0; i < h.size(); ++i)
            if (h[i] != f.heights()[i] || t[i] != f.tops()[i]) require(false, std::string("soft ground ") + m.name + " cell " + std::to_string(i) + ": gpu " + std::to_string(h[i]) + " cpu " + std::to_string(f.heights()[i]), d);
        ++fields;
    }
    gpu.shutdown(d);
    std::cout << "  soft ground: slopes of " << fields << " fields, 7 moves each, bit-identical\n";
}
} // namespace aiverse::computegpu::test

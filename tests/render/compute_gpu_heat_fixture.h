#pragma once
#include "compute_gpu_common.h"
#include "engine/world/heat/GpuHeat.h"

// heat.conduct (engine/world/heat/GpuHeat.h) against HeatField::conduct, bit for bit: random matter, hot air, several passes.
namespace aiverse::computegpu::test {
inline void runHeat(gfx::Device& d) {
    using namespace aiverse::heat;
    GpuHeat gpu;
    if (!gpu.initialize(d)) { std::cout << "  heat: GPU kernels unsupported, skipped\n"; return; }
    const std::array<int, 3> sizes[]{{1, 1, 1}, {37, 9, 5}, {16, 16, 16}, {64, 24, 48}};
    uint64_t seed = 7;
    for (const auto& size : sizes) for (const float speed : {100.f, 20000.f}) {
        HeatConfig c; c.size = size; c.speed = speed; c.warmGround = speed > 1000;
        HeatField f(c);
        Rng r(seed++);
        for (int z = 0; z < size[2]; ++z) for (int y = 0; y < size[1]; ++y) for (int x = 0; x < size[0];) {
            const auto m = uint8_t(r.range(0, int64_t(materials().size())));
            for (int64_t run = r.range(1, 9); run-- && x < size[0]; ++x) f.set(x, y, z, m, float(r.range(0, 3999)));
        }
        f.air({{3, 2, 2}, 5, 3000, 8});
        Buffers b(d);
        const GpuHeat::Buffers in{b.upload(heatMatterWords(f)), b.upload(heatLawWords(f)), b.upload(heatAirWords(f)), b.upload(std::vector<int32_t>(f.energies().begin(), f.energies().end())), b.make(f.cells() * 8)};
        for (int i = 0; i < 3; ++i) { submit(d, [&] { return gpu.encode(d, in, f); }); f.conduct(simd::SimdBackend::Scalar); }
        const auto got = b.read<int32_t>(in.energy, f.cells());
        for (size_t i = 0; i < got.size(); ++i)
            if (got[i] != f.energies()[i]) require(false, "heat cell " + std::to_string(i) + " of " + std::to_string(size[0]) + "x" + std::to_string(size[1]) + "x" + std::to_string(size[2]) + ": gpu " + std::to_string(got[i]) + " cpu " + std::to_string(f.energies()[i]), d);
    }
    gpu.shutdown(d);
    std::cout << "  heat: conduction of 4 fields at 2 speeds, 3 steps each, bit-identical\n";
}
} // namespace aiverse::computegpu::test

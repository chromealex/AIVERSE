#pragma once
#include "compute_gpu_common.h"
#include "engine/fluid/GpuLiqua.h"
#include <algorithm>

// LIQUA solver twin: deterministic (Fixed) substeps bit for bit over a whole run; float substep within tolerance.
namespace aiverse::computegpu::test {
namespace liqua {
using namespace aiverse::fluid;

template <class S>
struct Device {
    gfx::Device& d;
    Buffers b;
    GpuLiquaBuffers lb;
    explicit Device(gfx::Device& dev) : d(dev), b(dev) {}
    void upload(const BasicLiquaSolver<S>& s) {
        const size_t n = s.size();
        const auto g = s.neighborParams();
        lb.x = b.upload(gpuLiquaPack<S>(s.positions()));
        lb.v = b.upload(gpuLiquaPack<S>(s.velocities()));
        lb.pred = b.make(gpuLiquaBytes<S>(n, 3));
        lb.lam = b.make(gpuLiquaBytes<S>(n, 2));
        lb.delta = b.make(gpuLiquaBytes<S>(n, 3));
        lb.vtmp = b.make(gpuLiquaBytes<S>(n, 3));
        lb.grid.points = b.make(n * 16);
        lb.grid.pairsA = b.make(n * 8);
        lb.grid.pairsB = b.make(n * 8);
        lb.grid.radixScratch = b.make(spatial::gpuRadixScratchBytes(uint32_t(n)));
        lb.grid.ranges = b.make(size_t(g.dims[3]) * 8);
        lb.grid.neighbors = b.make(n * (g.info[3] + 1) * 4);
    }
    std::vector<BasicVec3<S>> read(gfx::BufferHandle h, size_t n) {
        return gpuLiquaUnpack<S>(b.read<uint32_t>(h, n * 3 * compute::kGpuRealWords<S>), n);
    }
};

template <class S>
inline BasicLiquaSolver<S> damBreak(int tenthsX, int tenthsY) {
    BasicLiquaSolver<S> s;
    BasicLiquaParams<S> p;
    p.boxHi = {S::fromRatio(8, 10), S::fromRatio(8, 10), S::fromRatio(4, 10)};
    if (!s.configure(p)) throw std::runtime_error("LIQUA configure");
    s.fillBox({S{}, S{}, S{}}, {S::fromRatio(tenthsX, 10), S::fromRatio(tenthsY, 10), S::fromRatio(4, 10)});
    // A jet entering from the side so particles also move fast and hit the walls.
    for (int k = 0; k < 24; ++k)
        s.addParticle({S::fromRatio(70, 100), S::fromRatio(40 + k, 100), S::fromRatio(5 + k, 100)},
                      {-S::fromInt(2), S{}, S::fromRatio(1, 2)});
    return s;
}

inline void runDeterministic(gfx::Device& d, GpuLiquaSolver& gpu, int steps) {
    auto cpu = damBreak<Fixed>(3, 5);
    const size_t n = cpu.size();
    Device<Fixed> dev(d);
    dev.upload(cpu);
    const auto params = gpuLiquaParams(cpu);
    const auto grid = cpu.neighborParams();
    for (int k = 0; k < steps; ++k) {
        submit(d, [&] { return gpu.step(d, dev.lb, params, grid, cpu.params().iterations); });
        cpu.step();
        if (k == 0 || k + 1 == steps || k % 10 == 9) {
            const auto x = dev.read(dev.lb.x, n), v = dev.read(dev.lb.v, n);
            for (size_t i = 0; i < n; ++i) {
                const auto& cx = cpu.positions()[i];
                const auto& cv = cpu.velocities()[i];
                if (!(x[i] == cx) || !(v[i] == cv))
                    require(false, "LIQUA fixed substep " + std::to_string(k) + " particle " + std::to_string(i) + " gpu x " +
                                       std::to_string(x[i].x.toDouble()) + "," + std::to_string(x[i].y.toDouble()) + " cpu x " +
                                       std::to_string(cx.x.toDouble()) + "," + std::to_string(cx.y.toDouble()), d);
            }
        }
    }
    std::cout << "  liqua fixed: " << n << " particles, " << steps << " substeps, positions and velocities bit-identical\n";
}

// Float: the CPU runs in double, the GPU in float. Compare one substep from a moving state.
inline void runFloat(gfx::Device& d, GpuLiquaSolver& gpu) {
    auto cpu = damBreak<FloatReal>(3, 5);
    for (int k = 0; k < 30; ++k) cpu.step();
    const size_t n = cpu.size();
    Device<FloatReal> dev(d);
    dev.upload(cpu);
    const auto params = gpuLiquaParams(cpu);
    submit(d, [&] { return gpu.step(d, dev.lb, params, cpu.neighborParams(), cpu.params().iterations); });
    cpu.step();
    const auto x = dev.read(dev.lb.x, n), v = dev.read(dev.lb.v, n);
    double maxX = 0, maxV = 0;
    for (size_t i = 0; i < n; ++i) {
        const auto ex = x[i] - cpu.positions()[i], ev = v[i] - cpu.velocities()[i];
        maxX = std::max({maxX, std::fabs(ex.x.toDouble()), std::fabs(ex.y.toDouble()), std::fabs(ex.z.toDouble())});
        maxV = std::max({maxV, std::fabs(ev.x.toDouble()), std::fabs(ev.y.toDouble()), std::fabs(ev.z.toDouble())});
    }
    // Stated tolerance for one substep: 1e-4 kernel units of position, 1e-2 kernel units/s of velocity
    // (position error / dt plus the viscosity term); measured on lavapipe: 8e-7 and 1e-4.
    if (maxX > 1e-4 || maxV > 1e-2)
        require(false, "LIQUA float substep error x " + std::to_string(maxX) + " v " + std::to_string(maxV), d);
    std::cout << "  liqua float: " << n << " particles, one substep, max error x " << maxX << " v " << maxV << " (tolerance 1e-4 / 1e-2)\n";
}
} // namespace liqua

inline void runLiqua(gfx::Device& d) {
    using namespace aiverse::fluid;
    if (!GpuLiquaSolver::supported(d)) { std::cout << "COMPUTE GPU liqua SKIP\n"; return; }
    {
        GpuLiquaSolver gpu;
        require(gpu.initialize(d, true), "compile LIQUA fixed kernels", d);
        liqua::runDeterministic(d, gpu, 40);
        gpu.shutdown(d);
    }
    {
        GpuLiquaSolver gpu;
        require(gpu.initialize(d, false), "compile LIQUA float kernels", d);
        liqua::runFloat(d, gpu);
        gpu.shutdown(d);
    }
    std::cout << "COMPUTE GPU liqua PASS\n";
}
} // namespace aiverse::computegpu::test

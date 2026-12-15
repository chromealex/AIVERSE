#pragma once
#include "compute_gpu_common.h"
#include "engine/fluid/GpuLiquaLattice.h"

namespace aiverse::computegpu::test {

// Odd dimensions exercise padded workgroups, all six walls and obstacle bounce-back.
template<class S> inline void runLiquaLattice(gfx::Device& d) {
    using namespace aiverse::fluid;
    BasicLiquaLattice<S> g;
    require(latticeInit(g, {7, 5, 3}, S::fromRatio(4,5)), "lattice init", d);
    for (uint32_t i = 0; i < g.cells.size(); ++i) {
        if (i % 13 == 4) { g.solid[i] = 1; continue; }
        require(latticeSeed(g, i, S::fromRatio(96 + i % 9,100),
            {S::fromRatio(int(i%5)-2,50), S::fromRatio(1,80), -S::fromRatio(1,60)}), "lattice seed", d);
    }
    GpuLiquaLattice<S> solver;
    require(solver.initialize(d), "compile D3Q19", d);
    Buffers buffers(d);
    const auto packed = latticePack(g.cells);
    auto src = buffers.upload(packed), dst = buffers.make(packed.size()*4);
    const auto mask = buffers.upload(g.solid);
    const auto small = buffers.make(16);
    std::vector<LatticeCell<S>> scratch;
    double maxError = 0;
    constexpr int ticks = compute::kGpuRealDeterministic<S> ? 24 : 6;
    for (int tick = 0; tick < ticks; ++tick) {
        submit(d, [&] {
            if (tick == 0) {
                require(!solver.step(d,g.size,g.omega,src,mask,src), "aliased lattice buffers accepted", d);
                require(!solver.step(d,g.size,g.omega,src,small,dst), "short lattice mask accepted", d);
            }
            return solver.step(d,g.size,g.omega,src,mask,dst);
        });
        require(latticeStep(g,scratch), "CPU lattice step", d);
        const auto got = buffers.read<uint32_t>(dst,packed.size());
        if constexpr (compute::kGpuRealDeterministic<S>) {
            require(got == latticePack(g.cells), "D3Q19 exact mismatch at tick " + std::to_string(tick+1), d);
        } else {
            for (size_t i = 0; i < got.size(); ++i) {
                const double err = std::abs(compute::gpuRealRead(got.data(),i,S{}).toDouble() -
                                            g.cells[i/19][i%19].toDouble());
                require(err <= 2e-5, "D3Q19 float divergence", d);
                maxError = std::max(maxError,err);
            }
        }
        std::swap(src,dst);
    }
    solver.shutdown(d);
    std::cout << "D3Q19 " << ticks << " steps, " << g.cells.size() << " cells, "
              << (compute::kGpuRealDeterministic<S> ? "bit-exact" : "float") << ", max error " << maxError << '\n';
}
} // namespace aiverse::computegpu::test

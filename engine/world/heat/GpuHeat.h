// GPU twin of the conduction step of HeatField (heat.conduct): Vulkan, GLES 3.1 and Metal from one body, integers only, the same
// bits as the CPU. Melting water and falling pieces stay on the CPU (HeatField::settle), they walk cell by cell in order.
//
//   GpuHeat gpu; gpu.initialize(device);
//   gpu.encode(device, {matter, laws, air, energy, state}, field);   // once per step; then read `energy` into takeEnergies()
//
// Buffers: matter four cells per word, laws heatLawWords(), air {temperature, flow} per cell, energy int per cell, state 8 bytes per cell.
#pragma once
#include "HeatField.h"
#include "engine/compute/shaders/generated/heat.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::heat {

inline constexpr int kHeatLawWords = 12;
inline std::vector<int32_t> heatLawWords(const HeatField& f) {
    std::vector<int32_t> w;
    for (const auto& l : f.laws()) for (int32_t v : {l.solidRate, l.liquidRate, l.melts, l.meltFrom, l.meltTo, l.boils, l.solidFlow, l.liquidFlow, 0, 0, 0, 0}) w.push_back(v);
    return w;
}
inline std::vector<uint32_t> heatMatterWords(const HeatField& f) {
    std::vector<uint32_t> w((f.cells() + 3) / 4, 0);
    for (size_t i = 0; i < f.cells(); ++i) w[i / 4] |= uint32_t(f.matter()[i]) << (8 * (i % 4));
    return w;
}
inline std::vector<int32_t> heatAirWords(const HeatField& f) {
    std::vector<int32_t> w;
    w.reserve(f.cells() * 2);
    for (size_t i = 0; i < f.cells(); ++i) { w.push_back(f.airTemperature()[i]); w.push_back(f.airFlow()[i]); }
    return w;
}
struct alignas(16) GpuHeatParams {
    std::array<int32_t, 4> size{};      // cells, first thread
    std::array<int32_t, 4> outside{};   // temperature and flow of the ground
};

class GpuHeat {
public:
    struct Buffers { gfx::BufferHandle matter, laws, air, energy, state; };
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 5); }
    bool initialize(gfx::Device& d) {
        return supported(d) && set_.initialize(d, {compute::heat::temperatures(), compute::heat::exchange()}, "Heat in matter");
    }
    // All passes of one HeatField::conduct(). False: nothing was changed, use the CPU.
    bool encode(gfx::Device& d, const Buffers& b, const HeatField& f) {
        using spatial::gpu_query_detail::bufferFits;
        const size_t n = f.cells();
        if (!set_.ready(d) || !d.frameSerial() || !spatial::gpuBuffersDistinct({b.matter, b.laws, b.air, b.energy, b.state}) || !bufferFits(d, b.matter, (n + 3) / 4 * 4) ||
            !bufferFits(d, b.laws, f.laws().size() * kHeatLawWords * 4) || !bufferFits(d, b.air, n * 8) || !bufferFits(d, b.energy, n * 4) || !bufferFits(d, b.state, n * 8)) return false;
        GpuHeatParams p;
        p.size = {f.config().size[0], f.config().size[1], f.config().size[2], 0};
        p.outside = {f.outsideTemperature(), f.config().warmGround ? f.outsideFlow() : 0, 0, 0};
        for (int pass = 0; pass < f.passes(); ++pass) for (size_t kernel = 0; kernel < 2; ++kernel)
            for (size_t first = 0; first < n; first += spatial::kMaxGpuQueryEntries) {
                p.size[3] = int32_t(first);
                const uint32_t threads = uint32_t(std::min<size_t>(spatial::kMaxGpuQueryEntries, n - first));
                if (!(kernel ? set_.encode(d, 1, {b.matter, b.air, b.state, b.energy}, &p, sizeof p, threads) : set_.encode(d, 0, {b.matter, b.laws, b.air, b.energy, b.state}, &p, sizeof p, threads))) return false;
            }
        return true;
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }

private:
    spatial::GpuKernelSet set_;
};

} // namespace nemi::heat

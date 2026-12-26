// GPU twin of the conduction step of HeatField (heat.conduct): Vulkan, GLES 3.1 and Metal from one body, integers only, the same
// bits as the CPU. Melting water and falling pieces stay on the CPU (HeatField::settle), they walk cell by cell in order.
//
//   GpuHeat gpu; gpu.initialize(device);
//   gpu.encode(device, {matter, laws, air, energy, state}, field);   // once per step; then read `energy` into takeEnergies()
//
// Buffers: matter four cells per word, laws heatLawWords(), air {temperature, flow} per cell, energy int per cell, state 8 bytes per cell.
#pragma once
#include "HeatField.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <string>

namespace aiverse::heat {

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

namespace gpu_heat_detail {
inline constexpr char kParams[] = "ivec4 size; ivec4 outside;";
inline constexpr char kState[] = R"S(
    uint c=i+uint(p.size.w);
    if(c>=uint(p.size.x*p.size.y*p.size.z))return;
    uint m=(matter[c>>2u]>>((c&3u)*8u))&255u;
    if(m==0u){state[c]=air[c];return;}
    uint l=m*3u;
    ivec4 a=laws[l],b=laws[l+1u];
    int h=energy[c];
    int over=max(h-b.x,0)>>6;
    int t=min(((h>>6)*a.x)>>11,a.z)+min((over*a.y)>>11,b.y!=0?b.y-a.z:1048576);
    state[c]=ivec2(t,h>a.w+(b.x-a.w)/2-1?b.w:b.z);
)S";
inline constexpr char kExchange[] = R"S(
    uint c=i+uint(p.size.w);
    int nx=p.size.x,ny=p.size.y,nz=p.size.z;
    if(c>=uint(nx*ny*nz))return;
    if(((matter[c>>2u]>>((c&3u)*8u))&255u)==0u)return;
    int x=int(c)%nx,y=int(c)/nx%ny,z=int(c)/(nx*ny);
    ivec2 own=state[c];
    int sum=0;
    for(int d=0;d<6;++d){
        ivec3 q=ivec3(x,y,z);
        int s=(d&1)*2-1;
        if(d<2)q.x+=s;else if(d<4)q.y+=s;else q.z+=s;
        ivec2 o=air[c];
        if(q.y<0)o=ivec2(p.outside.x,p.outside.y);
        else if(q.x>=0&&q.y<ny&&q.z>=0&&q.x<nx&&q.z<nz)o=state[uint(q.x+nx*(q.y+ny*q.z))];
        int f=(o.x-own.x)*min(o.y,own.y);
        sum+=(f+((f>>31)&255))>>8;
    }
    energy[c]+=sum;
)S";
inline std::string state(bool metal) {
    return spatial::gpuKernelSource(metal, {{"uint", "matter"}, {"ivec4", "laws"}, {"ivec2", "air"}, {"int", "energy"}, {"ivec2", "state", false}}, kParams, "", kState);
}
inline std::string exchange(bool metal) {
    return spatial::gpuKernelSource(metal, {{"uint", "matter"}, {"ivec2", "air"}, {"ivec2", "state"}, {"int", "energy", false}}, kParams, "", kExchange);
}
} // namespace gpu_heat_detail

class GpuHeat {
public:
    struct Buffers { gfx::BufferHandle matter, laws, air, energy, state; };
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 5); }
    bool initialize(gfx::Device& d) {
        using namespace gpu_heat_detail;
        return supported(d) && set_.initialize(d, {{state(true), state(false), 5}, {exchange(true), exchange(false), 4}}, "Heat in matter");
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

} // namespace aiverse::heat

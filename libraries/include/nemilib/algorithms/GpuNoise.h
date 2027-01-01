#pragma once
#include "engine/compute/shaders/generated/noise.h"
#include "engine/fledge/Noise.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <algorithm>
#include <cstring>
#include <optional>
#include <span>

namespace nemi::lib::algorithms {

// GPU twin of the noise in engine/fledge/Noise.h (Vulkan, GLES 3.1, Metal), one thread per point. Whole numbers only: every
// int64 is a uvec2 there, so the result is the same to the bit for every point, also where the CPU gives none.
using fledge::NoiseBasis, fledge::NoiseFractalMode, fledge::NoiseFractalOptions, fledge::NoiseWarpOptions;
using GpuNoiseKind=fledge::NoiseKind;
using GpuNoiseRequest=fledge::NoiseRequest;
using GpuNoiseResult=fledge::NoiseResult; // the GPU writes it as 5 x int64
inline constexpr int64_t noiseOne=fledge::kNoiseOne;

struct alignas(16) GpuNoiseParams {
    std::array<uint32_t,4> info{};      // count, kind, -, -
    std::array<uint32_t,4> seed{};      // seed low, high
    std::array<int32_t,4> period{};
    std::array<uint32_t,4> carrier{};   // octaves, lacunarity, gainQ16, basis | mode << 8
    std::array<uint32_t,4> carrierLimit{}; // (2^46 / lacunarity) low, high
    std::array<uint32_t,4> displacement{};
    std::array<uint32_t,4> displacementLimit{};
    std::array<int32_t,4> warp{};       // strengthQ16
};

namespace gpu_noise_detail {
// The rules of the CPU: a sum of octaves that has a value at the origin has valid options.
inline bool validFractal(uint32_t n,std::array<int32_t,3> period,const NoiseFractalOptions& o){
    GpuNoiseRequest r;r.dimensions=n;r.period=period;r.fractal=o;
    const std::array<int64_t,3> origin{};
    return fledge::noise(r,{&origin,1})[0].ok;
}
inline void packFractal(const NoiseFractalOptions& o,std::array<uint32_t,4>& opts,std::array<uint32_t,4>& limit){
    opts={o.octaves,o.lacunarity,uint32_t(o.gainQ16),uint32_t(o.basis)|(uint32_t(o.mode)<<8)};
    const int64_t l=(int64_t(1)<<46)/int64_t(o.lacunarity?o.lacunarity:1);
    limit={uint32_t(uint64_t(l)),uint32_t(uint64_t(l)>>32),0,0};
}
} // namespace gpu_noise_detail

// Dispatch parameters, or nullopt when the CPU rejects the options for every
// point.
inline std::optional<GpuNoiseParams> gpuNoiseParams(const GpuNoiseRequest& r,uint32_t count){
    using namespace gpu_noise_detail;
    if(r.dimensions!=2&&r.dimensions!=3)return {};
    auto period=r.period;
    if(r.dimensions==2)period[2]=0;
    for(uint32_t j=0;j<r.dimensions;++j)if(period[j]<0||period[j]>100000000)return {};
    bool ok=false;
    switch(r.kind){
        case GpuNoiseKind::Value: case GpuNoiseKind::Gradient: case GpuNoiseKind::SimplexSkew: case GpuNoiseKind::Cellular:
            ok=true;break;
        case GpuNoiseKind::Simplex:
            ok=period[0]==0&&period[1]==0&&period[2]==0;break;
        case GpuNoiseKind::Fractal: case GpuNoiseKind::Curl: case GpuNoiseKind::Vector:
            ok=validFractal(r.dimensions,period,r.fractal);break;
        case GpuNoiseKind::DomainWarp:
            ok=r.warp.strengthQ16>=-8*noiseOne&&r.warp.strengthQ16<=8*noiseOne&&validFractal(r.dimensions,period,r.warp.carrier)&&
               (r.warp.strengthQ16==0||validFractal(r.dimensions,period,r.warp.displacement));
            break;
        default: return {};
    }
    if(!ok)return {};
    GpuNoiseParams p{};
    p.info={count,uint32_t(r.kind),0,0};
    p.seed={uint32_t(r.seed),uint32_t(r.seed>>32),0,0};
    p.period={period[0],period[1],period[2],0};
    const auto& carrier=r.kind==GpuNoiseKind::DomainWarp?r.warp.carrier:r.fractal;
    packFractal(carrier,p.carrier,p.carrierLimit);
    packFractal(r.warp.displacement,p.displacement,p.displacementLimit);
    p.warp={r.warp.strengthQ16,0,0,0};
    return p;
}

// The results of the CPU.
template<std::size_t N> inline std::vector<GpuNoiseResult> gpuNoiseReference(GpuNoiseRequest r,std::span<const std::array<int64_t,N>> points){
    static_assert(N==2||N==3);
    r.dimensions=uint32_t(N);
    std::vector<std::array<int64_t,3>> at(points.size());
    for(std::size_t i=0;i<at.size();++i)std::copy(points[i].begin(),points[i].end(),at[i].begin());
    return fledge::noise(r,at);
}

// Points are uploaded as 3 x int64 per point (unused axes zero); results are
// read back as 5 x int64 per point.
template<std::size_t N> inline std::vector<int64_t> gpuNoisePackPoints(std::span<const std::array<int64_t,N>> points){
    std::vector<int64_t> out(points.size()*3,0);
    for(std::size_t i=0;i<points.size();++i)for(std::size_t j=0;j<N;++j)out[i*3+j]=points[i][j];
    return out;
}
inline std::vector<GpuNoiseResult> gpuNoiseDecode(std::span<const int64_t> raw){
    std::vector<GpuNoiseResult> out(raw.size()/5);
    for(std::size_t i=0;i<out.size();++i){
        out[i].ok=(raw[i*5]&1)!=0;
        out[i].value=raw[i*5+1];
        out[i].v={raw[i*5+2],raw[i*5+3],raw[i*5+4]};
    }
    return out;
}

class GpuNoise {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return spatial::gpuKernelSupported(d,2);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        using namespace gpu_noise_detail;
        return set_.initialize(d, {compute::noise::onPlane(), compute::noise::inSpace()}, "GPU integer noise");
    }
    // points: 3 x int64 per point (gpuNoisePackPoints); out: 5 x int64 per point.
    bool dispatch(gfx::Device& d,uint32_t dimensions,gfx::BufferHandle points,gfx::BufferHandle out,const GpuNoiseParams& p){
        const uint32_t n=p.info[0];
        if(!set_.ready(d)||!d.frameSerial()||(dimensions!=2&&dimensions!=3)||!n||n>spatial::kMaxGpuQueryEntries||
           !spatial::gpuBuffersDistinct({points,out}))return false;
        using spatial::gpu_query_detail::bufferFits;
        if(!bufferFits(d,points,size_t(n)*24)||!bufferFits(d,out,size_t(n)*40))return false;
        return set_.encode(d,dimensions==2?0:1,{points,out},&p,sizeof p,n);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::lib::algorithms

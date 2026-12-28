#pragma once
#include "Noise.h"
#include "NoiseBatch.h"
#include "engine/compute/shaders/generated/noise.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <cstring>
#include <optional>
#include <span>

namespace nemi::lib::algorithms {

// GPU twin of the integer noise in Noise.h (Vulkan, GLES 3.1, Metal). One
// thread per point. Every int64 of the CPU code is a uvec2 (low, high, two's
// complement) built from 32-bit integer operations only: wrapping 64-bit
// multiply, C++ truncating division (exact long division, or shifts for
// powers of two), arithmetic shifts for noiseFloor. The CPU code has no float,
// so the GPU result is bit-identical to the CPU reference for every point,
// including the "invalid" answer (std::nullopt) of out-of-range coordinates.
// The kernel follows the CPU operation order line by line; see the matching
// function names in Noise.h.
//
// Kinds: the six NoiseScalarKind values of NoiseBatch.h plus cellular F1/F2,
// curl and vector noise. Options are validated on the CPU with the same rules
// as NoiseBatch (gpuNoiseParams returns nullopt for options the CPU rejects).
enum class GpuNoiseKind : uint32_t { Value, Gradient, Simplex, SimplexSkew, Fractal, DomainWarp, Cellular, Curl, Vector };

struct GpuNoiseRequest {
    GpuNoiseKind kind=GpuNoiseKind::Fractal;
    uint32_t dimensions=2;              // 2 or 3
    uint64_t seed=0;
    std::array<int32_t,3> period{};     // first `dimensions` used
    NoiseFractalOptions fractal{};      // Fractal, Curl, Vector
    NoiseWarpOptions warp{};            // DomainWarp
};

// One result per point, the GPU output layout (5 x int64):
//   ok      - the CPU function returned a value;
//   value   - sample value (Cellular: F1 squared, Curl/Vector: 0);
//   v[0..2] - derivative (Cellular: v[0] = F2 squared; Curl: curl vector;
//             Vector: the component values).
struct GpuNoiseResult {
    bool ok=false;
    int64_t value=0;
    std::array<int64_t,3> v{};
    bool operator==(const GpuNoiseResult&) const=default;
};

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
inline bool validFractal(uint32_t n,std::array<int32_t,3> period,NoiseFractalOptions o){
    return n==2?noise_batch_detail::validFractal<2>({period[0],period[1]},o)
               :noise_batch_detail::validFractal<3>(period,o);
}
inline void packFractal(const NoiseFractalOptions& o,std::array<uint32_t,4>& opts,std::array<uint32_t,4>& limit){
    opts={o.octaves,o.lacunarity,uint32_t(o.gainQ16),uint32_t(o.basis)|(uint32_t(o.mode)<<8)};
    const int64_t l=(int64_t(1)<<46)/int64_t(o.lacunarity?o.lacunarity:1);
    limit={uint32_t(uint64_t(l)),uint32_t(uint64_t(l)>>32),0,0};
}
} // namespace gpu_noise_detail

// Dispatch parameters, or nullopt when the CPU rejects the options for every
// point (NoiseBatch InvalidOptions).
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

// CPU reference in the GPU result layout (Noise.h functions, unchanged).
template<std::size_t N> inline GpuNoiseResult gpuNoiseReference(const GpuNoiseRequest& r,std::array<int64_t,N> p){
    static_assert(N==2||N==3);
    std::array<int32_t,N> period{};for(std::size_t j=0;j<N;++j)period[j]=r.period[j];
    GpuNoiseResult out{};
    auto sample=[&](const std::optional<NoiseSample<N>>& s){
        if(!s)return;
        out.ok=true;out.value=s->value;
        for(std::size_t j=0;j<N;++j)out.v[j]=s->derivative[j];
    };
    switch(r.kind){
        case GpuNoiseKind::Value: sample(periodicValueNoiseSample(p,r.seed,period));break;
        case GpuNoiseKind::Gradient: sample(periodicGradientNoiseSample(p,r.seed,period));break;
        case GpuNoiseKind::Simplex: sample(simplexNoiseSample(p,r.seed));break;
        case GpuNoiseKind::SimplexSkew: sample(simplexSkewNoiseSample(p,r.seed,period));break;
        case GpuNoiseKind::Fractal: sample(fractalNoiseSample(p,r.seed,period,r.fractal));break;
        case GpuNoiseKind::DomainWarp: sample(domainWarpNoiseSample(p,r.seed,period,r.warp));break;
        case GpuNoiseKind::Cellular:
            if(auto c=cellularNoise(p,r.seed,period)){out.ok=true;out.value=c->firstSquared;out.v[0]=c->secondSquared;}
            break;
        case GpuNoiseKind::Curl:
            if(auto c=curlNoise(p,r.seed,period,r.fractal)){out.ok=true;for(std::size_t j=0;j<N;++j)out.v[j]=(*c)[j];}
            break;
        case GpuNoiseKind::Vector:
            if(auto c=vectorNoise(p,r.seed,period,r.fractal)){out.ok=true;for(std::size_t j=0;j<N;++j)out.v[j]=(*c)[j];}
            break;
    }
    return out;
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

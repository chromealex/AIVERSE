#pragma once
#include "Umbra.h"
#include "engine/compute/GpuReal.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace aiverse::lib::mechanics::umbra {
namespace detail {
inline std::string source(bool metal, bool exact) {
    return spatial::gpuKernelSource(metal, {{"uint","triangles"},{"uint","vertices",false}},
        "uvec4 count;", compute::gpuRealFunctions(exact), R"S(
if (i >= p.count.x) return;
uint k = 12u * i;
RT lx = LDR(triangles,k);
RT lz = LDR(triangles,k+1u);
RT height = LDR(triangles,k+2u);
for (uint j=0u; j<3u; ++j) {
    uint start = k+3u+j*3u;
    RT scale = rDiv(height,LDR(triangles,start+2u));
    RT x = rAdd(lx,rMul(LDR(triangles,start),scale));
    RT z = rAdd(lz,rMul(LDR(triangles,start+1u),scale));
    STR(vertices,i*6u+j*2u,x);
    STR(vertices,i*6u+j*2u+1u,z);
}
)S");
}
} // namespace detail

template<class S = Real> class GpuUmbra {
    spatial::GpuKernelSet kernel_;
public:
    // Preserve small offsets before float packing. A rejected primitive appends nothing.
    static bool append(std::vector<uint32_t>& words, const BasicProjection<S>& p) {
        if (!valid(p)) return false;
        using compute::gpuRealAppend;
        gpuRealAppend(words,p.source.x);
        gpuRealAppend(words,p.source.z);
        gpuRealAppend(words,p.source.y - p.receiverY);
        for (auto v : p.caster) {
            gpuRealAppend(words,v.x - p.source.x);
            gpuRealAppend(words,v.z - p.source.z);
            gpuRealAppend(words,p.source.y - v.y);
        }
        return true;
    }
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d,2) && kernel_.initialize(d,
            {{detail::source(true,exact),detail::source(false,exact),2}}, "UMBRA triangles");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    // Complete each output with checkedContour before host use.
    bool dispatch(gfx::Device& d, uint32_t count, gfx::BufferHandle triangles, gfx::BufferHandle vertices) {
        using spatial::gpu_query_detail::bufferFits;
        constexpr size_t bytes = sizeof(uint32_t) * compute::kGpuRealWords<S>;
        if (!count || count > spatial::kMaxGpuQueryEntries || !kernel_.ready(d) || !d.frameSerial()
            || !spatial::gpuBuffersDistinct({triangles,vertices})
            || !bufferFits(d,triangles,count * 12 * bytes) || !bufferFits(d,vertices,count * 6 * bytes)) return false;
        alignas(16) std::array<uint32_t,4> params{count};
        return kernel_.encode(d,0,{triangles,vertices},params.data(),sizeof params,count);
    }
};
} // namespace aiverse::lib::mechanics::umbra

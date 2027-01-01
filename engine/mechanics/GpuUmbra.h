#pragma once
#include "UmbraSupport.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/umbra.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::lib::mechanics::umbra {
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
    static bool appendSupport(std::vector<uint32_t>& words, const BasicSupport<S>& s) {
        if (!valid(s)) return false;
        const auto appendPoint = [&](BasicVec2<S> v) {
            compute::gpuRealAppend(words,v.x);
            compute::gpuRealAppend(words,v.y);
        };
        for (auto v : s.before) appendPoint(v);
        for (auto v : s.after) appendPoint(v);
        appendPoint(s.foot);
        compute::gpuRealAppend(words,s.halfWidth);
        return true;
    }
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d,2) && kernel_.initialize(d,
            {compute::umbra::shadows(exact)}, "UMBRA triangles");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    // Complete each output with checkedContour before host use.
    bool dispatch(gfx::Device& d, uint32_t count, gfx::BufferHandle triangles, gfx::BufferHandle vertices) {
        return encode(d,count,triangles,vertices,false);
    }
    bool dispatchSupport(gfx::Device& d, uint32_t count, gfx::BufferHandle contacts, gfx::BufferHandle result) {
        return encode(d,count,contacts,result,true);
    }
private:
    bool encode(gfx::Device& d, uint32_t count, gfx::BufferHandle triangles, gfx::BufferHandle vertices, bool support) {
        using spatial::gpu_query_detail::bufferFits;
        constexpr size_t bytes = sizeof(uint32_t) * compute::kGpuRealWords<S>;
        if (!count || count > spatial::kMaxGpuQueryEntries || !kernel_.ready(d) || !d.frameSerial()
            || !spatial::gpuBuffersDistinct({triangles,vertices})
            || !bufferFits(d,triangles,count * (support ? 15 : 12) * bytes) || !bufferFits(d,vertices,count * (support ? 3 : 6) * bytes)) return false;
        alignas(16) std::array<uint32_t,4> params{count,uint32_t(support)};
        return kernel_.encode(d,0,{triangles,vertices},params.data(),sizeof params,count);
    }
};
} // namespace nemi::lib::mechanics::umbra

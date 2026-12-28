#pragma once
#include "LiquaFlip.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/liqua_flip.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::fluid {

template<class S> inline std::vector<uint32_t> flipPack(const BasicLiquaSolver<S>& solver) {
    std::vector<uint32_t> words;
    words.reserve(solver.size()*(solver.apic() ? 15 : 6)*compute::kGpuRealWords<S>);
    for (size_t j=0; j<solver.size(); ++j) {
        for (auto v : {solver.positions()[j],solver.velocities()[j]})
            for (S value : flipAxes(v)) compute::gpuRealAppend(words,value);
        if (solver.apic()) for (S value : solver.affine()[j]) compute::gpuRealAppend(words,value);
    }
    return words;
}

namespace flip_detail {
struct alignas(16) Params {
    std::array<uint32_t,4> dims{}, stride{};
    std::array<std::array<uint32_t,4>,6> c{};
};
} // namespace flip_detail

struct FlipBuffers { gfx::BufferHandle src,dst,grid,p0,p1; };

template<class S> class GpuLiquaFlip {
    spatial::GpuKernelSet kernel_;
    std::vector<uint32_t> words_;
public:
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        if (!spatial::gpuKernelSupported(d,4)) return false;
        return kernel_.initialize(d,{compute::liqua_flip::gather(exact),compute::liqua_flip::relax(exact),
            compute::liqua_flip::advance(exact)},"LIQUA FLIP");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    bool step(gfx::Device& d, const BasicLiquaSolver<S>& solver, FlipBuffers b, uint32_t iterations=24) {
        FlipGrid g;
        if (!kernel_.ready(d) || !d.frameSerial() || !iterations || iterations>64 || !solver.size() ||
            !flipGrid(solver,g) || !spatial::gpuBuffersDistinct({b.src,b.dst,b.grid,b.p0,b.p1})) return false;
        const size_t size = sizeof(uint32_t)*compute::kGpuRealWords<S>;
        const uint32_t width = solver.apic() ? 15u : 6u;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d,b.src,solver.size()*width*size) || !bufferFits(d,b.dst,solver.size()*width*size) ||
            !bufferFits(d,b.grid,g.count*4*size) || !bufferFits(d,b.p0,g.count*size) ||
            !bufferFits(d,b.p1,g.count*size)) return false;
        flip_detail::Params p;
        p.dims = {g.size[0],g.size[1],g.size[2],g.count};
        p.stride = {1,g.stride[1],g.stride[2],uint32_t(solver.size())};
        const auto& c = solver.constants();
        words_.clear();
        for (auto xyz : {c.gravityDt,c.lo,c.hi})
            for (S v : flipAxes(xyz)) compute::gpuRealAppend(words_,v);
        compute::gpuRealAppend(words_,solver.params().dt);
        compute::gpuRealAppend(words_,S::fromRatio(1,20));
        for (size_t k=0; k<words_.size(); ++k) p.c[k/4][k%4] = words_[k];
        p.c[5][3] = width;
        if (!kernel_.encode(d,0,{b.src,b.grid,b.p0},&p,sizeof p,g.count)) return false;
        for (uint32_t t=0; t<iterations; ++t) {
            if (!kernel_.encode(d,1,{b.grid,b.p0,b.p1},&p,sizeof p,g.count)) return false;
            std::swap(b.p0,b.p1);
        }
        return kernel_.encode(d,2,{b.src,b.grid,b.p0,b.dst},&p,sizeof p,uint32_t(solver.size()));
    }
};
} // namespace nemi::fluid

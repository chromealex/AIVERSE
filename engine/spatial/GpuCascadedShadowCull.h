#pragma once
#include "CascadedShadowCulling.h"
#include "engine/compute/shaders/generated/shadow_casters.h"
#include "GpuComputeKernel.h"

namespace nemi::spatial {

// GPU twin of CascadedShadowCull::casterMask (SPATIUM stage 45): one thread
// per caster box tests every cascade with the same far-extent test and 2D
// separating-axis test as DirectionalShadowCull, in float. Box axes are the
// perpendiculars of the projected world axes (the edges of a projected box
// are parallel to them), frustum axes the edge normals of the CPU hull.
// The GPU tolerance is kGpuCascadeSlack times the CPU one, so a GPU mask is
// always a superset of the CPU mask (never drops a needed caster) and equal
// except for boxes within that tolerance of a cascade boundary.
inline constexpr float kGpuCascadeSlack=8.0f;
struct alignas(16) GpuCascade {
    std::array<float,4> light{};  // xyz, w = far extent along the light
    std::array<float,4> u{};      // xyz, w = tolerance
    std::array<float,4> v{};      // xyz, w = hull point count (<= 8)
    std::array<float,16> hull{};  // up to 8 CCW (u,v) points
};
static_assert(sizeof(GpuCascade)==112);
struct alignas(16) GpuCascadeParams {
    std::array<uint32_t,4> info{}; // casters, cascades
};
inline std::vector<GpuCascade> packGpuCascades(const CascadedShadowCull& csm){
    std::vector<GpuCascade> out;
    for(const auto& c:csm.cascades()){
        GpuCascade g;
        const auto& cull=c.cull;
        if(cull.frustumHull().size()>8)throw std::invalid_argument("cascade hull exceeds 8 points");
        for(int a=0;a<3;++a){g.light[size_t(a)]=cull.light()[size_t(a)];g.u[size_t(a)]=cull.u()[size_t(a)];g.v[size_t(a)]=cull.v()[size_t(a)];}
        g.light[3]=float(cull.frustumFar());g.u[3]=float(cull.tolerance())*kGpuCascadeSlack;
        g.v[3]=float(cull.frustumHull().size());
        for(size_t k=0;k<cull.frustumHull().size();++k){g.hull[2*k]=float(cull.frustumHull()[k][0]);g.hull[2*k+1]=float(cull.frustumHull()[k][1]);}
        out.push_back(g);
    }
    return out;
}

class GpuCascadedShadowCull {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::shadow_casters::casters()},"SPATIUM GPU cascaded shadow cull");
    }
    // casters: GpuBounds per caster; cascades: packGpuCascades; masks: uint per caster.
    bool dispatch(gfx::Device& d,gfx::BufferHandle casters,gfx::BufferHandle cascades,gfx::BufferHandle masks,const GpuCascadeParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[1]>8||!gpuBuffersDistinct({casters,cascades,masks}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,casters,size_t(p.info[0])*sizeof(GpuBounds))||!bufferFits(d,cascades,size_t(p.info[1])*sizeof(GpuCascade))||
           !bufferFits(d,masks,size_t(p.info[0])*4))return false;
        return set_.encode(d,0,{casters,cascades,masks},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

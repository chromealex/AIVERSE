#pragma once
#include "engine/compute/shaders/generated/ray_boxes.h"
#include "GpuWideBvhQuery.h"
#include "GpuRadixSort.h"
#include <cmath>
#include <limits>

namespace nemi::spatial {

// Batched closest-hit rays against a plain wide BVH packet (buildGpuWideBvh
// or GpuMortonBvhBuilder output). One thread per ray walks every root with
// the packet's escape links (stackless). Hit = entry AABB slab entry time in
// [tMin,tMax]; ties keep the lowest original index. SPATIUM stage 42.
struct alignas(16) GpuRay {
    std::array<float,4> origin{}; // xyz, w = tMin
    std::array<float,4> dir{};    // xyz, w = tMax
};
struct alignas(8) GpuRayHit {
    uint32_t index=0xffffffffu; // original input index, ~0 = miss
    float t=0;
};
static_assert(sizeof(GpuRay)==32&&sizeof(GpuRayHit)==8);
struct alignas(16) GpuRayParams {
    std::array<uint32_t,4> info{}; // rays, entries, nodes (incl. directory), roots
};
// Slab entry time of a ray against a box; false if missed or invalid. Axes
// with a zero direction component require the origin inside the slab.
inline bool gpuRaySlab(const GpuRay& r,const GpuBounds& b,float tMax,float& t){
    float near=r.origin[3],far=tMax;
    for(int a=0;a<3;++a){
        if(!(b.lo[a]<=b.hi[a]))return false;
        if(r.dir[a]==0){if(r.origin[a]<b.lo[a]||r.origin[a]>b.hi[a])return false;continue;}
        float t1=(b.lo[a]-r.origin[a])/r.dir[a],t2=(b.hi[a]-r.origin[a])/r.dir[a];
        near=std::max(near,std::min(t1,t2));far=std::min(far,std::max(t1,t2));
    }
    if(!(near<=far))return false;
    t=near;return true;
}
// Brute-force CPU reference over the original boxes.
inline std::vector<GpuRayHit> gpuRayReference(std::span<const GpuBounds> boxes,std::span<const GpuRay> rays){
    std::vector<GpuRayHit> out(rays.size());
    for(size_t i=0;i<rays.size();++i){
        auto& h=out[i];
        for(uint32_t j=0;j<boxes.size();++j){
            float t;
            const float limit=h.index==0xffffffffu?rays[i].dir[3]:h.t;
            if(gpuRaySlab(rays[i],boxes[j],limit,t)&&(h.index==0xffffffffu||t<h.t||(t==h.t&&j<h.index)))h={j,t};
        }
    }
    return out;
}

class GpuRayQuery {
    gfx::ComputeHandle kernel_{};
    gfx::Device* owner_=nullptr;
public:
    GpuRayQuery()=default;
    GpuRayQuery(const GpuRayQuery&)=delete;
    GpuRayQuery& operator=(const GpuRayQuery&)=delete;
    static bool supported(const gfx::Device& d){
        return GpuFlatQuery::supported(d)&&(d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(4,0));
    }
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernel_.valid())return true;
        owner_=&d;
        kernel_=gpu_query_detail::createKernel(d,compute::ray_boxes::firstHits(),"SPATIUM GPU ray BVH");
        if(!kernel_.valid()){shutdown(d);return false;}
        return true;
    }
    // nodes/entries: plain wide BVH packet; rays: GpuRay; hits: GpuRayHit.
    bool dispatch(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle entries,gfx::BufferHandle rays,
                  gfx::BufferHandle hits,const GpuRayParams& p){
        if(owner_!=&d||!kernel_.valid()||!d.frameSerial()||!p.info[0]||p.info[0]>kMaxGpuQueryEntries||
           !p.info[1]||!p.info[3]||p.info[2]<2*p.info[3])return false;
        const gfx::BufferHandle h[]={nodes,entries,rays,hits};
        for(size_t i=0;i<4;++i)for(size_t j=0;j<i;++j)if(h[i]==h[j])return false;
        if(!gpu_query_detail::bufferFits(d,nodes,size_t(p.info[2])*sizeof(GpuWideNode))||
           !gpu_query_detail::bufferFits(d,entries,size_t(p.info[1])*sizeof(GpuGridEntry))||
           !gpu_query_detail::bufferFits(d,rays,size_t(p.info[0])*sizeof(GpuRay))||
           !gpu_query_detail::bufferFits(d,hits,size_t(p.info[0])*sizeof(GpuRayHit)))return false;
        if(!d.beginCompute(kernel_))return false;
        for(uint32_t i=0;i<4;++i)d.setComputeBuffer(i,h[i]);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(p.info[0]);d.endCompute();return ok;
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        if(kernel_.valid())d.destroyCompute(kernel_);
        kernel_={};owner_=nullptr;
    }
};

} // namespace nemi::spatial

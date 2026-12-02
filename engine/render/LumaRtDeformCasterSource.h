// Synchronous capture of selected ModelDraw owners before view culling.
// Call only for the disjoint dedicated draw owners certified by the host.
#pragma once
#include "RtDeformCasterSource.h"

namespace aiverse::render {
template<class Submit>
bool captureLumaRtDeformCasters(Renderer3D& renderer,const gfx::Device& dev,
        RtDeform& deform,uint64_t scene,uint64_t revision,Submit&& submit,
        std::vector<GiGpuDeformedCasterBatch>& out,size_t limit){
    // Submit exactly once even when the optional caster route is refused.
    size_t used=0;
    if(!deform.visibilityCompatible(dev)||!scene||!revision||
       !giGpuCasterTriangleCount(0,{},{},limit,used,out)||
       (!out.empty()&&out.front().ownerIdentity()!=&deform)){
        std::forward<Submit>(submit)();return false;
    }
    std::vector<RtDeformCasterPrimitive> staged;
    bool complete=true;
    Renderer3D::ModelPacketTap previous;
    previous=renderer.exchangeModelPacketTap([&](const ModelDraw& d){
        if(previous)previous(d);
        if(!complete)return;
        try{
            complete=appendRtDeformCasterPrimitives(dev,d,renderer.modelLodEnabled(),
                                renderer.visibilityMask(),scene,revision,staged,limit-used);
        }catch(const std::exception&){complete=false;}
    });
    {
        struct Restore{
            Renderer3D& renderer;Renderer3D::ModelPacketTap& previous;
            ~Restore(){renderer.exchangeModelPacketTap(std::move(previous));}
        } restore{renderer,previous};
        std::forward<Submit>(submit)();
    }
    if(!complete)return false;
    try{
        auto next=out;
        for(const auto& p:staged){
            auto batch=p.deformedCasterBatch(deform);
            if(!batch.current(dev,scene,revision))return false;
            next.push_back(std::move(batch));
        }
        size_t total=0;
        if(!giGpuCasterTriangleCount(0,{},{},limit,total,next))return false;
        for(const auto& d:next)if(!d.current(dev,scene,revision))return false;
        out.swap(next);return true;
    }catch(const std::exception&){return false;}
}
} // namespace aiverse::render

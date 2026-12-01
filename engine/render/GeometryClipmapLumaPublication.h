// Explicit synchronous masked-route publication. No separate scene owner,
// second terrain selection, or implicit production activation.
#pragma once
#include "engine/render/GeometryClipmapLumaOccluders.h"
#include "engine/render/GiGpuPagedCasterPacket.h"
#include "engine/render/LumaWeavePostProcess.h"

namespace aiverse::render {
struct GeometryClipmapLumaPublicationRequest {
    LumaWeavePostProcess* post=nullptr;
    GeometryClipmapHeightPages* pages=nullptr; // exact source of the prepared GPU view
    GeometryClipmapLumaSceneCasters casters; // borrowed only through synchronous registration
    uint64_t sceneToken=0;
    size_t maxTriangles=GiGpuBvh::kMaxTriangles;
    GiGpuPagedCasterPacket* paged=nullptr; // optional persistent host CPU cache

    bool readyFor(const PostProcess* receiver,uint64_t revision)const {
        return post&&post==receiver&&pages&&casters.complete&&casters.triangles.size()<=65536&&
               maxTriangles&&maxTriangles<=(paged?GiGpuBvh::kMaxPagedTriangles:GiGpuBvh::kMaxTriangles)&&
               post->canPublishFreshCheckedGeometry(revision,sceneToken);
    }
    // Called after the real mask and suppression roster are certified and
    // all existing checked draw resources are prepared. The same mask is
    // then passed to Renderer3D; no replan or shadow caster frustum filter.
    bool publish(const GeometryClipmapGpuRenderer& owner,const GeometryClipmapGpuLease& view,
                 const GeometryClipmapMaskedPlan& mask,GeometryClipmapRenderOriginCm origin,
                 const PostProcess* receiver,uint64_t revision)const {
        if(!readyFor(receiver,revision))return false;
        if(paged){
            auto packed=collectGeometryClipmapLumaOccluders(owner,view,mask,*pages,origin,casters,maxTriangles);
            if(!packed||!paged->publish(*packed,[&](const GiGpuBvh& packet){
                // Physical pages can contain unreachable retired slots, so
                // validate against the explicit arena capacity, not live count.
                return post->publishFreshCheckedGeometry(packet,revision,sceneToken,
                                                         GiGpuBvh::kMaxPagedTriangles);
            }))return false;
        }else{
            auto bvh=buildGeometryClipmapLumaOccluders(owner,view,mask,*pages,origin,casters,maxTriangles);
            if(!bvh||!post->publishFreshCheckedGeometry(*bvh,revision,sceneToken))return false;
        }
        return post->planCheckedSurfaceReceivers(revision)==CheckedSurfaceReceiverPlan{sceneToken,revision};
    }
};
} // namespace aiverse::render

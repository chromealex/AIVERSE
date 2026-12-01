// Explicit synchronous masked-route publication. No separate scene owner,
// second terrain selection, or implicit production activation.
#pragma once
#include "engine/render/GeometryClipmapLumaOccluders.h"
#include "engine/render/GiGpuPagedCasterPacket.h"
#include "engine/render/LumaWeavePostProcess.h"
#include "engine/render/LumaMixedCasterRoster.h"
#include <functional>

namespace aiverse::render {
struct GeometryClipmapLumaPublicationRequest {
    LumaWeavePostProcess* post=nullptr;
    GeometryClipmapHeightPages* pages=nullptr; // exact source of the prepared GPU view
    GeometryClipmapLumaSceneCasters casters; // borrowed only through synchronous registration
    uint64_t sceneToken=0;
    size_t maxTriangles=GiGpuBvh::kMaxTriangles;
    GiGpuPagedCasterPacket* paged=nullptr; // optional persistent host CPU cache
    GeometryClipmapLumaCasterSource additionalCasters; // never captured by a GPU callback
    std::span<const GiGpuVertexCasterRange> gpuCasters; // synchronous, exact prepared Metal/Vulkan streams
    bool gpuCastersDisjoint=false; // host certifies complete, rebased, disjoint CPU/override/cluster/deformed owners
    std::span<const GiGpuClusterCasterBatch> gpuClusters; // exact current complete selector batches
    std::span<const GiGpuDeformedCasterBatch> gpuDeformed; // current RtDeform snapshots, one borrowed owner
    const LumaMixedCasterRoster* mixedRoster=nullptr; // sealed synchronous borrowed packet

    // Bind only to a fresh request, never merge duplicate manual lists.
    bool bindMixedRoster(const LumaMixedCasterRoster& roster){
        if(mixedRoster||additionalCasters||casters.complete||!casters.triangles.empty()||!gpuCasters.empty()||
           !gpuClusters.empty()||!gpuDeformed.empty()||gpuCastersDisjoint||!post||
           !roster.sealed()||!roster.current(sceneToken,roster.revision())||!roster.maskedCpuOwnerCurrent()||!roster.hostOwnersCurrent()||
           !post->screen().ownsDevice(roster.device())||maxTriangles>GiGpuBvh::kMaxPagedTriangles||
           roster.stats().triangles>=maxTriangles)return false;
        const bool gpu=!roster.overrides().empty()||!roster.clusters().empty()||!roster.deformed().empty();
        if(gpu&&(paged||!post->screen().gpuCasterSourcesSupported(!roster.overrides().empty(),!roster.deformed().empty())))return false;
        casters=roster.cpu();gpuCasters=roster.overrides();gpuClusters=roster.clusters();gpuDeformed=roster.deformed();
        gpuCastersDisjoint=gpu;mixedRoster=&roster;return true;
    }
    bool mixedRosterCurrent(uint64_t revision)const{
        if(!mixedRoster)return true; // legacy explicit contract unchanged
        const auto& r=*mixedRoster;
        if(!post||additionalCasters||!r.sealed()||!r.current(sceneToken,revision)||!r.maskedCpuOwnerCurrent()||!r.hostOwnersCurrent()||
           !post->screen().ownsDevice(r.device())||
           !r.sameOrigin(casters.origin)||!casters.complete)return false;
        const auto same=[](auto a,auto b){return a.data()==b.data()&&a.size()==b.size();};
        return r.stats().triangles<maxTriangles&&same(casters.triangles,r.cpu().triangles)&&same(gpuCasters,r.overrides())&&
               same(gpuClusters,r.clusters())&&same(gpuDeformed,r.deformed());
    }

    bool readyFor(const PostProcess* receiver,uint64_t revision)const {
        const bool gpu=!gpuCasters.empty()||!gpuClusters.empty()||!gpuDeformed.empty();
        size_t reserve=0;
        return mixedRosterCurrent(revision)&&post&&post==receiver&&pages&&casters.complete&&casters.triangles.size()<=65536&&
               maxTriangles&&maxTriangles<=((paged||gpu)?GiGpuBvh::kMaxPagedTriangles:GiGpuBvh::kMaxTriangles)&&
               (!gpu||(!paged&&gpuCastersDisjoint&&post->screen().gpuCasterSourcesSupported(!gpuCasters.empty(),!gpuDeformed.empty())&&
                    giGpuCasterTriangleCount(0,gpuCasters,gpuClusters,maxTriangles,reserve,gpuDeformed)&&reserve<maxTriangles))&&
               post->canPublishFreshCheckedGeometry(revision,sceneToken);
    }
    // Called after the real mask and suppression roster are certified and
    // all existing checked draw resources are prepared. The same mask is
    // then passed to Renderer3D; no replan or shadow caster frustum filter.
    bool publish(const GeometryClipmapGpuRenderer& owner,const GeometryClipmapGpuLease& view,
                 const GeometryClipmapMaskedPlan& mask,GeometryClipmapRenderOriginCm origin,
                 const PostProcess* receiver,uint64_t revision)const {
        if(!readyFor(receiver,revision))return false;
        size_t gpuCount=0;
        if(!giGpuCasterTriangleCount(0,gpuCasters,gpuClusters,maxTriangles,gpuCount,gpuDeformed))return false;
        const size_t prefixLimit=maxTriangles-gpuCount;
        if(!prefixLimit||!mask.clipmapTriangles||mask.clipmapTriangles>prefixLimit)return false;
        GeometryClipmapLumaSceneCasters scene=casters;
        std::vector<GeometryClipmapLumaSceneCaster> combined;
        const bool maskedOwner=mixedRoster&&mixedRoster->hasMaskedCpuOwner();
        if(additionalCasters||maskedOwner){
            if(origin.x!=scene.origin.x||origin.y!=scene.origin.y||origin.z!=scene.origin.z||
               !mask.clipmapTriangles||mask.clipmapTriangles>prefixLimit||
               !std::is_sorted(mask.suppressed.begin(),mask.suppressed.end()))return false;
            const size_t otherLimit=prefixLimit-size_t(mask.clipmapTriangles);
            // Filter external legacy heightfield casters exactly as the
            // canonical collector would, before charging remaining budget.
            for(const auto& caster:scene.triangles){
                if(caster.fallbackHeightfieldTile&&std::binary_search(mask.suppressed.begin(),
                     mask.suppressed.end(),*caster.fallbackHeightfieldTile))continue;
                if(combined.size()>=otherLimit)return false;
                combined.push_back(caster);
            }
            if(maskedOwner){
                if(!mixedRoster->appendMaskedCpuOwner(mask,origin,combined,otherLimit))return false;
            }else if(!additionalCasters(mask,origin,combined,otherLimit))return false;
            if(combined.size()>otherLimit)return false;
            scene.triangles=combined;
        }
        if(!mixedRosterCurrent(revision))return false;
        if(!gpuCasters.empty()||!gpuClusters.empty()||!gpuDeformed.empty()){
            auto prefix=collectGeometryClipmapLumaOccluders(owner,view,mask,*pages,origin,scene,prefixLimit);
            if(!prefix||!post->publishFreshCheckedGpuCasterGeometry(*prefix,gpuCasters,revision,sceneToken,
                                                                  maxTriangles,gpuClusters,gpuDeformed))return false;
        }else if(paged){
            auto packed=collectGeometryClipmapLumaOccluders(owner,view,mask,*pages,origin,scene,maxTriangles);
            if(!packed||!paged->publish(*packed,[&](const GiGpuBvh& packet){
                // Physical pages can contain unreachable retired slots, so
                // validate against the explicit arena capacity, not live count.
                return post->publishFreshCheckedGeometry(packet,revision,sceneToken,
                                                         GiGpuBvh::kMaxPagedTriangles);
            }))return false;
        }else{
            auto bvh=buildGeometryClipmapLumaOccluders(owner,view,mask,*pages,origin,scene,maxTriangles);
            if(!bvh||!post->publishFreshCheckedGeometry(*bvh,revision,sceneToken))return false;
        }
        return post->planCheckedSurfaceReceivers(revision)==CheckedSurfaceReceiverPlan{sceneToken,revision};
    }
};
} // namespace aiverse::render

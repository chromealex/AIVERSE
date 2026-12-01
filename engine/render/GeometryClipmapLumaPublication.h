// Explicit synchronous masked-route publication. No separate scene owner,
// second terrain selection, or implicit production activation.
#pragma once
#include "engine/render/GeometryClipmapLumaOccluders.h"
#include "engine/render/GiGpuPagedCasterPacket.h"
#include "engine/render/LumaWeavePostProcess.h"
#include "engine/render/LumaMixedCasterRoster.h"
#include "engine/render/LumaGpuTerrainReliefPacket.h"
#include "engine/render/GpuMaterialState.h"
#include <functional>

namespace aiverse::render {
// Explicit terrain visibility, with an optional checked displaced receiver
// group for selected terrain only. Optional contrast must be the exact
// same immutable material generation. ModelDraw receiver parity is separate.
struct GeometryClipmapTerrainReliefOptions {
    std::shared_ptr<const TerrainDisplacementAssets> contrast;
    bool displacedReceivers=false; // selected terrain colour/material/normal depth group
};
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
    std::optional<GeometryClipmapTerrainReliefOptions> terrainRelief; // opt-in, no legacy paged cache
    bool modelDisplacedReceivers=false; // separate ModelDraw receiver opt-in

    // Bind only to a fresh request, never merge duplicate manual lists.
    bool bindMixedRoster(const LumaMixedCasterRoster& roster){
        if(mixedRoster||additionalCasters||casters.complete||!casters.triangles.empty()||!gpuCasters.empty()||
           !gpuClusters.empty()||!gpuDeformed.empty()||gpuCastersDisjoint||!post||
           !roster.sealed()||!roster.current(sceneToken,roster.revision())||!roster.maskedCpuOwnerCurrent()||!roster.hostOwnersCurrent()||
           !post->screen().ownsDevice(roster.device())||maxTriangles>GiGpuBvh::kMaxPagedTriangles||
           roster.stats().triangles>=maxTriangles)return false;
        const bool gpu=!roster.overrides().empty()||!roster.clusters().empty()||!roster.deformed().empty();
        if(roster.alphaVisibilityEnabled()&&paged)return false;
        if(gpu&&(paged||!post->screen().gpuCasterSourcesSupported(!roster.overrides().empty(),!roster.deformed().empty())))return false;
        const auto source=roster.publicationCpu();
        // Alpha-blind source triangles must not escape via the public legacy
        // request either. Borrow the private span only inside publish().
        casters=roster.alphaVisibilityEnabled()?GeometryClipmapLumaSceneCasters{{},source.origin,false}:source;
        gpuCasters=roster.overrides();gpuClusters=roster.clusters();gpuDeformed=roster.deformed();
        gpuCastersDisjoint=gpu;mixedRoster=&roster;return true;
    }
    bool mixedRosterCurrent(uint64_t revision)const{
        if(!mixedRoster)return true; // legacy explicit contract unchanged
        const auto& r=*mixedRoster;
        if(!post||additionalCasters||!r.sealed()||!r.current(sceneToken,revision)||!r.maskedCpuOwnerCurrent()||!r.hostOwnersCurrent()||
           !post->screen().ownsDevice(r.device())||
           !r.sameOrigin(casters.origin))return false;
        const auto same=[](auto a,auto b){return a.data()==b.data()&&a.size()==b.size();};
        const auto source=r.publicationCpu();
        const bool cpuCurrent=source.complete&&(r.alphaVisibilityEnabled()?
            (!casters.complete&&casters.triangles.empty()&&!paged):
            (casters.complete&&same(casters.triangles,source.triangles)));
        return r.stats().triangles<maxTriangles&&cpuCurrent&&same(gpuCasters,r.overrides())&&
               same(gpuClusters,r.clusters())&&same(gpuDeformed,r.deformed());
    }

    bool prepareModelDisplacedReceivers(Renderer3D& renderer,uint64_t revision)const{
        if(!modelDisplacedReceivers)return true;
        if(!mixedRoster||!mixedRoster->macroVisibilityEnabled()||!mixedRosterCurrent(revision))return false;
        const auto& sources=mixedRoster->alphaSource_;
        const auto& device=mixedRoster->device();
        // Match actual selected model/material to a certified retained
        // source. The renderer copies its selected state; no roster
        // callback or material-vector address survives publication.
        return renderer.prepareCheckedModelMacroReceivers({sceneToken,revision},[&](const Model& model,const Material& mat){
            if(macro::heightReliefMaterialEnabled(mat)){
                return std::any_of(sources.reliefReceipts.begin(),sources.reliefReceipts.end(),[&](const auto& r){
                    return r.model==&model&&r.current(device)&&r.receipt.current(device,model,mat)&&
                        equivalentGpuMaterial(model,r.selected,model,mat);
                });
            }
            return macro::analyticSurfaceEnabled(mat.macro)&&
                std::any_of(sources.grainReceipts.begin(),sources.grainReceipts.end(),[&](const auto& r){
                    return r.model==&model&&r.normalSlot==mat.normalTex&&r.current(device)&&
                        equivalentGpuMaterial(model,r.selected,model,mat);
                });
        })&&mixedRosterCurrent(revision);
    }
    bool readyFor(const PostProcess* receiver,uint64_t revision)const {
        const bool gpu=!gpuCasters.empty()||!gpuClusters.empty()||!gpuDeformed.empty();
        const bool alpha=mixedRoster&&mixedRoster->alphaVisibilityEnabled();
        size_t reserve=0;
        if(!mixedRosterCurrent(revision)||(terrainRelief&&(!mixedRoster||paged||!post||!post->screen().pbrAvailable()))||
           (modelDisplacedReceivers&&(!mixedRoster||!mixedRoster->macroVisibilityEnabled())))return false;
        const auto source=alpha?mixedRoster->publicationCpu():casters;
        return post&&post==receiver&&pages&&source.complete&&source.triangles.size()<=65536&&
               maxTriangles&&maxTriangles<=((paged||gpu||alpha||terrainRelief)?GiGpuBvh::kMaxPagedTriangles:GiGpuBvh::kMaxTriangles)&&
               (!alpha||!paged)&&
               (!gpu||(!paged&&gpuCastersDisjoint&&post->screen().gpuCasterSourcesSupported(!gpuCasters.empty(),!gpuDeformed.empty())&&
                    giGpuCasterTriangleCount(0,gpuCasters,gpuClusters,maxTriangles,reserve,gpuDeformed)&&reserve<maxTriangles))&&
               post->canPublishFreshCheckedGeometry(revision,sceneToken);
    }
    // Called after the real mask and suppression roster are certified and
    // all existing checked draw resources are prepared. The same mask is
    // then passed to Renderer3D; no replan or shadow caster frustum filter.
    bool publish(const GeometryClipmapGpuRenderer& owner,const GeometryClipmapGpuLease& view,
                 const GeometryClipmapMaskedPlan& mask,GeometryClipmapRenderOriginCm origin,
                 const PostProcess* receiver,uint64_t revision,
                 const std::shared_ptr<const GeometryClipmapMaskedPlan>& selectedMask={},
                 const TerrainControlPbrLease& material={},
                 const GeometryClipmapMacroGrainLease& terrainGrain={},
                 Renderer3D* modelReceiverRenderer=nullptr)const {
        if(!readyFor(receiver,revision)||
           (modelDisplacedReceivers&&(!modelReceiverRenderer||
             !modelReceiverRenderer->checkedModelMacroReceiversPrepared({sceneToken,revision}))))return false;
        size_t gpuCount=0;
        if(!giGpuCasterTriangleCount(0,gpuCasters,gpuClusters,maxTriangles,gpuCount,gpuDeformed))return false;
        const size_t prefixLimit=maxTriangles-gpuCount;
        if(!prefixLimit||!mask.clipmapTriangles||mask.clipmapTriangles>prefixLimit)return false;
        const bool alpha=mixedRoster&&mixedRoster->alphaVisibilityEnabled();
        GeometryClipmapLumaSceneCasters scene=alpha?mixedRoster->publicationCpu():casters;
        std::vector<GeometryClipmapLumaSceneCaster> combined;
        const bool maskedOwner=mixedRoster&&mixedRoster->hasMaskedCpuOwner();
        std::vector<GiCpuAlphaTriangle> coverage;
        if(alpha){
            if(mixedRoster->alphaCoverage_.size()!=scene.triangles.size()||
               !std::is_sorted(mask.suppressed.begin(),mask.suppressed.end()))return false;
            coverage.reserve(prefixLimit);
            for(size_t i=0;i<scene.triangles.size();++i){
                const auto& c=scene.triangles[i];
                if(c.fallbackHeightfieldTile&&std::binary_search(mask.suppressed.begin(),mask.suppressed.end(),*c.fallbackHeightfieldTile))continue;
                // Tagged fallback terrain is always opaque; no alpha sidecar
                // may migrate across replacement ownership.
                if(c.fallbackHeightfieldTile&&mixedRoster->alphaCoverage_[i].image!=GiCpuAlphaTriangle::Opaque)return false;
                if(coverage.size()>=prefixLimit)return false;
                coverage.push_back(mixedRoster->alphaCoverage_[i]);
            }
        }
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
        if(terrainRelief){
            // Exact selected mask/material/U6, supplied by the same host
            // after baked-morph and receiver preflight. There is only one
            // terrain extraction and one sorted source permutation.
            if(!post->requireCheckedSurfaceView(revision)||!selectedMask||selectedMask.get()!=&mask||
               !material||!terrainGrain||!mixedRoster)return false;
            try{
                std::vector<GiGpuBvhTri> scenePrefix;
                scenePrefix.reserve(scene.triangles.size());
                for(const auto& caster:scene.triangles){
                    if(caster.fallbackHeightfieldTile&&std::binary_search(mask.suppressed.begin(),mask.suppressed.end(),
                        *caster.fallbackHeightfieldTile))continue;
                    if(scenePrefix.size()>=prefixLimit)return false;
                    scenePrefix.push_back(caster.triangle);
                }
                if(scenePrefix.size()<coverage.size())return false;
                coverage.resize(scenePrefix.size());
                auto source=TerrainControlMacroRayVisibility::build(mixedRoster->device(),owner,*pages,view,
                    selectedMask,material,terrainGrain,scene,terrainRelief->contrast,prefixLimit);
                if(!source||source->sceneTriangleCount()!=scenePrefix.size()||!mixedRosterCurrent(revision))return false;
                const size_t total=source->triangleCount()+gpuCount;
                if(total>maxTriangles)return false;
                auto retained=std::make_shared<const TerrainControlMacroRayVisibility>(std::move(*source));
                const auto& sidecars=mixedRoster->alphaSource_;
                const auto bindings=sidecars.reliefBindings();
                auto packet=LumaGpuTerrainReliefPacket::buildNative(mixedRoster->device(),std::move(retained),
                    scenePrefix,coverage,sidecars.images,bindings,total,gpuCount!=0,sceneToken,revision,
                    [this,revision]{return mixedRosterCurrent(revision);});
                if(!packet||!post->publishFreshCheckedTerrainReliefGeometry(*packet,revision,sceneToken,
                    maxTriangles,gpuCasters,gpuClusters,gpuDeformed))return false;
            }catch(const std::exception&){return false;}
        }else if(alpha){
            auto prefix=collectGeometryClipmapLumaOccluders(owner,view,mask,*pages,origin,scene,prefixLimit);
            if(!prefix||prefix->size()<coverage.size()||!mixedRosterCurrent(revision))return false;
            // The collector keeps surviving scene order, then appends the
            // exact masked CPU owner and terrain. Both latter sources have
            // already certified opaque/clipped geometry.
            coverage.resize(prefix->size());
            const auto& source=mixedRoster->alphaSource_;
            const auto& images=source.images;
            if(source.reliefTriangles){
                // The exact ModelDraw material receipts stay in the sealed
                // roster. Terrain/other opaque owner additions keep their
                // original default coverage. No relief row is inferred
                // from the terrain palette or GPU-only suffix.
                const auto bindings=source.reliefBindings();
                if(bindings.empty()||!mixedRosterCurrent(revision))return false;
                if(gpuCount){
                    if(!post->publishFreshCheckedGpuReliefCasterGeometry(*prefix,coverage,images,bindings,
                        gpuCasters,revision,sceneToken,maxTriangles,gpuClusters,gpuDeformed))return false;
                }else{
                    auto snapshot=GiCpuAlphaVisibility::buildShared(std::move(*prefix),std::move(coverage),
                                                                   images,source.reliefSources());
                    if(!snapshot||!mixedRosterCurrent(revision)||
                       !post->publishFreshCheckedReliefGeometry(*snapshot,bindings,revision,sceneToken))return false;
                }
            }else if(gpuCount){
                auto tail=LumaGpuAlphaPacket::buildFixed(coverage,images,prefix->size()+gpuCount,*prefix);
                if(!tail||!mixedRosterCurrent(revision)||
                   !post->publishFreshCheckedGpuCasterGeometry(*prefix,gpuCasters,revision,sceneToken,
                         maxTriangles,gpuClusters,gpuDeformed,&*tail))return false;
            }else{
                auto snapshot=GiCpuAlphaVisibility::buildShared(std::move(*prefix),std::move(coverage),images);
                if(!snapshot||!mixedRosterCurrent(revision)||
                   !post->publishFreshCheckedAlphaGeometry(*snapshot,revision,sceneToken))return false;
            }
        }else if(!gpuCasters.empty()||!gpuClusters.empty()||!gpuDeformed.empty()){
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

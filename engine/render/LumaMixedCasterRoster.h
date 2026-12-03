// Synchronous, frame-scoped automatic ModelDraw caster routing.
// A draw belongs to exactly ONE source route. No second scene traversal,
// simulation owner, mesh or GPU BVH allocation. Optional external scene
// owners append only their disjoint exact geometry, never a camera shortlist.
#pragma once
#include "LumaModelDrawCasterSource.h"
#include "LumaCasterDrawRoute.h"
#include "RtDeformCasterSource.h"
#include <utility>
#include <algorithm>
#include <iterator>
#include <vector>

namespace aiverse::render {
struct LumaMixedCasterRosterStats {
    size_t modelDraws=0,skipped=0,cpuDraws=0,overrideDraws=0,deformedDraws=0;
    size_t triangles=0,posedVertices=0,inspectionWork=0;
    size_t externalCpuTriangles=0,externalClusterBatches=0;
    size_t reliefTriangles=0,reliefSources=0,reliefHeightBytes=0;
};
class LumaMixedCasterRoster final {
public:
    // The host chooses the actual rebase, view token, publication revision
    // and remaining budget. Freeze the renderer's policy and GPU sources.
    // The roster and borrowed checked deformer outlive synchronous use.
    LumaMixedCasterRoster(const gfx::Device& dev,GeometryClipmapRenderOriginCm origin,
            uint64_t scene,uint64_t revision,uint32_t visibilityMask,bool modelLodEnabled,
            size_t limit,RtDeform* deform=nullptr)
        :dev_(&dev),origin_(origin),stamp_{dev.frameSerial(),dev.gpuSubmissionFence(),scene,revision},
         visibilityMask_(visibilityMask),modelLodEnabled_(modelLodEnabled),limit_(limit),deform_(deform){
        if(!stamp_.valid()||!limit||limit>GiGpuBvh::kMaxPagedTriangles||!dev.gpuHealthy())failed_=true;
    }
    LumaMixedCasterRoster(const LumaMixedCasterRoster&)=delete;
    LumaMixedCasterRoster& operator=(const LumaMixedCasterRoster&)=delete;
    bool failed()const noexcept{return failed_;}
    bool alphaVisibilityEnabled()const noexcept{return alphaEnabled_;}
    bool enableAlphaVisibility(){
        if(sealed_||capturing_||alphaEnabled_||!current(stamp_.scene,stamp_.revision)||
           stats_.modelDraws||stats_.triangles||!owners_.empty()||maskedCpuSource_)return rejectOwner();
        alphaEnabled_=true;alphaSource_.device=dev_;return true;
    }
    bool enableMacroVisibility(){
        if(!alphaEnabled_||sealed_||capturing_||alphaSource_.macroVisibility||
           !current(stamp_.scene,stamp_.revision)||stats_.modelDraws||stats_.triangles||!owners_.empty()||maskedCpuSource_)
            return rejectOwner();
        alphaSource_.macroVisibility=true;return true;
    }
    bool macroVisibilityEnabled()const noexcept{return alphaEnabled_&&alphaSource_.macroVisibility;}
    bool enableMacroReliefVisibility(){
        if(!alphaEnabled_||sealed_||capturing_||alphaSource_.reliefVisibility||
           !current(stamp_.scene,stamp_.revision)||stats_.modelDraws||stats_.triangles||!owners_.empty()||maskedCpuSource_)
            return rejectOwner();
        alphaSource_.macroVisibility=true;alphaSource_.reliefVisibility=true;return true;
    }
    bool macroReliefVisibilityEnabled()const noexcept{return alphaEnabled_&&alphaSource_.reliefVisibility;}
    bool sealed()const noexcept{return sealed_&&!failed_;}
    const gfx::Device& device()const noexcept{return *dev_;}
    size_t limit()const noexcept{return limit_;}
    size_t remainingTriangles()const noexcept{return failed_?0:limit_-stats_.triangles;}
    // A named scene owner is a disjoint explicit route, never nested in
    // the generic ModelDraw tap. Refuse a duplicate owner even if it would
    // otherwise mint fresh GPU selection buffers for the same geometry.
    bool ownerAppendReady(const Renderer3D& renderer,GeometryClipmapRenderOriginCm origin)const noexcept{
        return !sealed_&&!capturing_&&current(stamp_.scene,stamp_.revision)&&
               policyMatches(renderer)&&sameOrigin(origin);
    }
    bool rejectOwner()noexcept{return sealed_?false:refuse();}
    bool beginDisjointOwner(const void* owner,const Renderer3D& renderer,GeometryClipmapRenderOriginCm origin){
        if(!owner||!ownerAppendReady(renderer,origin)||owners_.size()>=64||
           std::find(owners_.begin(),owners_.end(),owner)!=owners_.end())return rejectOwner();
        try{owners_.push_back(owner);return true;}
        catch(const std::exception&){return refuse();}
    }
    // One disjoint CPU owner whose exact fallback is only known at the
    // real terrain suppression barrier. Register before sealing. Neither
    // the callback nor its borrowed owner may survive this synchronous view.
    bool setMaskedCpuOwner(const void* owner,const Renderer3D& renderer,
            GeometryClipmapRenderOriginCm origin,GeometryClipmapLumaCasterSource source,
            std::function<bool()> ownerCurrent){
        if(maskedCpuSource_||!source||!ownerCurrent)return rejectOwner();
        try{
            if(!ownerCurrent()||!beginDisjointOwner(owner,renderer,origin))return rejectOwner();
            maskedCpuSource_=std::move(source);maskedCpuCurrent_=std::move(ownerCurrent);
            return true;
        }catch(const std::exception&){return rejectOwner();}
    }
    // Optional view-wide source certificate. It must be pure and remain
    // valid until synchronous checked publication. Legacy callers unchanged.
    bool setHostCurrent(std::function<bool()> proof){
        if(sealed_||capturing_||hostCurrent_||!proof||
           !current(stamp_.scene,stamp_.revision))return rejectOwner();
        try{
            if(!proof())return refuse();
            hostCurrent_=std::move(proof);return true;
        }catch(...){return refuse();}
    }
    bool hostOwnersCurrent()const noexcept{
        try{return (!canopyProofRenderer_||(policyMatches(*canopyProofRenderer_)&&
                    canopyProofRenderer_->checkedTextureFreeVertexMotionAvailable()))&&
                   (packedWindReceipts_.empty()||(canopyProofRenderer_&&canopyProofRenderer_->checkedPackedWindRigAvailable()&&
                    std::all_of(packedWindReceipts_.begin(),packedWindReceipts_.end(),[&](const auto& source){return source.current(*dev_);})))&&
                   (nearestCutoutReceipts_.empty()||(canopyProofRenderer_&&
                    std::all_of(nearestCutoutReceipts_.begin(),nearestCutoutReceipts_.end(),[&](const auto& source){return source.current(*dev_);})))&&
                   (!alphaEnabled_||(hostCurrent_&&alphaCoverage_.size()==cpu_.size()&&
                    std::all_of(alphaSource_.receipts.begin(),alphaSource_.receipts.end(),[&](const auto& source){return source.current(*dev_);})&&
                    std::all_of(alphaSource_.grainReceipts.begin(),alphaSource_.grainReceipts.end(),[&](const auto& source){return source.current(*dev_);})&&
                    alphaSource_.reliefCurrent()&&(!reliefProofRenderer_||
                        (policyMatches(*reliefProofRenderer_)&&reliefProofRenderer_->checkedMacroReliefVisibilityAvailable()))))&&
                   (!hostCurrent_||hostCurrent_());}
        catch(...){return false;}
    }
    bool hasMaskedCpuOwner()const noexcept{return bool(maskedCpuSource_);}
    bool maskedCpuOwnerCurrent()const noexcept{
        if(!maskedCpuSource_)return true;
        try{return maskedCpuCurrent_&&maskedCpuCurrent_();}
        catch(...){return false;}
    }
    // Never mutate sealed spans. Stage independently, charge the original
    // roster's remaining budget AND the mask's residual publication budget.
    // The source cannot erase or replace already-certified CPU triangles.
    bool appendMaskedCpuOwner(const GeometryClipmapMaskedPlan& mask,
            GeometryClipmapRenderOriginCm origin,
            std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit)const{
        if(!sealed()||!current(stamp_.scene,stamp_.revision)||!sameOrigin(origin)||
           !maskedCpuSource_||!maskedCpuOwnerCurrent()||out.size()>limit||
           limit>GiGpuBvh::kMaxPagedTriangles)return false;
        try{
            std::vector<GeometryClipmapLumaSceneCaster> staged;
            const size_t available=std::min(limit-out.size(),remainingTriangles());
            if(!maskedCpuSource_(mask,origin,staged,available)||staged.size()>available||
               !current(stamp_.scene,stamp_.revision)||!maskedCpuOwnerCurrent())return false;
            for(const auto& c:staged)if(!giGpuCasterTriangleFinite(c.triangle))return false;
            out.insert(out.end(),staged.begin(),staged.end());return true;
        }catch(const std::exception&){return false;}
    }
    // Specialized scene owners use exact prepared aliases or complete GPU
    // selections rather than appendDraw(). Charge their CPU inspection to
    // the same bounded roster and verify the actual raster node ordering.
    bool inspectRigidOwnerModel(const Model& m){
        if(sealed_||capturing_||!current(stamp_.scene,stamp_.revision))return rejectOwner();
        try{
            if(m.nodes.size()>65536||m.meshes.size()>65536||m.order.size()>m.nodes.size()||
               !inspection_.add(1)||!inspection_.add(m.nodes.size())||
               !inspection_.add(m.meshes.size())||!inspection_.add(m.order.size()))return refuse();
            for(const auto& mesh:m.meshes)if(!inspection_.add(mesh.primitives.size()))return refuse();
            std::vector<uint8_t> seen(m.nodes.size(),0);
            for(int n:m.order){
                if(n<0||size_t(n)>=seen.size()||seen[size_t(n)])return refuse();
                seen[size_t(n)]=1;
            }
            for(size_t n=0;n<m.nodes.size();++n){
                const auto mesh=m.nodes[n].mesh;
                if(mesh<0)continue;
                if(!seen[n]||size_t(mesh)>=m.meshes.size()||
                   !inspection_.add(m.meshes[size_t(mesh)].primitives.size()))return refuse();
            }
            stats_.inspectionWork=inspection_.used();return true;
        }catch(const std::exception&){return refuse();}
    }
    const LumaMixedCasterRosterStats& stats()const noexcept{return stats_;}
    uint64_t sceneToken()const noexcept{return stamp_.scene;}
    uint64_t revision()const noexcept{return stamp_.revision;}
    bool current(uint64_t scene,uint64_t revision)const noexcept{
        return !failed_&&dev_->gpuHealthy()&&
               stamp_.matches(dev_->frameSerial(),dev_->gpuSubmissionFence(),scene,revision);
    }
    bool policyMatches(const Renderer3D& r)const noexcept{
        return r.modelPacketDeviceMatches(*dev_)&&r.visibilityMask()==visibilityMask_&&
               r.modelLodEnabled()==modelLodEnabled_;
    }
    bool sameOrigin(GeometryClipmapRenderOriginCm o)const noexcept{
        return o.x==origin_.x&&o.y==origin_.y&&o.z==origin_.z;
    }
    GeometryClipmapLumaSceneCasters cpu()const noexcept{
        // A legacy caller cannot see alpha-blind triangles, even if it
        // neglects the completeness bit.
        if(alphaEnabled_)return {{},origin_,false};
        return publicationCpu();
    }
    std::span<const GiGpuVertexCasterRange> overrides()const noexcept{return overrides_;}
    std::span<const GiGpuClusterCasterBatch> clusters()const noexcept{return clusters_;}
    std::span<const GiGpuDeformedCasterBatch> deformed()const noexcept{return deformed_;}
    // For explicit owner integration when the same draw is NOT captured by
    // another tap. Otherwise use captureModelDraws below. No retry on false.
    bool appendDraw(const ModelDraw& d){
        if(sealed_)return false;
        if(!current(stamp_.scene,stamp_.revision))return refuse();
        // Hard bound even for empty/skipped draws; no unbounded traversal.
        if(stats_.modelDraws>=GiGpuBvh::kMaxPagedTriangles)return refuse();
        ++stats_.modelDraws;
        if(!inspection_.add(1))return refuse();
        stats_.inspectionWork=inspection_.used();
        const auto* m=d.model;
        if(!m||!m->vb.valid()||m->nodes.empty()||!(d.layers&visibilityMask_)||
           (d.flags&kDrawNoCastShadow)||(d.flags&kDrawTransparent)){
            ++stats_.skipped;return true;
        }
        try{
            // The real raster iterates Model::order, not arbitrary nodes.
            // Verify exact correspondence before the existing adapters scan
            // node meshes. Reject independent LOD/STRATA/alias ownership here.
            if(m->nodes.size()>65536||m->meshes.size()>65536||m->order.size()>m->nodes.size()||(d.lodLevel>0&&!d.hostSelectedRigidLod)||
               d.rayTracingModel||d.gpuIndexed.valid()||!d.gpuIndexedPrimitives.empty()||
               !d.gpuShadowPrimitives.empty()||
               (m->geometry&&(d.geometry.clusters||d.geometry.shadowClusters)))return refuse();
            if(!inspection_.add(m->nodes.size())||!inspection_.add(m->order.size())||
               !inspection_.add(m->meshes.size()))return refuse();
            // Charge all mesh ranges: the override extent gate scans every
            // mesh, including alternative LODs. Charge actual node visits
            // separately because several nodes can reference one mesh.
            for(const auto& mesh:m->meshes)
                if(!inspection_.add(mesh.primitives.size()))return refuse();
            std::vector<uint8_t> seen(m->nodes.size(),0);
            for(int n:m->order){
                if(n<0||size_t(n)>=seen.size()||seen[size_t(n)])return refuse();
                seen[size_t(n)]=1;
            }
            const bool custom=d.vertexOverride.valid()||d.vertexOverrideCount;
            if(alphaEnabled_&&d.tint.w!=1.f)return refuse();
            if(d.hostSelectedRigidLod||d.useVertexParameters||alphaEnabled_){
                const size_t materials=d.materials?d.materials->size():m->materials.size();
                if(materials>65536||!inspection_.add(materials))return refuse();
                if(d.hostSelectedRigidLod&&(!m->skins.empty()||custom))return refuse();
            }
            bool posed=!m->skins.empty(); // raw override adapter requires no skins
            for(size_t n=0;n<m->nodes.size();++n){
                const auto& node=m->nodes[n];
                if(node.mesh<0)continue;
                if(!seen[n]||size_t(node.mesh)>=m->meshes.size())return refuse();
                const auto& mesh=m->meshes[size_t(node.mesh)];
                if((modelLodEnabled_&&!mesh.lods.empty()&&!custom&&!d.hostSelectedRigidLod)||
                   !inspection_.add(mesh.primitives.size()))return refuse();
                posed|=node.skin>=0||mesh.deformable;
                for(const auto& p:mesh.primitives)posed|=p.morphTargets!=0||!p.jointPalette.empty();
                if(d.hostSelectedRigidLod){
                    if(d.lodLevel<0)return refuse();
                    const int selected=forcedModelLod(node.mesh,mesh.lods,d.lodLevel).mesh;
                    if(selected<0||size_t(selected)>=m->meshes.size()||
                       !inspection_.add(m->meshes[size_t(selected)].primitives.size()))return refuse();
                }
            }
            // Custom streams are already morphed. Only skeleton state can
            // require RtDeform after override. Copy-mode handles mixed rigid
            // and skinned primitives in the SAME selected draw.
            if(custom){
                if(d.baked||!modelVertexOverrideGpuReady(*dev_,*m,d.vertexOverride,d.vertexOverrideCount)||
                   (d.flags&kDrawStatic))return refuse();
                posed=!m->skins.empty();
                for(const auto& node:m->nodes)posed|=node.skin>=0;
            }
            if(d.hostSelectedRigidLod&&(posed||!hostRigidLodDrawAdmitted(d)))return refuse();
            stats_.inspectionWork=inspection_.used();
            const bool dedicated=!m->geometry&&!m->geometryPoolPage&&!m->gpuBaseVertex&&
                                 !m->gpuFirstIndex&&m->vb!=m->ib;
            const bool gpu=giGpuClusterCasterBackendSupported(*dev_)&&
                (custom&&!posed?modelVertexOverrideBackendSupported(*dev_):
                 deform_&&deform_->visibilityCompatible(*dev_));
            const auto route=chooseLumaCasterDrawRoute(custom,posed,d.baked!=nullptr,
                               !m->vertices.empty()&&!m->indices.empty(),dedicated,gpu);
            const size_t remaining=limit_-stats_.triangles;
            if(route==LumaCasterDrawRoute::RetainedCpu){
                std::vector<GeometryClipmapLumaSceneCaster> next;
                const bool canopyAvailable=captureRenderer_&&captureRenderer_->checkedTextureFreeVertexMotionAvailable();
                const auto* packedDevice=canopyAvailable&&captureRenderer_->checkedPackedWindRigAvailable()?dev_:nullptr;
                const auto* cutoutDevice=canopyAvailable?dev_:nullptr;
                detail::CheckedAlphaDrawSidecars alphaNext;
                if(alphaEnabled_){
                    if(!inspection_.add(alphaSource_.receipts.size())||!inspection_.add(alphaSource_.images.size())||
                       !inspection_.add(alphaSource_.grainReceipts.size())||!inspection_.add(alphaSource_.reliefReceipts.size()))return refuse();
                    alphaNext=alphaSource_;
                    if(!detail::appendLumaModelDrawCastersImpl(d,modelLodEnabled_,visibilityMask_,next,remaining,
                       true,canopyAvailable,packedDevice,&packedWindReceipts_,nullptr,nullptr,&inspection_,&alphaNext)||
                       alphaNext.coverage.size()!=next.size()||alphaNext.bytes>LumaGpuAlphaPacket::kMaxAlphaBytes)return refuse();
                    // The actual renderer path must certify its supported
                    // sampler/fragment policy, as with the nearest route.
                    if(captureRenderer_&&!canopyAvailable&&std::any_of(alphaNext.coverage.begin(),alphaNext.coverage.end(),
                       [](const auto& c){return c.image!=GiCpuAlphaTriangle::Opaque;}))return refuse();
                    if(captureRenderer_&&alphaNext.reliefTriangles>alphaSource_.reliefTriangles){
                        if(!captureRenderer_->checkedMacroReliefVisibilityAvailable()||
                           (reliefProofRenderer_&&reliefProofRenderer_!=captureRenderer_))return refuse();
                        reliefProofRenderer_=captureRenderer_;
                    }
                    alphaCoverage_.insert(alphaCoverage_.end(),alphaNext.coverage.begin(),alphaNext.coverage.end());
                    alphaNext.coverage.clear();alphaSource_=std::move(alphaNext);
                    stats_.reliefTriangles=alphaSource_.reliefTriangles;
                    stats_.reliefSources=alphaSource_.reliefReceipts.size();
                    stats_.reliefHeightBytes=alphaSource_.heightBytes;
                }else if(!appendLumaModelDrawCasters(d,modelLodEnabled_,visibilityMask_,next,remaining,true,canopyAvailable,packedDevice,&packedWindReceipts_,cutoutDevice,&nearestCutoutReceipts_,&inspection_))
                    return refuse();
                if(canopyAvailable){
                    if(canopyProofRenderer_&&canopyProofRenderer_!=captureRenderer_)return refuse();
                    canopyProofRenderer_=captureRenderer_;
                }
                cpu_.insert(cpu_.end(),next.begin(),next.end());
                stats_.inspectionWork=inspection_.used();
                stats_.triangles+=next.size();++stats_.cpuDraws;return true;
            }
            if(route==LumaCasterDrawRoute::VertexOverride){
                std::vector<GiGpuVertexCasterRange> next;
                if(!remaining||!appendGiGpuVertexOverrideCasters(*dev_,d,visibilityMask_,stamp_.scene,next,remaining))
                    return refuse();
                size_t used=0;
                if(!giGpuCasterTriangleCount(0,next,{},remaining,used))return refuse();
                overrides_.insert(overrides_.end(),next.begin(),next.end());
                stats_.triangles+=used;++stats_.overrideDraws;return true;
            }
            if(route==LumaCasterDrawRoute::DeformedGpu){
                std::vector<RtDeformCasterPrimitive> captured;
                if(!remaining||!appendRtDeformCasterPrimitives(*dev_,d,modelLodEnabled_,
                              visibilityMask_,stamp_.scene,stamp_.revision,captured,remaining))return refuse();
                if(captured.size()>kGiGpuDeformedCasterMaxBatches-deformed_.size())return refuse();
                std::vector<GiGpuDeformedCasterBatch> next;next.reserve(captured.size());
                size_t vertices=stats_.posedVertices;
                for(const auto& p:captured){
                    auto batch=p.deformedCasterBatch(*deform_);
                    if(!batch.current(*dev_,stamp_.scene,stamp_.revision)||
                       batch.vertexCount()>kGiGpuDeformedCasterMaxVertices-vertices)return refuse();
                    vertices+=batch.vertexCount();next.push_back(std::move(batch));
                }
                size_t used=0;
                if(!giGpuCasterTriangleCount(0,{},{},remaining,used,next))return refuse();
                deformed_.insert(deformed_.end(),std::make_move_iterator(next.begin()),
                                 std::make_move_iterator(next.end()));
                stats_.triangles+=used;stats_.posedVertices=vertices;++stats_.deformedDraws;return true;
            }
            return refuse();
        }catch(const std::exception&){return refuse();}
    }
    // Explicit, disjoint owner adapter for WorldScene, exact portable STRATA
    // or other retained geometry. A tagged fallback tile remains tagged for
    // the later mask. No geometry is regenerated here.
    bool appendCpuOwner(const GeometryClipmapLumaSceneCasters& source){
        if(sealed_)return false;
        if(capturing_||!current(stamp_.scene,stamp_.revision)||!source.complete||!sameOrigin(source.origin)||
           source.triangles.size()>limit_-stats_.triangles)return refuse();
        try{
            for(const auto& c:source.triangles)if(!giGpuCasterTriangleFinite(c.triangle))return refuse();
            cpu_.insert(cpu_.end(),source.triangles.begin(),source.triangles.end());
            if(alphaEnabled_)alphaCoverage_.resize(cpu_.size()); // strict opaque/already clipped owner
            stats_.triangles+=source.triangles.size();stats_.externalCpuTriangles+=source.triangles.size();
            return true;
        }catch(const std::exception&){return refuse();}
    }
    // Explicit complete STRATA frontier owner, not a main-camera selection.
    // Charged conservatively for all reserved triangles; copies cannot enter
    // twice. Adapter and source leases remain borrowed through submission.
    bool appendClusterOwner(std::span<const GiGpuClusterCasterBatch> source){
        if(sealed_)return false;
        if(capturing_||!current(stamp_.scene,stamp_.revision)||
           source.size()>kGiGpuClusterCasterMaxBatches-clusters_.size())return refuse();
        try{
            auto next=clusters_;size_t added=0;
            for(const auto& c:source){
                if(!c.current(*dev_,stamp_.scene,stamp_.revision)||
                   c.reservedTriangles()>limit_-stats_.triangles-added)return refuse();
                for(const auto& old:next)if(c.aliasesSelection(old))return refuse();
                added+=c.reservedTriangles();next.push_back(c);
            }
            clusters_.swap(next);stats_.triangles+=added;stats_.externalClusterBatches+=source.size();return true;
        }catch(const std::exception&){return refuse();}
    }
    // Wrap an actual disjoint owner once. Existing taps are chained/restored;
    // on unsupported packets, still submit all ordinary raster draws.
    template<class Submit>
    bool captureModelDraws(Renderer3D& renderer,Submit&& submit){
        if(sealed_||capturing_||!current(stamp_.scene,stamp_.revision)||!policyMatches(renderer)){
            if(!sealed_)refuse();
            std::forward<Submit>(submit)();return false;
        }
        Renderer3D::ModelPacketTap previous;
        try{
            previous=renderer.exchangeModelPacketTap([&](const ModelDraw& d){
                if(previous)previous(d);
                if(!failed_){
                    if(!policyMatches(renderer))refuse();
                    else appendDraw(d);
                }
            });
        }catch(const std::exception&){
            refuse();std::forward<Submit>(submit)();return false;
        }
        capturing_=true;captureRenderer_=&renderer;
        struct Restore{
            LumaMixedCasterRoster& self;Renderer3D& renderer;Renderer3D::ModelPacketTap& previous;
            ~Restore(){renderer.exchangeModelPacketTap(std::move(previous));self.capturing_=false;self.captureRenderer_=nullptr;}
        } restore{*this,renderer,previous};
        try{std::forward<Submit>(submit)();}
        catch(...){refuse();throw;}
        if(!policyMatches(renderer)||!current(stamp_.scene,stamp_.revision))return refuse();
        return true;
    }
    // Name the actual ModelDraw owner BEFORE installing the tap. A refused
    // owner still submits the ordinary raster exactly once.
    template<class Submit>
    bool captureNamedModelDraws(const void* owner,Renderer3D& renderer,
            GeometryClipmapRenderOriginCm origin,Submit&& submit){
        if(!beginDisjointOwner(owner,renderer,origin)){
            std::forward<Submit>(submit)();return false;
        }
        return captureModelDraws(renderer,std::forward<Submit>(submit));
    }
    // Host explicitly certifies ALL remaining owners (terrain handled by
    // mask route, other disjoint sources included or known non-casters).
    // No implicit production switch or inference of completeness.
    bool seal(bool hostComplete){
        if(sealed_)return hostComplete&&current(stamp_.scene,stamp_.revision)&&maskedCpuOwnerCurrent()&&hostOwnersCurrent();
        if(capturing_||!hostComplete||!current(stamp_.scene,stamp_.revision)||!maskedCpuOwnerCurrent()||!hostOwnersCurrent())return refuse();
        try{
            size_t used=0;
            if(!giGpuCasterTriangleCount(cpu_.size(),overrides_,clusters_,limit_,used,deformed_)||
               used!=stats_.triangles||!giGpuMixedCasterSourcesCurrent(*dev_,{},overrides_,clusters_,deformed_,
                                                                     stamp_.scene,stamp_.revision))return refuse();
            sealed_=true;return true;
        }catch(const std::exception&){return refuse();}
    }
private:
    friend struct GeometryClipmapLumaPublicationRequest;
    GeometryClipmapLumaSceneCasters publicationCpu()const noexcept{
        return {cpu_,origin_,sealed()&&current(stamp_.scene,stamp_.revision)};
    }
    bool refuse()noexcept{failed_=true;return false;}
    const gfx::Device* dev_;
    GeometryClipmapRenderOriginCm origin_{};
    GiGpuCasterFrameStamp stamp_{};
    uint32_t visibilityMask_=0;bool modelLodEnabled_=false;
    size_t limit_=0;RtDeform* deform_=nullptr;
    bool failed_=false,sealed_=false,capturing_=false,alphaEnabled_=false;
    LumaMixedCasterRosterStats stats_{};
    LumaCasterInspectionBudget inspection_{};
    std::vector<const void*> owners_; // borrowed identity only, never dereferenced
    GeometryClipmapLumaCasterSource maskedCpuSource_;
    std::function<bool()> maskedCpuCurrent_;
    std::function<bool()> hostCurrent_;
    const Renderer3D* captureRenderer_=nullptr;
    const Renderer3D* canopyProofRenderer_=nullptr; // borrowed through checked publication
    const Renderer3D* reliefProofRenderer_=nullptr; // same view policy, not raster displacement proof
    std::vector<CheckedNearestCutout> nearestCutoutReceipts_; // actual retained alpha image generations
    std::vector<CheckedPackedWindRig> packedWindReceipts_; // bounded unique uploaded table/atlas generations
    detail::CheckedAlphaDrawSidecars alphaSource_;
    std::vector<GiCpuAlphaTriangle> alphaCoverage_;
    std::vector<GeometryClipmapLumaSceneCaster> cpu_;
    std::vector<GiGpuVertexCasterRange> overrides_;
    std::vector<GiGpuClusterCasterBatch> clusters_;
    std::vector<GiGpuDeformedCasterBatch> deformed_;
};
} // namespace aiverse::render

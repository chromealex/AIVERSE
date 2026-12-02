// Explicit CPU reference capture of actual retained ModelDraw packets.
// No access to raw BVH geometry: only the alpha-aware snapshot is exposed.
// Existing native Luma roster and GPU consumers remain strict/unchanged.
#pragma once
#include "engine/render/LumaModelDrawCasterSource.h"

namespace aiverse::render {
class LumaCpuAlphaDrawCapture {
public:
    explicit LumaCpuAlphaDrawCapture(const gfx::Device& dev,bool lodEnabled,uint32_t visibilityMask,
            size_t triangleLimit=GiGpuBvh::kMaxPagedTriangles,size_t inspectionLimit=kLumaCasterMaxInspectionWork)
        :dev_(&dev),frame_(dev.frameSerial()),fence_(dev.gpuSubmissionFence()),lodEnabled_(lodEnabled),
         mask_(visibilityMask),limit_(triangleLimit),work_(std::min(inspectionLimit,kLumaCasterMaxInspectionWork)){
        source_.device=&dev;
        if(limit_>GiGpuBvh::kMaxPagedTriangles)failed_=true;
    }
    LumaCpuAlphaDrawCapture(const LumaCpuAlphaDrawCapture&)=delete;
    LumaCpuAlphaDrawCapture& operator=(const LumaCpuAlphaDrawCapture&)=delete;
    size_t triangleCount()const noexcept{return triangles_.size();}
    size_t alphaBytes()const noexcept{return source_.bytes;}
    size_t inspectionWork()const noexcept{return work_.used();}
    bool enableMacroVisibility(){
        if(!current()||capturing_||work_.used()||source_.macroVisibility)return refuse();
        source_.macroVisibility=true;return true;
    }
    bool enableMacroReliefVisibility(){
        if(!current()||capturing_||work_.used()||source_.reliefVisibility)return refuse();
        source_.macroVisibility=true;source_.reliefVisibility=true;return true;
    }
    size_t reliefTriangleCount()const noexcept{return source_.reliefTriangles;}
    // Direct diagnostic packets are allowed without wind graph proof.
    // Host keeps models/device alive and freezes submitted state until seal.
    bool appendDraw(const ModelDraw& d){
        if(!current()||!work_.add(1))return refuse();
        const auto* m=d.model;
        if(!m||!m->vb.valid()||m->nodes.empty()||!(d.layers&mask_)||
           (d.flags&kDrawNoCastShadow)||(d.flags&kDrawTransparent))return true;
        try{
            if(d.rayTracingModel||d.tint.w!=1.f||m->nodes.size()>65536||m->meshes.size()>65536||
               m->order.size()>m->nodes.size()||!work_.add(m->nodes.size())||
               !work_.add(m->meshes.size())||!work_.add(m->order.size())||
               !work_.add(d.materials?d.materials->size():m->materials.size()))return refuse();
            for(const auto& mesh:m->meshes)if(!work_.add(mesh.primitives.size()))return refuse();
            std::vector<uint8_t> seen(m->nodes.size());
            for(int n:m->order){
                if(n<0||size_t(n)>=seen.size()||seen[size_t(n)])return refuse();
                seen[size_t(n)]=1;
            }
            for(size_t n=0;n<m->nodes.size();++n){
                const auto mesh=m->nodes[n].mesh;
                if(mesh<0)continue;
                if(!seen[n]||size_t(mesh)>=m->meshes.size()||!work_.add(m->meshes[size_t(mesh)].primitives.size()))return refuse();
                if(d.hostSelectedRigidLod){
                    const int selected=forcedModelLod(mesh,m->meshes[size_t(mesh)].lods,d.lodLevel).mesh;
                    if(selected<0||size_t(selected)>=m->meshes.size()||
                       !work_.add(m->meshes[size_t(selected)].primitives.size()))return refuse();
                }
            }
            if(!work_.add(models_.size())||!work_.add(packed_.size())||
               !work_.add(source_.receipts.size())||!work_.add(source_.images.size())||
               !work_.add(source_.grainReceipts.size())||!work_.add(source_.reliefReceipts.size()))return refuse();
            bool known=false;
            for(const auto& old:models_)if(old.model==m){if(!old.current())return refuse();known=true;break;}
            if(!known&&models_.size()>=GiGpuBvh::kMaxPagedTriangles)return refuse();
            detail::CheckedAlphaDrawSidecars next=source_;
            auto packed=packed_;
            std::vector<GeometryClipmapLumaSceneCaster> staged;
            const bool canopy=renderer_&&renderer_->checkedTextureFreeVertexMotionAvailable();
            const auto* packedDevice=canopy&&renderer_->checkedPackedWindRigAvailable()?dev_:nullptr;
            if(!detail::appendLumaModelDrawCastersImpl(d,lodEnabled_,mask_,staged,limit_-triangles_.size(),
                    true,canopy,packedDevice,&packed,nullptr,nullptr,&work_,&next)||
               staged.size()!=next.coverage.size()||!current()||
               (renderer_&&next.reliefTriangles&&!renderer_->checkedMacroReliefVisibilityAvailable()))return refuse();
            // Reserve every destination before exposing any prefix.
            reserveBounded(triangles_,triangles_.size()+staged.size(),limit_);
            reserveBounded(coverage_,coverage_.size()+staged.size(),limit_);
            if(!known)models_.push_back({m,m->geometryRevision,m->materialRevision,m->vb,m->ib});
            for(const auto& c:staged)triangles_.push_back(c.triangle);
            coverage_.insert(coverage_.end(),next.coverage.begin(),next.coverage.end());
            next.coverage.clear();
            source_=std::move(next);packed_=std::move(packed);
            if(canopy)usedCanopy_=true;
            return true;
        }catch(...){return refuse();}
    }
    // Observe the existing real renderer packet tap, never redraw or
    // independently select LOD. The host certifies disjoint owner coverage.
    template<class Submit>
    bool captureModelDraws(Renderer3D& renderer,Submit&& submit){
        if(!current()||capturing_||(renderer_&&renderer_!=&renderer)||
           !renderer.modelPacketDeviceMatches(*dev_)||renderer.visibilityMask()!=mask_||
           renderer.modelLodEnabled()!=lodEnabled_){
            refuse();std::forward<Submit>(submit)();return false;
        }
        Renderer3D::ModelPacketTap previous;
        try{
            previous=renderer.exchangeModelPacketTap([&](const ModelDraw& d){
                if(previous)previous(d);
                if(!failed_)appendDraw(d);
            });
        }catch(...){refuse();std::forward<Submit>(submit)();return false;}
        renderer_=&renderer;capturing_=true;
        struct Restore {
            LumaCpuAlphaDrawCapture& self;Renderer3D& renderer;Renderer3D::ModelPacketTap& previous;
            ~Restore(){renderer.exchangeModelPacketTap(std::move(previous));self.capturing_=false;}
        } restore{*this,renderer,previous};
        try{std::forward<Submit>(submit)();}
        catch(...){refuse();throw;}
        if(!current())return refuse();
        return true;
    }
    // Proof is supplied by the actual scene owner (completeness, lifetime,
    // transforms and per-instance overrides). Validate before AND after BVH
    // construction. Returned snapshot is immutable and independent of Model.
    std::optional<GiCpuAlphaVisibility> seal(const std::function<bool()>& hostCurrent){
        if(capturing_||!hostCurrent||!current()){refuse();return {};}
        try{
            if(!hostCurrent()||!sourcesCurrent()){refuse();return {};}
            auto snapshot=GiCpuAlphaVisibility::buildShared(std::move(triangles_),std::move(coverage_),source_.images,
                                                            source_.reliefSources());
            if(!snapshot||!hostCurrent()||!sourcesCurrent()){refuse();return {};}
            sealed_=true;
            return snapshot;
        }catch(...){refuse();return {};}
    }
private:
    // Avoid quadratic reallocation/copying for a long sequence of small
    // retained instance packets. All allocation stays below the declared cap.
    template<class T>
    static void reserveBounded(std::vector<T>& dst,size_t needed,size_t limit){
        if(needed<=dst.capacity())return;
        dst.reserve(std::min(limit,std::max(needed,std::max(size_t(8),dst.capacity()*2u))));
    }
    struct ModelReceipt {
        const Model* model;uint64_t geometry,material;gfx::BufferHandle vb,ib;
        bool current()const noexcept{return model&&model->geometryRevision==geometry&&model->materialRevision==material&&
            model->vb==vb&&model->ib==ib;}
    };
    bool current()const noexcept {
        return !failed_&&!sealed_&&dev_->gpuHealthy()&&dev_->frameSerial()==frame_&&dev_->gpuSubmissionFence()==fence_&&
               (!renderer_||(renderer_->modelPacketDeviceMatches(*dev_)&&renderer_->visibilityMask()==mask_&&
                            renderer_->modelLodEnabled()==lodEnabled_));
    }
    bool sourcesCurrent()const noexcept {
        return current()&&(!usedCanopy_||(renderer_&&renderer_->checkedTextureFreeVertexMotionAvailable()))&&
            (packed_.empty()||(renderer_&&renderer_->checkedPackedWindRigAvailable()))&&
            std::all_of(models_.begin(),models_.end(),[](const auto& m){return m.current();})&&
            std::all_of(source_.receipts.begin(),source_.receipts.end(),[&](const auto& r){return r.current(*dev_);})&&
            std::all_of(source_.grainReceipts.begin(),source_.grainReceipts.end(),[&](const auto& r){return r.current(*dev_);})&&
            source_.reliefCurrent()&&(!source_.reliefTriangles||!renderer_||renderer_->checkedMacroReliefVisibilityAvailable())&&
            std::all_of(packed_.begin(),packed_.end(),[&](const auto& r){return r.current(*dev_);});
    }
    bool refuse()noexcept{failed_=true;return false;}
    const gfx::Device* dev_;
    uint64_t frame_,fence_;
    bool lodEnabled_;uint32_t mask_;size_t limit_;
    LumaCasterInspectionBudget work_;
    bool failed_=false,sealed_=false,capturing_=false,usedCanopy_=false;
    const Renderer3D* renderer_=nullptr;
    detail::CheckedAlphaDrawSidecars source_;
    std::vector<ModelReceipt> models_;
    std::vector<CheckedPackedWindRig> packed_;
    std::vector<GiGpuBvhTri> triangles_;
    std::vector<GiCpuAlphaTriangle> coverage_;
};
} // namespace aiverse::render

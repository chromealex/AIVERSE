// Capture current ModelDraw deformation inputs before camera culling.
// Reuse RtDeform, not another animation kernel or mesh owner. Explicit
// checked candidate only; the host freezes the real sources for submission.
#pragma once
#include "RtDeformVisibilityValidation.h"
#include "GiGpuDeformedCasterBatch.h"
#include "GiGpuCasterRefitMetal.h"
#include <array>
#include <cmath>
#include <limits>
#include <iterator>

namespace aiverse::render {
class RtDeformCasterPrimitive {
public:
    bool valid()const noexcept{return device_&&captureIdentity_&&stamp_.valid()&&job_.model&&index_.valid()&&indexCount_!=0;}
    uint32_t triangleCount()const noexcept{return indexCount_/3;}
    uint32_t mode()const noexcept{return job_.mode;}
    GiGpuDeformedCasterBatch deformedCasterBatch(RtDeform& deform)const;
    bool current(const gfx::Device& dev,uint64_t scene,uint64_t revision)const{
        if(!valid()||device_!=&dev||!stamp_.matches(dev.frameSerial(),dev.gpuSubmissionFence(),scene,revision))return false;
        const auto& m=*job_.model;
        if(m.geometryRevision!=geometryRevision_||m.materialRevision!=materialRevision_||
           m.vb!=originalVb_||m.ib!=index_||m.geometryPoolPage||m.gpuBaseVertex||m.gpuFirstIndex||
           node_>=m.nodes.size())return false;
        const auto mesh=m.nodes[node_].mesh;
        if(mesh<0||size_t(mesh)>=m.meshes.size()||primitive_>=m.meshes[size_t(mesh)].primitives.size())return false;
        const auto& p=m.meshes[size_t(mesh)].primitives[primitive_];
        if(p.firstIndex!=firstIndex_||p.indexCount!=indexCount_||
           p.firstVertex!=job_.firstVertex||p.vertexCount!=job_.vertexCount||
           ((job_.mode&kRtDeformMorph)&&m.morphTex!=job_.morphTex)||
           ((job_.mode&kRtDeformBaked)&&m.baked.tex!=job_.bakedTex))return false;
        if(customStream_&&!modelVertexOverrideGpuReady(dev,m,job_.source,job_.bufferVertices))return false;
        if(!customStream_&&job_.source!=originalVb_)return false;
        return (dev.info().backend!=gfx::Backend::Vulkan||dev.computeIndexStreamReadable(index_))&&
               validateRtDeformVisibilityJob(dev,job_,params_,paletteCount_)&&
               rtDeformVisibilityBufferFits(dev,index_,(uint64_t(firstIndex_)+indexCount_)*sizeof(uint32_t));
    }
    bool encodeGpu(gfx::Device& dev,RtDeform& deform,gfx::ComputeHandle expand,
        uint64_t scene,uint64_t revision,gfx::BufferHandle triangles,gfx::BufferHandle status,
        uint32_t firstTriangle,uint32_t totalTriangles)const {
        if(!rtDeformVisibilityBackendSupported(dev)||!dev.gpuHealthy()||!dev.canUpdateSharedBuffers()||
           !current(dev,scene,revision)||!deform.visibilityCompatible(dev)||!expand.valid()||triangles==status||
           deform.visibilityUsesBuffer(index_)||deform.visibilityUsesBuffer(originalVb_)||
           deform.visibilityUsesBuffer(job_.source)||
           triangles==index_||triangles==originalVb_||triangles==job_.source||
           status==index_||status==originalVb_||status==job_.source||
           !totalTriangles||totalTriangles>GiGpuBvh::kMaxPagedTriangles||
           firstTriangle>totalTriangles||triangleCount()>totalTriangles-firstTriangle||
           !rtDeformVisibilityBufferFits(dev,triangles,uint64_t(totalTriangles)*sizeof(GiGpuBvhTri))||
           !rtDeformVisibilityBufferFits(dev,status,sizeof(uint32_t)))return false;
        // Immediately consume the one pose scratch before another primitive
        // (which may overlap its model-relative vertex span) overwrites it.
        const auto pose=deform.dispatchVisibilityPose(dev,job_,params_,paletteCount_,status,triangles);
        if(!pose.valid()||pose==index_)return false;
        GiGpuCasterExpandUniforms u;u.world=world_;
        u.range={firstIndex_,triangleCount(),firstTriangle,job_.bufferVertices};
        u.span={job_.firstVertex,job_.vertexCount,0,0};
        if(!dev.beginCompute(expand))return false;
        dev.setComputeBuffer(0,triangles);dev.setComputeBuffer(1,pose);
        if(dev.info().backend==gfx::Backend::Vulkan){
            if(!dev.bindComputeGeometryRead(2,index_)){dev.endCompute();return false;}
        }else dev.setComputeBuffer(2,index_);
        dev.setComputeBuffer(3,status);
        dev.setComputeUniforms(&u,sizeof(u));
        const bool ok=dev.dispatchChecked(triangleCount());dev.endCompute();
        return ok&&dev.gpuHealthy();
    }
    bool encodeMetal(gfx::Device& dev,RtDeform& deform,gfx::ComputeHandle expand,
        uint64_t scene,uint64_t revision,gfx::BufferHandle triangles,gfx::BufferHandle status,
        uint32_t firstTriangle,uint32_t totalTriangles)const{
        return dev.info().backend==gfx::Backend::Metal&&encodeGpu(dev,deform,expand,scene,revision,
                                                               triangles,status,firstTriangle,totalTriangles);
    }
private:
    friend bool appendRtDeformCasterPrimitives(const gfx::Device&,const ModelDraw&,bool,
        uint32_t,uint64_t,uint64_t,std::vector<RtDeformCasterPrimitive>&,size_t);
    const gfx::Device* device_=nullptr;
    bool customStream_=false;
    std::shared_ptr<const uint8_t> captureIdentity_;
    RtDeformJob job_{};
    std::vector<float> params_;
    GiGpuCasterFrameStamp stamp_{};
    gfx::BufferHandle originalVb_{},index_{};
    uint64_t geometryRevision_=0,materialRevision_=0;
    uint32_t node_=0,primitive_=0,firstIndex_=0,indexCount_=0,paletteCount_=0;
    mat4 world_{};
};

// Capture the immutable input snapshot, but borrow the one explicit checked
// RtDeform owner. The host retains both real source and owner through the
// submission and uses visibilityReleaseReady before releasing it.
inline GiGpuDeformedCasterBatch RtDeformCasterPrimitive::deformedCasterBatch(RtDeform& deform)const{
    if(!valid()||deform.purpose()!=RtDeformPurpose::CheckedVisibility)return {};
    try{
        const auto snapshot=std::make_shared<const RtDeformCasterPrimitive>(*this);
        GiGpuDeformedCasterBatch batch;
        batch.stamp_=stamp_;batch.captureIdentity_=captureIdentity_;
        batch.ownerIdentity_=&deform;batch.triangles_=triangleCount();batch.vertices_=job_.vertexCount;
        batch.sources_={originalVb_,job_.source,index_};
        batch.current_=[snapshot,&deform](const gfx::Device& dev,uint64_t scene,uint64_t revision){
            return deform.visibilityCompatible(dev)&&snapshot->current(dev,scene,revision);
        };
        batch.ownerUses_=[&deform](gfx::BufferHandle h){return deform.visibilityUsesBuffer(h);};
        batch.encode_=[snapshot,&deform](gfx::Device& dev,gfx::ComputeHandle expand,
                uint64_t scene,uint64_t revision,gfx::BufferHandle triangles,gfx::BufferHandle status,
                uint32_t first,uint32_t total){
            return snapshot->encodeGpu(dev,deform,expand,scene,revision,triangles,status,first,total);
        };
        return batch;
    }catch(const std::exception&){return {};}
}

// Same bakedRow helper and model-space joint matrices used by raster.
// Validate time/clip spans before bakedRow's float-to-int conversion.
inline bool rtDeformCasterBakedSample(const Model& m,const BakedSample& b,float& a,float& z,float& mix){
    if(!m.baked.tex.valid()||m.baked.rows<=0||m.baked.joints<=0||
       !std::isfinite(m.baked.fps)||m.baked.fps<=0||!std::isfinite(b.mix))return false;
    const auto row=[&](int clip,float time,bool loop,float& out){
        if(!std::isfinite(time))return false;
        if(clip<0||size_t(clip)>=m.baked.clips.size()){out=0;return true;}
        const auto& c=m.baked.clips[size_t(clip)];
        const float frame=time*m.baked.fps+.5f;
        if(!std::isfinite(frame)||double(frame)<std::numeric_limits<int>::min()||
           double(frame)>std::numeric_limits<int>::max()||c.firstRow<0||c.frames<=0||
           int64_t(c.firstRow)+c.frames>m.baked.rows)return false;
        const int r=bakedRow(m,clip,time,loop);
        if(r<0||r>=m.baked.rows||r>8388607)return false;
        out=float(r);return true;
    };
    mix=std::clamp(b.mix,0.f,1.f);
    return row(b.clipA,b.timeA,b.loopA,a)&&row(b.clipB,b.timeB,b.loopB,z);
}

inline bool appendRtDeformCasterPrimitives(const gfx::Device& dev,const ModelDraw& d,
        bool modelLodEnabled,uint32_t visibilityMask,uint64_t scene,uint64_t revision,
        std::vector<RtDeformCasterPrimitive>& out,size_t limit){
    const GiGpuCasterFrameStamp stamp{dev.frameSerial(),dev.gpuSubmissionFence(),scene,revision};
    if(!stamp.valid()||!rtDeformVisibilityBackendSupported(dev)||!dev.gpuHealthy()||
       !dev.supportsCompute()||!limit||limit>GiGpuBvh::kMaxPagedTriangles||out.size()>limit)return false;
    const auto* m=d.model;
    if(!m||!(d.layers&visibilityMask)||(d.flags&kDrawNoCastShadow)||(d.flags&kDrawTransparent))return true;
    constexpr uint32_t flags=kDrawUnlit|kDrawNoReceiveShadow|kDrawKeepShadow;
    if((d.flags&~flags)||!std::isfinite(d.tint.w)||d.tint.w<.99f||d.dissolve!=0||
       d.staticCache||d.useVertexParameters||d.variant>=0||d.nodeMaterial||d.nodeMask||
       d.rayTracingModel||d.gpuIndexed.valid()||!d.gpuIndexedPrimitives.empty()||!d.gpuShadowPrimitives.empty()||
       d.lodLevel>0||m->geometry||m->geometryPoolPage||m->gpuBaseVertex||m->gpuFirstIndex||
       !m->materialTechniques.bySource.empty()||m->bspVisibility||!m->vb.valid()||!m->ib.valid()||
       m->vb==m->ib||m->nodes.empty()||m->nodes.size()>65536||m->bindWorld.size()!=m->nodes.size()||
       (d.nodeWorld&&d.nodeWorld->size()!=m->nodes.size())||(d.pose&&d.pose->size()!=m->nodes.size())||
       (d.materials&&d.materials->size()<m->materials.size())||!modelCpuFiniteAffine(d.world))return false;
    const auto overrideStatus=modelVertexOverrideStatus(*m,d.vertexOverride,d.vertexOverrideCount);
    const bool custom=overrideStatus==ModelVertexOverrideStatus::Ready;
    if(!custom&&overrideStatus!=ModelVertexOverrideStatus::Disabled)return false;
    // Exactly the same checked dedicated stream that Renderer3D admits.
    // Baked + override remains a raster exclusion on both backends.
    if(custom&&(d.baked||!modelVertexOverrideGpuReady(dev,*m,d.vertexOverride,d.vertexOverrideCount)))return false;
    if(d.baked&&!m->baked.tex.valid())return false;
    const auto source=custom?d.vertexOverride:m->vb;
    gfx::BufferInfo sourceInfo{};
    if(!dev.bufferInfo(source,sourceInfo)||sourceInfo.logicalBytes%sizeof(ModelVertex))return false;
    const size_t vertices=custom?size_t(d.vertexOverrideCount):sourceInfo.logicalBytes/sizeof(ModelVertex);
    if(!vertices||vertices>kRtDeformVisibilityMaxVertices||
       vertices>sourceInfo.logicalBytes/sizeof(ModelVertex))return false;
    size_t used=0,posedVertices=0;
    if(out.size()>kGiGpuDeformedCasterMaxBatches)return false;
    for(const auto& old:out){
        if(!old.current(dev,scene,revision)||old.triangleCount()>limit-used||
           old.job_.vertexCount>kGiGpuDeformedCasterMaxVertices-posedVertices)return false;
        used+=old.triangleCount();posedVertices+=old.job_.vertexCount;
    }
    const auto& world=d.nodeWorld?*d.nodeWorld:m->bindWorld;
    const auto& mats=d.materials?*d.materials:m->materials;
    try{
        std::vector<RtDeformCasterPrimitive> staged;
        for(size_t n=0;n<m->nodes.size();++n){
            const auto& node=m->nodes[n];
            if(node.mesh<0)continue;
            if(size_t(node.mesh)>=m->meshes.size())return false;
            const auto& mesh=m->meshes[size_t(node.mesh)];
            // Do not infer the final LOD from a pre-cull draw packet.
            if(!mesh.lods.empty()&&(modelLodEnabled||d.lodLevel!=0))return false;
            for(size_t i=0;i<mesh.primitives.size();++i){
                const auto& p=mesh.primitives[i];
                if(!p.indexCount||(d.primitiveMaterialFilter>=0&&p.material!=d.primitiveMaterialFilter))continue;
                if(d.materialMask&&(p.material<0||size_t(p.material)>=d.materialMask->size()||
                    !(*d.materialMask)[size_t(p.material)]))continue;
                if(p.material<0||size_t(p.material)>=mats.size())return false;
                const auto& mat=mats[size_t(p.material)];
                if(!mat.castShadow)continue;
                if(mat.alpha!=AlphaMode::Opaque||mat.transparent||mat.shaderGraph||
                   macro::analyticSurfaceEnabled(mat.macro)||macro::heightReliefProfileEnabled(mat.macro)||
                   p.indexCount%3||p.indexCount/3>limit-used||!p.vertexCount||
                   uint64_t(p.firstVertex)+p.vertexCount>vertices||
                   uint64_t(p.firstIndex)+p.indexCount>UINT32_MAX||i>UINT32_MAX||
                   p.morphTargets<0||p.morphTargets>kMaxMorphTargets||
                   p.morphAliasMesh>=0||p.morphAliasPrimitive>=0||
                   p.vertexCount>kGiGpuDeformedCasterMaxVertices-posedVertices||
                   out.size()+staged.size()>=kGiGpuDeformedCasterMaxBatches)return false;
                RtDeformCasterPrimitive c;c.device_=&dev;c.customStream_=custom;
                c.captureIdentity_=std::make_shared<const uint8_t>(0);
                c.stamp_=stamp;c.originalVb_=m->vb;c.index_=m->ib;
                c.geometryRevision_=m->geometryRevision;c.materialRevision_=m->materialRevision;
                c.node_=uint32_t(n);c.primitive_=uint32_t(i);c.firstIndex_=p.firstIndex;c.indexCount_=p.indexCount;
                auto& j=c.job_;j.model=m;j.source=source;j.bufferVertices=uint32_t(vertices);
                j.firstVertex=p.firstVertex;j.vertexCount=p.vertexCount;
                const bool skinned=node.skin>=0&&!p.jointPalette.empty();
                if(!p.jointPalette.empty()&&!skinned)return false;
                c.world_=skinned?d.world:d.world*world[n];
                if(!modelCpuFiniteAffine(c.world_))return false;
                if(skinned){
                    if(size_t(node.skin)>=m->skins.size()||p.jointPalette.size()>kMaxPaletteJoints)return false;
                    const auto& skin=m->skins[size_t(node.skin)];
                    if(skin.joints.size()!=skin.inverseBind.size())return false;
                    c.paletteCount_=uint32_t(p.jointPalette.size());
                    if(d.baked&&node.skin==m->baked.skin){
                        if(!rtDeformCasterBakedSample(*m,*d.baked,j.bakedRowA,j.bakedRowB,j.bakedMix))return false;
                        j.mode|=kRtDeformBaked;j.bakedTex=m->baked.tex;
                        c.params_.resize((c.paletteCount_+3u)&~3u,0.f);
                        for(size_t k=0;k<p.jointPalette.size();++k){
                            if(p.jointPalette[k]>=skin.joints.size()||p.jointPalette[k]>=m->baked.joints)return false;
                            c.params_[k]=float(p.jointPalette[k]);
                        }
                    }else{
                        j.mode|=kRtDeformSkin;
                        c.params_.resize(size_t(c.paletteCount_)*12);
                        for(size_t k=0;k<p.jointPalette.size();++k){
                            const auto joint=p.jointPalette[k];
                            if(joint>=skin.joints.size())return false;
                            const int nodeId=skin.joints[joint];
                            if(nodeId<0||size_t(nodeId)>=world.size()||
                               !modelCpuFiniteAffine(world[size_t(nodeId)])||
                               !modelCpuFiniteAffine(skin.inverseBind[joint]))return false;
                            const auto matrix=modelSkinJointMatrix(skin,joint,world);
                            if(!modelCpuFiniteAffine(matrix))return false;
                            for(int r=0;r<3;++r)for(int col=0;col<4;++col)
                                c.params_[k*12+size_t(r)*4+size_t(col)]=matrix.at(r,col);
                        }
                    }
                }
                // VIVID override is already morphed. Raster still applies skin.
                if(!custom&&p.morphTargets>0){
                    const float* weights=d.pose?(*d.pose)[n].w:node.weights;
                    std::array<float,128> sparse{};
                    uint32_t active=0;
                    for(int target=0;target<p.morphTargets;++target){
                        const float w=weights[target];
                        if(!std::isfinite(w))return false;
                        if(w!=0.f){sparse[active]=w;sparse[64+active]=float(target);++active;}
                    }
                    if(active){
                        if(!m->morphTex.valid()||m->morphTexWidth<=0)return false;
                        j.mode|=kRtDeformMorph;j.morphParams=uint32_t(c.params_.size()/4);
                        c.params_.insert(c.params_.end(),sparse.begin(),sparse.end());
                        j.morphTex=m->morphTex;j.morphActive=active;j.morphTexel=p.morphTexel;
                        j.morphFirstVertex=p.firstVertex;j.morphVertexCount=p.vertexCount;
                        j.morphTargets=uint32_t(p.morphTargets);j.morphTexWidth=uint32_t(m->morphTexWidth);
                    }
                }
                if(!c.current(dev,scene,revision))return false;
                used+=c.triangleCount();posedVertices+=c.job_.vertexCount;staged.push_back(std::move(c));
            }
        }
        out.insert(out.end(),std::make_move_iterator(staged.begin()),std::make_move_iterator(staged.end()));
        return true;
    }catch(const std::exception&){return false;}
}
} // namespace aiverse::render

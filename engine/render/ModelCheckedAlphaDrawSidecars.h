// Internal CPU-only draw sidecars. No native packet may consume these
// alpha-blind positions without the matching coverage and image generation.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/GiCpuAlphaVisibility.h"
#include "engine/render/LumaGpuReliefPacket.h"
#include "engine/render/GpuMaterialState.h"
#include "engine/render/LumaCasterDrawRoute.h"
#include <algorithm>

namespace aiverse::render::detail {
struct CheckedAlphaImageReceipt {
    const Model* model=nullptr;
    uint64_t geometryRevision=0,materialRevision=0;
    int slot=-1;
    std::shared_ptr<const UploadedModelAlphaGeneration> generation;
    bool current(const gfx::Device& dev)const noexcept {
        if(!model||geometryRevision!=model->geometryRevision||materialRevision!=model->materialRevision||
           slot<0||size_t(slot)>=model->images.size()||!generation||!generation->texture.valid())return false;
        const auto& im=model->images[size_t(slot)];
        const auto& source=generation->image;
        if(im.uploadedAlphaVisibility!=generation||im.tex!=generation->texture||
           im.proceduralGraphImage||im.proceduralGraphRetired||im.proceduralGraphPin||
           im.compressed||im.gpuCompressed||im.gpuNormalXY||im.importedLinearRadiance||
           im.virtualFallbackMaxDimension||im.virtualAlphaMask.valid()||im.macroNormalRelief||
           source.levels.empty()||im.width<=0||im.height<=0||
           source.levels[0].width!=uint32_t(im.width)||source.levels[0].height!=uint32_t(im.height)||
           source.repeatU!=im.repeat||source.repeatV!=im.repeat||
           (im.nearest?(source.filter!=GiCpuAlphaFilter::Nearest||im.alphaCoverageMipmaps||source.levels.size()!=1):
                       (source.filter!=GiCpuAlphaFilter::Trilinear||!im.alphaCoverageMipmaps||
                        source.levels.back().width!=1||source.levels.back().height!=1)))return false;
        gfx::TextureInfo info{};
        return dev.textureInfo(im.tex,info)&&info.width==im.width&&info.height==im.height&&info.format==gfx::PixelFormat::RGBA8;
    }
};
struct CheckedAlphaMaterial {
    uint32_t image=GiCpuAlphaTriangle::Opaque;
    float baseAlpha=1.f,cutoff=.5f;
    float2 scale{1,1},offset{};
    float rotation=0.f;
    bool requiresOpaqueVertexAlpha=false;
    bool vertex(const ModelVertex& v,float2& uv)const noexcept {
        // Current colour and depth/shadow masks differ for non-opaque
        // vertex alpha. Do not silently use either as all-pass visibility.
        if(requiresOpaqueVertexAlpha&&((v.color>>24)&255u)!=255u)return false;
        const float u=v.uv.x*scale.x,w=v.uv.y*scale.y;
        const float c=std::cos(rotation),s=std::sin(rotation);
        uv={c*u+s*w+offset.x,-s*u+c*w+offset.y};
        return std::isfinite(uv.x)&&std::isfinite(uv.y)&&std::abs(uv.x)<=10000.f&&std::abs(uv.y)<=10000.f;
    }
};
struct CheckedGrainModelReceipt {
    const Model* model=nullptr;
    uint64_t geometry=0,material=0;
    gfx::BufferHandle vb{},ib{};
    int normalSlot=-1;
    gfx::TextureHandle normal{};
    Material selected{}; // actual draw-selected material, not only the common normal image
    bool current(const gfx::Device& dev)const noexcept{
        if(!model||geometry!=model->geometryRevision||material!=model->materialRevision||
           vb!=model->vb||ib!=model->ib||normalSlot<0||size_t(normalSlot)>=model->images.size()||
           !normal.valid()||model->images[size_t(normalSlot)].tex!=normal)return false;
        gfx::TextureInfo info{};return dev.textureInfo(normal,info)&&info.width>0&&info.height>0;
    }
};
struct CheckedGrainMaterial {
    macro::RayGrainProfile profile;
    float2 scale{1,1},offset{},metric{1,1};
    float rotation=0.f;
    bool vertex(const ModelVertex& v,float2& uv)const noexcept{
        const float u=v.uv.x*scale.x,w=v.uv.y*scale.y,c=std::cos(rotation),s=std::sin(rotation);
        uv={(c*u+s*w+offset.x)*metric.x,(-s*u+c*w+offset.y)*metric.y};
        return std::isfinite(uv.x)&&std::isfinite(uv.y);
    }
};
// Store the actual selected Material by value. ModelDraw override arrays
// can be temporary; the host certifies their immutable draw-time values.
// No pointer into a caller-owned material vector survives its draw tap.
struct CheckedReliefDrawSource {
    const Model* model=nullptr;
    uint64_t geometry=0;
    gfx::BufferHandle vb{},ib{};
    Material selected;
    macro::CheckedUploadedMacroRelief receipt;
    bool current(const gfx::Device& dev)const{
        return model&&geometry==model->geometryRevision&&vb==model->vb&&ib==model->ib&&
            receipt.current(dev,*model,selected);
    }
};
struct CheckedReliefMaterial {
    uint32_t source=UINT32_MAX;
    float2 scale{1,1},offset{};
    float rotation=0.f;
    bool vertex(const ModelVertex& v,float2& uv)const noexcept{
        const float u=v.uv.x*scale.x,w=v.uv.y*scale.y,c=std::cos(rotation),s=std::sin(rotation);
        uv={c*u+s*w+offset.x,-s*u+c*w+offset.y};
        return std::isfinite(uv.x)&&std::isfinite(uv.y);
    }
};
struct CheckedAlphaDrawSidecars {
    const gfx::Device* device=nullptr;
    std::vector<CheckedAlphaImageReceipt> receipts;
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images;
    std::vector<GiCpuAlphaTriangle> coverage; // only the current staged draw
    size_t bytes=0,grainTriangles=0;
    bool macroVisibility=false;
    std::vector<CheckedGrainModelReceipt> grainReceipts;
    bool reliefVisibility=false;
    size_t reliefTriangles=0,reliefBytes=0,heightBytes=0;
    std::vector<CheckedReliefDrawSource> reliefReceipts;
    bool reliefCurrent()const noexcept{
        try{
            return reliefReceipts.empty()||(device&&
                std::all_of(reliefReceipts.begin(),reliefReceipts.end(),
                    [&](const auto& source){return source.current(*device);}));
        }catch(...){return false;}
    }
    std::vector<macro::RayReliefSource> reliefSources()const{
        std::vector<macro::RayReliefSource> out;out.reserve(reliefReceipts.size());
        for(const auto& r:reliefReceipts)out.push_back(r.receipt.source);
        return out;
    }
    // Borrow these only during synchronous native publication from this
    // sealed owner. The packet builder rechecks every live receipt.
    std::vector<LumaGpuReliefBinding> reliefBindings()const{
        std::vector<LumaGpuReliefBinding> out;out.reserve(reliefReceipts.size());
        for(const auto& r:reliefReceipts)out.push_back({r.model,&r.selected,&r.receipt});
        return out;
    }
    std::optional<CheckedReliefMaterial> reliefMaterial(const Model& model,const Material& mat,
            LumaCasterInspectionBudget& work){
        if(!reliefVisibility||!macroVisibility||!device||!macro::heightReliefMaterialEnabled(mat)||
           mat.alpha!=AlphaMode::Opaque||mat.transparent||mat.coverageFringe||mat.doubleSided||
           mat.shaderGraph||mat.shading!=ShadingModel::Pbr||mat.team!=TeamMode::None||mat.baseColor.w!=1.f||
           mat.subsurface.mode!=SubsurfaceMode::None||mat.sssStrength!=0.f||mat.thinTransmission!=0.f||
           !work.add(reliefReceipts.size()+1u))return {};
        if(const auto* base=resolveMaterialImage(model,mat,&Material::baseTex);
           base&&(base->virtualFallbackMaxDimension||runtimeGraphImage(*base)))return {};
        // Deduplicate exact source/material/chart receipts, never rerun
        // the height decoder for each triangle or each identical instance.
        size_t index=0;
        for(;index<reliefReceipts.size();++index){
            const auto& old=reliefReceipts[index];
            if(old.model!=&model)continue;
            if(!old.current(*device))return {};
            if(old.receipt.current(*device,model,mat))break;
        }
        if(index==reliefReceipts.size()){
            if(index>=GiCpuAlphaVisibility::kMaxReliefSources)return {};
            const auto* hi=resolveMaterialImageIndex(model,macro::heightReliefImageIndex(mat));
            if(!hi||!macro::uploadedMacroHeightCurrent(*device,*hi,hi->uploadedMacroHeightVisibility))return {};
            const auto& gen=*hi->uploadedMacroHeightVisibility;
            const size_t count=size_t(gen.width)*gen.height,raw=gen.channels.size();
            const size_t decoded=count*(sizeof(float)+sizeof(float3));
            if(bytes>LumaGpuReliefPacket::kMaxImageBytes||
               heightBytes>LumaGpuReliefPacket::kMaxImageBytes-bytes||
               raw>LumaGpuReliefPacket::kMaxImageBytes-bytes-heightBytes||
               decoded>GiCpuAlphaVisibility::kMaxReliefBytes-reliefBytes||
               decoded>GiCpuAlphaVisibility::kMaxAlphaBytes-bytes-reliefBytes||
               !work.add(count))return {};
            auto receipt=macro::captureUploadedMacroRelief(*device,model,mat);
            if(!receipt)return {};
            reliefReceipts.push_back({&model,model.geometryRevision,model.vb,model.ib,mat,std::move(*receipt)});
            reliefBytes+=decoded;heightBytes+=raw;
        }
        return CheckedReliefMaterial{uint32_t(index),mat.uvScale,mat.uvOffset,mat.uvRotation};
    }
    std::optional<CheckedGrainMaterial> grainMaterial(const Model& model,const Material& mat,
            LumaCasterInspectionBudget& work){
        if(!macroVisibility||!device||!macro::analyticSurfaceEnabled(mat.macro)||
           mat.macroDerivedHeightTex>=0||mat.alpha!=AlphaMode::Opaque||mat.transparent||
           mat.coverageFringe||mat.doubleSided||mat.shaderGraph||mat.shading!=ShadingModel::Pbr||
           mat.team!=TeamMode::None||mat.baseColor.w!=1.f||!std::isfinite(mat.uvRotation))return {};
        const auto* normal=resolveMaterialImage(model,mat,&Material::normalTex);
        if(!normal||normal->proceduralGraphImage||normal->proceduralGraphRetired||
           normal->proceduralGraphPin||normal->virtualFallbackMaxDimension||
           !normal->tex.valid()||normal->tex!=resolvedMaterialTexture(model,mat,&Material::normalTex))return {};
        if(const auto* base=resolveMaterialImage(model,mat,&Material::baseTex);
           base&&base->virtualFallbackMaxDimension)return {};
        CheckedGrainModelReceipt receipt{&model,model.geometryRevision,model.materialRevision,
            model.vb,model.ib,mat.normalTex,normal->tex,mat};
        if(!receipt.current(*device)||!work.add(grainReceipts.size()+1u))return {};
        bool known=false;
        for(const auto& old:grainReceipts)if(old.model==receipt.model&&old.normalSlot==receipt.normalSlot){
            if(!old.current(*device)||old.normal!=receipt.normal)return {};
            if(equivalentGpuMaterial(model,old.selected,model,mat)){known=true;break;}
        }
        if(!known){
            if(grainReceipts.size()>=GiCpuAlphaVisibility::kMaxImages)return {};
            grainReceipts.push_back(receipt);
        }
        return CheckedGrainMaterial{macro::rayGrainProfile(mat.macro),mat.uvScale,mat.uvOffset,
                                    {mat.macro.tileMetresU,mat.macro.tileMetresV},mat.uvRotation};
    }
    std::optional<CheckedAlphaMaterial> material(const Model& model,const Material& mat,
            LumaCasterInspectionBudget& work) {
        if(!device||mat.alpha!=AlphaMode::Mask||mat.transparent||mat.coverageFringe||
           mat.team!=TeamMode::None||(mat.shading!=ShadingModel::Pbr&&mat.shading!=ShadingModel::Unlit)||
           !std::isfinite(mat.alphaCutoff)||mat.alphaCutoff<=0.f||mat.alphaCutoff>1.f||
           !std::isfinite(mat.baseColor.w)||mat.baseColor.w<0.f||mat.baseColor.w>1.f||
           !std::isfinite(mat.uvRotation))return {};
        const auto* im=resolveMaterialImage(model,mat,&Material::baseTex);
        if(!im||im->tex!=resolvedMaterialTexture(model,mat,&Material::baseTex))return {};
        CheckedAlphaImageReceipt receipt{&model,model.geometryRevision,model.materialRevision,mat.baseTex,im->uploadedAlphaVisibility};
        if(!receipt.current(*device)||!work.add(receipts.size()+images.size()+receipt.generation->image.levels.size()))return {};
        bool known=false;
        for(const auto& old:receipts)if(old.model==receipt.model&&old.slot==receipt.slot){
            if(old.geometryRevision!=receipt.geometryRevision||old.materialRevision!=receipt.materialRevision||
               old.generation!=receipt.generation)return {};
            known=true;break;
        }
        if(!known){
            if(receipts.size()>=GiCpuAlphaVisibility::kMaxImages)return {};
            receipts.push_back(receipt);
        }
        const auto* source=&receipt.generation->image;
        size_t index=0;
        for(;index<images.size();++index)if(images[index].get()==source)break;
        if(index==images.size()){
            if(index>=GiCpuAlphaVisibility::kMaxImages)return {};
            size_t next=bytes;
            for(const auto& level:source->levels){
                if(level.alpha.size()>GiCpuAlphaVisibility::kMaxAlphaBytes-next)return {};
                next+=level.alpha.size();
            }
            if(reliefVisibility&&(next>LumaGpuReliefPacket::kMaxImageBytes||
               heightBytes>LumaGpuReliefPacket::kMaxImageBytes-next||
               reliefBytes>GiCpuAlphaVisibility::kMaxAlphaBytes-next))return {};
            images.emplace_back(receipt.generation,source);
            bytes=next;
        }
        return CheckedAlphaMaterial{uint32_t(index),mat.baseColor.w,mat.alphaCutoff,
            mat.uvScale,mat.uvOffset,mat.uvRotation,mat.vertexColors&&!mat.vertexOcclusion};
    }
};
} // namespace aiverse::render::detail

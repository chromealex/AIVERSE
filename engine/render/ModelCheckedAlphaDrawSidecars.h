// Internal CPU-only draw sidecars. No native packet may consume these
// alpha-blind positions without the matching coverage and image generation.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/GiCpuAlphaVisibility.h"
#include "engine/render/LumaCasterDrawRoute.h"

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
struct CheckedAlphaDrawSidecars {
    const gfx::Device* device=nullptr;
    std::vector<CheckedAlphaImageReceipt> receipts;
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images;
    std::vector<GiCpuAlphaTriangle> coverage; // only the current staged draw
    size_t bytes=0;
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
            images.emplace_back(receipt.generation,source);
            bytes=next;
        }
        return CheckedAlphaMaterial{uint32_t(index),mat.baseColor.w,mat.alphaCutoff,
            mat.uvScale,mat.uvOffset,mat.uvRotation,mat.vertexColors&&!mat.vertexOcclusion};
    }
};
} // namespace aiverse::render::detail

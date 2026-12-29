// Checked retained reference to the actual packed WindRig texture bindings.
// No name-key lookup, second rig generation, readback or replacement shader.
#pragma once
#include "engine/render/ModelCanonicalVertexMotion.h"
#include <optional>
#include <vector>

namespace nemi::render {
struct CheckedPackedWindImage {
    int index=-1,width=0,height=0;
    gfx::TextureHandle texture{};
    std::shared_ptr<const std::vector<uint8_t>> pixels;
    bool current(const gfx::Device& dev,const Model& model)const noexcept{
        if(index<0||size_t(index)>=model.images.size()||!pixels||!texture.valid())return false;
        const auto& image=model.images[size_t(index)];
        if(image.tex!=texture||image.width!=width||image.height!=height||
           image.proceduralGraphRetired||image.proceduralGraphImage||image.proceduralGraphPin||
           image.gpuCompressed||image.gpuNormalXY||image.importedLinearRadiance||
           image.virtualFallbackMaxDimension||image.macroNormalRelief||
           !image.nearest||image.repeat||
           !sameImagePixelGeneration(image.sourcePixelGeneration,pixels))return false;
        gfx::TextureInfo info{};
        return dev.textureInfo(texture,info)&&info.width==width&&info.height==height&&
               info.format==gfx::PixelFormat::RGBA8;
    }
};
struct CheckedPackedWindRig {
    const Model* model=nullptr; // owner retains source through synchronous publication
    uint64_t geometryRevision=0,materialRevision=0;
    CheckedPackedWindImage rig,atlas;
    uint32_t nodes=0;
    bool current(const gfx::Device& dev)const noexcept{
        return model&&model->geometryRevision==geometryRevision&&
            model->materialRevision==materialRevision&&rig.current(dev,*model)&&atlas.current(dev,*model);
    }
    bool same(const CheckedPackedWindRig& o)const noexcept{
        return model==o.model&&geometryRevision==o.geometryRevision&&materialRevision==o.materialRevision&&
            rig.index==o.rig.index&&atlas.index==o.atlas.index&&rig.texture==o.rig.texture&&
            atlas.texture==o.atlas.texture&&rig.pixels==o.rig.pixels&&atlas.pixels==o.atlas.pixels;
    }
    // What moves its vertices in this wind, borrowed from here.
    VertexMovers movers(float4 anim)const noexcept{
        VertexMovers out;
        out.wind=anim;out.rig=*rig.pixels;out.masks=*atlas.pixels;
        return out;
    }
};
inline std::optional<CheckedPackedWindRig> checkedPackedWindRig(
        const gfx::Device& dev,const Model& model,const Material& material){
    if(canonicalVertexMotionKind(material)!=CanonicalVertexMotionKind::PackedWindRig)return {};
    CheckedPackedWindRig source;
    source.model=&model;source.geometryRevision=model.geometryRevision;source.materialRevision=model.materialRevision;
    const auto image=[&](size_t slot,CheckedPackedWindImage& out){
        const auto* i=resolveMaterialImageIndex(model,material.graphTextures[slot],&material.graphSourcePins[slot]);
        if(!i||i->width!=wind::kTextureWidth||i->height<=0||i->height>4096||
           i->tex!=resolvedGraphSourceTexture(model,material,slot))return false;
        out.index=material.graphTextures[slot];out.width=i->width;out.height=i->height;out.texture=i->tex;
        out.pixels=i->sourcePixelGeneration.lock();
        return out.pixels&&out.pixels->size()==size_t(out.width)*size_t(out.height)*4u&&out.current(dev,model);
    };
    if(!image(0,source.rig)||!image(1,source.atlas)||source.rig.texture==source.atlas.texture)return {};
    const auto& r=*source.rig.pixels;
    source.nodes=uint32_t(r[0])|(uint32_t(r[1])<<8);
    if(r[3]!=1||r[2]>40||!source.nodes||source.nodes>wind::kMaxNodes||
       (1u+size_t(source.nodes)*4u)*4u>r.size()||
       source.atlas.pixels->size()>size_t(wind::kMaxMasks)*wind::kMaskSamples)return {};
    return source;
}
inline constexpr size_t kCheckedPackedWindRigReceipts=256;
inline bool appendCheckedPackedWindRigReceipt(std::vector<CheckedPackedWindRig>& out,
        const CheckedPackedWindRig& source){
    for(const auto& old:out)if(old.same(source))return true;
    if(out.size()>=kCheckedPackedWindRigReceipts)return false;
    out.push_back(source);return true;
}
} // namespace nemi::render

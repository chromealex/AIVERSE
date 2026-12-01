// Checked retained reference to the actual packed WindRig texture bindings.
// No name-key lookup, second rig generation, readback or replacement shader.
#pragma once
#include "engine/render/ModelCanonicalVertexMotion.h"
#include <optional>
#include <vector>

namespace aiverse::render {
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
    // Shader reads at most four parents. Validate ONLY this vertex's actual
    // path, bounded by the triangle budget, before PackedWindRig evaluation.
    bool validVertex(uint32_t color)const noexcept{
        uint32_t n=color&65535u;
        if(n==wind::kNoNode)return true;
        if(n>=nodes)return false;
        for(int level=0;level<wind::kMaxLevels&&n!=wind::kNoNode;++level){
            if(n>=nodes)return false;
            const size_t at=(1u+size_t(n)*4u)*4u;
            if(at+15>=rig.pixels->size())return false;
            const auto& bytes=*rig.pixels;
            const uint32_t parent=uint32_t(bytes[at+10])|(uint32_t(bytes[at+11])<<8);
            const size_t mask=bytes[at+12];
            if((mask+1u)*size_t(wind::kMaskSamples)>atlas.pixels->size()||
               (parent!=wind::kNoNode&&parent>=n))return false;
            n=parent;
        }
        return true;
    }
    bool position(const ModelVertex& v,const mat4& xf,float4 anim,float3& out)const noexcept{
        if(!canonicalCanopyParamsValid(anim)||!modelCpuFiniteAffine(xf)||
           !canonicalCanopyFinite(v.pos,10000.f)||!canonicalCanopyFinite(v.nrm,2.f)||
           !validVertex(v.color))return false;
        const auto w=xf.transformPoint(v.pos);
        if(!canonicalCanopyFinite(w,50000.f))return false;
        // Exact SG_VERTEX normal convention, including mirrored and
        // nonuniformly scaled nodes: transpose(M) * (cofactor(M)*n*sign).
        const float3 c0{xf.at(0,0),xf.at(1,0),xf.at(2,0)};
        const float3 c1{xf.at(0,1),xf.at(1,1),xf.at(2,1)};
        const float3 c2{xf.at(0,2),xf.at(1,2),xf.at(2,2)};
        const float determinant=dot(c0,cross(c1,c2));
        if(!std::isfinite(determinant)||std::abs(determinant)<1.e-12f)return false;
        const auto sg=(cross(c1,c2)*v.nrm.x+cross(c2,c0)*v.nrm.y+cross(c0,c1)*v.nrm.z)*
            (determinant<0.f?-1.f:1.f);
        const float3 localNormal{dot(c0,sg),dot(c1,sg)+1.e-6f,dot(c2,sg)};
        const float len=length(localNormal);
        if(!std::isfinite(len)||len<=0.f)return false;
        const auto n=localNormal*(1.f/len);
        const wind::PackedWindRig eval(*rig.pixels,rig.width,*atlas.pixels,atlas.width);
        const auto offset=eval.offset({v.pos.x,v.pos.y,v.pos.z},{n.x,n.y,n.z},v.color,
                                      {anim.x,anim.y,anim.z,anim.w});
        out=xf.transformPoint(v.pos+float3{offset.x,offset.y,offset.z});
        return canonicalCanopyFinite(out,50000000.f);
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
} // namespace aiverse::render

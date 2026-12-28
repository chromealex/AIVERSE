// Opt-in model VT feedback using the same GPU deformation source as Renderer3D:
// skin palettes (U3), baked joint texture (tex7) and morph deltas (U4/tex8).
// Non-VT materials still draw into depth to occlude virtual feedback.
// The adapter is not game-specific; its resolver supplies material page mapping.
#pragma once
#include "Renderer3D.h"
#include "engine/render/shaders/generated/model_feedback.h"
#include "VirtualTextureModelFeedback.h"
#include <array>
#include <cmath>
#include <cstring>
#include <string>
#include <utility>

namespace nemi::render {

struct alignas(16) VirtualTextureDeformedFeedbackU6 {
    float page[4] = {};       // baseTileCountX,Y,layer,explicitMip
    float texels[4] = {};     // logicalWidth,logicalHeight,mipLevels,mipBias
    float virtualUv[4] = {1,1,0,0};
    float policy[4] = {};     // alphaMask,LODfade,threshold,invert
    float scenePixel[4] = {1,1,0,0};
    float alphaMode[4] = {};  // x: source is full-res R8 tex15
    float addressModes[4] = {}; // U/V: 0=clamp, 1=repeat, 2=mirror
};
static_assert(sizeof(VirtualTextureDeformedFeedbackU6) == 112);

class VirtualTextureDeformedModelFeedback {
public:
    // Builds six deformation variants (rigid dynamic, skin, baked, morph,
    // skin+morph, baked+morph), with backface and double-sided culling.
    bool initialize(gfx::Device& dev, bool depthAttachment) {
        if (device_) return false;
        device_ = &dev;
        const uint8_t white[] = {255,255,255,255};
        gfx::TextureDesc td;
        td.width = td.height = 1;
        td.data = white;
        td.filter = gfx::Filter::Nearest;
        td.label = "VT deformed fallback";
        white_ = dev.createTexture(td);
        if (!white_.valid()) { shutdown(); return false; }
        for(int mode=0;mode<6;++mode) {
            const bool skinned=mode==1 || mode==4;
            const bool baked=mode==2 || mode==5;
            const bool morphed=mode>=3;
            const std::string defines=std::string(skinned?"#define SKINNED 1\n#define NEMI_BONES 240\n":"")+
                (baked?"#define BAKED 1\n#define NEMI_BONES 20\n":"")+(morphed?"#define MORPH 1\n":"");
            const std::string vertex=defines+model_feedback::whole::kVertex,fragment=defines+model_feedback::whole::kFragment,
                metal=defines+model_feedback::whole::kMetal;
            gfx::ShaderDesc sd;
            sd.glslVertex=vertex.c_str();
            sd.glslFragment=fragment.c_str();
            sd.msl=metal.c_str();
            sd.textureSlots=16; sd.uniformSlots=7;
            sd.label="VT feedback deformed model";
            shader_[mode]=dev.createShader(sd);
            if (!shader_[mode].valid()) { shutdown(); return false; }
            for (int side=0;side<2;++side) {
                gfx::PipelineDesc pd;
                pd.shader=shader_[mode];
                pd.attrs[0]={0,gfx::VertexFormat::Float3,0};
                pd.attrs[1]={1,gfx::VertexFormat::Float3,12};
                pd.attrs[2]={2,gfx::VertexFormat::Float2,24};
                pd.attrs[3]={3,gfx::VertexFormat::Float4,32};
                pd.attrs[4]={4,gfx::VertexFormat::UByte4N,48};
                pd.attrs[5]={5,gfx::VertexFormat::UByte4,52};
                pd.attrs[6]={6,gfx::VertexFormat::UByte4N,56};
                pd.attrCount=7;
                pd.stride=sizeof(ModelVertex);
                pd.indexType=gfx::IndexType::UInt32;
                pd.cull=side?gfx::CullMode::None:gfx::CullMode::Back;
                pd.depthTest=depthAttachment;
                pd.depthWrite=depthAttachment;
                pd.blend=gfx::BlendMode::Opaque;
                pd.colorFormat=gfx::PixelFormat::RGBA8;
                pd.label="VT feedback animated model";
                pipeline_[mode][side]=dev.createPipeline(pd);
                if (!pipeline_[mode][side].valid()) { shutdown(); return false; }
            }
        }
        return true;
    }

    bool connect(Renderer3D& renderer, VirtualTextureMaterialResolver resolve) {
        if (!device_ || attached_) return false;
        renderer_ = &renderer;
        resolve_ = std::move(resolve);
        attached_ = true;
        renderer.setVirtualTextureDeformedModelFeedback(
            [this](gfx::Device& dev, const Renderer3D::FeedbackDeformedModel& info) {
                return draw(dev,info);
            });
        return true;
    }
    void disconnect() {
        if (attached_ && renderer_)
            renderer_->clearVirtualTextureDeformedModelFeedback();
        attached_ = false;
        renderer_ = nullptr;
        resolve_ = {};
    }
    void shutdown() {
        disconnect();
        if (!device_) return;
        for (auto& list : pipeline_)
            for (auto handle : list)
                if (handle.valid()) device_->destroyPipeline(handle);
        for (auto handle : shader_)
            if (handle.valid()) device_->destroyShader(handle);
        if (white_.valid()) device_->destroyTexture(white_);
        shader_={};
        pipeline_={};
        white_={};
        device_=nullptr;
    }
    bool ready() const { return device_ && shader_[0].valid(); }

private:
    bool draw(gfx::Device& dev, const Renderer3D::FeedbackDeformedModel& it) {
        if (!attached_ || !renderer_) return false;
        int mode = 0;
        if (it.baked) mode=it.morphOffset>=0?5:2;
        else if (it.jointOffset>=0) mode=it.morphOffset>=0?4:1;
        else if (it.morphOffset>=0) mode=3;
        const gfx::PipelineHandle p=pipeline_[mode][it.material.doubleSided?1:0];
        if (!p.valid()) return false;

        float inst[36] = {};
        std::memcpy(inst,it.world.m,sizeof(float)*16);
        inst[16]=inst[17]=inst[18]=inst[19]=1.0f;
        inst[28]=it.animation.x; inst[29]=it.animation.y;
        inst[30]=it.animation.z; inst[31]=it.animation.w;
        inst[32]=it.lodThreshold;
        inst[33]=it.lodInvert?1.0f:0.0f;
        float material[40] = {};
        material[0]=it.material.baseColor.x;
        material[1]=it.material.baseColor.y;
        material[2]=it.material.baseColor.z;
        material[3]=it.material.baseColor.w;
        material[12]=it.material.alphaCutoff;
        material[16]=it.material.uvOffset.x;
        material[17]=it.material.uvOffset.y;
        material[18]=it.material.uvScale.x;
        material[19]=it.material.uvScale.y;
        material[20]=it.material.uvRotation;

        VirtualTextureMaterialMapping map;
        if (resolve_) {
            VirtualTextureMaterialMapping resolved;
            if (resolve_(it.model,it.material,resolved)) map=resolved;
        }
        VirtualTextureDeformedFeedbackU6 vt;
        vt.page[0]=float(map.baseTilesX);
        vt.page[1]=float(map.baseTilesY);
        vt.page[2]=float(map.layer);
        vt.page[3]=float(map.explicitMip);
        vt.texels[0]=map.texelWidth;
        vt.texels[1]=map.texelHeight;
        vt.texels[2]=float(map.mipLevels);
        vt.texels[3]=map.mipBias;
        vt.virtualUv[0]=map.uvScaleX;
        vt.virtualUv[1]=map.uvScaleY;
        vt.virtualUv[2]=map.uvOffsetX;
        vt.virtualUv[3]=map.uvOffsetY;
        vt.addressModes[0]=float(uint32_t(map.addressU));
        vt.addressModes[1]=float(uint32_t(map.addressV));
        vt.policy[0]=it.material.alpha==AlphaMode::Mask?1.0f:0.0f;
        const auto alphaMask=resolvedMaterialAlphaCoverage(it.model,it.material);
        vt.alphaMode[0]=alphaMask.valid()?1.0f:0.0f;
        vt.policy[1]=it.lodThreshold<1.0f?1.0f:0.0f;
        vt.policy[2]=it.lodThreshold;
        vt.policy[3]=it.lodInvert?1.0f:0.0f;
        vt.scenePixel[0]=it.pixelGrid.scaleX;
        vt.scenePixel[1]=it.pixelGrid.scaleY;
        vt.scenePixel[2]=it.pixelGrid.offsetX;
        vt.scenePixel[3]=it.pixelGrid.offsetY;

        dev.setPipeline(p);
        renderer_->bindLitFrame(); // U1, camera VP, same frame ABI as model shaders
        dev.setUniforms(0,inst,sizeof(inst));
        dev.setUniforms(2,material,sizeof(material));
        dev.setUniforms(6,&vt,sizeof(vt));
        if (mode==1 || mode==4) {
            constexpr size_t kPaletteFloats=size_t(kMaxPaletteJoints)*12;
            if (it.jointOffset<0 ||
                size_t(it.jointOffset)+kPaletteFloats>it.jointData.size())
                return true; // incomplete state: skip, never draw wrong geometry
            dev.setUniforms(3,it.jointData.data()+it.jointOffset,
                            kPaletteFloats*sizeof(float));
        }
        if (mode==2 || mode==5) {
            if (!it.model.baked.tex.valid()) return true;
            float joints[80] = {};
            for(size_t j=0;j<it.primitive.jointPalette.size() && j<80;++j)
                joints[j]=float(it.primitive.jointPalette[j]);
            dev.setUniforms(3,joints,sizeof(joints));
            dev.setTexture(7,it.model.baked.tex);
        }
        if (it.morphOffset>=0) {
            if (!it.model.morphTex.valid() || it.model.morphTexWidth<=0 ||
                size_t(it.morphOffset)+2*kMaxMorphTargets+1>it.morphData.size())
                return true;
            // As in ModelPass: the weights, their targets, where the targets are.
            constexpr size_t kSlots=size_t(kMaxMorphTargets);
            float morph[2*kSlots+8] = {};
            std::memcpy(morph,it.morphData.data()+it.morphOffset,2*kSlots*sizeof(float));
            morph[2*kSlots+0]=float(it.primitive.morphTexel);
            morph[2*kSlots+1]=float(it.primitive.firstVertex);
            morph[2*kSlots+2]=float(it.primitive.vertexCount);
            morph[2*kSlots+3]=float(it.primitive.morphTargets);
            morph[2*kSlots+4]=float(it.model.morphTexWidth);
            morph[2*kSlots+5]=it.morphData[size_t(it.morphOffset)+2*kSlots];
            dev.setUniforms(4,morph,sizeof(morph));
            dev.setTexture(8,it.model.morphTex);
        }
        const auto alpha=resolvedMaterialTexture(it.model,it.material,&Material::baseTex,white_);
        dev.setTexture(1,alpha);
        // Bind the exact R8 coverage for masked VT images, irrespective of
        // whether this draw also uses bone textures and morph deltas.
        dev.setTexture(15,alphaMask.valid()?alphaMask:white_);
        dev.setVertexBuffer(it.model.vb);
        dev.setIndexBuffer(it.model.ib);
        dev.drawIndexed(it.indexCount,
            it.firstIndex+it.gpuFirstIndex,it.gpuBaseVertex);
        return true;
    }
    gfx::Device* device_ = nullptr;
    Renderer3D* renderer_ = nullptr;
    bool attached_ = false;
    VirtualTextureMaterialResolver resolve_;
    gfx::TextureHandle white_;
    std::array<gfx::ShaderHandle,6> shader_{};
    std::array<std::array<gfx::PipelineHandle,2>,6> pipeline_{};
};

} // namespace nemi::render

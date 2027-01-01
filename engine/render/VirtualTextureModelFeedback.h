// Ready-to-bind rigid ModelVertex VT feedback material adapter.
// Entirely engine-side: no game-module/Terra dependencies. A material resolver
// maps models to virtual page ranges, while non-VT materials write zero IDs
// and still populate feedback depth for correct occlusion.
#pragma once
#include "Renderer3D.h"
#include "shaders/generated/page_requests.h"
#include <cmath>
#include <cstddef>
#include <cstring>
#include <functional>
#include <utility>

namespace nemi::render {

struct VirtualTextureMaterialMapping {
    // Zero tile counts explicitly mean this material has no VT pages.
    int baseTilesX = 0, baseTilesY = 0;
    int layer = 0, mipLevels = 1;
    float texelWidth = 1, texelHeight = 1, mipBias = 0;
    float uvScaleX = 1, uvScaleY = 1;
    float uvOffsetX = 0, uvOffsetY = 0;
    gfx::SamplerAddressMode addressU = gfx::SamplerAddressMode::ClampToEdge;
    gfx::SamplerAddressMode addressV = gfx::SamplerAddressMode::ClampToEdge;
};
using VirtualTextureMaterialResolver = std::function<bool(
    const Model&, const Material&, VirtualTextureMaterialMapping&)>;

// The block of page_requests.fdg. Matrices are column-major; clipFromLocal = view projection * model.
struct alignas(16) VirtualTextureRequestUniforms {
    float clipFromLocal[16] = {};
    float page[4] = {1, 1, 0, 0};            // tiles of the finest level, layer
    float texels[4] = {1024, 1024, 1, 0};    // size of the finest level, levels, bias of the level
    float virtualUv[4] = {1, 1, 0, 0};       // scale, offset
    float alphaUv0[4] = {1, 0, 0, 0};        // the uv of the opacity, as the main material turns it
    float alphaUv1[4] = {0, 1, 0, 0};
    float coverage[4] = {1, 0.5f, 1, 0};     // opacity of the material, cutoff, share of the level of detail, 1: the others
    float scenePixel[4] = {1, 1, 0, 0};      // from pixels here to those of the scene: scale, offset
    float addressModes[4] = {};              // of u and v: clamp 0, repeat 1, mirror 2
};
static_assert(sizeof(VirtualTextureRequestUniforms) == 192);

// One program and its pipeline for the vertices of a model: position at location 0, uv at 2.
class VirtualTextureRequestProgram {
public:
    enum class Holes { None, Alpha, Red };   // Red: an opacity texture of one channel
    bool initialize(gfx::Device& dev, Holes holes, bool fading, bool twoSided, bool depthAttachment) {
        if (shader_.valid() || pipeline_.valid()) return false;
        namespace p = page_requests;
        gfx::ShaderDesc sd;
        const auto use = [&](const char* vertex, const char* fragment, const char* metal) {
            sd.glslVertex = vertex; sd.glslFragment = fragment; sd.msl = metal;
        };
        if (holes == Holes::None) {
            if (fading) use(p::fading::kVertex, p::fading::kFragment, p::fading::kMetal);
            else use(p::solid::kVertex, p::solid::kFragment, p::solid::kMetal);
        } else if (holes == Holes::Alpha) {
            if (fading) use(p::holes_fading::kVertex, p::holes_fading::kFragment, p::holes_fading::kMetal);
            else use(p::holes::kVertex, p::holes::kFragment, p::holes::kMetal);
        } else {
            if (fading) use(p::red_holes_fading::kVertex, p::red_holes_fading::kFragment, p::red_holes_fading::kMetal);
            else use(p::red_holes::kVertex, p::red_holes::kFragment, p::red_holes::kMetal);
        }
        masked_ = holes != Holes::None;
        sd.textureSlots = masked_ ? 1 : 0;
        sd.uniformSlots = 1;
        sd.label = "VirtualTextureFeedbackMaterial";
        shader_ = dev.createShader(sd);
        if (!shader_.valid()) return false;
        gfx::PipelineDesc pd;
        pd.shader = shader_;
        pd.attrs[0] = {0, gfx::VertexFormat::Float3, uint32_t(offsetof(ModelVertex, pos))};
        pd.attrs[1] = {2, gfx::VertexFormat::Float2, uint32_t(offsetof(ModelVertex, uv))};
        pd.attrCount = 2;
        pd.stride = sizeof(ModelVertex);
        pd.indexType = gfx::IndexType::UInt32;
        pd.cull = twoSided ? gfx::CullMode::None : gfx::CullMode::Back;
        pd.depthTest = pd.depthWrite = depthAttachment;
        pd.blend = gfx::BlendMode::Opaque;
        pd.colorFormat = gfx::PixelFormat::RGBA8;
        pd.colorAttachmentCount = 1;
        pd.sampleCount = 1;
        pd.label = "VirtualTextureFeedbackMaterial";
        pipeline_ = dev.createPipeline(pd);
        if (!pipeline_.valid()) { shutdown(dev); return false; }
        return true;
    }
    bool ready() const { return shader_.valid() && pipeline_.valid(); }
    gfx::PipelineHandle pipeline() const { return pipeline_; }
    bool bind(gfx::Device& dev, const VirtualTextureRequestUniforms& u, gfx::TextureHandle opacity) const {
        if (!ready() || (masked_ && !opacity.valid())) return false;
        dev.setPipeline(pipeline_);
        dev.setUniforms(0, &u, sizeof u);
        if (masked_) dev.setTexture(0, opacity);
        return true;
    }
    void shutdown(gfx::Device& dev) {
        if (pipeline_.valid()) dev.destroyPipeline(pipeline_);
        if (shader_.valid()) dev.destroyShader(shader_);
        *this = {};
    }
private:
    gfx::ShaderHandle shader_;
    gfx::PipelineHandle pipeline_;
    bool masked_ = false;
};

// Includes opaque, masked, LOD-fading and masked+LOD-fading pipeline
// variants, each in single/double-sided cull states. Handles resources
// explicitly: disconnect() before Renderer3D or this object is destroyed,
// shutdown() before destroying gfx::Device.
class VirtualTextureModelFeedback {
public:
    bool initialize(gfx::Device& dev, bool depthAttachment) {
        if (device_) return false;
        device_ = &dev;
        const uint8_t white[4] = {255,255,255,255};
        gfx::TextureDesc whiteDesc;
        whiteDesc.width = whiteDesc.height = 1;
        whiteDesc.format = gfx::PixelFormat::RGBA8;
        whiteDesc.filter = gfx::Filter::Nearest;
        whiteDesc.data = white;
        whiteDesc.label = "VT feedback alpha fallback";
        ownedWhite_ = dev.createTexture(whiteDesc);
        if (!ownedWhite_.valid()) { shutdown(); return false; }
        // R8 cutouts read the red channel, not the alpha channel (R8
        // sampled alpha defaults to 1). RGBA textures keep their alpha
        // for non-virtualized and non-R8 masked models.
        for (int holes=0;holes<3;++holes)
            for (int fading=0;fading<2;++fading)
                for (int twoSided=0;twoSided<2;++twoSided)
                    if (!programs_[holes][fading][twoSided].initialize(
                            dev,VirtualTextureRequestProgram::Holes(holes),fading!=0,twoSided!=0,depthAttachment)) {
                        shutdown();
                        return false;
                    }
        return true;
    }

    bool ready() const {
        return device_ && programs_[0][0][0].ready();
    }

    // Configures all rigid model feedback variants on this renderer.
    // To activate automatic scheduling, also call:
    // renderer.setVirtualTextureFeedback(&pass, {}, {});
    // A non-VT model still draws into depth using a zero feedback ID.
    bool connect(Renderer3D& renderer,
                 VirtualTextureMaterialResolver resolve,
                 gfx::TextureHandle fallbackWhite = {}) {
        if (!ready() || attached_) return false;
        renderer_ = &renderer;
        resolve_ = std::move(resolve);
        fallbackWhite_ = fallbackWhite.valid() ? fallbackWhite : ownedWhite_;
        renderer.setVirtualTextureModelFeedback(
            programs_[0][0][0].pipeline(),
            [this](gfx::Device& dev,const Model& model,
                   const Primitive&,const Material& material,const mat4& world) {
                return drawMaterial(dev,model,material,world,false,false,
                                    1.0f,false,{});
            });
        renderer.setVirtualTextureMaskedModelFeedback(
            programs_[1][0][0].pipeline(),
            [this](gfx::Device& dev,const Model& model,
                   const Primitive&,const Material& material,const mat4& world) {
                return drawMaterial(dev,model,material,world,true,false,
                                    1.0f,false,{});
            });
        renderer.setVirtualTextureLodModelFeedback(
            programs_[0][1][0].pipeline(),
            [this](gfx::Device& dev,const Model& model,
                   const Primitive&,const Material& material,const mat4& world,
                   float threshold,bool invert,
                   const Renderer3D::FeedbackPixelGrid& grid) {
                return drawMaterial(dev,model,material,world,false,true,
                                    threshold,invert,grid);
            });
        renderer.setVirtualTextureMaskedLodModelFeedback(
            programs_[1][1][0].pipeline(),
            [this](gfx::Device& dev,const Model& model,
                   const Primitive&,const Material& material,const mat4& world,
                   float threshold,bool invert,
                   const Renderer3D::FeedbackPixelGrid& grid) {
                return drawMaterial(dev,model,material,world,true,true,
                                    threshold,invert,grid);
            });
        attached_ = true;
        return true;
    }

    // Explicitly detach before releasing either Renderer3D or this binder.
    void disconnect() {
        if (attached_ && renderer_) renderer_->clearVirtualTextureModelFeedback();
        renderer_ = nullptr;
        attached_ = false;
        resolve_ = {};
        fallbackWhite_ = {};
    }

    void shutdown() {
        disconnect();
        if (!device_) return;
        for (auto& masks : programs_)
            for (auto& fades : masks)
                for (auto& program : fades)
                    program.shutdown(*device_);
        if (ownedWhite_.valid()) device_->destroyTexture(ownedWhite_);
        ownedWhite_ = {};
        device_ = nullptr;
    }

private:
    bool drawMaterial(gfx::Device& dev,const Model& model,
                      const Material& material,const mat4& world,
                      bool masked,bool fading,float threshold,bool invert,
                      const Renderer3D::FeedbackPixelGrid& grid) {
        if (!renderer_ || !device_ || !attached_) return false;
        VirtualTextureRequestUniforms u;
        const mat4 clip = renderer_->viewProj() * world;
        std::memcpy(u.clipFromLocal,clip.m,sizeof(u.clipFromLocal));

        VirtualTextureMaterialMapping map;
        // Unmapped materials still draw depth to hide background VT pages.
        // page=(0,0,...) makes the shader write zero.
        if (resolve_) {
            VirtualTextureMaterialMapping resolved;
            if (resolve_(model,material,resolved)) map = resolved;
        }
        u.page[0] = float(map.baseTilesX);
        u.page[1] = float(map.baseTilesY);
        u.page[2] = float(map.layer);
        u.texels[0] = map.texelWidth;
        u.texels[1] = map.texelHeight;
        u.texels[2] = float(map.mipLevels);
        u.texels[3] = map.mipBias;
        u.virtualUv[0] = map.uvScaleX;
        u.virtualUv[1] = map.uvScaleY;
        u.virtualUv[2] = map.uvOffsetX;
        u.virtualUv[3] = map.uvOffsetY;
        u.addressModes[0] = float(uint32_t(map.addressU));
        u.addressModes[1] = float(uint32_t(map.addressV));

        // Identical KHR_texture_transform convention to model_draw.fdg:
        // uv = rotate(uv0 * scale, -rotation) + offset.
        const float c=std::cos(material.uvRotation),s=std::sin(material.uvRotation);
        u.alphaUv0[0] = c*material.uvScale.x;
        u.alphaUv0[1] = s*material.uvScale.y;
        u.alphaUv0[2] = material.uvOffset.x;
        u.alphaUv1[0] = -s*material.uvScale.x;
        u.alphaUv1[1] = c*material.uvScale.y;
        u.alphaUv1[2] = material.uvOffset.y;
        u.coverage[0] = material.baseColor.w;
        u.coverage[1] = material.alphaCutoff;
        u.coverage[2] = threshold;
        u.coverage[3] = invert ? 1.0f : 0.0f;
        u.scenePixel[0] = grid.scaleX;
        u.scenePixel[1] = grid.scaleY;
        u.scenePixel[2] = grid.offsetX;
        u.scenePixel[3] = grid.offsetY;

        gfx::TextureHandle alpha = fallbackWhite_;
        bool redChannel = false;
        if (const auto* resolved=resolveMaterialImage(model,material,&Material::baseTex)) {
            const auto& image=*resolved;
            if (masked && image.virtualAlphaMask.valid()) {
                alpha=image.virtualAlphaMask;
                redChannel=true;
            } else if (image.tex.valid()) alpha=image.tex;
        }
        const auto& program = programs_[masked?(redChannel?2:1):0][fading?1:0][material.doubleSided?1:0];
        return program.bind(dev,u,masked ? alpha : gfx::TextureHandle{});
    }

    gfx::Device* device_ = nullptr;              // non-owning
    Renderer3D* renderer_ = nullptr;             // non-owning
    bool attached_ = false;
    VirtualTextureMaterialResolver resolve_;
    gfx::TextureHandle fallbackWhite_;
    gfx::TextureHandle ownedWhite_;
    VirtualTextureRequestProgram programs_[3][2][2];   // holes, fading, two sides
};

} // namespace nemi::render

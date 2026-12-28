#include "engine/render/shaders/generated/ui_draw.h"
#include "UiLinear.h"
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
#include "engine/markup/MarkupUiAlphaReadback.h"
#endif

namespace nemi::ui {

bool UiLinearComposite::init(gfx::Device& dev) {
    dev_ = &dev;
    if (!dev.supports(gfx::PixelFormat::RGBA8_sRGB)) return false;
    gfx::ShaderDesc sd;
    sd.glslVertex = render::ui_draw::over_scene::kVertex; sd.glslFragment = render::ui_draw::over_scene::kFragment; sd.msl = render::ui_draw::over_scene::kMetal;
    sd.textureSlots = 2; sd.label = "ui-linear-composite";
    shader_ = dev.createShader(sd);
    if (!shader_.valid()) return false;
    gfx::PipelineDesc pd;
    pd.shader = shader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
    pd.attrCount = 1;
    pd.stride = 8;
    pd.indexType = gfx::IndexType::None;
    pd.cull = gfx::CullMode::None;
    pd.depthTest = false; pd.depthWrite = false;
    pd.blend = gfx::BlendMode::Opaque;
    pd.label = "ui-linear-composite";
    composite_ = dev.createPipeline(pd);
    pd.blend = gfx::BlendMode::Premultiplied;
    pd.label = "ui-linear-over";
    over_ = dev.createPipeline(pd);
    const float tri[6] = {-1, -1, 3, -1, -1, 3};
    gfx::BufferDesc bd; bd.data = tri; bd.size = sizeof tri; bd.label = "ui-linear-triangle";
    triangle_ = dev.createBuffer(bd);
    if (!composite_.valid() || !over_.valid() || !triangle_.valid()) { shutdown(); return false; }
    dev.setScreenReadable(true);   // Metal: the drawable must be a copy source
    return true;
}

void UiLinearComposite::shutdown() {
    if (!dev_) return;
    resize(0, 0);
    if (triangle_.valid()) dev_->destroyBuffer(triangle_);
    if (composite_.valid()) dev_->destroyPipeline(composite_);
    if (over_.valid()) dev_->destroyPipeline(over_);
    if (shader_.valid()) dev_->destroyShader(shader_);
    triangle_ = {}; composite_ = over_ = {}; shader_ = {};
    dev_->setScreenReadable(false);
    dev_ = nullptr;
}

void UiLinearComposite::resize(int w, int h) {
    if (w == w_ && h == h_ && (w == 0 || layer_.valid())) return;
    for (gfx::TextureHandle* t : {&layer_, &layerDepth_, &scene_})
        if (t->valid()) { dev_->destroyTexture(*t); *t = {}; }
    w_ = w; h_ = h;
    if (w <= 0 || h <= 0) return;
    gfx::TextureDesc td;
    td.width = w; td.height = h; td.renderTarget = true;
    td.format = gfx::PixelFormat::RGBA8_sRGB; td.filter = gfx::Filter::Nearest; td.label = "ui-linear-layer";
    layer_ = dev_->createTexture(td);
    td.format = gfx::PixelFormat::RGBA8; td.label = "ui-linear-scene";   // render target: the screen's format (Metal copies)
    scene_ = dev_->createTexture(td);
    if (dev_->info().backend == gfx::Backend::Metal) {   // Metal pipelines always carry a depth attachment format
        td.format = gfx::PixelFormat::Depth; td.label = "ui-linear-depth";
        layerDepth_ = dev_->createTexture(td);
    }
}

bool UiLinearComposite::beginLayer(int w, int h) {
    if (!ready() || w <= 0 || h <= 0) return false;
    resize(w, h);
    if (!layer_.valid() || !scene_.valid()) return false;
    gfx::PassDesc p;
    p.colorTarget = layer_;
    p.depthTarget = layerDepth_;
    p.clearColor[0] = p.clearColor[1] = p.clearColor[2] = p.clearColor[3] = 0;
    dev_->beginPass(p);
    return true;
}

#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
std::shared_ptr<markup::UiAlphaEvidence> UiLinearComposite::captureMarkupAlpha(markup::FrameKey frame) {
    if(!dev_||w_!=int(frame.width)||h_!=int(frame.height))return {};
    return markup::scheduleUiAlphaReadback(*dev_,frame,layer_);
}
#endif

void UiLinearComposite::composite(gfx::TextureHandle color, gfx::TextureHandle depth, int w, int h, bool drew) {
    // the copy runs between passes (Metal: a blit encoder); a failed copy (screen not readable yet,
    // size mismatch) still shows the UI, blended over the scene in sRGB like the default path
    const bool copied = drew && dev_->copyColor(color, scene_);
    gfx::PassDesc p;
    p.colorTarget = color;
    p.depthTarget = depth;
    p.clearColorEnabled = false;
    p.clearDepthEnabled = false;
    dev_->beginPass(p);
    dev_->setViewport({0, 0, w, h});
    if (!drew) return;
    dev_->setScissor({});
    const float u[4] = {dev_->info().renderTargetFlipY ? 1.0f : 0.0f, copied ? 1.0f : 0.0f, 0, 0};
    dev_->setPipeline(copied ? composite_ : over_);
    dev_->setVertexBuffer(triangle_);
    dev_->setUniforms(0, u, sizeof u);
    dev_->setTexture(0, scene_);
    dev_->setTexture(1, layer_);
    dev_->draw(3);
}

} // namespace nemi::ui

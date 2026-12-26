// Overlays of the main view after the transparent models (section main.overlays): light halos, custom
// sprite renderers, immediate triangles and lines, the selection outline, the ray tracing debug view and the
// final RT reflection light refresh. render() schedules it last; order and state are unchanged.
#include "Renderer3D.h"
#include "Renderer3DDrawUniforms.h"
#include "RtScene.h"
#include <cstdint>

namespace aiverse::render {

void Renderer3D::renderOverlays(const gfx::PassDesc& mainPass, int sw, int sh, bool rtPublished) {
    lights.drawHalos(viewProj_);   // additive glows, depth-tested against the scene
    // custom renderers (sprites) after translucent meshes: they don't write depth, so water drawn
    // later would tint them; overlays (fog of war, markers) still come on top
    for (auto& fn : customDraws_.custom_) fn(*dev_);
    if (!tris_.empty()) {
        dev_->updateBuffer(triVB_, tris_.data(), tris_.size() * sizeof(ColorVertex));
        dev_->setPipeline(triPipe_);
        uploadFrameUniforms(false);
        dev_->setVertexBuffer(triVB_);
        dev_->draw(uint32_t(tris_.size()));
        ++drawCalls_;
        profile_.cameraOverlayTriangles += uint64_t(tris_.size()) / 3;
    }
    if (!lines_.empty()) {
        dev_->updateBuffer(lineVB_, lines_.data(), lines_.size() * sizeof(ColorVertex));
        dev_->setPipeline(linePipe_);
        uploadFrameUniforms(false);
        dev_->setVertexBuffer(lineVB_);
        dev_->draw(uint32_t(lines_.size()));
        ++drawCalls_;
    }
    if (selectionOutline_.sceneSelectionOutline_) selectionOutline_.render(*this, mainPass, sw, sh);
    // Ray tracing debug view: over the display image (after PRISMA), else over the scene.
    if (rayTracing_.rtScene_ && rayTracing_.rtDebugView_ != RtDebugView::Off) {
        if (post_) customDraws_.displayDraws_.push_back([this](gfx::Device& d, gfx::TextureHandle, int w, int h) { rayTracing_.drawDebug(d, w, h); });
        else rayTracing_.drawDebug(*dev_, sw, sh);
    }
    // RT reflections: the hit lighting is the frame's final raster light data (selected lights, light map
    // rendered this frame, dynamic GI overlay); republish before the post chain resolves.
    if (rtPublished && post_) rayTracing_.refreshReflectionLights(*this, post_);
}

} // namespace aiverse::render

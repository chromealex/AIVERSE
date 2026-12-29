// Linear UI blending (game.json "ui": {"blend": "linear"}): the UI is drawn into an sRGB-encoded layer
// (the GPU blends in linear light), then one full-screen pass composites it over a copy of the scene in
// linear light. Private to UiLayer.
#pragma once
#include <array>
#include "engine/gfx/Gfx.h"
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
#include "engine/markup/MarkupUiCoverage.h"
#endif

namespace nemi::ui {

class UiLinearComposite {
public:
    // False when the device lacks sRGB render targets or the shader fails: the caller keeps the sRGB path.
    bool init(gfx::Device& dev);
    void shutdown();
    bool ready() const { return parts_[1] != 0; }

    // Begins the layer pass (cleared to transparent), sized w x h.
    bool beginLayer(int w, int h);
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    // Only between the completed layer pass and the existing composite.
    std::shared_ptr<markup::UiAlphaEvidence> captureMarkupAlpha(markup::FrameKey frame);
#endif
    // After the layer pass ended: composites it into `color` / `depth` (invalid = the screen) and leaves that
    // pass open for the caller. `drew` = false skips the composite (only reopens the pass).
    void composite(gfx::TextureHandle color, gfx::TextureHandle depth, int w, int h, bool drew);

private:
    gfx::Device* dev_ = nullptr;
    std::array<int32_t, 9> parts_{};   // named in engine/fledge/ui_linear.fdg
};

} // namespace nemi::ui

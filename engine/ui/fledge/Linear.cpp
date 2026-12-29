// The layer of linear light, over engine/fledge/ui_linear.fdg.
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include "engine/render/shaders/generated/ui_draw.h"
#include "engine/ui/UiLinear.h"
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
#include "engine/markup/MarkupUiAlphaReadback.h"
#endif

namespace nemi::ui {
using namespace fledge::detail;

bool UiLinearComposite::init(gfx::Device& dev) {
    using namespace render::ui_draw::over_scene;
    dev_ = &dev;
    fl_str texts[]{given(kVertex), given(kFragment), given(kMetal)};
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ui_linear_open(door.door(), {texts, 3}, items(std::span(parts_)));
}
void UiLinearComposite::shutdown() {
    if (!dev_) return;
    gfx::DeviceDoor door(*dev_);
    const ThreadMemory memory;
    nemi_fdg_ui_linear_close(door.door(), items(std::span(parts_)));
    dev_ = nullptr;
}
bool UiLinearComposite::beginLayer(int w, int h) {
    if (!ready()) return false;
    gfx::DeviceDoor door(*dev_);
    const SmallMemory memory;
    return nemi_fdg_ui_linear_begin(door.door(), items(std::span(parts_)), w, h);
}
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
std::shared_ptr<markup::UiAlphaEvidence> UiLinearComposite::captureMarkupAlpha(markup::FrameKey frame) {
    if (!dev_ || parts_[7] != int(frame.width) || parts_[8] != int(frame.height)) return {};
    return markup::scheduleUiAlphaReadback(*dev_, frame, gfx::TextureHandle{uint32_t(parts_[4])});
}
#endif
void UiLinearComposite::composite(gfx::TextureHandle color, gfx::TextureHandle depth, int w, int h, bool drew) {
    gfx::DeviceDoor door(*dev_);
    const SmallMemory memory;
    nemi_fdg_ui_linear_lay(door.door(), items(std::span(parts_)), int32_t(color.id), int32_t(depth.id), w, h, drew);
}

} // namespace nemi::ui

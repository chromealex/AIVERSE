#include "LaunchScreens.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::string launchText(std::string_view what, const LaunchScreen& s) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_launch_text(given(what), {value(s.back), value(s.bar), s.scale, s.w, s.h, s.icon, s.moving}));
}

std::vector<int> launchSizes(std::string_view platform, float scale) {
    const EditorMemory memory;
    return copiedAs<int>(nemi_editor_fdg_launch_sizes(given(platform), scale));
}

LaunchStrip launchStrip(std::span<const float> times, int w, int h) {
    const EditorMemory memory;
    int32_t size[4]{};
    LaunchStrip out;
    out.px = copiedAs<uint8_t>(nemi_editor_fdg_launch_strip(items(times), w, h, items(std::span<int32_t>(size))));
    out.w = size[0];
    out.h = size[1];
    out.step = size[2];
    out.first = size[3];
    return out;
}

} // namespace nemi::fledge

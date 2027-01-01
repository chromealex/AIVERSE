#include "LaunchScreens.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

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

// What the windows of Linux and Windows share (and the events of Android): wishes for the window as numbers, events from Fledge (engine/system/fledge/desktop.fdg) and
// the frames until the program quits. Only for the platform files.
#pragma once
#include "engine/platform/KeyNames.h"
#include "engine/platform/PlatformCommon.h"
#include "engine/platform/WindowPresence.h"
#include "engine/gfx/Gfx.h"
#include "engine/pulse/PlatformTiming.h"
#include "engine/system/fledge/Glue.h"

#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace nemi::platform::detail {
using namespace native;

// The numbers that Fledge keeps for the window: window_x11.fdg, window_win32.fdg
using WindowRow = std::array<int64_t, 40>;
inline fl_arr_long given(WindowRow& row) { return {row.data(), int64_t(row.size())}; }

struct WindowWish : std::array<int32_t, 10> {
    WindowWish(const AppConfig& c, WindowPresence presence)
        : std::array<int32_t, 10>{c.width, c.height, c.minWidth, c.minHeight, c.resizable, c.keepAspect, int32_t(c.windowMode), int32_t(presence), state().touch,
                                  int(c.clearColor[0] * 255) | int(c.clearColor[1] * 255) << 8 | int(c.clearColor[2] * 255) << 16} {}
    operator fl_arr_int() { return {data(), int64_t(size())}; }
};

inline Event windowEvent(int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods, KeyCodes keys) {
    Event e;
    e.type = EventType(kind);
    if (e.type != EventType::Resized) e.x = x, e.y = y;
    e.mods = uint8_t(mods);
    e.repeat = (mods & 0x100) != 0;
    switch (e.type) {
    case EventType::MouseWheel: e.wheelX = a, e.wheelY = b; break;
    case EventType::MouseMove: e.deltaX = a, e.deltaY = b; break;
    case EventType::KeyDown: case EventType::KeyUp: e.key = keyFromCode(keys, static_cast<unsigned long>(code)); break;
    case EventType::Resized: break;
    case EventType::Char: e.codepoint = uint32_t(code); break;
    case EventType::TouchBegin: case EventType::TouchMove: case EventType::TouchEnd: case EventType::TouchCancel: e.touchId = code; break;
    default: e.button = int(code);
    }
    return e;
}

// Draws until the program quits. `events` hands over what happened and says whether the window can be seen; `present` shows a frame of
// OpenGL and `read` gets its pixels, bottom row first (Vulkan does both inside endFrame).
template <class Events, class Present, class Read>
void runFrames(gfx::Device& device, bool vulkan, Events&& events, Present&& present, Read&& read) {
    auto& S = state();
    const CaptureRequest capture = captureRequestFromEnv();
    const auto save = [&capture](int w, int h, const std::vector<uint8_t>& px, bool bottomUp) {
        if (!writePPM(capture.path, w, h, px.data(), bottomUp)) std::fprintf(stderr, "screenshot: cannot write %s\n", capture.path.c_str());
    };
    FrameClock clock(capture.active());
    for (long frame = 1; !S.quit;) {
        const bool seen = events();
        if (S.quit) break;
        if (!seen) { clock.reset(); continue; }
        const double dt = clock.tick(std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count());
        const bool last = capture.active() && frame++ >= capture.frames, wanted = last && !capture.path.empty();
        if (vulkan && wanted) device.captureNextFrame([&save](int w, int h, std::vector<uint8_t> px) { save(w, h, px, false); });
        pulse::timed(pulse::Phase::Begin, [&] { device.beginFrame(S.fbW, S.fbH); });
        if (S.cb.frame) S.cb.frame(device, dt);
        pulse::timed(pulse::Phase::End, [&] { device.endFrame(); });
        if (S.cb.afterFrame) S.cb.afterFrame(device);
        if (wanted && !vulkan) {
            std::vector<uint8_t> px(size_t(S.fbW) * size_t(S.fbH) * 4);
            read(px.data());
            save(S.fbW, S.fbH, px, true);
        }
        if (last) S.quit = true;
        if (!vulkan) pulse::timed(pulse::Phase::Present, present);
    }
    if (S.cb.shutdown) S.cb.shutdown();
}

} // namespace nemi::platform::detail

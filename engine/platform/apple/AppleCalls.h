// What the files of macOS and iOS share: calls of the library in engine/platform/apple/fledge. Only for those .cpp files.
#pragma once
#include "engine/platform/DesktopWindow.h"
#include "engine/platform/apple/fledge/generated/nemi_apple_fdg.h"

namespace nemi::platform::apple {

using native::given;
using native::text;

// Mouse events have a button and a way at any time, which windows of other systems give only for some.
inline Event event(int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods, KeyCodes keys) {
    Event e = detail::windowEvent(kind, x, y, a, b, code, mods, keys);
    if (e.type == EventType::MouseDown || e.type == EventType::MouseUp || e.type == EventType::MouseMove) e.button = int(code), e.deltaX = a, e.deltaY = b;
    return e;
}

inline void sized(void*, double w, double h, double scale) {
    auto& S = detail::state();
    S.winW = float(w), S.winH = float(h), S.scale = float(scale);
    S.fbW = int(w * scale), S.fbH = int(h * scale);
}

inline double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

// Downloads of packs, then replies and events of plugins
inline void beforeFrame() {
    pulse::timed(pulse::Phase::Content, [] { pollContent(); });
    pulse::timed(pulse::Phase::Plugins, [] { detail::pluginFrame(); });
}

} // namespace nemi::platform::apple

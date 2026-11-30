#pragma once
#include <windows.h>
#include <algorithm>
#include <span>

namespace aiverse::studio {
// The native surface (Scene, Game, FX) inside window that has keyboard focus, or null when focus is elsewhere
// (the web view). A surface that was hidden or moved to another window no longer counts.
inline HWND surfaceFocus(HWND window, HWND focus, std::span<const HWND> surfaces) {
    const bool surface = std::find(surfaces.begin(), surfaces.end(), focus) != surfaces.end();
    return focus && surface && IsChild(window, focus) && IsWindowVisible(focus) ? focus : nullptr;
}
}

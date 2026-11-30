#pragma once
#include <windows.h>

namespace aiverse::studio {
// GetAsyncKeyState reads physical buttons; with swapped buttons the primary button is the physical right one.
inline int primaryButtonKey(bool swapped) { return swapped ? VK_RBUTTON : VK_LBUTTON; }
inline bool primaryButtonDown() {
    return (GetAsyncKeyState(primaryButtonKey(GetSystemMetrics(SM_SWAPBUTTON) != 0)) & 0x8000) != 0;
}
}

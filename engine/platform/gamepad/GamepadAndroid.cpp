// Android: gamepads from the input queue. engine/system/fledge/android_input.fdg reads the events and keeps the pads in the order in which they send
// something first; PlatformAndroid.cpp hands it every event.
#include "engine/platform/android/AndroidGame.h"

namespace nemi::platform::detail {

void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]) {
    for (int i = 0; i < kMaxGamepads; i++) {
        const float* row = &androidPads[size_t(i * kPadCells)];
        GamepadState& p = pads[i];
        p.connected = row[0] != 0;
        p.name = p.connected ? "Gamepad" : "";
        for (int b = 0; b < int(PadButton::Count); b++) p.buttons[b] = row[1 + b] != 0;
        for (int a = 0; a < int(PadAxis::Count); a++) p.axes[a] = row[1 + int(PadButton::Count) + a];
    }
}

} // namespace nemi::platform::detail

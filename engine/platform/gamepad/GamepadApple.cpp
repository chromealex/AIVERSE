// macOS and iOS: GameController (Xbox, PlayStation, Switch Pro, MFi pads), controllers in the order they came. The calls of the system are Fledge
// (engine/platform/apple/fledge/apple/small.fdg).
#include "engine/platform/Gamepad.h"
#include "engine/platform/apple/AppleCalls.h"

namespace nemi::platform::detail {

void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]) {
    int32_t buttons[kMaxGamepads];
    float axes[kMaxGamepads][int(PadAxis::Count)];
    nemi_apple_fdg_read_pads({buttons, kMaxGamepads}, {axes[0], kMaxGamepads * int64_t(PadAxis::Count)});
    for (int i = 0; i < kMaxGamepads; i++) {
        GamepadState& p = pads[i];
        p.connected = buttons[i] >= 0;
        if (!p.connected) continue;
        if (p.name.empty()) p.name = apple::text(nemi_apple_fdg_vendor(i));
        for (int b = 0; b < int(PadButton::Count); b++) p.buttons[b] = buttons[i] >> b & 1;
        std::copy(std::begin(axes[i]), std::end(axes[i]), p.axes);
    }
}

} // namespace nemi::platform::detail

// Windows: the four places of XInput, in Fledge (engine/system/fledge/pads.fdg). Pads that only DirectInput knows (old generic joysticks)
// are not read.
#include "engine/platform/Gamepad.h"
#include "engine/system/fledge/Glue.h"

#include <algorithm>
#include <chrono>
#include <iterator>

namespace nemi::platform::detail {
using namespace native;

void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]) {
    static int64_t row[10];
    const Memory memory;
    const int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    bool buttons[kMaxGamepads][16] = {};
    float axes[kMaxGamepads][std::extent_v<decltype(GamepadState::axes)>];
    int known = 0;
    for (int i = 0; i < kMaxGamepads; ++i) known |= int(pads[i].connected) << i;
    const int there = nemi_system_fdg_xinput_poll({row, 10}, known, now, {buttons[0], sizeof buttons}, {axes[0], int64_t(sizeof axes / sizeof(float))});
    for (int i = 0; i < kMaxGamepads; ++i) {
        GamepadState& p = pads[i];
        const bool connected = there >> i & 1;
        if (connected) {
            if (!p.connected) p.name = "XInput controller";
            std::copy_n(buttons[i], std::size(p.buttons), p.buttons);
            std::copy_n(axes[i], std::size(p.axes), p.axes);
        }
        p.connected = connected;
    }
}

} // namespace nemi::platform::detail

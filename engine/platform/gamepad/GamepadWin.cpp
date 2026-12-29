// Windows: the four places of XInput, in Fledge (engine/system/fledge/pads.fdg). Pads that only DirectInput knows (old generic joysticks)
// are not read.
#include "engine/platform/Gamepad.h"
#include "engine/system/fledge/Glue.h"

#include <chrono>

namespace nemi::platform::detail {
using namespace native;

void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]) {
    static int64_t row[8];
    const Memory memory;
    const int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    for (int i = 0; i < kMaxGamepads; ++i) {
        GamepadState& p = pads[i];
        if (!p.connected && now < row[4 + i]) continue;   // an empty place is slow to ask
        const bool there = nemi_system_fdg_xinput_read({row, 8}, i, now, {p.buttons, int64_t(std::size(p.buttons))}, {p.axes, int64_t(std::size(p.axes))});
        if (there && !p.connected) p.name = "XInput controller";
        p.connected = there;
    }
}

} // namespace nemi::platform::detail

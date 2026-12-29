// Linux joystick devices (/dev/input/js0..3), looked for again every two seconds: Fledge, engine/system/fledge/pads.fdg.
#include "engine/platform/Gamepad.h"
#include "engine/system/fledge/Glue.h"

#include <chrono>

namespace nemi::platform::detail {
using namespace native;

void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]) {
    static int64_t row[20];
    const int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    const Memory memory;
    if (now - row[16] > 2000) nemi_system_fdg_pads_find({row, 20}, now, {[](void* all, int32_t i, fl_str name) {
        GamepadState& p = static_cast<GamepadState*>(all)[i];
        p = GamepadState{};
        p.name = text(name);
        p.connected = true;
    }, pads});
    for (int i = 0; i < kMaxGamepads; ++i)
        if (pads[i].connected && !nemi_system_fdg_pads_read({row, 20}, i, {pads[i].buttons, int64_t(std::size(pads[i].buttons))}, {pads[i].axes, int64_t(std::size(pads[i].axes))})) pads[i].connected = false;
}

} // namespace nemi::platform::detail

// Platforms without a gamepad backend: no pads.
#include "engine/platform/Gamepad.h"

namespace nemi::platform::detail {
void pollGamepadBackend(GamepadState (&)[kMaxGamepads]) {}
} // namespace nemi::platform::detail

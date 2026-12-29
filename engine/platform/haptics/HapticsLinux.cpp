// Linux: force feedback of the event device beside a joystick, in Fledge (engine/system/fledge/pads.fdg).
#include "PadMotors.h"

namespace nemi::platform::haptics::detail {
namespace {
int64_t g_row[20];

bool ready(int slot) {
    const native::Memory memory;
    return nemi_system_fdg_pads_motors({g_row, 20}, slot, slot >= 0 && slot < kMaxGamepadDevices && platform::gamepad(slot).connected);
}
int devices(DeviceInfo* out, int max) { return padDevices(out, max, ready); }
void motors(int slot, float low, float high) {
    const native::Memory memory;
    if (ready(slot)) nemi_system_fdg_pads_shake({g_row, 20}, slot, low, high);
}
void stop(int slot) { motors(slot, 0, 0); }
} // namespace

const Backend& platformBackend() {
    static const Backend b{"evdev", devices, motors, nullptr, stop};
    return b;
}
} // namespace nemi::platform::haptics::detail

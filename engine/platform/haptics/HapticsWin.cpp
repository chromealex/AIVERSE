// Windows: the two motors of the four places of XInput, in Fledge (engine/system/fledge/pads.fdg).
#include "PadMotors.h"

namespace nemi::platform::haptics::detail {
namespace {
int64_t g_row[8];

int devices(DeviceInfo* out, int max) {
    const native::Memory memory;
    if (!nemi_system_fdg_xinput_motors({g_row, 8})) return 0;
    return padDevices(out, max, [](int i) { return platform::gamepad(i).connected; });
}
void motors(int device, float low, float high) {
    const native::Memory memory;
    if (device >= 0 && device < kMaxGamepadDevices) nemi_system_fdg_xinput_shake({g_row, 8}, device, low, high);
}
void stop(int device) { motors(device, 0, 0); }
} // namespace

const Backend& platformBackend() {
    static const Backend b{"xinput", devices, motors, nullptr, stop};
    return b;
}
} // namespace nemi::platform::haptics::detail

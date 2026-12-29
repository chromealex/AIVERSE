// macOS and iOS: the motors of gamepads and the Taptic Engine of an iPhone through Core Haptics. The calls of the system are Fledge
// (engine/platform/apple/fledge/apple/haptics.fdg).
#include "engine/platform/Haptics.h"
#include "engine/platform/apple/AppleCalls.h"

namespace nemi::platform::haptics::detail {
namespace {
enum Order { kDevice, kPhone, kMotors, kAdd, kPlay, kStopPhone };   // haptics.fdg

int order(Order what, int slot = 0, float x = 0, float y = 0, float z = 0) {
    static const auto devices = [] {
        const auto f = nemi_apple_fdg_haptics();
        nemi_apple_fdg_keep();
        return f;
    }();
    return devices.fn(devices.ctx, what, slot, x, y, z);
}

int devices(DeviceInfo* out, int max) {
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++)
        if (const int motors = order(kDevice, i)) out[n++] = {i, DeviceKind::Gamepad, apple::text(nemi_apple_fdg_vendor(i)), motors == 2, true};
    if (n < max && order(kPhone)) out[n++] = {kPhoneDevice, DeviceKind::Phone, "Taptic Engine", false, true};
    return n;
}

void motors(int device, float low, float high) { order(kMotors, device, low, high); }

void pattern(int device, const Pattern& p) {
    if (device != kPhoneDevice) return;
    for (size_t i = 0; i < p.ms.size(); i++) order(kAdd, 0, float(p.ms[i]), p.amplitude[i] / 255.0f, p.sharpness[i] / 255.0f);
    order(kPlay);
}

void stop(int device) { device == kPhoneDevice ? order(kStopPhone) : order(kMotors, device); }
} // namespace

const Backend& platformBackend() {
    static const Backend b{"corehaptics", devices, motors, pattern, stop};
    return b;
}
} // namespace nemi::platform::haptics::detail

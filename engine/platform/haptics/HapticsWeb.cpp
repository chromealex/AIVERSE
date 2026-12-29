// Web: the motors of pads (vibrationActuator: Chrome, Edge, Firefox) and navigator.vibrate of a phone, which knows only on and off. Safari has
// neither. The calls are Fledge (engine/platform/web/fledge/web/devices.fdg).
#include "engine/platform/Haptics.h"
#include "engine/platform/web/fledge/generated/nemi_web_fdg.h"

namespace nemi::platform::haptics::detail {
namespace {
constexpr int kPhoneBit = 16;

int devices(DeviceInfo* out, int max) {
    const int found = nemi_web_fdg_vibrating();
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++)
        if (found & (1 << i)) { out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = "Gamepad"; out[n].dualMotor = true; out[n].amplitude = true; n++; }
    if ((found & kPhoneBit) && n < max) { out[n].index = kPhoneDevice; out[n].kind = DeviceKind::Phone; out[n].name = "navigator.vibrate"; out[n].dualMotor = false; out[n].amplitude = false; n++; }
    return n;
}
void motors(int device, float low, float high) {
    if (device >= 0 && device < kMaxGamepadDevices) nemi_web_fdg_motors(device, low, high);
}
void pattern(int device, const Pattern& p) {
    if (device == kPhoneDevice)
        nemi_web_fdg_vibrate({const_cast<uint16_t*>(p.ms.data()), int64_t(p.ms.size())}, {const_cast<uint8_t*>(p.amplitude.data()), int64_t(p.amplitude.size())});
}
void stop(int device) {
    if (device == kPhoneDevice) nemi_web_fdg_still();
    else motors(device, 0, 0);
}
} // namespace

const Backend& platformBackend() {
    static const Backend b{"web", devices, motors, pattern, stop};
    return b;
}
} // namespace nemi::platform::haptics::detail

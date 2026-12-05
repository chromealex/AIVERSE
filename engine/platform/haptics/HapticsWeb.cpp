// Web: Gamepad API vibrationActuator ("dual-rumble", Chrome / Edge / Firefox with standard pads) and
// navigator.vibrate for the phone (Android browsers; on/off only, so amplitude becomes a pulse-width
// pattern). Safari has neither: no devices, nothing happens.
#include "engine/platform/Haptics.h"

#include <emscripten.h>

#include <algorithm>
#include <vector>

namespace aiverse::platform::haptics::detail {
namespace {
// bit i: gamepad i has a dual-rumble actuator; bit 4: navigator.vibrate exists on a touch device
EM_JS(int, aiverse_web_haptic_devices, (), {
    var mask = 0;
    var pads = navigator.getGamepads ? navigator.getGamepads() : [];
    for (var i = 0; i < 4; i++) {
        var p = pads[i];
        if (p && p.connected && p.vibrationActuator && p.vibrationActuator.playEffect) mask |= 1 << i;
    }
    if (typeof navigator.vibrate === 'function' && ('ontouchstart' in window || navigator.maxTouchPoints > 0)) mask |= 16;
    return mask;
});
EM_JS(void, aiverse_web_rumble, (int index, float low, float high), {
    var pads = navigator.getGamepads ? navigator.getGamepads() : [];
    var p = pads[index];
    if (!p || !p.vibrationActuator || !p.vibrationActuator.playEffect) return;
    try {
        if (low <= 0 && high <= 0) { if (p.vibrationActuator.reset) p.vibrationActuator.reset(); return; }
        p.vibrationActuator.playEffect('dual-rumble', { startDelay: 0, duration: 250, strongMagnitude: low, weakMagnitude: high }).catch(function() {});
    } catch (e) {}
});
EM_JS(void, aiverse_web_vibrate, (const int* ms, int count), {
    if (typeof navigator.vibrate !== 'function') return;
    var pattern = [];
    for (var i = 0; i < count; i++) pattern.push(HEAP32[(ms >> 2) + i]);
    try { navigator.vibrate(count ? pattern : 0); } catch (e) {}
});

int devices(DeviceInfo* out, int max) {
    const int mask = aiverse_web_haptic_devices();
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++)
        if (mask & (1 << i)) { out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = "Gamepad"; out[n].dualMotor = true; out[n].amplitude = true; n++; }
    if ((mask & 16) && n < max) { out[n].index = kPhoneDevice; out[n].kind = DeviceKind::Phone; out[n].name = "navigator.vibrate"; out[n].dualMotor = false; out[n].amplitude = false; n++; }
    return n;
}

void motors(int device, float low, float high) {
    if (device >= 0 && device < kMaxGamepadDevices) aiverse_web_rumble(device, std::clamp(low, 0.f, 1.f), std::clamp(high, 0.f, 1.f));
}

// on/off pattern: each step becomes on for amplitude share of its length (at least 10 ms), off for the rest
void pattern(int device, const Pattern& p) {
    if (device != kPhoneDevice) return;
    std::vector<int> ms;
    for (size_t i = 0; i < p.ms.size(); ++i) {
        const int len = p.ms[i];
        int on = p.amplitude[i] == 0 ? 0 : std::max(10, len * p.amplitude[i] / 255);
        on = std::min(on, len);
        if (ms.size() % 2 == 1) ms.push_back(0);   // keep on/off alternation: the pattern starts "on"
        ms.push_back(on);
        ms.push_back(len - on);
    }
    while (!ms.empty() && ms.back() == 0) ms.pop_back();
    if (!ms.empty()) aiverse_web_vibrate(ms.data(), int(ms.size()));
}

void stop(int device) {
    if (device == kPhoneDevice) aiverse_web_vibrate(nullptr, 0);
    else motors(device, 0, 0);
}
} // namespace

const Backend& platformBackend() {
    static const Backend b{"web", devices, motors, pattern, stop};
    return b;
}
} // namespace aiverse::platform::haptics::detail

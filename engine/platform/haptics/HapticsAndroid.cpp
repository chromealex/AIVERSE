// Android: the phone's Vibrator (VibrationEffect.createWaveform, API 26 = the template's minSdk) and the
// vibrators of gamepads (InputDevice.getVibrator, one motor: low/high become one level) through
// NemiActivity (platform/android/template, called through engine/system/fledge/activity.fdg). Needs android.permission.VIBRATE
// (a normal permission in the template manifest). Java exceptions are cleared: haptics never stop a game.
#include "engine/platform/Haptics.h"
#include "engine/platform/android/AndroidGame.h"

#include <algorithm>
#include <cmath>

namespace nemi::platform::haptics::detail {
namespace {
using platform::detail::callActivity;

int g_phone = -1;                 // NemiActivity.hapticPhone(): 0 none, 1 on/off, 2 amplitude
int32_t g_padId[kMaxGamepadDevices] = {-1, -1, -1, -1};
bool g_padVib[kMaxGamepadDevices] = {};

int devices(DeviceInfo* out, int max) {
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++) {
        const int32_t id = int32_t(platform::detail::androidInput[size_t(17 + i)] - 1);
        if (id != g_padId[i]) {   // a new pad in the slot: ask once whether it has a vibrator
            g_padId[i] = id;
            g_padVib[i] = id >= 0 && callActivity("hapticPadAvailable", "(I)Z", {}, {id}) > 0;
        }
        if (id < 0 || !g_padVib[i]) continue;
        out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = platform::gamepad(i).name; out[n].dualMotor = false; out[n].amplitude = true;
        n++;
    }
    if (g_phone < 0) g_phone = int(std::max<int64_t>(callActivity("hapticPhone", "()I"), 0));
    if (g_phone > 0 && n < max) {
        out[n].index = kPhoneDevice; out[n].kind = DeviceKind::Phone; out[n].name = "Vibrator"; out[n].dualMotor = false; out[n].amplitude = g_phone == 2;
        n++;
    }
    return n;
}

void motors(int device, float low, float high) {
    if (device < 0 || device >= kMaxGamepadDevices || g_padId[device] < 0) return;
    const int amp = int(std::lround(std::clamp(std::max(low, high), 0.f, 1.f) * 255.f));
    callActivity("hapticPad", "(III)V", {}, {g_padId[device], amp > 0 ? 250 : 0, amp});
}

void pattern(int device, const Pattern& p) {
    if (device != kPhoneDevice || p.ms.empty()) return;
    std::vector<int64_t> numbers{int64_t(p.ms.size())};   // two arrays, each behind its length
    numbers.insert(numbers.end(), p.ms.begin(), p.ms.end());
    numbers.push_back(int64_t(p.amplitude.size()));
    numbers.insert(numbers.end(), p.amplitude.begin(), p.amplitude.end());
    callActivity("hapticPattern", "([J[I)V", {}, std::move(numbers));
}

void stop(int device) {
    if (device == kPhoneDevice) callActivity("hapticCancel", "()V");
    else motors(device, 0, 0);
}
} // namespace

const Backend& platformBackend() {
    static const Backend b{"android", devices, motors, pattern, stop};
    return b;
}
} // namespace nemi::platform::haptics::detail

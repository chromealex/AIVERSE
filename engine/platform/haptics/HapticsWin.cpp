// Windows: XInputSetState on the four XInput slots (the same DLL GamepadWin.cpp loads at run time; nothing
// is linked). XInput has two motors: wLeftMotorSpeed is the large (low) one, wRightMotorSpeed the small one.
#include "engine/platform/Haptics.h"
#include "engine/platform/Gamepad.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <xinput.h>

#include <algorithm>
#include <cstdio>

namespace aiverse::platform::haptics::detail {
namespace {
using SetStateFn = DWORD(WINAPI*)(DWORD, XINPUT_VIBRATION*);
SetStateFn g_set = nullptr;
bool g_tried = false;

SetStateFn setter() {
    if (!g_tried) {
        g_tried = true;
        HMODULE m = LoadLibraryA("xinput1_4.dll");
        if (!m) m = LoadLibraryA("xinput9_1_0.dll");
        if (m) g_set = reinterpret_cast<SetStateFn>(reinterpret_cast<void*>(GetProcAddress(m, "XInputSetState")));
    }
    return g_set;
}

int devices(DeviceInfo* out, int max) {
    if (!setter()) return 0;
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++) {
        const auto& p = platform::gamepad(i);
        if (!p.connected) continue;
        out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = p.name; out[n].dualMotor = true; out[n].amplitude = true;
        n++;
    }
    return n;
}

void motors(int device, float low, float high) {
    auto set = setter();
    if (!set || device < 0 || device >= kMaxGamepadDevices) return;
    XINPUT_VIBRATION v{};
    v.wLeftMotorSpeed = WORD(std::clamp(low, 0.f, 1.f) * 65535.f);
    v.wRightMotorSpeed = WORD(std::clamp(high, 0.f, 1.f) * 65535.f);
    set(DWORD(device), &v);
}

void stop(int device) { motors(device, 0, 0); }
} // namespace

const Backend& platformBackend() {
    static const Backend b{"xinput", devices, motors, nullptr, stop};
    return b;
}
} // namespace aiverse::platform::haptics::detail

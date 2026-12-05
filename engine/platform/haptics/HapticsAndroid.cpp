// Android: the phone's Vibrator (VibrationEffect.createWaveform, API 26 = the template's minSdk) and the
// vibrators of gamepads (InputDevice.getVibrator, one motor: low/high become one level) through
// AiverseActivity (platform/android/template, JNI on the game thread). Needs android.permission.VIBRATE
// (a normal permission in the template manifest). Java exceptions are cleared: haptics never stop a game.
#include "engine/platform/Haptics.h"
#include "engine/platform/Gamepad.h"

#include <jni.h>

#include <algorithm>
#include <cmath>
#include <vector>

namespace aiverse::platform::detail {
JNIEnv* androidGameThreadEnv();          // PlatformAndroid.cpp
jobject androidActivity();
int32_t androidGamepadDeviceId(int slot);   // GamepadAndroid.cpp
} // namespace aiverse::platform::detail

namespace aiverse::platform::haptics::detail {
namespace {
int g_phone = -1;                 // AiverseActivity.hapticPhone(): 0 none, 1 on/off, 2 amplitude
int32_t g_padId[kMaxGamepadDevices] = {-1, -1, -1, -1};
bool g_padVib[kMaxGamepadDevices] = {};

bool call(const char* name, const char* sig, auto&& invoke) {
    JNIEnv* env = platform::detail::androidGameThreadEnv();
    jobject act = platform::detail::androidActivity();
    if (!env || !act) return false;
    jclass cls = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(cls, name, sig);
    if (m) invoke(env, act, m);
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(cls);
    return m != nullptr;
}

int devices(DeviceInfo* out, int max) {
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++) {
        const int32_t id = platform::detail::androidGamepadDeviceId(i);
        if (id != g_padId[i]) {   // a new pad in the slot: ask once whether it has a vibrator
            g_padId[i] = id;
            g_padVib[i] = false;
            if (id >= 0) call("hapticPadAvailable", "(I)Z", [&](JNIEnv* env, jobject act, jmethodID m) { g_padVib[i] = env->CallBooleanMethod(act, m, jint(id)); });
        }
        if (id < 0 || !g_padVib[i]) continue;
        out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = platform::gamepad(i).name; out[n].dualMotor = false; out[n].amplitude = true;
        n++;
    }
    if (g_phone < 0) {
        g_phone = 0;
        call("hapticPhone", "()I", [&](JNIEnv* env, jobject act, jmethodID m) { g_phone = env->CallIntMethod(act, m); });
    }
    if (g_phone > 0 && n < max) {
        out[n].index = kPhoneDevice; out[n].kind = DeviceKind::Phone; out[n].name = "Vibrator"; out[n].dualMotor = false; out[n].amplitude = g_phone == 2;
        n++;
    }
    return n;
}

void motors(int device, float low, float high) {
    if (device < 0 || device >= kMaxGamepadDevices || g_padId[device] < 0) return;
    const int amp = int(std::lround(std::clamp(std::max(low, high), 0.f, 1.f) * 255.f));
    call("hapticPad", "(III)V", [&](JNIEnv* env, jobject act, jmethodID m) { env->CallVoidMethod(act, m, jint(g_padId[device]), jint(amp > 0 ? 250 : 0), jint(amp)); });
}

void pattern(int device, const Pattern& p) {
    if (device != kPhoneDevice || p.ms.empty()) return;
    call("hapticPattern", "([J[I)V", [&](JNIEnv* env, jobject act, jmethodID m) {
        const jsize n = jsize(p.ms.size());
        jlongArray t = env->NewLongArray(n);
        jintArray a = env->NewIntArray(n);
        if (!t || !a) return;
        std::vector<jlong> tv(p.ms.begin(), p.ms.end());
        std::vector<jint> av(p.amplitude.begin(), p.amplitude.end());
        env->SetLongArrayRegion(t, 0, n, tv.data());
        env->SetIntArrayRegion(a, 0, n, av.data());
        env->CallVoidMethod(act, m, t, a);
        env->DeleteLocalRef(t);
        env->DeleteLocalRef(a);
    });
}

void stop(int device) {
    if (device == kPhoneDevice) call("hapticCancel", "()V", [&](JNIEnv* env, jobject act, jmethodID m) { env->CallVoidMethod(act, m); });
    else motors(device, 0, 0);
}
} // namespace

const Backend& platformBackend() {
    static const Backend b{"android", devices, motors, pattern, stop};
    return b;
}
} // namespace aiverse::platform::haptics::detail

// The Android files that need no NDK (engine/platform/android/ActivityAndroid.cpp, HapticsAndroid.cpp, GamepadAndroid.cpp) on the Java of this
// computer. The classes in tests/fledge/java stand in for the activity and for Android's own. The events of keys, mice, fingers and pads come
// from functions of this file with the names of libandroid's. The sum is that of the C++ with JNI that the Fledge code took the place of.
#include "engine/platform/CameraPermission.h"
#include "engine/platform/Gamepad.h"
#include "engine/platform/Haptics.h"
#include "engine/platform/Microphone.h"
#include "engine/platform/PlatformCommon.h"
#include "engine/platform/Plugins.h"
#include "engine/platform/SystemSpeech.h"
#include "engine/platform/android/AndroidGame.h"
#include "engine/system/fledge/Glue.h"
#include "tests/fledge/java/Machine.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi;

struct Played {   // an AInputEvent
    int kind, device, source, action, code, meta, repeat, tool, buttons, fingers;
    int id[4];
    float x[4], y[4], axes[24];
};
#define API extern "C" __attribute__((visibility("default")))
API int AInputEvent_getType(const Played* e) { return e->kind; }
API int AInputEvent_getDeviceId(const Played* e) { return e->device; }
API int AInputEvent_getSource(const Played* e) { return e->source; }
API int AKeyEvent_getAction(const Played* e) { return e->action; }
API int AKeyEvent_getKeyCode(const Played* e) { return e->code; }
API int AKeyEvent_getMetaState(const Played* e) { return e->meta; }
API int AKeyEvent_getRepeatCount(const Played* e) { return e->repeat; }
API int AMotionEvent_getAction(const Played* e) { return e->action; }
API int AMotionEvent_getMetaState(const Played* e) { return e->meta; }
API size_t AMotionEvent_getPointerCount(const Played* e) { return size_t(e->fingers); }
API int AMotionEvent_getPointerId(const Played* e, size_t i) { return e->id[i]; }
API int AMotionEvent_getToolType(const Played* e, size_t) { return e->tool; }
API int AMotionEvent_getButtonState(const Played* e) { return e->buttons; }
API float AMotionEvent_getX(const Played* e, size_t i) { return e->x[i]; }
API float AMotionEvent_getY(const Played* e, size_t i) { return e->y[i]; }
API float AMotionEvent_getAxisValue(const Played* e, int32_t axis, size_t) { return e->axes[axis]; }

namespace nemi::platform {
GamepadState testPads[kMaxGamepads];
const GamepadState& gamepad(int index) { return testPads[index]; }
namespace detail {
State& state() { static State s; return s; }
}
}

namespace {

constexpr uint64_t kWant = 0xc63501a594495570ull;
uint64_t g_sum = 0xcbf29ce484222325ull;
bool g_say;
uint32_t g_random = 17;

uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}
void line(const std::string& s) {
    if (g_say) std::printf("%s\n", s.c_str());
    for (const char c : s) g_sum = (g_sum ^ uint8_t(c)) * 0x100000001b3ull;
}
std::string number(double v) {
    char out[32];
    std::snprintf(out, sizeof out, "%g ", v);
    return out;
}

} // namespace
void nemi::plugins::detail::completeCall(uint64_t id, bool ok, const std::string& text) { line("answer " + std::to_string(id) + (ok ? " yes " : " no ") + text); }
namespace {

void events(int count) {
    auto& pads = platform::testPads;
    const int keys[] = {4, 5, 19, 20, 21, 22, 24, 29, 35, 47, 54, 61, 62, 66, 67, 77, 96, 97, 99, 100, 102, 103, 106, 107, 108, 109, 110, 113, 131, 999, 1000, 3000};
    const int metas[] = {0, 0, 1, 2, 0x1000, 0x10000, 0x1001};
    for (int i = 0; i < count; ++i) {
        Played e{};
        const bool pad = chance(4) == 0;
        e.kind = chance(20) == 0 ? 3 : 1 + int(chance(2));
        e.device = pad ? int(chance(6)) * 3 : 0;
        e.source = pad ? (chance(2) ? 0x401 : 0x1000010) : chance(2) ? 0x101 : 0x1002;
        e.action = e.kind == 1 ? int(chance(3)) : int(chance(14));
        e.code = keys[chance(32)];
        e.meta = metas[chance(7)];
        e.repeat = int(chance(3));
        e.tool = chance(3) == 0 ? 3 : 1;
        e.buttons = int(chance(8));
        e.fingers = 1 + int(chance(4));
        if (e.action == 5 || e.action == 6) e.action |= int(chance(uint32_t(e.fingers))) << 8;
        for (int f = 0; f < 4; ++f) e.id[f] = (f + int(chance(2))) % 5, e.x[f] = float(chance(24000)) / 10, e.y[f] = float(chance(10800)) / 10;
        for (float& a : e.axes) a = float(int(chance(21)) - 10) / 10;
        std::string held;
        const int took = platform::detail::androidEvent(&e, chance(2) ? 2.75f : 1.0f);
        held = std::to_string(platform::detail::androidHeld.touches()) + " " + std::to_string(platform::detail::androidHeld.keys());
        line("took " + std::to_string(took) + " held " + held);
        platform::detail::pollGamepadBackend(pads);
        std::string s;
        for (const auto& p : pads) {
            s += p.connected ? p.name + " " : "- ";
            for (const bool b : p.buttons) s += b ? '1' : '0';
            for (const float a : p.axes) s += " " + number(a);
        }
        line(s);
    }
}

void calls(int mood) {
    const std::string texts[] = {"", "plain", "h\xC3\xA9\xE2\x82\xAC", "\xF0\x9F\x98\x80 smile", "https://example.com/a?b=c", "a\nb\tc", "\xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82"};
    line("mood " + std::to_string(mood));
    platform::detail::showSoftKeyboard(mood % 2 == 0, {});
    line("speech " + std::to_string(platform::systemSpeechAvailable()) + std::to_string(platform::systemScreenReaderActive()));
    platform::systemSpeechStop();
    platform::detail::state().clipboard = "own";
    line("paste " + platform::clipboardText());
    line("camera " + std::to_string(int(platform::camera::permission())) + " microphone " + std::to_string(int(platform::microphone::permission())));
    platform::camera::request();
    platform::microphone::request();
    for (const auto& t : texts) {
        line("speak " + std::to_string(platform::systemSpeak(t, "de", mood % 2 == 1)));
        platform::setClipboardText(t);
        line("open " + std::to_string(platform::openUrl(t)));
        line("plugin " + std::to_string(platform::androidPlugins().available(t)));
        platform::androidPlugins().call(t, "method", t + "!", 0x123456789aull);
    }
    for (const size_t n : {0, 1, 5, 7, 3000}) line("png " + std::to_string(platform::setClipboardPng(std::vector<uint8_t>(n, uint8_t(n)))));
    const auto& haptics = platform::haptics::detail::platformBackend();
    platform::haptics::DeviceInfo found[8];
    const int n = haptics.devices(found, 8);
    for (int i = 0; i < n; ++i) line(found[i].name + " " + std::to_string(found[i].index) + std::to_string(found[i].amplitude));
    for (int i = -1; i < 6; ++i) {
        haptics.motors(i, float(i) * 0.2f, 0.3f);
        haptics.stop(i);
    }
    platform::haptics::Pattern p;
    p.ms = {0, 20, 30, 400};
    p.amplitude = {0, 255, 0, 80};
    haptics.pattern(platform::haptics::kPhoneDevice, p);
    haptics.stop(platform::haptics::kPhoneDevice);
}

std::string tell(const java::Machine& java, int64_t game, std::string name, std::string kind, int64_t number = 0) {
    const native::Memory memory;
    std::string out;
    int64_t known = 0;
    nemi_system_fdg_activity_call(int64_t(reinterpret_cast<intptr_t>(java.vm())), game, {&known, 1}, native::given(name), native::given(kind), {}, {&number, 1}, native::into(out));
    return out;
}

} // namespace

int main(int argc, char** argv) {
    g_say = argc > 1;
    java::Machine java;
    if (!java.start(argc > 2 ? argv[2] : NEMI_TEST_CLASSES)) {
        std::printf("no Java here: skipped\n");
        return 0;
    }
    const int64_t game = java.make("software/nemi/platform/Game");
    if (game == 0) {
        std::printf("no compiler of Java here: skipped\n");
        return 0;
    }
    platform::detail::androidGame = {int64_t(reinterpret_cast<intptr_t>(java.vm())), game, {}};
    platform::detail::state().cb.event = [](const platform::Event& e) {
        line("event " + std::to_string(int(e.type)) + " " + number(double(e.x)) + number(double(e.y)) + number(double(e.wheelX)) + number(double(e.wheelY)) + std::to_string(int(e.key)) + " " +
             std::to_string(e.mods) + " " + std::to_string(e.repeat) + " " + std::to_string(e.codepoint) + " " + std::to_string(e.touchId) + " " + std::to_string(e.button));
    };
    events(3000);
    for (const int mood : {0, 1, 2, 3, 4, 9}) {
        tell(java, game, "setMood", "(I)V", mood);
        calls(mood);
        tell(java, game, "setMood", "(I)V", 0);
        line(tell(java, game, "take", "()Ljava/lang/String;"));
    }
    if (g_say) std::printf("0x%016llx\n", static_cast<unsigned long long>(g_sum));
    if (g_sum != kWant) std::printf("0x%016llx\n", static_cast<unsigned long long>(g_sum));
    return g_sum != kWant;
}

// What the platform of Android asks of Java and of the input queue: the keyboard on the screen, the clipboard, links, speech, plugins, permissions
// and events. The calls are Fledge code (engine/system/fledge/activity.fdg, android_input.fdg). Nothing here needs the NDK, so
// tests/fledge/android_activity.cpp runs it on the Java of a desktop. An older activity without a method has the answer of "no".
#include "AndroidGame.h"
#include "engine/platform/CameraPermission.h"
#include "engine/platform/DesktopWindow.h"
#include "engine/platform/Microphone.h"
#include "engine/platform/Plugins.h"
#include "engine/platform/SystemSpeech.h"

namespace nemi::platform {
using detail::callActivity;
using detail::state;

namespace detail {
void showSoftKeyboard(bool show, const TextInputArea&) { callActivity("showTextInput", "(Z)V", {}, {show}); }

bool androidEvent(const void* event, float density) {
    const native::Memory memory;
    return nemi_system_fdg_android_event({androidInput.data(), int64_t(androidInput.size())}, {androidPads.data(), int64_t(androidPads.size())}, const_cast<void*>(event), androidGame.vm, density,
        {[](void*, int32_t key) { return keyFromCode(KeyCodes::Android, static_cast<unsigned long>(key)) != Key::Unknown; }, nullptr},
        {[](void*, int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods) {
            const Event e = windowEvent(kind, x, y, a, b, code, mods, KeyCodes::Android);
            switch (e.type) {
            case EventType::KeyDown: androidHeld.keyDown(int(e.key)); break;
            case EventType::KeyUp: androidHeld.keyUp(int(e.key)); break;
            case EventType::TouchBegin: case EventType::TouchMove: androidHeld.touchMove(int32_t(e.touchId), e.x, e.y); break;
            case EventType::TouchEnd: case EventType::TouchCancel: androidHeld.touchEnd(int32_t(e.touchId)); break;
            default: break;
            }
            dispatch(e);
        }, nullptr});
}
} // namespace detail

bool systemSpeechAvailable() { return callActivity("ttsAvailable", "()Z") > 0; }
bool systemSpeak(const std::string& text, const std::string& lang, bool interrupt) {
    return !text.empty() && callActivity("ttsSpeak", "(Ljava/lang/String;Ljava/lang/String;Z)Z", {text, lang}, {interrupt}) > 0;
}
void systemSpeechStop() { callActivity("ttsStop", "()V"); }
bool systemScreenReaderActive() { return callActivity("screenReaderActive", "()Z") > 0; }

std::string clipboardText() {
    std::string out = state().clipboard;
    callActivity("clipboardText", "()Ljava/lang/String;", {}, {}, &out);
    return out;
}
void setClipboardText(const std::string& s) {
    state().clipboard = s;
    callActivity("setClipboardText", "(Ljava/lang/String;)V", {s});
}
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
bool setClipboardPng(const std::vector<uint8_t>& png) {
    const native::Memory memory;
    return !png.empty() && png.size() <= 16u * 1024u * 1024u &&
           nemi_system_fdg_activity_copy(detail::androidGame.vm, detail::androidGame.activity, const_cast<uint8_t*>(png.data()), int32_t(png.size()));
}
#endif
bool openUrl(const std::string& url) { return detail::urlAllowed(url) && callActivity("openUrl", "(Ljava/lang/String;)Z", {url}) > 0; }

// Native plugins: Java classes that the manifest names (NemiPlugin.java)
plugins::detail::Backend& androidPlugins() {
    static struct : plugins::detail::Backend {
        bool available(const std::string& name) override { return callActivity("pluginAvailable", "(Ljava/lang/String;)Z", {name}) > 0; }
        void call(const std::string& name, const std::string& method, const std::string& args, uint64_t id) override {
            const int64_t did = callActivity("pluginCall", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;J)V", {name, method, args}, {int64_t(id)});
            if (did == detail::kNoMethod) plugins::detail::completeCall(id, false, "activity has no pluginCall: not NemiActivity");
            if (did == detail::kJavaThrew) plugins::detail::completeCall(id, false, "pluginCall threw");
        }
    } backend;
    return backend;
}

// CAMERA and RECORD_AUDIO are asked for while the program runs; nemibuild writes them to the manifest when game.json has "camera" or "voice".
// The activity says 0 unknown, 1 asking, 2 granted, 3 denied.
namespace {
template <class Permission> Permission permissionOf(const char* method) {
    switch (callActivity(method, "()I")) {
    case detail::kNoMethod: case 3: return Permission::Denied;
    case 1: return Permission::Asking;
    case 2: return Permission::Granted;
    default: return Permission::Unknown;
    }
}
} // namespace
namespace camera {
Permission permission() { return permissionOf<Permission>("cameraPermission"); }
void request() { callActivity("requestCamera", "()V"); }
} // namespace camera
namespace microphone {
Permission permission() { return permissionOf<Permission>("microphonePermission"); }
void request() { callActivity("requestMicrophone", "()V"); }
} // namespace microphone

} // namespace nemi::platform

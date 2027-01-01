// macOS and iOS: whether the program may use the microphone and the camera. The text of the question is NSMicrophoneUsageDescription and
// NSCameraUsageDescription of the app (nemibuild writes them from game.json "voice" and "camera"). The calls of the system are Fledge
// (engine/platform/apple/fledge/apple/small.fdg).
#include "engine/platform/CameraPermission.h"
#include "engine/platform/Microphone.h"
#include "engine/platform/apple/AppleCalls.h"

#include <atomic>

namespace nemi::platform {
namespace {
// AVAuthorizationStatus: 0 not asked or no answer yet, 1 restricted, 2 denied, 3 granted
struct Access {
    bool sound;
    std::atomic<bool> asked{false};
    template <class Permission> Permission now() const {
        const int status = nemi_apple_fdg_allowed(sound);
        return status == 3 ? Permission::Granted : status > 0 ? Permission::Denied : asked ? Permission::Asking : Permission::Unknown;
    }
    void ask() {
        if (nemi_apple_fdg_allowed(sound) == 0 && !asked.exchange(true)) nemi_apple_fdg_ask(sound);
    }
};
Access g_microphone{true}, g_camera{false};
} // namespace

microphone::Permission microphone::permission() { return g_microphone.now<Permission>(); }
void microphone::request() { g_microphone.ask(); }
camera::Permission camera::permission() { return g_camera.now<Permission>(); }
void camera::request() { g_camera.ask(); }
} // namespace nemi::platform

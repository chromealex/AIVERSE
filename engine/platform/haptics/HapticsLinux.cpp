// Linux: force feedback through evdev (FF_RUMBLE). GamepadLinux.cpp reads /dev/input/jsN; the matching
// event device is the evdev sibling in /sys/class/input/jsN/device/eventM. One rumble effect per pad is
// uploaded once and updated in place; each update plays it for 250 ms (System re-sends while held), so a
// crashed game never leaves a pad buzzing. Needs write access to the event node (the usual uaccess rule
// for game controllers); without it the pad has no haptics and nothing fails.
#include "engine/platform/Haptics.h"
#include "engine/platform/Gamepad.h"

#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

namespace aiverse::platform::haptics::detail {
namespace {
struct Pad { int fd = -1; int effect = -1; bool tried = false; };
Pad g_pads[kMaxGamepadDevices];

int openFor(int slot) {
    char dir[64];
    std::snprintf(dir, sizeof dir, "/sys/class/input/js%d/device", slot);
    DIR* d = ::opendir(dir);
    if (!d) return -1;
    int fd = -1;
    while (dirent* e = ::readdir(d)) {
        if (std::strncmp(e->d_name, "event", 5) != 0) continue;
        std::string path = std::string("/dev/input/") + e->d_name;
        fd = ::open(path.c_str(), O_RDWR | O_NONBLOCK);
        break;
    }
    ::closedir(d);
    if (fd < 0) return -1;
    unsigned long bits[(FF_MAX + 8 * sizeof(unsigned long)) / (8 * sizeof(unsigned long))] = {};
    if (ioctl(fd, EVIOCGBIT(EV_FF, sizeof bits), bits) < 0 ||
        !(bits[FF_RUMBLE / (8 * sizeof(unsigned long))] & (1ul << (FF_RUMBLE % (8 * sizeof(unsigned long)))))) {
        ::close(fd);
        return -1;
    }
    return fd;
}

Pad* pad(int slot) {
    if (slot < 0 || slot >= kMaxGamepadDevices) return nullptr;
    Pad& p = g_pads[slot];
    if (!platform::gamepad(slot).connected) {
        if (p.fd >= 0) ::close(p.fd);
        p = Pad{};
        return nullptr;
    }
    if (p.fd < 0 && !p.tried) { p.tried = true; p.fd = openFor(slot); }
    return p.fd >= 0 ? &p : nullptr;
}

int devices(DeviceInfo* out, int max) {
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; i++) {
        if (!pad(i)) continue;
        out[n].index = i; out[n].kind = DeviceKind::Gamepad; out[n].name = platform::gamepad(i).name; out[n].dualMotor = true; out[n].amplitude = true;
        n++;
    }
    return n;
}

void motors(int slot, float low, float high) {
    Pad* p = pad(slot);
    if (!p) return;
    ff_effect e{};
    e.type = FF_RUMBLE;
    e.id = int16_t(p->effect);
    e.u.rumble.strong_magnitude = uint16_t(std::clamp(low, 0.f, 1.f) * 65535.f);
    e.u.rumble.weak_magnitude = uint16_t(std::clamp(high, 0.f, 1.f) * 65535.f);
    e.replay.length = 250;
    if (ioctl(p->fd, EVIOCSFF, &e) < 0) { ::close(p->fd); p->fd = -1; return; }
    p->effect = e.id;
    input_event play{};
    play.type = EV_FF;
    play.code = uint16_t(p->effect);
    play.value = (low > 0 || high > 0) ? 1 : 0;
    if (::write(p->fd, &play, sizeof play) < 0) { /* the pad left: the next poll drops it */ }
}

void stop(int slot) { motors(slot, 0, 0); }
} // namespace

const Backend& platformBackend() {
    static const Backend b{"evdev", devices, motors, nullptr, stop};
    return b;
}
} // namespace aiverse::platform::haptics::detail

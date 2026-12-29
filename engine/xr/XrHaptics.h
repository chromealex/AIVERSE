#pragma once
// Nemi XR · controller haptics through the shared haptics system (roadmap xr-ar, stage X2b).
//
// platform::haptics::System mixes effects and rules (game.json "haptics") and drives gamepad motors. A headset has
// no gamepad, so without this bridge every effect would go to the phone channel or nowhere. XrHapticsBridge
// installs a backend that wraps the platform's own: the platform's devices stay, and the two XR controllers appear
// as gamepads in free gamepad slots while `setControllers(true)`. Motor levels sent to those slots become short
// controller pulses through the sink (OpenXrInput::vibrate on a headset); the haptics keep-alive re-sends a held
// level before the pulse runs out. The heavy and light motors map to one amplitude and a frequency between
// lowHz and highHz.
//
//   xr::XrHapticsBridge bridge({}, [&](ei::XrHand h, float amp, float sec, float hz) { openxr.vibrate(h, amp, sec, hz); },
//                              [&](ei::XrHand h) { openxr.stopVibration(h); });
//   bridge.install();                    // once the XR session runs
//   bridge.setControllers(input.focused());
//   ...haptics::system().trigger("grab", 1); haptics::system().update(dt);
//   bridge.uninstall();                  // session end: the platform backend is back
//
// Per-hand pulses (grab, UI hover) skip the mixer: bridge.pulse(hand, amplitude, seconds).
// Presentation only: never called from simulation code. GPU-TWIN: exempt — control code, two devices.
#include "engine/platform/Haptics.h"
#include "engine/platform/input/XrInput.h"

#include <algorithm>
#include <array>
#include <functional>

namespace nemi::xr {

struct XrHapticsOptions {
    float lowHz = 80.0f;     // heavy motor only
    float highHz = 250.0f;   // light motor only
    float pulseSeconds = 2.5f * platform::haptics::System::kKeepAlive;  // outlives one keep-alive gap
};

// What the one motor of a hand does for a heavy and a light one of a gamepad (engine/fledge/xr_runtime.fdg).
struct XrHandBuzz { float amplitude, frequencyHz; };
XrHandBuzz xrHandBuzz(float heavy, float light, float lowHz, float highHz);
// The first gamepad slot below `most` without a bit in `used`, or -1.
int xrFreeSlot(unsigned used, int most);

class XrHapticsBridge {
public:
    using Hand = lib::gameplay::enhanced::XrHand;
    using Sink = std::function<void(Hand, float amplitude, float seconds, float frequencyHz)>;
    using Stop = std::function<void(Hand)>;

    XrHapticsBridge(XrHapticsOptions options, Sink sink, Stop stop)
        : options_(options), sink_(std::move(sink)), stop_(std::move(stop)) {}
    ~XrHapticsBridge() { uninstall(); }
    XrHapticsBridge(const XrHapticsBridge&) = delete;
    XrHapticsBridge& operator=(const XrHapticsBridge&) = delete;

    // Wraps the current backend (one bridge at a time). Returns false when another bridge is installed.
    bool install() {
        if (active() == this) return true;
        if (active()) return false;
        inner_ = &platform::haptics::detail::backend();
        active() = this;
        platform::haptics::detail::setBackend(&kBackend);
        return true;
    }
    void uninstall() {
        if (active() != this) return;
        stopHands();
        active() = nullptr;
        platform::haptics::detail::setBackend(inner_ == &platform::haptics::detail::platformBackend() ? nullptr : inner_);
        inner_ = nullptr;
    }
    bool installed() const { return active() == this; }

    // Controllers tracked and the session focused: they count as gamepads. Off stops them.
    void setControllers(bool on) {
        if (controllers_ && !on) stopHands();
        controllers_ = on;
    }
    bool controllers() const { return controllers_; }

    // Gamepad slot of a hand while controllers are on (-1 otherwise); valid after the system listed devices.
    int slot(Hand h) const { return controllers_ ? slots_[std::size_t(h)] : -1; }

    // A direct pulse on one hand, outside the mixer (grab, UI hover). Scaled by the player's haptics settings.
    void pulse(Hand h, float amplitude, float seconds, float frequencyHz = 0) {
        const auto& s = platform::haptics::system().settings();
        if (!controllers_ || !s.enabled || !s.gamepad || !sink_) return;
        const float a = XrHapticsBridge::amplitude(amplitude * s.strength, 0);
        if (a > 0) { sink_(h, a, seconds, frequencyHz); ++pulses_; }
    }

    // Amplitude and frequency for a heavy/light motor pair.
    static float amplitude(float low, float high) { return xrHandBuzz(low, high, 0, 0).amplitude; }
    float frequency(float low, float high) const { return xrHandBuzz(low, high, options_.lowHz, options_.highHz).frequencyHz; }
    std::uint64_t pulses() const { return pulses_; }

private:
    static XrHapticsBridge*& active() { static XrHapticsBridge* bridge = nullptr; return bridge; }

    void stopHands() {
        if (stop_) { stop_(Hand::Left); stop_(Hand::Right); }
    }

    static int devices(platform::haptics::DeviceInfo* out, int max) {
        XrHapticsBridge* b = active();
        const platform::haptics::Backend& in = b ? *b->inner_ : platform::haptics::detail::platformBackend();
        int n = in.devices ? std::clamp(in.devices(out, max), 0, max) : 0;
        if (!b) return n;
        b->slots_ = {-1, -1};
        if (!b->controllers_) return n;
        unsigned used = 0;
        for (int i = 0; i < n; ++i)
            if (out[i].kind == platform::haptics::DeviceKind::Gamepad && out[i].index >= 0 &&
                out[i].index < platform::haptics::kMaxGamepadDevices) used |= 1u << out[i].index;
        static const char* names[2] = {"XR controller (left)", "XR controller (right)"};
        for (int h = 0; h < 2 && n < max; ++h) {
            const int s = xrFreeSlot(used, platform::haptics::kMaxGamepadDevices);
            if (s < 0) break;
            used |= 1u << s;
            b->slots_[std::size_t(h)] = s;
            platform::haptics::DeviceInfo d;
            d.index = s;
            d.kind = platform::haptics::DeviceKind::Gamepad;
            d.name = names[h];
            d.dualMotor = true;
            d.amplitude = true;
            out[n++] = d;
        }
        return n;
    }
    int handOf(int device) const {
        for (int h = 0; h < 2; ++h) if (controllers_ && slots_[std::size_t(h)] == device) return h;
        return -1;
    }
    static void motors(int device, float low, float high) {
        XrHapticsBridge* b = active();
        if (!b) return;
        if (const int h = b->handOf(device); h >= 0) {
            if (low <= 0 && high <= 0) { if (b->stop_) b->stop_(Hand(h)); return; }
            if (b->sink_) {
                const XrHandBuzz z = xrHandBuzz(low, high, b->options_.lowHz, b->options_.highHz);
                b->sink_(Hand(h), z.amplitude, b->options_.pulseSeconds, z.frequencyHz);
                ++b->pulses_;
            }
            return;
        }
        if (b->inner_->motors) b->inner_->motors(device, low, high);
    }
    static void pattern(int device, const platform::haptics::Pattern& p) {
        XrHapticsBridge* b = active();
        if (b && b->handOf(device) < 0 && b->inner_->pattern) b->inner_->pattern(device, p);
    }
    static void stop(int device) {
        XrHapticsBridge* b = active();
        if (!b) return;
        if (const int h = b->handOf(device); h >= 0) { if (b->stop_) b->stop_(Hand(h)); return; }
        if (b->inner_->stop) b->inner_->stop(device);
    }
    static inline const platform::haptics::Backend kBackend{"xr", &devices, &motors, &pattern, &stop};

    XrHapticsOptions options_;
    Sink sink_;
    Stop stop_;
    const platform::haptics::Backend* inner_ = nullptr;
    bool controllers_ = false;
    std::array<int, 2> slots_{-1, -1};
    std::uint64_t pulses_ = 0;
};

} // namespace nemi::xr

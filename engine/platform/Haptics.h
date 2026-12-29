// Haptic feedback devices: gamepad rumble motors and phone vibrators behind one presentation-only system.
//
//   auto& h = platform::haptics::system();
//   h.configure(config);                 // HapticsData.h: effects + rules (game.json "haptics")
//   h.setSettings(settings);             // player preference: on/off, strength, gamepad / phone
//   h.trigger("physics.contact", 6.5f);  // an event with a magnitude -> the rules' effects
//   h.play("explosion");                 // or an effect directly
//   h.update(dt);                        // once per frame: mixes voices and drives the devices
//
// Backends (engine/platform/haptics/Haptics<Platform>.*): Windows XInputSetState, Linux evdev FF_RUMBLE,
// macOS / iOS GameController haptics + Core Haptics (the iPhone's own engine), Android Vibrator /
// VibrationEffect and InputDevice vibrators, web Gamepad vibrationActuator + navigator.vibrate; other
// platforms are a no-op. Gamepad device indices follow platform::gamepad() slots (0..3); the phone is
// kPhoneDevice. Never call from simulation code: haptics read presentation copies only and never affect
// ticks, commands or checksums.
#pragma once
#include "engine/platform/HapticsData.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::platform::haptics {

constexpr int kMaxGamepadDevices = 4;
constexpr int kPhoneDevice = 4;
constexpr int kMaxDevices = 5;

enum class DeviceKind : uint8_t { Gamepad, Phone };

struct DeviceInfo {
    int index = -1;                 // 0..3 gamepad slot, kPhoneDevice for the phone
    DeviceKind kind = DeviceKind::Gamepad;
    std::string name;
    bool dualMotor = true;          // separate low / high motors
    bool amplitude = true;          // variable strength (web navigator.vibrate and old phones: on/off only)
};

// A platform backend. Gamepads are streamed (motors() whenever the mix changes and every kKeepAlive
// seconds while non-zero); the phone gets one-shot waveforms (pattern()).
struct Backend {
    const char* name = "none";
    int (*devices)(DeviceInfo* out, int max) = nullptr;               // connected haptic devices
    void (*motors)(int device, float low, float high) = nullptr;     // 0..1 each; 0, 0 stops
    void (*pattern)(int device, const Pattern& pattern) = nullptr;   // phone waveform
    void (*stop)(int device) = nullptr;
};

struct Stats {
    uint64_t motorCalls = 0, patternCalls = 0, triggers = 0, played = 0, suppressed = 0;
    Motors lastGamepad;             // last sent (after settings)
    float lastPhone = 0;            // last phone level (continuous channel)
};

class System {
public:
    static constexpr float kKeepAlive = 0.1f;       // re-send a held gamepad level (web / Linux effects time out)
    static constexpr float kPhoneSlice = 0.08f;     // continuous channels reach the phone as slices this long

    void configure(Config config);
    const Config& config() const { return rules_.config(); }
    void setSettings(const Settings& s);
    const Settings& settings() const { return settings_; }

    // An event with a magnitude; returns how many rules fired. Continuous rules hold a channel level.
    int trigger(const std::string& event, float magnitude);
    // One rule of config().rules by index (hosts that filter rules themselves); true when it fired.
    bool triggerRule(size_t rule, float magnitude);
    uint32_t play(const std::string& effect, float scale = 1, Target target = Target::Auto, int priority = 0);
    uint32_t play(const Effect& effect, float scale = 1, Target target = Target::Auto, int priority = 0);
    void setContinuous(const std::string& key, float intensity, float sharpness, Target target = Target::Auto);
    void stopAll();

    void update(float dt);
    std::vector<DeviceInfo> devices() const;
    bool gamepadConnected() const;
    double clock() const { return state_[0].clock; }
    const Stats& stats() const { return stats_; }
    size_t voices() const { return mixer_.voices(); }

    struct State { double clock; float low, high, since, slice, strength; bool enabled, gamepad, phone; };   // HapState of haptics.fdg

private:
    int ways(Target t, bool padConnected) const;
    void sendPhone(const Pattern& p);
    void fire(const Triggered& t);
    RuleSet rules_ = [] { RuleSet r; r.configure(defaultConfig()); return r; }();
    Settings settings_;
    Mixer mixer_;
    std::array<State, 1> state_{{{0, 0, 0, 0, 0, 1, true, true, true}}};
    Stats stats_;
};

// The process-wide system (platform state, like the gamepads).
System& system();

namespace detail {
// The platform's own backend (engine/platform/haptics/Haptics<Platform>.*).
const Backend& platformBackend();
// Tests / tools: replaces the backend (nullptr = the platform's own).
void setBackend(const Backend* backend);
const Backend& backend();
} // namespace detail

} // namespace nemi::platform::haptics

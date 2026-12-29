// Haptic feedback data (presentation only): effects with intensity / sharpness envelopes, the two-motor
// mapping of gamepads, phone waveforms, data-driven event rules, player settings and the voice mixer.
//
//   haptics::Config c = haptics::defaultConfig();          // or parseConfig(game.json "haptics")
//   haptics::Sample s = haptics::sampleEffect(c.effects.at("impact"), 0.02f);
//   haptics::Motors m = haptics::motorsFor(s);             // low (heavy) / high (light) motor 0..1
//
// The code is Fledge (engine/fledge/haptics.fdg, haptics_file.fdg). Device-free: the editor ops (haptics_ops.fdg), tests and the runtime share it. The device
// system and per-platform backends are in Haptics.h. Nothing here reads or writes simulation state; event
// magnitudes come from presentation copies (physics contact events, vehicle telemetry, sim events).
#pragma once
#include "engine/data/Json.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <vector>

namespace nemi::platform::haptics {

// Where an effect goes. Auto: the gamepads when one is connected, otherwise the phone.
enum class Target : uint8_t { Auto, Gamepad, Phone, All };

struct Key {            // envelope keyframe (linear between keys)
    float time = 0;     // seconds from the start
    float intensity = 0;   // 0..1
    float sharpness = 0.5f;   // 0 heavy / low motor .. 1 crisp / high motor
};

struct Effect {
    std::string id;
    float duration = 0.1f;          // seconds (0.005 .. 10)
    float intensity = 1, sharpness = 0.5f;   // a flat effect when keys is empty
    std::vector<Key> keys;          // sorted by time, inside [0, duration]
};

struct Sample { float intensity = 0, sharpness = 0; };
struct Motors {
    float low = 0, high = 0;        // 0..1: low = large (heavy) motor, high = small (light) motor
    bool operator==(const Motors&) const = default;
};

// One rule: an event with a magnitude becomes an effect (one-shot) or the level of a continuous channel.
struct Rule {
    std::string event;              // engine sources: physics.contact, vehicle.road, vehicle.kerb, vehicle.skid,
                                    // vehicle.landing, vehicle.surface, quake, damage, weapon.fire, explosion;
                                    // game sim events by name (hit, died, attack, ...) through the game client
    std::string effect;             // effect id
    float min = 0, max = 1;         // magnitude range -> 0..1
    float curve = 1;                // response exponent (> 1 softer start)
    float gain = 1;                 // output scale (0..2)
    float threshold = 0;            // normalized level below which nothing plays
    float cooldown = 0;             // seconds between two one-shots of this rule
    bool continuous = false;        // level of a channel held while the event keeps coming
    Target target = Target::Auto;
    int priority = 0;               // higher wins when voices run out
    std::string who = "self";       // sim events: self (the viewer acts), target (the viewer's unit is hit), any
    std::string magnitude = "one";  // sim events: one, value, fixed (value / 65536)
};

struct Config {
    std::map<std::string, Effect> effects;
    std::vector<Rule> rules;
};

// Player preference (InputFlow user profile "haptics", or the client's haptics.cfg).
struct Settings {
    bool enabled = true;
    float strength = 1;             // 0..2
    bool gamepad = true, phone = true;
    bool operator==(const Settings&) const = default;
};

// A phone waveform: steps of `ms` each at amplitude 0..255 (Android createWaveform, Core Haptics curve,
// navigator.vibrate on/off).
struct Pattern {
    std::vector<uint16_t> ms;
    std::vector<uint8_t> amplitude;
    std::vector<uint8_t> sharpness;
    uint32_t totalMs() const { uint32_t t = 0; for (auto m : ms) t += m; return t; }
};

inline float clamp01(float v) { return std::isfinite(v) ? std::clamp(v, 0.f, 1.f) : 0.f; }
Sample sampleEffect(const Effect& e, float t);
// Sharpness 0 drives only the heavy motor, 1 only the light one, 0.5 both at full intensity.
Motors motorsFor(Sample s);
// Envelope -> phone waveform, `stepMs` per step, consecutive equal steps merged.
Pattern patternFor(const Effect& e, float scale, int stepMs = 10);
float normalizeMagnitude(const Rule& r, float magnitude);
const char* targetName(Target t);

bool parseEffect(const std::string& id, const Json& j, Effect& out, std::string* error);
// The "haptics" block: {"effects": {id: effect}, "rules": [rule]}. Effects missing from the block come from
// the built-in library (defaultConfig) when `withDefaults` is set; rules replace the defaults when present.
bool parseConfig(const Json& j, Config& out, std::string* error, bool withDefaults = true);
Json writeConfig(const Config& c);
// Built-in library: short, recognisable shapes every game can name without authoring its own.
Config defaultConfig();
bool parseSettings(const Json& j, Settings& out, std::string* error);
Json writeSettings(const Settings& s);

// Voices and continuous channels mixed into one motor pair per output class. Mixing takes the strongest
// motor value (rumble motors saturate; summing two impacts would just clip).
class Mixer {
public:
    static constexpr size_t kMaxVoices = 16;
    struct Output { Motors gamepad, phone; };

    // Returns the voice id (0 when dropped: no room for a lower priority).
    uint32_t play(const Effect& e, float scale, Target target, int priority = 0);
    void stop(uint32_t id);
    void stopAll();
    // A continuous level, held for `hold` seconds unless set again.
    void setContinuous(const std::string& key, float intensity, float sharpness, Target target, float hold = 0.15f);
    size_t voices() const;
    size_t channels() const { return channels_.size(); }

    // Advances time; `padConnected` resolves Target::Auto. Values are unscaled by settings (0..2 headroom
    // before the final clamp by the device system).
    Output advance(float dt, bool padConnected);

    struct Voice { int64_t id; float time, scale, duration, intensity, sharpness; int32_t keys, target, priority; };   // HapVoice of haptics.fdg
    struct Channel { float intensity, sharpness, hold; int32_t target; };   // HapChannel
    // The rows for a call of haptics.fdg that does more than the mix; `passed` afterwards forgets the channels that nobody holds.
    struct Rows { std::span<Voice> voices; std::span<Key> keys; int32_t stride; std::span<Channel> channels; };
    Rows rows() { return {voices_, keys_, int32_t(keys_.size() / kMaxVoices), channels_}; }
    void passed();

private:
    std::array<Voice, kMaxVoices> voices_{};
    std::vector<Key> keys_ = std::vector<Key>(kMaxVoices * 4);   // the same number for each voice
    std::vector<Channel> channels_;
    std::vector<std::string> names_;   // of the channels
    uint32_t serial_ = 0;
};

// Rule evaluation with cooldowns, device-free: what an event would play. The device system (Haptics.h) and
// the haptics_preview op both use it.
struct Triggered { const Rule* rule = nullptr; const Effect* effect = nullptr; float level = 0; };

class RuleSet {
public:
    void configure(Config c);
    const Config& config() const { return config_; }
    // Every matching rule whose level is above its threshold and whose cooldown has passed at `now` (seconds).
    std::vector<Triggered> evaluate(const std::string& event, float magnitude, double now);
    // One rule by index (hosts that filter rules themselves, e.g. sim events by "who").
    Triggered evaluateRule(size_t i, float magnitude, double now);
    void resetCooldowns();

    struct Row { double last; float low, high, curve, gain, threshold, cooldown; int32_t event; bool held; };   // HapRule of haptics.fdg

private:
    Config config_;
    std::vector<Row> rows_;
    std::map<std::string, int, std::less<>> events_;
    std::vector<int32_t> which_;   // what the last call found
    std::vector<float> levels_;
};

} // namespace nemi::platform::haptics

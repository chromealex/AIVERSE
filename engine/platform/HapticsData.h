// Haptic feedback data (presentation only): effects with intensity / sharpness envelopes, the two-motor
// mapping of gamepads, phone waveforms, data-driven event rules, player settings and the voice mixer.
//
//   haptics::Config c = haptics::defaultConfig();          // or parseConfig(game.json "haptics")
//   haptics::Sample s = haptics::sampleEffect(c.effects.at("impact"), 0.02f);
//   haptics::Motors m = haptics::motorsFor(s);             // low (heavy) / high (light) motor 0..1
//
// Header-only and device-free: the editor ops (HapticsOps.cpp), tests and the runtime share it. The device
// system and per-platform backends are in Haptics.h. Nothing here reads or writes simulation state; event
// magnitudes come from presentation copies (physics contact events, vehicle telemetry, sim events).
#pragma once
#include "engine/data/Json.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace aiverse::platform::haptics {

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

inline Sample sampleEffect(const Effect& e, float t) {
    if (!(t >= 0) || t > e.duration) return {};
    if (e.keys.empty()) return {clamp01(e.intensity), clamp01(e.sharpness)};
    if (t <= e.keys.front().time) return {clamp01(e.keys.front().intensity), clamp01(e.keys.front().sharpness)};
    for (size_t i = 1; i < e.keys.size(); ++i) {
        const Key& a = e.keys[i - 1];
        const Key& b = e.keys[i];
        if (t > b.time) continue;
        const float span = b.time - a.time;
        const float u = span > 1e-6f ? (t - a.time) / span : 1.f;
        return {clamp01(a.intensity + (b.intensity - a.intensity) * u), clamp01(a.sharpness + (b.sharpness - a.sharpness) * u)};
    }
    return {clamp01(e.keys.back().intensity), clamp01(e.keys.back().sharpness)};
}

// Sharpness 0 drives only the heavy motor, 1 only the light one, 0.5 both at full intensity.
inline Motors motorsFor(Sample s) {
    const float i = clamp01(s.intensity), sh = clamp01(s.sharpness);
    return {i * std::min(1.f, 2.f * (1.f - sh)), i * std::min(1.f, 2.f * sh)};
}

// Envelope -> phone waveform, `stepMs` per step, consecutive equal steps merged.
inline Pattern patternFor(const Effect& e, float scale, int stepMs = 10) {
    Pattern p;
    stepMs = std::clamp(stepMs, 1, 1000);
    const int total = std::max(1, int(std::lround(e.duration * 1000.f)));
    for (int at = 0; at < total; at += stepMs) {
        const int len = std::min(stepMs, total - at);
        const Sample s = sampleEffect(e, (float(at) + float(len) * 0.5f) / 1000.f);
        const auto amp = uint8_t(std::lround(clamp01(s.intensity * scale) * 255.f));
        const auto sharp = uint8_t(std::lround(clamp01(s.sharpness) * 255.f));
        if (!p.ms.empty() && p.amplitude.back() == amp && p.sharpness.back() == sharp && p.ms.back() + len <= 65535) {
            p.ms.back() = uint16_t(p.ms.back() + len);
            continue;
        }
        p.ms.push_back(uint16_t(len));
        p.amplitude.push_back(amp);
        p.sharpness.push_back(sharp);
    }
    return p;
}

inline float normalizeMagnitude(const Rule& r, float magnitude) {
    if (!std::isfinite(magnitude)) return 0;
    const float span = r.max - r.min;
    float u = span > 1e-9f ? (magnitude - r.min) / span : (magnitude >= r.max ? 1.f : 0.f);
    u = clamp01(u);
    if (r.curve != 1.f && u > 0) u = std::pow(u, r.curve);
    if (u < r.threshold || u <= 0) return 0;
    return std::clamp(u * r.gain, 0.f, 2.f);
}

inline const char* targetName(Target t) {
    switch (t) { case Target::Gamepad: return "gamepad"; case Target::Phone: return "phone"; case Target::All: return "all"; default: return "auto"; }
}

namespace detail {
inline bool fail(std::string* error, const std::string& where, const std::string& what) {
    if (error) *error = where + ": " + what;
    return false;
}
inline bool allowed(const Json& o, std::initializer_list<const char*> keys, const std::string& where, std::string* error) {
    if (!o.isObject()) return fail(error, where, "expected an object");
    for (const auto& [k, v] : o.members()) {
        (void)v;
        bool ok = false;
        for (const char* a : keys) ok = ok || k == a;
        if (!ok) return fail(error, where + "." + k, "unknown field");
    }
    return true;
}
inline bool number(const Json& o, const char* key, float& out, float lo, float hi, const std::string& where, std::string* error) {
    if (!o.has(key)) return true;
    const Json& v = o[key];
    const double d = v.isNumber() ? v.toDouble() : NAN;
    if (!v.isNumber() || !std::isfinite(d) || d < lo || d > hi)
        return fail(error, where + "." + key, "a number from " + Json::number(double(lo)).dump() + " to " + Json::number(double(hi)).dump());
    out = float(d);
    return true;
}
inline bool flag(const Json& o, const char* key, bool& out, const std::string& where, std::string* error) {
    if (!o.has(key)) return true;
    if (o[key].type() != Json::Type::Bool) return fail(error, where + "." + key, "true or false");
    out = o[key].boolean();
    return true;
}
inline bool word(const Json& o, const char* key, std::string& out, std::initializer_list<const char*> choices, const std::string& where, std::string* error) {
    if (!o.has(key)) return true;
    const std::string s = o[key].str();
    for (const char* c : choices) if (s == c) { out = s; return true; }
    std::string list;
    for (const char* c : choices) list += std::string(list.empty() ? "" : ", ") + c;
    return fail(error, where + "." + key, "one of " + list);
}
inline Json num(float v) { return Json::number(double(v), 4); }
} // namespace detail

inline bool parseEffect(const std::string& id, const Json& j, Effect& out, std::string* error) {
    using namespace detail;
    const std::string at = "haptics.effects." + id;
    if (id.empty() || id.size() > 64) return fail(error, "haptics.effects", "effect ids are 1..64 characters");
    if (!allowed(j, {"duration", "intensity", "sharpness", "keys"}, at, error)) return false;
    Effect e;
    e.id = id;
    if (!number(j, "duration", e.duration, 0.005f, 10.f, at, error) || !number(j, "intensity", e.intensity, 0, 1, at, error) ||
        !number(j, "sharpness", e.sharpness, 0, 1, at, error))
        return false;
    if (j.has("keys")) {
        const Json& keys = j["keys"];
        if (!keys.isArray() || keys.size() > 64) return fail(error, at + ".keys", "an array of up to 64 [time, intensity, sharpness] keys");
        for (size_t i = 0; i < keys.size(); ++i) {
            const Json& k = keys[i];
            const std::string kat = at + ".keys[" + std::to_string(i) + "]";
            if (!k.isArray() || k.size() < 2 || k.size() > 3) return fail(error, kat, "[time, intensity] or [time, intensity, sharpness]");
            for (size_t c = 0; c < k.size(); ++c)
                if (!k[c].isNumber() || !std::isfinite(k[c].toDouble())) return fail(error, kat, "numbers only");
            Key key{float(k[0].toDouble()), float(k[1].toDouble()), k.size() > 2 ? float(k[2].toDouble()) : e.sharpness};
            if (key.time < 0 || key.time > e.duration + 1e-6f) return fail(error, kat, "time must be inside 0..duration");
            if (key.intensity < 0 || key.intensity > 1 || key.sharpness < 0 || key.sharpness > 1) return fail(error, kat, "intensity and sharpness are 0..1");
            if (!e.keys.empty() && key.time < e.keys.back().time) return fail(error, kat, "keys must be sorted by time");
            e.keys.push_back(key);
        }
    }
    out = std::move(e);
    return true;
}

inline bool parseRule(const Json& j, size_t index, Rule& out, std::string* error) {
    using namespace detail;
    const std::string at = "haptics.rules[" + std::to_string(index) + "]";
    if (!allowed(j, {"event", "effect", "min", "max", "curve", "gain", "threshold", "cooldown", "continuous", "target", "priority", "who", "magnitude"}, at, error))
        return false;
    Rule r;
    r.event = j.getStr("event");
    r.effect = j.getStr("effect");
    if (r.event.empty() || r.event.size() > 64) return fail(error, at + ".event", "an event name (1..64 characters)");
    if (r.effect.empty()) return fail(error, at + ".effect", "an effect id");
    if (!number(j, "min", r.min, -1e6f, 1e6f, at, error) || !number(j, "max", r.max, -1e6f, 1e6f, at, error) ||
        !number(j, "curve", r.curve, 0.1f, 8.f, at, error) || !number(j, "gain", r.gain, 0, 2, at, error) ||
        !number(j, "threshold", r.threshold, 0, 1, at, error) || !number(j, "cooldown", r.cooldown, 0, 60, at, error) ||
        !flag(j, "continuous", r.continuous, at, error))
        return false;
    if (r.max <= r.min) return fail(error, at, "max must be greater than min");
    std::string target = "auto";
    if (!word(j, "target", target, {"auto", "gamepad", "phone", "all"}, at, error) ||
        !word(j, "who", r.who, {"self", "target", "any"}, at, error) ||
        !word(j, "magnitude", r.magnitude, {"one", "value", "fixed"}, at, error))
        return false;
    r.target = target == "gamepad" ? Target::Gamepad : target == "phone" ? Target::Phone : target == "all" ? Target::All : Target::Auto;
    if (j.has("priority")) {
        if (!j["priority"].isNumber()) return fail(error, at + ".priority", "an integer -100..100");
        r.priority = int(std::clamp<int64_t>(j["priority"].integer(), -100, 100));
    }
    out = std::move(r);
    return true;
}

// The "haptics" block: {"effects": {id: effect}, "rules": [rule]}. Effects missing from the block come from
// the built-in library (defaultConfig) when `withDefaults` is set; rules replace the defaults when present.
inline Config defaultConfig();

inline bool parseConfig(const Json& j, Config& out, std::string* error, bool withDefaults = true) {
    using namespace detail;
    if (!allowed(j, {"effects", "rules"}, "haptics", error)) return false;
    Config c = withDefaults ? defaultConfig() : Config{};
    if (j.has("effects")) {
        if (!j["effects"].isObject() || j["effects"].size() > 256) return fail(error, "haptics.effects", "an object of up to 256 effects");
        for (const auto& [id, e] : j["effects"].members()) {
            Effect parsed;
            if (!parseEffect(id, e, parsed, error)) return false;
            c.effects[id] = std::move(parsed);
        }
    }
    if (j.has("rules")) {
        if (!j["rules"].isArray() || j["rules"].size() > 512) return fail(error, "haptics.rules", "an array of up to 512 rules");
        c.rules.clear();
        for (size_t i = 0; i < j["rules"].size(); ++i) {
            Rule r;
            if (!parseRule(j["rules"][i], i, r, error)) return false;
            if (!c.effects.count(r.effect)) return fail(error, "haptics.rules[" + std::to_string(i) + "].effect", "unknown effect '" + r.effect + "'");
            c.rules.push_back(std::move(r));
        }
    }
    out = std::move(c);
    return true;
}

inline Json writeEffect(const Effect& e) {
    using detail::num;
    Json o = Json::object();
    o.set("duration", num(e.duration));
    if (e.keys.empty()) {
        o.set("intensity", num(e.intensity));
        o.set("sharpness", num(e.sharpness));
        return o;
    }
    Json keys = Json::array();
    for (const auto& k : e.keys) {
        Json a = Json::array();
        a.push(num(k.time)); a.push(num(k.intensity)); a.push(num(k.sharpness));
        keys.push(std::move(a));
    }
    o.set("keys", std::move(keys));
    return o;
}

inline Json writeRule(const Rule& r) {
    using detail::num;
    const Rule d;
    Json o = Json::object();
    o.set("event", Json::string(r.event));
    o.set("effect", Json::string(r.effect));
    if (r.min != d.min) o.set("min", num(r.min));
    if (r.max != d.max) o.set("max", num(r.max));
    if (r.curve != d.curve) o.set("curve", num(r.curve));
    if (r.gain != d.gain) o.set("gain", num(r.gain));
    if (r.threshold != d.threshold) o.set("threshold", num(r.threshold));
    if (r.cooldown != d.cooldown) o.set("cooldown", num(r.cooldown));
    if (r.continuous) o.set("continuous", Json::fromBool(true));
    if (r.target != d.target) o.set("target", Json::string(targetName(r.target)));
    if (r.priority != d.priority) o.set("priority", Json::number(int64_t(r.priority)));
    if (r.who != d.who) o.set("who", Json::string(r.who));
    if (r.magnitude != d.magnitude) o.set("magnitude", Json::string(r.magnitude));
    return o;
}

inline Json writeConfig(const Config& c) {
    Json effects = Json::object();
    for (const auto& [id, e] : c.effects) effects.set(id, writeEffect(e));
    Json rules = Json::array();
    for (const auto& r : c.rules) rules.push(writeRule(r));
    Json o = Json::object();
    o.set("effects", std::move(effects));
    o.set("rules", std::move(rules));
    return o;
}

// Built-in library: short, recognisable shapes every game can name without authoring its own.
inline Config defaultConfig() {
    Config c;
    auto add = [&](const char* id, float duration, std::vector<Key> keys, float intensity = 1, float sharpness = 0.5f) {
        Effect e;
        e.id = id; e.duration = duration; e.keys = std::move(keys); e.intensity = intensity; e.sharpness = sharpness;
        c.effects[id] = std::move(e);
    };
    add("tap", 0.03f, {}, 0.5f, 0.9f);
    add("click", 0.015f, {}, 0.35f, 1.0f);
    add("impact", 0.12f, {{0, 1, 0.7f}, {0.03f, 0.6f, 0.5f}, {0.12f, 0, 0.3f}});
    add("heavy", 0.35f, {{0, 1, 0.2f}, {0.1f, 0.7f, 0.1f}, {0.35f, 0, 0}});
    add("explosion", 0.9f, {{0, 1, 0.6f}, {0.08f, 1, 0.15f}, {0.4f, 0.45f, 0.05f}, {0.9f, 0, 0}});
    add("damage", 0.2f, {{0, 0.9f, 0.5f}, {0.05f, 0.5f, 0.35f}, {0.2f, 0, 0.2f}});
    add("fire", 0.06f, {{0, 0.8f, 0.85f}, {0.06f, 0, 0.6f}});
    add("kerb", 0.08f, {{0, 0.7f, 0.8f}, {0.08f, 0, 0.6f}});
    add("landing", 0.25f, {{0, 1, 0.15f}, {0.25f, 0, 0}});
    add("road", 0.1f, {}, 1, 0.65f);       // continuous textures: the rule's level times this flat shape
    add("skid", 0.1f, {}, 1, 0.9f);
    add("rumble", 0.1f, {}, 1, 0.1f);
    auto rule = [&](const char* event, const char* effect, float min, float max, float cooldown, bool continuous, float curve = 1) {
        Rule r;
        r.event = event; r.effect = effect; r.min = min; r.max = max; r.cooldown = cooldown; r.continuous = continuous; r.curve = curve;
        r.threshold = 0.02f;
        c.rules.push_back(std::move(r));
    };
    rule("physics.contact", "impact", 1, 12, 0.06f, false, 1.5f);   // closing speed, m/s
    rule("vehicle.kerb", "kerb", 0.4f, 3, 0.08f, false);           // spring compression rate, m/s
    rule("vehicle.landing", "landing", 1, 6, 0.3f, false);         // heave rate at touch-down, m/s
    rule("vehicle.surface", "tap", 2, 30, 0.2f, false);            // speed when a wheel changes surface, m/s
    rule("vehicle.road", "road", 0.05f, 1.5f, 0, true, 1.5f);      // mean spring activity, m/s
    rule("vehicle.skid", "skid", 0.1f, 1, 0, true);                // slipping wheel share x speed factor
    rule("quake", "rumble", 0.05f, 3, 0, true);                    // PHYSIS QuakeEvent magnitude x distance falloff
    rule("damage", "damage", 1, 60, 0.1f, false);                  // health lost
    rule("weapon.fire", "fire", 0, 1, 0.04f, false);
    rule("explosion", "explosion", 0, 1, 0.15f, false);
    return c;
}

inline bool parseSettings(const Json& j, Settings& out, std::string* error) {
    using namespace detail;
    if (!allowed(j, {"enabled", "strength", "gamepad", "phone"}, "haptics", error)) return false;
    Settings s;
    if (!flag(j, "enabled", s.enabled, "haptics", error) || !number(j, "strength", s.strength, 0, 2, "haptics", error) ||
        !flag(j, "gamepad", s.gamepad, "haptics", error) || !flag(j, "phone", s.phone, "haptics", error))
        return false;
    out = s;
    return true;
}

inline Json writeSettings(const Settings& s) {
    Json o = Json::object();
    o.set("enabled", Json::fromBool(s.enabled));
    o.set("strength", detail::num(s.strength));
    o.set("gamepad", Json::fromBool(s.gamepad));
    o.set("phone", Json::fromBool(s.phone));
    return o;
}

// Voices and continuous channels mixed into one motor pair per output class. Mixing takes the strongest
// motor value (rumble motors saturate; summing two impacts would just clip).
class Mixer {
public:
    static constexpr size_t kMaxVoices = 16;
    struct Output { Motors gamepad, phone; };

    // Returns the voice id (0 when dropped: no room for a lower priority).
    uint32_t play(const Effect& e, float scale, Target target, int priority = 0) {
        if (!(scale > 0)) return 0;
        if (voices_.size() >= kMaxVoices) {
            auto weakest = std::min_element(voices_.begin(), voices_.end(), [](const Voice& a, const Voice& b) {
                return a.priority != b.priority ? a.priority < b.priority : a.time > b.time;   // lowest, then oldest
            });
            if (weakest->priority > priority) return 0;
            voices_.erase(weakest);
        }
        voices_.push_back({++serial_, e, 0, std::min(scale, 2.f), target, priority});
        return serial_;
    }
    void stop(uint32_t id) { voices_.erase(std::remove_if(voices_.begin(), voices_.end(), [&](const Voice& v) { return v.id == id; }), voices_.end()); }
    void stopAll() { voices_.clear(); channels_.clear(); }
    // A continuous level, held for `hold` seconds unless set again.
    void setContinuous(const std::string& key, float intensity, float sharpness, Target target, float hold = 0.15f) {
        if (!(intensity > 0)) { channels_.erase(key); return; }
        channels_[key] = {std::min(intensity, 2.f), clamp01(sharpness), target, hold};
    }
    size_t voices() const { return voices_.size(); }
    size_t channels() const { return channels_.size(); }

    // Advances time; `padConnected` resolves Target::Auto. Values are unscaled by settings (0..2 headroom
    // before the final clamp by the device system).
    Output advance(float dt, bool padConnected) {
        Output out;
        auto route = [&](Target t, Motors m) {
            const bool pad = t == Target::Gamepad || t == Target::All || (t == Target::Auto && padConnected);
            const bool phone = t == Target::Phone || t == Target::All || (t == Target::Auto && !padConnected);
            if (pad) { out.gamepad.low = std::max(out.gamepad.low, m.low); out.gamepad.high = std::max(out.gamepad.high, m.high); }
            if (phone) { out.phone.low = std::max(out.phone.low, m.low); out.phone.high = std::max(out.phone.high, m.high); }
        };
        for (auto& v : voices_) {
            Sample s = sampleEffect(v.effect, v.time);
            s.intensity *= v.scale;
            route(v.target, scaled(s));
            v.time += std::max(0.f, dt);
        }
        voices_.erase(std::remove_if(voices_.begin(), voices_.end(), [](const Voice& v) { return v.time > v.effect.duration; }), voices_.end());
        for (auto it = channels_.begin(); it != channels_.end();) {
            route(it->second.target, scaled({it->second.intensity, it->second.sharpness}));
            it->second.hold -= std::max(0.f, dt);
            it = it->second.hold <= 0 ? channels_.erase(it) : std::next(it);
        }
        return out;
    }

private:
    static Motors scaled(Sample s) {   // intensity may exceed 1 by scale: keep the ratio, clamp later
        const float sh = clamp01(s.sharpness), i = std::max(0.f, s.intensity);
        return {i * std::min(1.f, 2.f * (1.f - sh)), i * std::min(1.f, 2.f * sh)};
    }
    struct Voice { uint32_t id; Effect effect; float time; float scale; Target target; int priority; };
    struct Channel { float intensity, sharpness; Target target; float hold; };
    std::vector<Voice> voices_;
    std::map<std::string, Channel> channels_;
    uint32_t serial_ = 0;
};

// Rule evaluation with cooldowns, device-free: what an event would play. The device system (Haptics.h) and
// the haptics_preview op both use it.
struct Triggered { const Rule* rule = nullptr; const Effect* effect = nullptr; float level = 0; };

class RuleSet {
public:
    void configure(Config c) { config_ = std::move(c); lastFire_.assign(config_.rules.size(), -1e9); }
    const Config& config() const { return config_; }
    // Every matching rule whose level is above its threshold and whose cooldown has passed at `now` (seconds).
    std::vector<Triggered> evaluate(const std::string& event, float magnitude, double now) {
        std::vector<Triggered> out;
        for (size_t i = 0; i < config_.rules.size(); ++i)
            if (config_.rules[i].event == event)
                if (Triggered t = evaluateRule(i, magnitude, now); t.rule) out.push_back(t);
        return out;
    }
    // One rule by index (hosts that filter rules themselves, e.g. sim events by "who").
    Triggered evaluateRule(size_t i, float magnitude, double now) {
        if (lastFire_.size() != config_.rules.size()) lastFire_.assign(config_.rules.size(), -1e9);
        if (i >= config_.rules.size()) return {};
        const Rule& r = config_.rules[i];
        const float level = normalizeMagnitude(r, magnitude);
        if (level <= 0) return {};
        auto e = config_.effects.find(r.effect);
        if (e == config_.effects.end()) return {};
        if (!r.continuous) {
            if (now - lastFire_[i] < double(r.cooldown)) return {};
            lastFire_[i] = now;
        }
        return {&r, &e->second, level};
    }
    void resetCooldowns() { lastFire_.assign(config_.rules.size(), -1e9); }

private:
    Config config_;
    std::vector<double> lastFire_;
};

} // namespace aiverse::platform::haptics

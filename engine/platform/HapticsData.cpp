// The host side of engine/fledge/haptics.fdg and haptics_file.fdg: keeps the rows of the mixer and the rules, and turns files into Config.
#include "engine/platform/HapticsData.h"
#include "engine/platform/HapticSources.h"
#include "engine/fledge/Call.h"

#include <cstddef>

namespace nemi::platform::haptics {
namespace {

using fledge::detail::SmallMemory;
using fledge::detail::given;
using fledge::detail::items;
using fledge::detail::text;
using fledge::detail::value;

static_assert(sizeof(Key) == sizeof(HapKey) && offsetof(Key, sharpness) == offsetof(HapKey, sharpness));
static_assert(sizeof(Mixer::Voice) == sizeof(HapVoice) && offsetof(Mixer::Voice, priority) == offsetof(HapVoice, priority));
static_assert(sizeof(Mixer::Channel) == sizeof(HapChannel) && offsetof(Mixer::Channel, target) == offsetof(HapChannel, target));
static_assert(sizeof(RuleSet::Row) == sizeof(HapRule) && offsetof(RuleSet::Row, held) == offsetof(HapRule, held));
static_assert(sizeof(VehicleTracker::Wheel) == sizeof(HapWheel) && offsetof(VehicleTracker::Wheel, slips) == offsetof(HapWheel, slips));
static_assert(sizeof(VehicleTracker::Ride) == sizeof(HapRide) && offsetof(VehicleTracker::Ride, airborne) == offsetof(HapRide, airborne));
static_assert(sizeof(PlayerTracker::Body) == sizeof(HapBody) && offsetof(PlayerTracker::Body, seen) == offsetof(HapBody, seen));

constexpr double kNever = -1e9;

template <class List> auto row(List& list) { return items(std::span(list)); }

// The binary form of `reflect`: numbers of 4 bytes with the lowest first, bool as a byte, a count before texts and lists.
struct Reading {
    const uint8_t* at;
    size_t left;

    template <class T> void number(T& to) {
        if (left < sizeof(T)) return;
        std::memcpy(&to, at, sizeof(T));
        at += sizeof(T);
        left -= sizeof(T);
    }
    size_t count() {
        uint32_t n = 0;
        number(n);
        return n <= left ? n : 0;
    }
    std::string word() {
        const size_t n = count();
        std::string s(reinterpret_cast<const char*>(at), n);
        at += n;
        left -= n;
        return s;
    }
    Effect effect() {
        Effect e;
        e.id = word();
        number(e.duration);
        number(e.intensity);
        number(e.sharpness);
        e.keys.resize(count());
        for (Key& k : e.keys) number(k);
        return e;
    }
    Rule rule() {
        Rule r;
        r.event = word();
        r.effect = word();
        r.who = word();
        r.magnitude = word();
        for (float* f : {&r.min, &r.max, &r.curve, &r.gain, &r.threshold, &r.cooldown}) number(*f);
        int32_t target = 0;
        number(target);
        r.target = Target(target);
        number(r.priority);
        number(r.continuous);
        return r;
    }
};

struct Writing {
    std::vector<uint8_t> bytes;

    template <class T> void number(const T& from) {
        const auto* b = reinterpret_cast<const uint8_t*>(&from);
        bytes.insert(bytes.end(), b, b + sizeof(T));
    }
    void word(const std::string& s) {
        number(uint32_t(s.size()));
        bytes.insert(bytes.end(), s.begin(), s.end());
    }
    void effect(const Effect& e) {
        word(e.id);
        number(e.duration);
        number(e.intensity);
        number(e.sharpness);
        number(uint32_t(e.keys.size()));
        for (const Key& k : e.keys) number(k);
    }
    void rule(const Rule& r) {
        for (const std::string* s : {&r.event, &r.effect, &r.who, &r.magnitude}) word(*s);
        for (float f : {r.min, r.max, r.curve, r.gain, r.threshold, r.cooldown}) number(f);
        number(int32_t(r.target));
        number(int32_t(r.priority));
        number(r.continuous);
    }
};

bool failed(std::string fault, std::string* error) {
    if (fault.empty()) return false;
    if (error) *error = std::move(fault);
    return true;
}

bool config(fl_arr_u8 bytes, Config& out, std::string* error) {
    Reading r{bytes.ptr, size_t(bytes.len)};
    if (failed(r.word(), error)) return false;
    Config c;
    for (size_t i = 0, n = r.count(); i < n; ++i) {
        Effect e = r.effect();
        std::string id = e.id;
        c.effects.emplace_hint(c.effects.end(), std::move(id), std::move(e));
    }
    c.rules.resize(r.count());
    for (Rule& rule : c.rules) rule = r.rule();
    out = std::move(c);
    return true;
}

} // namespace

Sample sampleEffect(const Effect& e, float t) {
    const HapSample s = nemi_fdg_haptics_sample(row(e.keys), e.duration, e.intensity, e.sharpness, t);
    return {s.intensity, s.sharpness};
}

Motors motorsFor(Sample s) {
    const HapMotors m = nemi_fdg_haptics_motors(s.intensity, s.sharpness);
    return {m.low, m.high};
}

Pattern patternFor(const Effect& e, float scale, int stepMs) {
    const size_t most = size_t(std::max(1.f, std::isfinite(e.duration) ? e.duration * 1000.f : 1.f)) / size_t(std::clamp(stepMs, 1, 1000)) + 2;
    Pattern p{std::vector<uint16_t>(most), std::vector<uint8_t>(most), std::vector<uint8_t>(most)};
    const int n = nemi_fdg_haptics_pattern(row(e.keys), e.duration, e.intensity, e.sharpness, scale, stepMs, row(p.ms), row(p.amplitude), row(p.sharpness));
    p.ms.resize(size_t(n));
    p.amplitude.resize(size_t(n));
    p.sharpness.resize(size_t(n));
    return p;
}

float normalizeMagnitude(const Rule& r, float magnitude) { return nemi_fdg_haptics_level(r.min, r.max, r.curve, r.gain, r.threshold, magnitude); }

const char* targetName(Target t) {
    constexpr const char* names[] = {"auto", "gamepad", "phone", "all"};
    return names[size_t(t) < 4 ? size_t(t) : 0];
}

bool parseEffect(const std::string& id, const Json& j, Effect& out, std::string* error) {
    const SmallMemory memory;
    const auto bytes = nemi_fdg_haptics_effect(given(id), given(j.dump(-1)));
    Reading r{bytes.ptr, size_t(bytes.len)};
    if (failed(r.word(), error)) return false;
    out = r.effect();
    return true;
}

bool parseConfig(const Json& j, Config& out, std::string* error, bool withDefaults) {
    const SmallMemory memory;
    return config(nemi_fdg_haptics_read(given(j.dump(-1)), withDefaults), out, error);
}

Config defaultConfig() {
    const SmallMemory memory;
    Config c;
    config(nemi_fdg_haptics_read(given({}), true), c, nullptr);
    return c;
}

Json writeConfig(const Config& c) {
    Writing w;
    w.word("");
    w.number(uint32_t(c.effects.size()));
    for (const auto& [id, e] : c.effects) {
        w.word(id);
        const size_t skip = 4 + e.id.size();
        Writing one;
        one.effect(e);
        w.bytes.insert(w.bytes.end(), one.bytes.begin() + ptrdiff_t(skip), one.bytes.end());
    }
    w.number(uint32_t(c.rules.size()));
    for (const Rule& r : c.rules) w.rule(r);
    const SmallMemory memory;
    return Json::parse(text(nemi_fdg_haptics_write(row(w.bytes))));
}

bool parseSettings(const Json& j, Settings& out, std::string* error) {
    const SmallMemory memory;
    HapWish wish[1] = {};
    if (failed(text(nemi_fdg_haptics_wish(given(j.dump(-1)), row(wish))), error)) return false;
    out = {wish[0].enabled, wish[0].strength, wish[0].gamepad, wish[0].phone};
    return true;
}

Json writeSettings(const Settings& s) {
    const SmallMemory memory;
    return Json::parse(text(nemi_fdg_haptics_wish_text(s.strength, s.enabled, s.gamepad, s.phone)));
}

uint32_t Mixer::play(const Effect& e, float scale, Target target, int priority) {
    if (!(scale > 0)) return 0;
    const int at = nemi_fdg_haptics_room(row(voices_), priority);
    if (at < 0) return 0;
    size_t stride = keys_.size() / kMaxVoices;
    if (e.keys.size() > stride) {
        std::vector<Key> wider(kMaxVoices * e.keys.size());
        for (size_t v = 0; v < kMaxVoices; ++v) std::copy_n(keys_.begin() + ptrdiff_t(v * stride), stride, wider.begin() + ptrdiff_t(v * e.keys.size()));
        keys_ = std::move(wider);
        stride = e.keys.size();
    }
    std::copy(e.keys.begin(), e.keys.end(), keys_.begin() + ptrdiff_t(size_t(at) * stride));
    voices_[size_t(at)] = {++serial_, 0, std::min(scale, 2.f), e.duration, e.intensity, e.sharpness, int32_t(e.keys.size()), int32_t(target), priority};
    return serial_;
}

void Mixer::stop(uint32_t id) {
    for (Voice& v : voices_) if (v.id == int64_t(id)) v.id = 0;
}

void Mixer::stopAll() {
    voices_ = {};
    channels_.clear();
    names_.clear();
}

size_t Mixer::voices() const {
    return size_t(std::count_if(voices_.begin(), voices_.end(), [](const Voice& v) { return v.id != 0; }));
}

void Mixer::setContinuous(const std::string& key, float intensity, float sharpness, Target target, float hold) {
    const size_t i = size_t(std::find(names_.begin(), names_.end(), key) - names_.begin());
    if (!(intensity > 0)) {
        if (i == names_.size()) return;
        names_.erase(names_.begin() + ptrdiff_t(i));
        channels_.erase(channels_.begin() + ptrdiff_t(i));
        return;
    }
    if (i == names_.size()) {
        names_.push_back(key);
        channels_.emplace_back();
    }
    channels_[i] = {std::min(intensity, 2.f), sharpness, hold, int32_t(target)};
}

Mixer::Output Mixer::advance(float dt, bool padConnected) {
    const HapMix m = nemi_fdg_haptics_advance(row(voices_), row(keys_), int32_t(keys_.size() / kMaxVoices), row(channels_), dt, padConnected);
    passed();
    return {{m.low, m.high}, {m.phone_low, m.phone_high}};
}

void Mixer::passed() {
    for (size_t i = channels_.size(); i-- > 0;) {
        if (channels_[i].hold > 0) continue;
        channels_.erase(channels_.begin() + ptrdiff_t(i));
        names_.erase(names_.begin() + ptrdiff_t(i));
    }
}

void RuleSet::configure(Config c) {
    config_ = std::move(c);
    rows_.clear();
    events_.clear();
    for (const Rule& r : config_.rules) {
        const int event = events_.emplace(r.event, int(events_.size())).first->second;
        // a rule without its effect gives nothing: no level is above zero
        rows_.push_back({kNever, r.min, r.max, r.curve, config_.effects.contains(r.effect) ? r.gain : 0.f, r.threshold, r.cooldown, event, r.continuous});
    }
    which_.resize(rows_.size());
    levels_.resize(rows_.size());
}

void RuleSet::resetCooldowns() {
    for (Row& r : rows_) r.last = kNever;
}

std::vector<Triggered> RuleSet::evaluate(const std::string& event, float magnitude, double now) {
    const auto known = events_.find(event);
    if (known == events_.end()) return {};
    const int n = nemi_fdg_haptics_fire(row(rows_), 0, int32_t(rows_.size()), known->second, magnitude, now, row(which_), row(levels_));
    std::vector<Triggered> out;
    out.reserve(size_t(n));
    for (size_t i = 0; i < size_t(n); ++i) {
        const Rule& r = config_.rules[size_t(which_[i])];
        out.push_back({&r, &config_.effects.at(r.effect), levels_[i]});
    }
    return out;
}

Triggered RuleSet::evaluateRule(size_t i, float magnitude, double now) {
    if (i >= rows_.size() || !nemi_fdg_haptics_fire(row(rows_), int32_t(i), 1, -1, magnitude, now, row(which_), row(levels_))) return {};
    const Rule& r = config_.rules[i];
    return {&r, &config_.effects.at(r.effect), levels_[0]};
}

// ---------------------------------------------------------------- HapticSources.h

void VehicleTracker::step(std::span<Wheel> now, float speed, float heave, float dt, std::vector<SourceEvent>& out) {
    const HapRide r = nemi_fdg_haptics_ride(row(before_), items(now), value(ride_), speed, heave, dt, kerbRate);
    std::memcpy(&ride_, &r, sizeof ride_);
    constexpr const char* names[] = {"vehicle.road", "vehicle.kerb", "vehicle.landing", "vehicle.surface", "vehicle.skid"};
    const float sizes[] = {r.road, r.kerb, r.landing, r.surface, r.skid};
    for (int i = 0; i < 5; ++i) if (r.given >> i & 1) out.push_back({names[i], sizes[i]});
}

void PlayerTracker::update(int64_t health, uint64_t shots, uint64_t life, std::vector<SourceEvent>& out) {
    const HapHurt h = nemi_fdg_haptics_hurt(row(body_), health, int64_t(shots), int64_t(life));
    if (h.damage > 0) out.push_back({"damage", h.damage});
    if (h.shots > 0) out.push_back({"weapon.fire", h.shots});
}

namespace sources {
float closing(const float (&a)[3], const float (&b)[3], const float (&normal)[3]) {
    return nemi_fdg_haptics_closing(a[0], a[1], a[2], b[0], b[1], b[2], normal[0], normal[1], normal[2]);
}
float quake(float magnitude, float dx, float dz, float radius) { return nemi_fdg_haptics_quake(magnitude, dx, dz, radius); }
} // namespace sources

} // namespace nemi::platform::haptics

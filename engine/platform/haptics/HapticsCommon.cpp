// Shared haptic device system (Haptics.h): the devices and what they get. The rules of it are engine/fledge/haptics.fdg.
#include "engine/platform/Haptics.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstddef>

namespace nemi::platform::haptics {
namespace {
const Backend* g_override = nullptr;
static_assert(sizeof(System::State) == sizeof(HapState) && offsetof(System::State, phone) == offsetof(HapState, phone));

auto row(auto& list) { return fledge::detail::items(std::span(list)); }

enum Way { Pad = 2, Phone = 4 };   // the bits of `ways` in haptics.fdg; 1 is that it plays at all
} // namespace

namespace detail {
void setBackend(const Backend* b) { g_override = b; }
const Backend& backend() { return g_override ? *g_override : platformBackend(); }
} // namespace detail

System& system() {
    static System s;
    return s;
}

void System::configure(Config config) {
    mixer_.stopAll();
    rules_.configure(std::move(config));
}

void System::setSettings(const Settings& s) {
    settings_ = s;
    settings_.strength = nemi_fdg_haptics_strength(s.strength);
    State& state = state_[0];
    state.strength = settings_.strength;
    state.enabled = s.enabled;
    state.gamepad = s.gamepad;
    state.phone = s.phone;
    if (!settings_.enabled || settings_.strength <= 0) mixer_.stopAll();
}

std::vector<DeviceInfo> System::devices() const {
    std::vector<DeviceInfo> out(kMaxDevices);
    const Backend& b = detail::backend();
    const int n = b.devices ? std::clamp(b.devices(out.data(), kMaxDevices), 0, kMaxDevices) : 0;
    out.resize(size_t(n));
    return out;
}

bool System::gamepadConnected() const {
    for (const auto& d : devices()) if (d.kind == DeviceKind::Gamepad) return true;
    return false;
}

int System::ways(Target t, bool padConnected) const { return nemi_fdg_haptics_ways(row(state_), int32_t(t), padConnected); }

void System::sendPhone(const Pattern& p) {
    const Backend& b = detail::backend();
    if (!b.pattern || p.ms.empty()) return;
    b.pattern(kPhoneDevice, p);
    ++stats_.patternCalls;
}

uint32_t System::play(const Effect& e, float scale, Target target, int priority) {
    const auto list = devices();
    const auto has = [&](DeviceKind kind) { return std::any_of(list.begin(), list.end(), [&](const DeviceInfo& d) { return d.kind == kind; }); };
    const int way = ways(target, has(DeviceKind::Gamepad));
    if (!way || !(scale > 0)) { ++stats_.suppressed; return 0; }
    // the phone gets the whole envelope at once (its vibrator plays waveforms, not per-frame levels)
    if ((way & Phone) && has(DeviceKind::Phone)) sendPhone(patternFor(e, std::min(2.f, scale * settings_.strength)));
    ++stats_.played;
    return way & Pad ? mixer_.play(e, scale, Target::Gamepad, priority) : 0;
}

uint32_t System::play(const std::string& id, float scale, Target target, int priority) {
    auto it = rules_.config().effects.find(id);
    if (it == rules_.config().effects.end()) return 0;
    return play(it->second, scale, target, priority);
}

void System::setContinuous(const std::string& key, float intensity, float sharpness, Target target) {
    mixer_.setContinuous(key, ways(target, gamepadConnected()) ? intensity : 0.f, sharpness, target);
}

void System::fire(const Triggered& t) {
    if (t.rule->continuous) {
        const Sample shape = sampleEffect(*t.effect, 0);
        setContinuous("rule:" + t.rule->event + ":" + t.rule->effect, t.level * shape.intensity, shape.sharpness, t.rule->target);
    } else {
        play(*t.effect, t.level, t.rule->target, t.rule->priority);
    }
}

int System::trigger(const std::string& event, float magnitude) {
    ++stats_.triggers;
    int fired = 0;
    for (const auto& t : rules_.evaluate(event, magnitude, clock())) { fire(t); ++fired; }
    return fired;
}

bool System::triggerRule(size_t rule, float magnitude) {
    ++stats_.triggers;
    const Triggered t = rules_.evaluateRule(rule, magnitude, clock());
    if (!t.rule) return false;
    fire(t);
    return true;
}

void System::stopAll() {
    mixer_.stopAll();
    const Backend& b = detail::backend();
    if (b.stop) for (int d = 0; d < kMaxDevices; ++d) b.stop(d);
    state_[0].low = state_[0].high = 0;
    stats_.lastGamepad = {};
}

void System::update(float dt) {
    const auto list = devices();
    bool pad = false, phone = false;
    for (const auto& d : list) { pad = pad || d.kind == DeviceKind::Gamepad; phone = phone || d.kind == DeviceKind::Phone; }
    const Backend& b = detail::backend();
    const Mixer::Rows m = mixer_.rows();
    const HapStep s = nemi_fdg_haptics_turn(row(state_), row(m.voices), row(m.keys), m.stride, row(m.channels), dt, pad, b.motors != nullptr, phone);
    mixer_.passed();
    if (s.send) {
        for (const auto& d : list)
            if (d.kind == DeviceKind::Gamepad) {
                const float both = std::max(s.low, s.high);
                b.motors(d.index, d.dualMotor ? s.low : both, d.dualMotor ? s.high : both);
                ++stats_.motorCalls;
            }
    }
    stats_.lastGamepad = {s.low, s.high};
    stats_.lastPhone = s.phone;
    // a level that is held reaches the phone in short slices
    if (s.slice) sendPhone({{uint16_t(kPhoneSlice * 1000.f)}, {uint8_t(std::lround(s.phone * 255.f))}, {uint8_t(std::lround(s.sharpness * 255.f))}});
}

} // namespace nemi::platform::haptics

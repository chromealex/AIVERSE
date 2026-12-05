// Shared haptic device system (Haptics.h): rules, mixing, settings and the backend dispatch.
#include "engine/platform/Haptics.h"

#include <algorithm>

namespace aiverse::platform::haptics {
namespace {
const Backend* g_override = nullptr;
float level(float v) { return std::clamp(v, 0.f, 1.f); }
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
    settings_.strength = std::isfinite(s.strength) ? std::clamp(s.strength, 0.f, 2.f) : 1.f;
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

bool System::allowed(Target t, bool padConnected) const {
    if (!settings_.enabled || settings_.strength <= 0) return false;
    const bool pad = t == Target::Gamepad || t == Target::All || (t == Target::Auto && padConnected);
    const bool phone = t == Target::Phone || t == Target::All || (t == Target::Auto && !padConnected);
    return (pad && settings_.gamepad) || (phone && settings_.phone);
}

void System::sendPhone(const Pattern& p) {
    const Backend& b = detail::backend();
    if (!b.pattern || p.ms.empty()) return;
    b.pattern(kPhoneDevice, p);
    ++stats_.patternCalls;
}

uint32_t System::play(const Effect& e, float scale, Target target, int priority) {
    const bool pad = gamepadConnected();
    if (!allowed(target, pad) || !(scale > 0)) { ++stats_.suppressed; return 0; }
    // the phone gets the whole envelope at once (its vibrator plays waveforms, not per-frame levels)
    const bool phone = settings_.phone && (target == Target::Phone || target == Target::All || (target == Target::Auto && !pad));
    if (phone) {
        bool hasPhone = false;
        for (const auto& d : devices()) hasPhone = hasPhone || d.kind == DeviceKind::Phone;
        if (hasPhone) sendPhone(patternFor(e, std::min(2.f, scale * settings_.strength)));
    }
    const bool padOut = settings_.gamepad && (target == Target::Gamepad || target == Target::All || (target == Target::Auto && pad));
    if (!padOut) { ++stats_.played; return 0; }
    ++stats_.played;
    return mixer_.play(e, scale, Target::Gamepad, priority);
}

uint32_t System::play(const std::string& id, float scale, Target target, int priority) {
    auto it = rules_.config().effects.find(id);
    if (it == rules_.config().effects.end()) return 0;
    return play(it->second, scale, target, priority);
}

void System::setContinuous(const std::string& key, float intensity, float sharpness, Target target) {
    mixer_.setContinuous(key, allowed(target, gamepadConnected()) ? intensity : 0.f, sharpness, target);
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
    for (const auto& t : rules_.evaluate(event, magnitude, clock_)) { fire(t); ++fired; }
    return fired;
}

bool System::triggerRule(size_t rule, float magnitude) {
    ++stats_.triggers;
    const Triggered t = rules_.evaluateRule(rule, magnitude, clock_);
    if (!t.rule) return false;
    fire(t);
    return true;
}

void System::stopAll() {
    mixer_.stopAll();
    const Backend& b = detail::backend();
    if (b.stop) for (int d = 0; d < kMaxDevices; ++d) b.stop(d);
    sent_ = {};
    stats_.lastGamepad = {};
}

void System::update(float dt) {
    dt = std::isfinite(dt) ? std::clamp(dt, 0.f, 0.25f) : 0.f;
    clock_ += dt;
    const auto list = devices();
    bool pad = false, phone = false;
    for (const auto& d : list) { pad = pad || d.kind == DeviceKind::Gamepad; phone = phone || d.kind == DeviceKind::Phone; }
    const Mixer::Output mix = mixer_.advance(dt, pad);
    const float k = settings_.enabled ? settings_.strength : 0.f;
    Motors m{level(mix.gamepad.low * k), level(mix.gamepad.high * k)};
    if (!settings_.gamepad) m = {};
    const Backend& b = detail::backend();
    sinceSent_ += dt;
    const bool changed = std::fabs(m.low - sent_.low) > 0.01f || std::fabs(m.high - sent_.high) > 0.01f;
    const bool hold = (m.low > 0 || m.high > 0) && sinceSent_ >= kKeepAlive;
    if ((changed || hold) && b.motors) {
        for (const auto& d : list)
            if (d.kind == DeviceKind::Gamepad) {
                if (d.dualMotor) b.motors(d.index, m.low, m.high);
                else { const float one = std::max(m.low, m.high); b.motors(d.index, one, one); }
                ++stats_.motorCalls;
            }
        sent_ = m;
        sinceSent_ = 0;
    }
    stats_.lastGamepad = m;
    // continuous channels routed to the phone: short slices while the level holds
    const float phoneLevel = settings_.phone ? level(std::max(mix.phone.low, mix.phone.high) * k) : 0.f;
    stats_.lastPhone = phoneLevel;
    phoneSlice_ -= dt;
    if (phone && phoneLevel > 0.03f && phoneSlice_ <= 0) {
        Pattern p;
        p.ms.push_back(uint16_t(kPhoneSlice * 1000.f));
        p.amplitude.push_back(uint8_t(std::lround(phoneLevel * 255.f)));
        const float sh = mix.phone.low + mix.phone.high > 0 ? mix.phone.high / (mix.phone.low + mix.phone.high) : 0.5f;
        p.sharpness.push_back(uint8_t(std::lround(level(sh) * 255.f)));
        sendPhone(p);
        phoneSlice_ = kPhoneSlice;
    }
}

} // namespace aiverse::platform::haptics

#include "Privacy.h"
#ifdef __ANDROID__
#include "engine/platform/android/StartupTrace.h"
#endif

#include "Ads.h"
#include "Analytics.h"
#include "ServiceProvider.h"
#include "engine/platform/Plugins.h"

namespace nemi::privacy {
namespace {
struct State {
    bool loaded = false;
    bool applying = false;
    std::string provider;
    Tracking tracking = Tracking::Unavailable;
    Consent consent;
    bool consentSet = false;
    int listener = 0;
};
State& S() { static State s; return s; }

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.provider = services::firstProvider("privacy", "att mock-att");
    if (s.provider.empty()) return;
    s.tracking = Tracking::NotDetermined; // until the plugin tells otherwise
    s.listener = plugins::addListener(s.provider, [](const std::string& ev, const std::string& data) {
        if (ev != "status") return;
        S().tracking = parseTracking(services::heard(data, {"status"})[0]);
        apply();
    });
    plugins::call(s.provider, "status", "{}", [](const plugins::Result& r) {
        if (!r.ok) return;
        Tracking t = parseTracking(services::heard(r.data, {"status"})[0]);
        if (t != S().tracking) { S().tracking = t; apply(); }
    });
}

void answer(const std::function<void(Tracking)>& cb, const plugins::Result& r) {
    if (r.ok) S().tracking = parseTracking(services::heard(r.data, {"status"})[0]);
    apply();
    if (cb) cb(S().tracking);
}
} // namespace

namespace {
constexpr const char* kNames[] = {"unavailable", "notDetermined", "restricted", "denied", "authorized"};
}
const char* name(Tracking t) { return kNames[int(t)]; }

Tracking parseTracking(const std::string& s) {
    for (int i = 1; i < 5; ++i) if (s == kNames[i]) return Tracking(i);
    return Tracking::Unavailable;
}

std::string provider() { load(); return S().provider; }
Tracking tracking() { load(); return S().tracking; }
bool trackingAllowed() { Tracking t = tracking(); return t == Tracking::Authorized || t == Tracking::Unavailable; }
Consent consent() { return S().consent; }
bool consentSet() { return S().consentSet; }
void attach() { load(); }

void requestTracking(std::function<void(Tracking)> cb) {
    load();
    if (S().provider.empty()) { if (cb) cb(Tracking::Unavailable); return; }
    plugins::call(S().provider, "request", "{}", [cb](const plugins::Result& r) { answer(cb, r); });
}

void refreshTracking(std::function<void(Tracking)> cb) {
    load();
    if (S().provider.empty()) { if (cb) cb(Tracking::Unavailable); return; }
    plugins::call(S().provider, "status", "{}", [cb](const plugins::Result& r) { answer(cb, r); });
}

void setConsent(const Consent& c) {
    S().consent = c;
    S().consentSet = true;
    apply();
#ifdef __ANDROID__
    // Only the explicit consent path enables diagnostic delivery. Never start an
    // SDK at boot or infer permission from the default analytics setting.
    platform::startup::Sink report = [](const platform::startup::Mark& m, bool previous, int reason) {
        auto fields = json::Value::object();
        fields.set("stage", json::Value::string(m.stage))
              .set("screen", json::Value::string(m.screen))
              .set("elapsed_ms", json::Value::number(int64_t(m.ms)))
              .set("launch", json::Value::string(std::to_string(m.launch)))
              .set("step_index", json::Value::number(int64_t(m.sequence)))
              .set("detail", json::Value::number(int64_t(m.detail)))
              .set("exit_reason", json::Value::number(int64_t(reason)));
        analytics::event(previous ? "startup_previous" : "startup_stage", json::dump(fields));
        if (previous || m.stage == "screen_present" || m.stage == "screen_error" || m.stage == "egl_terminal")
            analytics::flush();
    };
    platform::startup::trace().consent(c.analytics ? report : nullptr);
#endif
}

void apply() {
    State& s = S();
    if (s.applying) return; // analytics / ads loading call attach() → load(), never back into apply
    s.applying = true;
    load();
    const bool tracking = trackingAllowed();
    ads::setConsent(s.consent.personalizedAds && tracking, s.consent.ageRestricted);
    analytics::setConsent(s.consentSet ? s.consent.analytics : analytics::consented(), tracking);
    s.applying = false;
}

void reset() {
    if (S().listener) plugins::removeListener(S().listener);
    S() = State{};
}

} // namespace nemi::privacy

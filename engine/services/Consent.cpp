#include "Consent.h"

#include "Privacy.h"
#include "ServiceProvider.h"
#include "engine/platform/Plugins.h"

namespace nemi::consent {
namespace {
struct State { bool loaded = false; std::string provider; };
State& S() { static State s; return s; }

void load() {
    if (S().loaded) return;
    S().loaded = true;
    S().provider = services::firstProvider("consent", "ump mock-consent");
}

Result parse(const plugins::Result& r) {
    Result out;
    out.error = r.error;
    if (!r.ok) return out;
    out.error.clear();
    const auto v = services::heard(r.data, {"status", "!canRequestAds", "?personalized", "!personalized", "?optionsRequired"});
    for (Status s : {Status::NotRequired, Status::Required, Status::Obtained}) if (v[0] == name(s)) out.status = s;
    out.canRequestAds = !v[1].empty();
    out.personalized = !v[out.status == Status::NotRequired ? 3 : 2].empty();
    out.privacyOptionsRequired = !v[4].empty();
    return out;
}

// The CMP answer is the GDPR consent of the privacy service: ads and analytics get it before the callback runs.
// No answer (error / unknown status) leaves what the game set.
void forward(const Result& r) {
    if (!r.error.empty() || r.status == Status::Unknown) return;
    privacy::Consent c = privacy::consent();
    c.personalizedAds = r.personalized;
    privacy::setConsent(c);
}

void send(const char* method, const std::vector<std::string>& rows, std::function<void(const Result&)> cb) {
    load();
    if (S().provider.empty()) {   // no CMP in this build: nothing to ask
        if (cb) cb({Status::NotRequired, true, true, false, ""});
        return;
    }
    plugins::call(S().provider, method, services::message(rows), [cb](const plugins::Result& r) {
        const Result res = parse(r);
        forward(res);
        if (cb) cb(res);
    });
}
} // namespace

bool available() { load(); return !S().provider.empty(); }
std::string provider() { load(); return S().provider; }

void request(std::function<void(const Result&)> cb, bool debugEEA) {
    send("request", debugEEA ? std::vector<std::string>{"debugGeography", "eea"} : std::vector<std::string>{}, std::move(cb));
}
void showOptions(std::function<void(const Result&)> cb) { send("options", {}, std::move(cb)); }

const char* name(Status s) {
    switch (s) {
    case Status::NotRequired: return "notRequired";
    case Status::Required: return "required";
    case Status::Obtained: return "obtained";
    default: return "unknown";
    }
}

void reset() { S() = State{}; }

} // namespace nemi::consent

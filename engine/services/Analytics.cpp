// The events for the plugins are made by engine/fledge/service_text.fdg.
#include "Analytics.h"

#include "Privacy.h"
#include "ServiceProvider.h"
#include "engine/fledge/Call.h"
#include "engine/platform/Plugins.h"

namespace nemi::analytics {
namespace {
using namespace fledge::detail;

struct State {
    bool loaded = false;
    std::vector<std::string> providers;
    bool consent = true;
};
State& S() { static State s; return s; }

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.providers = services::availableProviders("analytics", "gameanalytics facebook appmetrica mock-analytics");
    s.consent = services::heard(plugins::gameSection("analytics"), {"?consentRequired"})[0].empty();
    privacy::attach(); // an ATT answer that arrived on its own (prompt at launch) reaches the providers
}

// Sends to every provider.
void send(const std::string& method, const std::string& args) {
    load();
    for (auto& p : S().providers) plugins::call(p, method, args);
}

// The same for what needs the consent of the player.
template <class Make> void sendEvent(const char* method, Make make) {
    load();
    if (!S().consent || S().providers.empty()) return;
    std::string args;
    {
        const SmallMemory memory;
        args = text(make());
    }
    if (!args.empty()) send(method, args);
}
} // namespace

bool available() { load(); return !S().providers.empty(); }
std::vector<std::string> providers() { load(); return S().providers; }
bool consented() { load(); return S().consent; }
std::string cleanFields(const std::string& fields) {
    const SmallMemory memory;
    return text(nemi_fdg_analytics_fields(given(fields)));
}

void event(const std::string& name, const std::string& fields) {
    if (!name.empty()) sendEvent("event", [&] { return nemi_fdg_analytics_event(given(name), given(fields)); });
}

void design(const std::string& id, const std::string& fields, std::optional<double> value) {
    if (!id.empty()) sendEvent("design", [&] { return nemi_fdg_analytics_design(given(id), given(fields), value.value_or(0), value.has_value()); });
}

void progression(Progression status, const std::string& path, const std::string& fields, std::optional<int64_t> score) {
    const char* names[] = {"start", "complete", "fail"};
    const std::string points = score ? std::to_string(*score) : std::string();
    sendEvent("progression", [&] { return nemi_fdg_analytics_progress(given(names[int(status)]), given(path), given(fields), given(points)); });
}

void resource(Flow flow, const std::string& currency, double amount, const std::string& itemType,
              const std::string& itemId, const std::string& fields) {
    const std::vector<std::string> words{flow == Flow::Source ? "source" : "sink", currency, itemType, itemId};
    sendEvent("resource", [&] { return nemi_fdg_analytics_flow(GivenTexts(words), amount, given(fields)); });
}

void purchase(const std::string& currency, int64_t priceMicros, const std::string& itemType, const std::string& itemId,
              const std::string& cartType, const std::string& receipt, const std::string& fields) {
    const std::vector<std::string> words{currency, itemType, itemId, cartType};
    sendEvent("purchase", [&] { return nemi_fdg_analytics_sale(GivenTexts(words), priceMicros, given(receipt), given(fields)); });
}

void setUserId(const std::string& id) { send("user", services::message({"id", id})); }

void setUserProperty(const std::string& key, const std::string& value) {
    if (!key.empty()) send("user", services::message({"{properties", services::message({"=" + key, value})}));
}

void setConsent(bool analytics, bool tracking) {
    load();
    S().consent = analytics;
    send("consent", services::message({"?analytics", analytics ? "1" : "", "?tracking", tracking ? "1" : ""}));
}

void flush() { send("flush", "{}"); }

void deferredLink(std::function<void(const std::string&)> cb) {
    load();
    for (auto& p : S().providers) {
        if (p != "facebook" && p != "mock-analytics") continue;
        plugins::call(p, "deferredLink", "{}", [cb](const plugins::Result& r) {
            if (cb) cb(r.ok ? services::heard(r.data, {"url"})[0] : "");
        });
        return;
    }
    if (cb) cb("");
}

void reset() { S() = State{}; }

} // namespace nemi::analytics

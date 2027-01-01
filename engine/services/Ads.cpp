#include "Ads.h"

#include "Privacy.h"
#include "ServiceProvider.h"
#include "engine/platform/Plugins.h"

namespace nemi::ads {
namespace {

constexpr const char* kNames[] = {"interstitial", "rewarded", "banner"};
const char* name(Format f) { return kNames[int(f)]; }
const char* flag(bool on) { return on ? "1" : ""; }

struct State {
    bool loaded = false;
    std::string provider;
    bool enabled = true;
    bool ready[3] = {};
    int listener = 0;
};
State& S() { static State s; return s; }

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.provider = services::firstProvider("ads", "yandex-ads admob applovin ironsource yandex-games mock-ads");
    if (s.provider.empty()) return;
    privacy::attach(); // the ATT answer (asked at launch by the "att" plugin) sets personalised ads
    s.listener = plugins::addListener(s.provider, [](const std::string& ev, const std::string& data) {
        if (ev != "loaded" && ev != "failed" && ev != "opened" && ev != "closed") return;
        const std::string format = services::heard(data, {"format"})[0];
        for (int i = 0; i < 3; ++i) if (format == kNames[i]) S().ready[i] = ev == "loaded";
    });
}

void send(const char* method, const std::vector<std::string>& rows) {
    if (available()) plugins::call(S().provider, method, services::message(rows));
}
} // namespace

bool available() { load(); return !S().provider.empty(); }
std::string provider() { load(); return S().provider; }
bool ready(Format f) { load(); return S().ready[int(f)]; }
bool enabled() { return S().enabled; }

void setEnabled(bool on) {
    S().enabled = on;
    if (!on) hideBanner();
}

void preload(Format f) { send("load", {"format", name(f)}); }

void show(Format f, std::function<void(const ShowResult&)> cb, const std::string& placement) {
    ShowResult none;
    if (!available()) none.error = "no ad network on this platform";
    else if (f == Format::Banner) none.error = "use showBanner() for banners";
    else if (f == Format::Interstitial && !S().enabled) none.error = "ads disabled";
    if (!none.error.empty()) { if (cb) cb(none); return; }
    std::vector<std::string> args{"format", name(f)};
    if (!placement.empty()) args.insert(args.end(), {"placement", placement});
    S().ready[int(f)] = false;
    plugins::call(S().provider, "show", services::message(args), [cb, f](const plugins::Result& r) {
        ShowResult res;
        res.error = r.error;
        if (r.ok) {
            const auto v = services::heard(r.data, {"!shown", "?rewarded", "error"});
            res = {!v[0].empty(), f == Format::Rewarded && !v[1].empty(), v[2]};
        }
        preload(f); // the next one loads while the game goes on
        if (cb) cb(res);
    });
}

void showBanner(bool top) {
    if (S().enabled) send("banner", {"format", "banner", "?show", "1", "position", top ? "top" : "bottom"});
}

void hideBanner() { send("banner", {"format", "banner", "?show", ""}); }

void setConsent(bool personalized, bool ageRestricted) {
    send("consent", {"?personalized", flag(personalized), "?ageRestricted", flag(ageRestricted)});
}

} // namespace nemi::ads

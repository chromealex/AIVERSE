#include "Links.h"

#include "ServiceProvider.h"
#include "engine/fledge/Call.h"
#include "engine/platform/Plugins.h"

#include <chrono>

namespace nemi::links {
namespace {
using Clock = std::chrono::steady_clock;

struct State {
    bool loaded = false;
    std::vector<std::string> providers;
    std::vector<int> pluginListeners;
    services::Hearers<std::function<void(const Link&)>> hearers;
    std::string lastUrl;
    Clock::time_point lastAt{};
    bool initialAsked = false, initialDone = false;
    int initialPending = 0;
    Link initial;
    std::vector<std::function<void(const Link&)>> initialWaiters;
};
State& S() { static State s; return s; }

void deliver(const Link& l) {
    State& s = S();
    if (l.url.empty()) return;
    const auto now = Clock::now();
    if (l.url == s.lastUrl && now - s.lastAt < std::chrono::seconds(5)) return;   // OS + SDK both report it
    s.lastUrl = l.url;
    s.lastAt = now;
    s.hearers.tell(l);
}

Link read(const std::string& source, const std::string& data) {
    const auto v = services::heard(data, {"url", "?deferred", "{data"});
    return {v[0], source, !v[1].empty(), v[2].empty() ? "{}" : v[2]};
}

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.providers = services::availableProviders("links", "deeplinks appsflyer mock-links");
    for (const std::string& p : s.providers)
        s.pluginListeners.push_back(plugins::addListener(p, [p](const std::string& ev, const std::string& data) {
            if (ev == "link") deliver(read(p, data));
        }));
}

void finishInitial() {
    State& s = S();
    s.initialDone = true;
    const auto waiters = std::move(s.initialWaiters);
    s.initialWaiters.clear();
    for (auto& w : waiters) w(s.initial);
    deliver(s.initial);
}
} // namespace

bool available() { load(); return !S().providers.empty(); }
std::vector<std::string> providers() { load(); return S().providers; }

void initial(std::function<void(const Link&)> cb) {
    load();
    State& s = S();
    if (s.initialDone) { if (cb) cb(s.initial); return; }
    if (cb) s.initialWaiters.push_back(std::move(cb));
    if (s.initialAsked) return;
    s.initialAsked = true;
    s.initialPending = int(s.providers.size());
    if (s.initialPending == 0) { finishInitial(); return; }
    for (const std::string& p : s.providers)
        plugins::call(p, "initial", "{}", [p](const plugins::Result& r) {
            State& st = S();
            if (r.ok && st.initial.url.empty())
                if (Link l = read(p, r.data); !l.url.empty()) st.initial = l;
            if (--st.initialPending == 0) finishInitial();
        });
}

int onLink(std::function<void(const Link&)> cb) { load(); return S().hearers.add(std::move(cb)); }
void removeListener(int id) { S().hearers.list.erase(id); }

Parsed parse(const std::string& url) {
    using namespace fledge::detail;
    const SmallMemory memory;
    const auto v = texts(nemi_fdg_service_link(given(url)));
    Parsed p{v[0], v[1], v[2], {}};
    for (size_t i = 3; i + 1 < v.size(); i += 2) p.query.emplace_back(v[i], v[i + 1]);
    return p;
}

std::string query(const Parsed& p, const std::string& key, const std::string& def) {
    for (auto& [k, v] : p.query) if (k == key) return v;
    return def;
}

void reset() {
    for (int id : S().pluginListeners) plugins::removeListener(id);
    S() = State{};
}

} // namespace nemi::links

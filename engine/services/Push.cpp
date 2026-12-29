#include "Push.h"

#include "ServiceProvider.h"
#include "engine/platform/Plugins.h"

#include <cstdio>

namespace nemi::push {
namespace {
using services::heard;

struct State {
    bool loaded = false;
    std::string provider;
    int pluginListener = 0;
    std::string token;
    services::Hearers<std::function<void(const std::string&, const std::string&)>> hearers;
};
State& S() { static State s; return s; }

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.provider = services::firstProvider("push", "push mock-push");
    if (s.provider.empty()) return;
    s.pluginListener = plugins::addListener(s.provider, [](const std::string& ev, const std::string& data) {
        if (ev.starts_with("app.")) return;
        if (ev == "token") S().token = heard(data, {"token"})[0];
        S().hearers.tell(ev, data);
    });
}

void send(const char* method, const std::vector<std::string>& rows, plugins::Callback cb = {}) {
    load();
    if (!S().provider.empty()) plugins::call(S().provider, method, services::message(rows), std::move(cb));
    else if (cb) cb({false, "null", "no notifications in this build"});
}
} // namespace

bool available() { load(); return !S().provider.empty(); }
std::string provider() { load(); return S().provider; }

void requestPermission(std::function<void(bool)> cb) {
    send("permission", {}, [cb](const plugins::Result& r) { if (cb) cb(r.ok && !heard(r.data, {"?granted"})[0].empty()); });
}

void token(std::function<void(const std::string&)> cb) {
    if (!S().token.empty()) { if (cb) cb(S().token); return; }
    send("token", {}, [cb](const plugins::Result& r) {
        const std::string t = r.ok ? heard(r.data, {"token"})[0] : std::string();
        if (!t.empty()) S().token = t;
        if (cb) cb(t);
    });
}

void schedule(const Local& n, std::function<void(bool, const std::string&)> cb) {
    if (n.id.empty()) { if (cb) cb(false, "push: a local notification needs an id"); return; }
    char delay[400];
    std::snprintf(delay, sizeof delay, "%.3f", n.delay < 0 ? 0.0 : n.delay);
    send("schedule", {"id", n.id, "title", n.title, "body", n.body, "#delay", delay, "category", n.category, "tag", n.tag,
                      "#repeat", std::to_string(n.repeat), "{data", n.data},
         [cb](const plugins::Result& r) { if (cb) cb(r.ok, r.error); });
}

void cancel(const std::string& id) { send("cancel", {"id", id}); }
void cancelCategory(const std::string& c) { send("cancel", {"category", c}); }
void cancelTag(const std::string& t) { send("cancel", {"tag", t}); }
void cancelAll() { send("cancel", {"?all", "1"}); }
void setBadge(int count) { send("badge", {"#count", std::to_string(count)}); }

int onEvent(std::function<void(const std::string&, const std::string&)> cb) { load(); return S().hearers.add(std::move(cb)); }
void removeListener(int id) { S().hearers.list.erase(id); }

void reset() {
    if (S().pluginListener) plugins::removeListener(S().pluginListener);
    S() = State{};
}

} // namespace nemi::push

#include "Social.h"

#include "ServiceProvider.h"
#include "engine/platform/Plugins.h"

#include <cstdio>
#include <cstdlib>

namespace nemi::social {
namespace {
using services::heard;
using services::message;

struct State {
    bool loaded = false;
    std::string provider;
    int pluginListener = 0;
    services::Hearers<std::function<void(const std::string&, const std::string&)>> hearers;
};
State& S() { static State s; return s; }

void load() {
    State& s = S();
    if (s.loaded) return;
    s.loaded = true;
    s.provider = services::firstProvider("social", "steam mock-social");
    if (s.provider.empty()) return;
    s.pluginListener = plugins::addListener(s.provider, [](const std::string& ev, const std::string& data) {
        if (!ev.starts_with("app.") && ev != "purchase") S().hearers.tell(ev, data); // not the store and the platform in the same plugin
    });
}

void send(const char* method, const std::vector<std::string>& rows, plugins::Callback cb = {}) {
    load();
    if (!S().provider.empty()) plugins::call(S().provider, method, message(rows), std::move(cb));
    else if (cb) cb({false, "null", "no social platform in this build"});
}

std::string digits(double v) {
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.17g", v);
    return buf;
}
} // namespace

bool available() { load(); return !S().provider.empty(); }
std::string provider() { load(); return S().provider; }

void user(std::function<void(const User&)> cb) {
    send("user", {}, [cb](const plugins::Result& r) {
        const auto v = heard(r.ok ? r.data : "", {"id", "name", "language", "country"});
        if (cb) cb({v[0], v[1], v[2], v[3], r.ok, r.error});
    });
}

void unlock(const std::string& id, std::function<void(bool, const std::string&)> cb) {
    send("unlock", {"id", id}, [cb](const plugins::Result& r) { if (cb) cb(r.ok, r.error); });
}

void progress(const std::string& id, int current, int max) {
    send("progress", {"id", id, "#current", std::to_string(current), "#max", std::to_string(max)});
}

void achievements(std::function<void(bool, const std::vector<Achievement>&, const std::string&)> cb) {
    send("achievements", {}, [cb](const plugins::Result& r) {
        std::vector<Achievement> out;
        const auto v = heard(r.ok ? r.data : "", {"id", "name", "description", "?unlocked", "#unlockTime", "progress"}, true);
        for (size_t i = 0; i + 5 < v.size(); i += 6)
            out.push_back({v[i], v[i + 1], v[i + 2], !v[i + 3].empty(), std::strtoll(v[i + 4].c_str(), nullptr, 10), float(std::strtod(v[i + 5].c_str(), nullptr))});
        if (cb) cb(r.ok, out, r.error);
    });
}

void setStat(const std::string& id, double value) { send("stat", {"id", id, "#set", digits(value)}); }
void addStat(const std::string& id, double delta) { send("stat", {"id", id, "#add", digits(delta)}); }

void stat(const std::string& id, std::function<void(bool, double)> cb) {
    send("stat", {"id", id}, [cb](const plugins::Result& r) {
        if (cb) cb(r.ok, r.ok ? std::strtod(heard(r.data, {"value"})[0].c_str(), nullptr) : 0.0);
    });
}

void friends(std::function<void(bool, const std::vector<Friend>&, const std::string&)> cb) {
    send("friends", {}, [cb](const plugins::Result& r) {
        std::vector<Friend> out;
        const auto v = heard(r.ok ? r.data : "", {"id", "name", "state", "?playingThisGame", "status"}, true);
        for (size_t i = 0; i + 4 < v.size(); i += 5) out.push_back({v[i], v[i + 1], v[i + 2].empty() ? "offline" : v[i + 2], !v[i + 3].empty(), v[i + 4]});
        if (cb) cb(r.ok, out, r.error);
    });
}

void setPresence(const std::string& key, const std::string& value) { send("presence", {"key", key, "value", value}); }
void clearPresence() { send("presence", {"?clear", "1"}); }
void overlay(const std::string& page) { send("overlay", {"page", page}); }

void invite(const std::string& connect, const std::string& friendId) {
    std::vector<std::string> rows{"connect", connect};
    if (!friendId.empty()) rows.insert(rows.end(), {"friend", friendId});
    send("invite", rows);
}

int onEvent(std::function<void(const std::string&, const std::string&)> cb) { load(); return S().hearers.add(std::move(cb)); }
void removeListener(int id) { S().hearers.list.erase(id); }

void reset() {
    if (S().pluginListener) plugins::removeListener(S().pluginListener);
    S() = State{};
}

} // namespace nemi::social

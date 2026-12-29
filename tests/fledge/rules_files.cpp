// The readers of rules in Fledge (rules_*.fdg) against the results of the C++ ones: every document as it is and with one value changed at
// a time, what is read, what is said about mistakes, and which keys the readers ask for.
//     nemi_fledge_rules_files_tests [FILE [changes [document [change]]]]: another file of documents (a list of objects, or texts
// with \1 between them); RULES_SHOW=1 prints what was read
#include "engine/game/Environment.h"
#include "engine/game/GameData.h"
#include "engine/game/Triggers.h"
#include "engine/game/fledge/RulesFields.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>

using namespace nemi;
using namespace nemi::game;
namespace nemi::game { void loadEnvironment(EnvDef& d, const Rules& r, const Json& rules, const Json& map); }

namespace {
uint64_t hash = 14695981039346656037ull;
void add(uint64_t n) {
    for (int i = 0; i < 8; ++i) hash = (hash ^ ((n >> (8 * i)) & 255)) * 1099511628211ull;
}
void add(const std::string& s) {
    add(s.size());
    for (char c : s) hash = (hash ^ uint8_t(c)) * 1099511628211ull;
}
const char* shown = std::getenv("RULES_SHOW");

struct Dice {
    uint64_t s = 7;
    uint32_t operator()(size_t n) {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t((s >> 33) % n);
    }
} dice;

void collect(Json& j, std::vector<Json*>& out) {
    out.push_back(&j);
    if (j.isArray())
        for (size_t i = 0; i < j.size(); ++i) collect(j.at(i), out);
    if (j.isObject())
        for (auto& [k, v] : j.membersMut()) collect(v, out);
}
Json changed(const Json& from) {
    Json j = from;
    std::vector<Json*> all;
    collect(j, all);
    if (all.size() < 2) return j;
    Json& at = *all[1 + dice(all.size() - 1)];
    switch (dice(12)) {
    case 0: at = Json(); break;
    case 1: at = Json::number(int64_t(dice(9)) - 3); break;
    case 2: at = Json::parse("0.37"); break;
    case 3: at = Json::string("nothing"); break;
    case 4: at = Json::parse(dice(2) ? "true" : "false"); break;
    case 5: at = Json::array(); break;
    case 6: at = Json::object(); break;
    case 7: at = Json::number(int64_t(1) << (15 + dice(40))); break;
    case 8: { const Json other = *all[1 + dice(all.size() - 1)]; at = other; break; }
    case 9:
        if (at.isObject() && at.size()) { const std::string k = at.members()[dice(at.size())].first; at.erase(k); }
        else at = Json::parse("-2.5");
        break;
    case 10:
        if (at.isObject()) at.set("unknown", Json::number(int64_t(1)));
        else if (at.isArray() && at.size()) { const Json again = at.at(dice(at.size())); at.push(again); }
        else at = Json::parse("1e3");
        break;
    default:
        if (at.isNumber()) at = Json::number(at.fx() * Real::fromInt(int(dice(5)) - 1));
        else if (at.isString()) at = Json::string(at.str() + "x");
        else at = Json::string("");
    }
    return j;
}

// The names of the values of a document, for what a reader has asked for.
void places(const Json& j, const std::string& name, std::map<const Json*, std::string>& out) {
    out[&j] = name;
    size_t i = 0;
    for (const Json& x : j.items()) places(x, name + "/" + std::to_string(i++), out);
    if (j.isObject()) for (auto& [k, v] : j.members()) places(v, name + "/" + k, out);
}
void addLog(const JsonAccessLog& log, const Json& j) {
    std::map<const Json*, std::string> at;
    places(j, "", at);
    std::vector<std::string> all;
    auto say = [&](const Json* o, const std::string& what) {
        const auto it = at.find(o);
        // The C++ readers asked copies of these two, so nobody heard of it.
        if (it == at.end() || !o->isObject() || what == " key showUpgradeTarget" || it->second == "/raid/extraction") return;
        all.push_back(it->second + what);
    };
    for (auto& [o, k] : log.keys) say(o, " key " + k);
    for (auto* o : log.iterated) say(o, " all");
    for (auto& d : log.defaults) say(d.object, " usual " + d.key + "=" + d.def);
    std::sort(all.begin(), all.end());
    all.erase(std::unique(all.begin(), all.end()), all.end());
    for (auto& s : all) {
        add(s);
        if (shown) std::printf("log%s\n", s.c_str());
    }
}

template <class T> void addValue(const T& v) {
    fledge::Packed p;
    p(v);
    for (int64_t n : p.n) add(uint64_t(n));
    for (const Json* j : p.kept) add(j->dump(-1));
    if (!shown) return;
    for (int64_t n : p.n) std::printf("n %lld\n", (long long)n);
    for (const Json* j : p.kept) std::printf("json %s\n", j->dump(-1).c_str());
}
int good = 0, bad = 0;
template <class F> bool attempt(F&& f) {
    try {
        f();
        ++good;
        return true;
    } catch (const JsonError& e) {
        add(std::string("json ") + e.what());
        if (shown) std::printf("json error %s\n", e.what());
    } catch (const std::exception& e) {
        add(std::string(e.what()));
        if (shown) std::printf("error %s\n", e.what());
    }
    ++bad;
    return false;
}
void read(const Json& j, bool logged) {
    JsonAccessLog log;
    Rules r;
    bool ok;
    if (logged) Json::setAccessLog(&log);
    ok = attempt([&] { r = loadRules(j); });
    Json::setAccessLog(nullptr);
    if (logged && ok) addLog(log, j);
    [](auto& x) { if constexpr (requires { x.perkHits; }) x.perkHits.clear(); }(r);   // on their way to ProgressionData.cpp
    if (ok) addValue(r);
}
// The blocks of the rules as a map would give them.
void readMap(const Json& j, const Json& map) {
    const Rules r = loadRules(j);
    attempt([&] { addValue(raidRulesForMap(r, map)); });
    attempt([&] { auto defs = r.gridFields; applyMapGridFields(defs, map, r); addValue(defs); });
    attempt([&] { std::string id; const Json m = effectiveModes(j, map, &id); add(id); addValue(parseModes(r, m)); });
    attempt([&] { addValue(loadVictory(map["victory"], r.victory)); });
    attempt([&] { addValue(parseTimedRules(r, "map", map["timedRules"])); });
    attempt([&] { FlowFieldRules f = r.movement.flow; loadFlowFieldRules(map["movement"]["flowField"], f, "map"); addValue(f); });
    attempt([&] { addValue(parseAIPlayerRules(map["ai"], "players[1].ai")); });
}
// Triggers and weather of a map, with the rules of the last document that had types.
void readPlace(const Rules& r, const Json& j, const Json& map, bool logged) {
    JsonAccessLog log;
    if (logged) Json::setAccessLog(&log);
    const bool ok = attempt([&] { TriggerSet all; loadTriggers(r, j, map, all); Json::setAccessLog(nullptr); addValue(all); });
    if (logged) Json::setAccessLog(&log);
    const bool air = attempt([&] { EnvDef d; loadEnvironment(d, r, j, map); Json::setAccessLog(nullptr); addValue(d); });
    Json::setAccessLog(nullptr);
    if (logged && ok && air) addLog(log, map);
}
Json mapOf(const Json& j) {
    Json map = Json::object();
    for (const char* k : {"raid", "modes", "victory", "timedRules", "movement", "ai", "matchMode"}) if (j.has(k)) map.set(k, j[k]);
    if (j["fields"].isObject()) map.set("gridFields", j["fields"]);
    return map;
}
} // namespace

int main(int argc, char** argv) {
    const std::string file = argc > 1 ? argv[1] : std::string(NEMI_FLEDGE_ROOT) + "/tests/fledge/rules_files.json";
    const int changes = argc > 2 ? std::atoi(argv[2]) : 40;
    const int only = argc > 3 ? std::atoi(argv[3]) : -1, change = argc > 4 ? std::atoi(argv[4]) : -1;
    std::stringstream text;
    text << std::ifstream(file).rdbuf();
    std::vector<Json> docs;
    if (text.str().starts_with("[")) docs = Json::parse(text.str()).items();
    else
        for (std::string one; std::getline(text, one, '\1');) try { docs.push_back(Json::parse(one)); } catch (const std::exception&) {}
    std::fprintf(stderr, "%zu documents\n", docs.size());
    for (const char* s : {"damage", "speed", "range", "hp", "what", ""}) { bool ok = false; add(uint64_t(parseStat(s, &ok))); add(ok); add(isAIPreset(s)); }
    add(isAIPreset("rush"));
    const char* keep = shown;
    Rules last;
    const auto start = std::chrono::steady_clock::now();
    for (size_t i = 0; i < docs.size(); ++i) {
        if (only >= 0 && size_t(only) != i) continue;
        const Json& j = docs[i];
        dice.s = i * 7919 + 5;
        for (int c = 0; c <= changes; ++c) {
            const Json d = c ? changed(j) : j;
            const uint64_t before = hash;
            if (only >= 0) hash = 1;
            shown = change < 0 || change == c ? keep : nullptr;
            if (shown && change >= 0) std::printf("%s\n", d.dump(1).c_str());
            read(d, c % 4 < 2);
            const uint64_t whole = hash;
            bool ok = true;
            try {
                Rules r = loadRules(j);
                if (!r.types.empty()) last = std::move(r);
            } catch (const std::exception&) { ok = false; }
            if (ok) { const Json m = mapOf(j); if (m.size()) readMap(j, c ? changed(m) : m); }
            if (j.has("triggers") || j.has("environment")) readPlace(last, c % 3 == 1 ? d : j, c % 3 == 1 ? j : d, c % 4 < 2);
            if (only >= 0 || argc > 5) std::printf("%zu.%d %016llx %016llx\n", i, c, (unsigned long long)whole, (unsigned long long)hash);
            if (argc > 5) hash = 1; else if (only >= 0) hash = before;
        }
    }
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    std::fprintf(stderr, "%d read, %d refused, %.0f ms\n", good, bad, ms);
    std::printf("rules files %016llx\n", (unsigned long long)hash);
    return argc > 1 || hash == 0xdbd722fc01b89d59 ? 0 : 1;
}

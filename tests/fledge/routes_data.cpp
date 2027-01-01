// Routes of a map in Fledge (routes_data.fdg): random documents, good and damaged, give what the C++ before gave, with the same errors and the same
// keys asked for. With an argument: times.
#include "engine/game/RoutesData.h"
#include <chrono>
#include <cstdio>
#include <functional>
#include <random>
#include <set>

using namespace nemi;
using namespace nemi::game;
namespace {
uint64_t hash = 1469598103934665603ull;
void add(const std::string& s) {
    for (const char c : s) hash = (hash ^ uint8_t(c)) * 1099511628211ull;
    hash = (hash ^ 0xffu) * 1099511628211ull;
}
void add(int64_t v) { add(std::to_string(v)); }
void add(Real v) { add(int64_t(q16(v))); }
void add(Vec2 v) { add(v.x), add(v.y); }
void add(const RouteRules& r) {
    for (int64_t v : {int64_t(r.lines), int64_t(r.smooth), int64_t(r.groups), int64_t(r.flyAll), int64_t(r.flySingle)}) add(v);
    for (Real v : {r.columnPadding, r.flyColumnPadding, r.trim, r.inOut, r.jitter, r.fade, r.coverageStep, r.rowSpacing, r.flyRowSpacing}) add(v);
}
void add(const RouteDef& r) {
    add(r.from), add(r.to), add(int64_t(r.flying));
    for (size_t i = 0; i < r.points.size(); ++i) {
        add(r.points[i]), add(int64_t(r.zones[i])), add(r.slowdown[i]);
        for (Real v : r.offsets[i]) add(v);
    }
    for (const auto& line : r.lines) {
        add(int64_t(line.size()));
        for (Vec2 v : line) add(v);
    }
    for (const auto& b : r.blockers) add(b);
    for (const auto& [id, all] : r.coverage) {
        add(id);
        for (Real v : all) add(v);
    }
}

struct Dice {
    std::mt19937_64 numbers{7};
    int in(int low, int high) { return low + int(numbers() % uint64_t(high - low + 1)); }
    bool one(int of) { return in(1, of) == 1; }
};
Json number(Dice& d) {
    static const char* const odd[] = {"0", "-0.5", "1e2", "3.14159265358979", "9223372036854775808", "-7", "0.00001", "123456789.123456789"};
    if (d.one(25)) return Json::numberText(odd[d.in(0, 7)]);
    const int from = d.in(0, 40000), n = d.in(1, 10) * 1000;
    return Json::number(double(from) / n, d.in(0, 6));
}
Json any(Dice& d) {
    switch (d.in(0, 6)) {
    case 0: return Json();
    case 1: return Json::fromBool(d.one(2));
    case 2: return Json::string(d.one(3) ? "" : "tower \"1\"");
    case 3: return Json::array();
    case 4: return Json::object();
    case 5: { Json j = Json::object(); j.set("at", number(d)), j.set("x", Json()); return j; }
    default: return number(d);
    }
}
Json spot(Dice& d) {
    Json j = Json::array();
    for (int i = d.one(60) ? d.in(0, 3) : 2; i > 0; --i) j.push(d.one(150) ? any(d) : number(d));
    return j;
}
Json list(Dice& d, int least, int most, const std::function<Json()>& item) {
    if (d.one(60)) return any(d);
    Json j = Json::array();
    for (int i = d.in(least, most); i > 0; --i) j.push(item());
    return j;
}
Json route(Dice& d) {
    Json j = Json::object();
    if (!d.one(40)) j.set("from", d.one(40) ? any(d) : Json::string("a" + std::to_string(d.in(0, 20))));
    if (!d.one(40)) j.set("to", d.one(40) ? any(d) : Json::string(d.one(3) ? "вышка" : "b\n"));
    const bool near = d.one(4);
    int k = 0;
    j.set("points", list(d, d.one(20) ? 0 : 2, 7, [&] {
        ++k;
        Json at = spot(d);
        if (near) at = Json::array(), at.push(Json::number(1.0 + 0.1 * k, 3)), at.push(number(d));
        if (d.one(2)) return at;
        Json p = Json::object();
        p.set("at", at);
        if (d.one(2)) p.set("offsets", list(d, 0, 9, [&] { return d.one(50) ? any(d) : d.one(3) ? Json::number(int64_t(0)) : number(d); }));
        if (d.one(2)) p.set("zone", d.one(20) ? number(d) : Json::number(int64_t(d.in(-1, 5))));
        if (d.one(2)) p.set("slowdown", number(d));
        return p;
    }));
    if (d.one(3)) j.set("lines", list(d, 0, 7, [&] { return list(d, 0, 5, [&] { return spot(d); }); }));
    if (d.one(4)) j.set("blockers", list(d, 0, 3, [&] { return d.one(9) ? any(d) : Json::string("gate"); }));
    if (d.one(4)) j.set("towersCoverage", list(d, 0, 3, [&] {
        if (d.one(20)) return any(d);
        Json c = Json::object();
        if (!d.one(20)) c.set("point", Json::string("p"));
        c.set("distances", list(d, 0, d.one(10) ? 24 : 5, [&] { return number(d); }));
        return c;
    }));
    if (d.one(4)) j.set("flying", d.one(5) ? any(d) : Json::fromBool(true));
    return d.one(200) ? any(d) : j;
}
void some(Json& j, Dice& d, std::initializer_list<const char*> keys, int of) {
    for (const char* key : keys)
        if (d.one(of)) j.set(key, d.one(30) ? any(d) : number(d));
}
// The keys that a reader asked for: which object, by its text; how often does not matter.
void add(const JsonAccessLog& log) {
    Json::setAccessLog(nullptr);
    std::set<std::string> asked;
    for (const auto& [object, key] : log.keys) asked.insert(object->dump(-1) + key);
    for (const auto* object : log.iterated) asked.insert(object->dump(-1));
    for (const auto& one : log.defaults) asked.insert(one.object->dump(-1) + one.key + one.def);
    for (const std::string& one : asked) add(one);
}
} // namespace

int main(int argc, char**) {
    Dice dice;
    int good = 0, all = 0;
    const auto tried = [&](const std::function<void()>& f) {
        JsonAccessLog log;
        const bool hears = dice.one(3);
        if (hears) Json::setAccessLog(&log);
        ++all;
        try {
            f();
            ++good;
        } catch (const JsonError& e) {
            add(std::string("json ") + e.what());
        } catch (const std::exception& e) {
            add(e.what());
        }
        Json::setAccessLog(nullptr);
        if (hears) add(log);
    };
    for (int round = 0; round < 20000; ++round) {
        RouteRules rules;
        Json lanes = Json::object(), r = Json::object(), g = Json::object();
        some(r, dice, {"lines", "columnPadding", "flyColumnPadding", "trim", "smooth", "inOut", "jitter", "fade", "coverageStep"}, 5);
        some(g, dice, {"rowSpacing", "flyRowSpacing", "enabled"}, 5);
        if (dice.one(4)) g.set("flyAll", Json::fromBool(true));
        if (dice.one(4)) g.set("flySingle", Json::fromBool(true));
        if (!dice.one(10)) lanes.set("routes", dice.one(40) ? any(dice) : r);
        if (!dice.one(10)) lanes.set("groups", dice.one(9) ? any(dice) : g);
        tried([&] {
            RouteRules read;
            loadRouteRules(lanes, read);
            rules = read;
            add(rules);
        });
        rules.smooth = std::min(rules.smooth, 12);
        const Json j = route(dice);
        const int index = dice.in(0, 30);
        tried([&] {
            const RouteDef d = parseRoute(j, index);
            add(d);
            Json::setAccessLog(nullptr);
            add(routeToJson(d).dump(-1)), add(routeAiLength(d));
            for (const auto& line : buildRouteLines(d, rules)) {
                add(polylineLength(line)), add(int64_t(line.size()));
                for (Vec2 v : line) add(v);
            }
            const auto fly = flyingRoute(d.points[0], d.points[1], rules);
            add(fly);
            for (const auto& line : buildRouteLines(fly, rules)) add(polylineLength(line));
        });
        Json s = Json::object();
        if (!dice.one(30)) s.set("size", spot(dice));
        if (dice.one(3)) s.set("center", spot(dice));
        if (dice.one(2)) {
            Json b = Json::object();
            some(b, dice, {"left", "right", "top", "bottom"}, 2);
            s.set("bounds", dice.one(2) ? b : list(dice, dice.one(9) ? 3 : 4, 4, [&] { return number(dice); }));
        }
        some(s, dice, {"smooth"}, 3);
        if (dice.one(50)) s = any(dice);
        tried([&] {
            const ScreenDef d = parseScreen(s, index * 3 + 1, index);
            add(int64_t(d.enabled)), add(d.size), add(d.center);
            for (Real v : {d.left, d.right, d.top, d.bottom, d.smooth}) add(v);
        });
        std::vector<int> a, b;
        for (int i = dice.in(0, 2); i > 0; --i) a.push_back(dice.in(0, 3));
        for (int i = dice.in(0, 2); i > 0; --i) b.push_back(dice.in(0, 3));
        add(int64_t(screenGroupsMatch(a, b)));
    }
    std::printf("routes_data: %d of %d good, %016llx\n", good, all, (unsigned long long)hash);
    if (argc > 1) {
        const auto time = [](const char* name, int n, const std::function<void()>& f) {
            const auto from = std::chrono::steady_clock::now();
            for (int i = 0; i < n; ++i) f();
            std::printf("  %s %.2f us\n", name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
        };
        Json j = Json::object(), points = Json::array(), lanes = Json::object(), r = Json::object();
        j.set("from", Json::string("a")), j.set("to", Json::string("b"));
        for (int i = 0; i < 12; ++i) {
            Json p = Json::object(), at = Json::array();
            at.push(Json::number(i * 3.25 + 1)), at.push(Json::number(i % 3 * 1.5));
            p.set("at", at), p.set("slowdown", Json::number(1.5));
            points.push(p);
        }
        j.set("points", points);
        r.set("lines", Json::number(int64_t(6))), r.set("trim", Json::number(0.5)), lanes.set("routes", r);
        const RouteDef d = parseRoute(j, 0);
        RouteRules rules;
        const auto lines = buildRouteLines(d, rules);
        time("rules", 20000, [&] { loadRouteRules(lanes, rules); });
        time("a route of 12 points read", 20000, [&] { (void)parseRoute(j, 0); });
        time("written", 20000, [&] { (void)routeToJson(d); });
        time("its six lines", 5000, [&] { (void)buildRouteLines(d, rules); });
        time("the length of a line", 50000, [&] { (void)polylineLength(lines[0]); });
        time("its length for a computer player", 50000, [&] { (void)routeAiLength(d); });
        time("a route through the air", 50000, [&] { (void)flyingRoute({}, {Real::fromInt(9), Real::fromInt(4)}, rules); });
    }
    return argc > 1 || hash == 0x1a48b25fd57625a7 ? 0 : 1;
}

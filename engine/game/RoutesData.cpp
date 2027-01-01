// Routes of a map: their data and the lines that units walk. In Fledge: engine/fledge/routes_data.fdg.
#include "RoutesData.h"
#include "engine/fledge/JsonOut.h"
#include "fledge/RulesRead.h"

namespace nemi::game {
using namespace fledge::detail;

// In the order of routes_data.fdg.
template <class F> void fields(ScreenDef& s, F&& f) { f(s.size, s.center, s.left, s.right, s.top, s.bottom, s.smooth); }

namespace {
// The offsets go as one list, eight for each point.
void pack(fledge::Packed& to, const RouteDef& r) {
    to(r.from, r.to, r.points, int64_t(r.offsets.size() * 8));
    for (const auto& all : r.offsets) to(all);
    to(r.zones, r.slowdown, r.lines, r.blockers, r.coverage, r.flying);
}
RouteDef route(fledge::Unpacked from) {
    RouteDef r;
    from(r.from, r.to, r.points);
    r.offsets.resize(size_t(from.get<int64_t>() / 8));
    for (auto& all : r.offsets) from(all);
    from(r.zones, r.slowdown, r.lines, r.blockers, r.coverage, r.flying);
    return r;
}
fledge::Packed packed(const RouteDef& r) {
    fledge::Packed out;
    pack(out, r);
    return out;
}
Items numbers(const fledge::Packed& p) { return items(std::span(p.n)); }
} // namespace

void loadRouteRules(const Json& lanes, RouteRules& r) { r = readRules<RouteRules>(lanes, NEMI_RULES_READER(routes_rules), rulesPacked(r)); }
RouteDef parseRoute(const Json& j, int index) {
    const fledge::RulesDoc doc(j);
    const ThreadMemory memory;
    fl_arr_long out{};
    doc.done(pick<Real>(nemi_fdg_routes_read, nemi_fdg_routes_read_float)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), index, &out));
    return route(fledge::Unpacked(out));
}
Json routeToJson(const RouteDef& r) {
    const ThreadMemory memory;
    return fledge::jsonFrom(pick<Real>(nemi_fdg_routes_write, nemi_fdg_routes_write_float)(numbers(packed(r))));
}
std::vector<std::vector<Vec2>> buildRouteLines(const RouteDef& r, const RouteRules& rr) {
    auto from = packed(r);
    from(rr);
    const ThreadMemory memory;
    return fledge::Unpacked(pick<Real>(nemi_fdg_routes_lines, nemi_fdg_routes_lines_float)(numbers(from))).get<std::vector<std::vector<Vec2>>>();
}
Real polylineLength(const std::vector<Vec2>& pts) {
    const SmallMemory memory;
    return std::bit_cast<Real>(pick<Real>(nemi_fdg_routes_length, nemi_fdg_routes_length_float)(items(std::span(pts))));
}
Real routeAiLength(const RouteDef& r) {
    const ThreadMemory memory;
    return std::bit_cast<Real>(pick<Real>(nemi_fdg_routes_felt, nemi_fdg_routes_felt_float)(numbers(packed(r))));
}
RouteDef flyingRoute(Vec2 from, Vec2 to, const RouteRules& rr) {
    RouteDef r;
    r.flying = true;
    r.points.resize(5);
    r.offsets.assign(5, {});
    r.zones.assign(5, 0);
    r.slowdown.assign(5, Real{});
    const std::array<Real, 5> given{from.x, from.y, to.x, to.y, rr.inOut};
    const SmallMemory memory;
    pick<Real>(nemi_fdg_routes_flight, nemi_fdg_routes_flight_float)(items(std::span(given)), items(std::span(&r.points[0].x, 10)));
    return r;
}

ScreenDef parseScreen(const Json& j, int mapW, int mapH) {
    ScreenDef s;
    if (j.isNull()) return s;
    const fledge::RulesDoc doc(j);
    const ThreadMemory memory;
    fl_arr_long out{};
    doc.done(pick<Real>(nemi_fdg_routes_screen, nemi_fdg_routes_screen_float)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), mapW, mapH, value(s.smooth), &out));
    fledge::Unpacked{out}(s);
    s.enabled = true;
    return s;
}
bool screenGroupsMatch(const std::vector<int>& a, const std::vector<int>& b) {
    const SmallMemory memory;
    return nemi_fdg_routes_together(items(std::span(a)), items(std::span(b)));
}
} // namespace nemi::game

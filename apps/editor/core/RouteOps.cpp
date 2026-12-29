#include "RouteOps.h"
#include "SoundGenOps.h"
#include <cmath>
#include <stdexcept>

namespace nemi::editor {

std::vector<RoutePreviewLine> routePreviewLines(const game::Rules& rules, const MapDoc& doc) {
    std::vector<RoutePreviewLine> out;
    const Json& rs = doc.data.extra["routes"];
    for (size_t i = 0; i < rs.size(); ++i) {
        try {
            const auto lines = game::buildRouteLines(game::parseRoute(rs[i], int(i)), rules.routes);
            for (size_t k = 0; k < lines.size(); ++k) {
                RoutePreviewLine l; l.route = int(i); l.line = int(k);
                for (Vec2 p : lines[k]) l.pts.push_back({float(p.x.toDouble()), float(p.y.toDouble())});
                out.push_back(std::move(l));
            }
        } catch (const std::exception&) {}
    }
    return out;
}

namespace {

Json look(const game::RouteDef& r, const game::Rules& rules) {
    const auto lines = game::buildRouteLines(r, rules.routes);
    Json j = Json::object();
    j.set("route", game::routeToJson(r));
    j.set("length", Json::number(game::polylineLength(lines[0])));
    j.set("aiLength", Json::number(game::routeAiLength(r)));
    j.set("lineCount", Json::number(int64_t(lines.size())));
    return j;
}

Vec2 placeOf(const DocEntity& e) {
    const auto side = [](float v) { return fromQ16(int64_t(std::llround(double(v) * 65536.0))); };
    return {side(e.x), side(e.z)};
}

Json straight(const Workspace& ws, const Json& pair) {
    const auto place = [&](size_t i) { return placeOf(ws.map.data.entities.at(size_t(pair[i].integer()))); };
    game::RouteDef r = game::flyingRoute(place(0), place(1), ws.project.rules.routes);
    r.points.erase(r.points.begin() + 2); // no middle point on the ground
    r.flying = false;
    return game::routeToJson(r)["points"];
}

} // namespace

Json mapEntities(const Workspace& ws) {
    const game::Rules& rules = ws.project.rules;
    Json out = Json::array();
    for (const DocEntity& e : ws.map.data.entities) {
        const int type = rules.findType(e.type);
        Json one = Json::object();
        if (!e.id.empty()) one.set("id", Json::string(e.id));
        one.set("x", exactNumber(e.x));
        one.set("z", exactNumber(e.z));
        one.set("garrison", Json::fromBool(type >= 0 && rules.types[size_t(type)].garrisonMax > 0));
        out.push(std::move(one));
    }
    return out;
}

std::optional<Json> routeAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    Json out = Json::array();
    if (what == "route.look") {
        for (size_t i = 0; i < with.size(); ++i) out.push(look(game::parseRoute(with[i], int(i)), ws.project.rules));
    } else if (what == "route.straight") {
        for (const Json& pair : with.items()) out.push(straight(ws, pair));
    } else if (what == "route.screen") {
        game::parseScreen(with, ws.map.data.w, ws.map.data.h); // says what is wrong
    } else return std::nullopt;
    return out;
}

} // namespace nemi::editor

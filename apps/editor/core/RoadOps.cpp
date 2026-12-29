#include "RoadOps.h"
#include "engine/fledge/RoadNet.h"
#include "engine/roads/RoadNet.h"
#include "engine/roads/RoadRows.h"
#include <stdexcept>

namespace nemi::editor {

using namespace nemi::roads;

namespace {

using Types = std::vector<RoadTypeDef>;

Types types(const Json& rules) {
    try { return loadRoadTypes(rules); }
    catch (const std::exception&) { return loadRoadTypes(Json()); }
}

Json count(int64_t n) { return Json::number(n); }

// The order for road_edit.fdg: numbers as they are, the place of a kind of roads for its name, and for null the metres that a bridge
// beside the water has.
std::vector<Real> orderOf(const Json& given, const Types& kinds, const Json& rules) {
    std::vector<Real> out;
    out.reserve(given.size());
    for (const Json& x : given.items()) {
        if (x.isNumber()) out.push_back(x.fx());
        else if (x.isNull()) out.push_back(Real::fromInt(16) / roadCellMeters(rules));
        else {
            const int kind = findRoadType(kinds, x.str());
            if (kind < 0) throw std::runtime_error("unknown road type '" + x.str() + "' (road_types)");
            out.push_back(Real::fromInt(kind));
        }
    }
    return out;
}

// Changes the network. The ids of what is new. Throws why it does not work.
std::vector<int32_t> change(RoadNetwork& n, const Types& types, const std::vector<Real>& order, const MapDoc& doc) {
    const nemi::roads::detail::Row net(n, types, Real::fromRatio(1, 2), Real::fromInt(4));
    std::string error;
    const auto& cells = doc.data.cells;
    const std::vector<Real> row = fledge::roadChanged<Real>(net.items, order, net.kinds, {reinterpret_cast<const uint8_t*>(cells.data()), cells.size()},
                                                            doc.data.w, error);
    if (!error.empty()) throw std::runtime_error(error);
    nemi::roads::detail::Reader read{row, 0};
    std::vector<int32_t> made(size_t(read.count()));
    for (int32_t& id : made) id = read.count();
    n.nodes.resize(size_t(read.count()));
    for (RoadNode& d : n.nodes) {
        d.id = read.count();
        d.p = read.place();
        d.y = read.real();
    }
    std::vector<RoadEdge> edges(size_t(read.count()));
    for (RoadEdge& e : edges) {
        if (const int from = read.count(); from >= 0) e = n.edges[size_t(from)];
        e.id = read.count();
        e.a = read.count();
        e.b = read.count();
        e.typeIndex = read.count();
        e.type = types[size_t(e.typeIndex)].id;
        e.curved = read.yes();
        e.reversed = read.yes();
        e.c1 = read.place();
        e.c2 = read.place();
        e.y1 = read.real();
        e.y2 = read.real();
        for (RoadAttach& at : e.attach) {
            at.edge = read.count();
            at.dir = int8_t(read.count());
            at.lane0 = int8_t(read.count());
            at.lane1 = int8_t(read.count());
        }
    }
    n.edges = std::move(edges);
    return made;
}

// The network as it goes on the map, and what there is to know about it.
Json seen(const RoadNetwork& n, const Types& kinds) {
    const RoadGeometry g = buildRoadGeometry(n, kinds);
    Json out = Json::object(), about = Json::object(), edges = Json::array(), junctions = Json::array(), issues = Json::array();
    for (size_t i = 0; i < n.edges.size(); ++i) {
        Json e = Json::object();
        e.set("id", count(n.edges[i].id));
        e.set("length", Json::number(g.edges[i].length));
        int64_t spans[2] = {};
        for (const auto& s : g.edges[i].spans) ++spans[s.tunnel];
        if (spans[0]) e.set("bridges", count(spans[0]));
        if (spans[1]) e.set("tunnels", count(spans[1]));
        const RoadTypeDef& kind = kinds[size_t(n.edges[i].typeIndex)];
        e.set("lanes", Json::string(std::to_string(kind.lanes(1)) + "+" + std::to_string(kind.lanes(-1))));
        edges.push(std::move(e));
    }
    for (const auto& j : g.junctions) {
        Json o = Json::object();
        o.set("node", count(j.node));
        o.set("arms", count(int64_t(j.arms.size())));
        o.set("signal", Json::fromBool(j.signal));
        if (j.split) o.set("split", Json::fromBool(true));
        junctions.push(std::move(o));
    }
    for (const auto& s : g.issues) issues.push(Json::string(s));
    about.set("edgeInfo", std::move(edges));
    about.set("junctions", std::move(junctions));
    about.set("issues", std::move(issues));
    out.set("network", roadNetworkToJson(n));
    out.set("about", std::move(about));
    return out;
}

Json shownTypes(const Json& rules) {
    Json out = Json::object();
    out.set("cellMeters", Json::number(roadCellMeters(rules)));
    try { out.set("types", roadTypesToJson(rules)); }
    catch (const std::exception&) { out.set("types", roadTypesToJson(Json())); }
    return out;
}

const RoadEdge& edgeOf(const RoadNetwork& n, const Json& with) {
    const int at = n.edgeIndex(int32_t(with.getInt("edge", -1)));
    if (at < 0) throw std::runtime_error("no road edge " + std::to_string(with.getInt("edge", -1)));
    return n.edges[size_t(at)];
}

Json pointOf(Vec2 p) {
    Json out = Json::array();
    out.push(Json::number(p.x));
    out.push(Json::number(p.y));
    return out;
}

// The points that would bend a straight road and leave it straight.
Json straight(const RoadNetwork& n, const RoadEdge& e) {
    const Vec2 a = n.nodes[size_t(n.nodeIndex(e.a))].p, b = n.nodes[size_t(n.nodeIndex(e.b))].p;
    Json out = Json::array();
    out.push(pointOf(a + (b - a) / Real::fromInt(3)));
    out.push(pointOf(a + (b - a) * Real::fromRatio(2, 3)));
    return out;
}

// Where along a road, 0 to 1, a point is nearest, and on which side of it.
Json nearest(const RoadNetwork& n, const Types& kinds, const RoadEdge& e, const Json& point) {
    const RoadGeometry g = buildRoadGeometry(n, kinds);
    const RoadEdgeGeom& road = g.edges[size_t(&e - n.edges.data())];
    Real along, beside;
    roadProject(road, {point[size_t(0)].fx(), point[size_t(1)].fx()}, along, beside);
    Json out = Json::object();
    out.set("at", Json::number(road.length > Real{} ? along / road.length : Real::fromRatio(1, 2)));
    out.set("side", count(beside < Real{} ? -1 : 1));
    return out;
}

} // namespace

std::optional<Json> roadAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("road.")) return std::nullopt;
    const Json& rules = ws.project.rulesJson["roadTypes"];
    if (what == "road.types") return shownTypes(rules);
    if (what == "road.check") {
        loadRoadTypes(with); // says what is wrong
        return Json::object();
    }
    const Types kinds = types(rules);
    if (what == "road.look") return seen(parseRoadNetwork(with, kinds), kinds);
    RoadNetwork n = parseRoadNetwork(with["network"], kinds);
    if (what == "road.straight") return straight(n, edgeOf(n, with));
    if (what == "road.nearest") return nearest(n, kinds, edgeOf(n, with), with["point"]);
    if (what != "road.change") return std::nullopt;
    const auto made = change(n, kinds, orderOf(with["order"], kinds, rules), ws.map);
    parseRoadNetwork(roadNetworkToJson(n), kinds); // says what would be wrong on the map
    Json out = seen(n, kinds), ids = Json::array();
    for (const int32_t id : made) ids.push(count(id));
    out.set("made", std::move(ids));
    return out;
}

} // namespace nemi::editor

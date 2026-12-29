#include "RoadOps.h"
#include <algorithm>
#include <stdexcept>
#include "../../../engine/fledge/RoadNet.h"
#include "../../../engine/roads/RoadRows.h"

namespace nemi::editor {

using namespace game;
using namespace nemi::roads;   // spline roads (engine/roads)

namespace roads {

std::vector<RoadTypeDef> types(const Workspace& ws) {
    try { return loadRoadTypes(ws.project.rulesJson["roadTypes"]); }
    catch (const std::exception&) { return loadRoadTypes(Json()); }
}

RoadNetwork read(const MapDoc& doc, const std::vector<RoadTypeDef>& types) {
    return parseRoadNetwork(doc.data.extra["roadNetwork"], types);
}

void write(MapDoc& doc, const RoadNetwork& n) {
    if (n.nodes.empty() && n.edges.empty()) { doc.data.extra.erase("roadNetwork"); return; }
    doc.data.extra.set("roadNetwork", roadNetworkToJson(n));
}

namespace {

constexpr int64_t kNone = -2147483648;   // NONE of road_edit.fdg

// What road_edit.fdg is asked to do.
struct Order {
    enum What { Draw, Cut, Remove, Move };
    std::vector<Real> items;

    explicit Order(What what) { count(what); }
    void count(int64_t n) { items.push_back(Real::fromInt(n)); }
    void put(Real x) { items.push_back(x); }
    void put(Vec2 p) { items.insert(items.end(), {p.x, p.y}); }
    void ids(const Json& list) {
        count(int64_t(list.items().size()));
        for (const Json& id : list.items()) count(int32_t(id.integer()));
    }
};

// Changes the network. The ids of what is new. Throws why it does not work.
std::vector<int32_t> change(RoadNetwork& n, const std::vector<RoadTypeDef>& types, const Order& order, const MapDoc& doc) {
    const nemi::roads::detail::Row net(n, types, Real::fromRatio(1, 2), Real::fromInt(4));
    std::string error;
    const auto& cells = doc.data.cells;
    const std::vector<Real> row = fledge::roadChanged<Real>(net.items, order.items, net.kinds, {reinterpret_cast<const uint8_t*>(cells.data()), cells.size()},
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

} // namespace

} // namespace roads

// ------------------------------------------------------------------ MCP

namespace {
void needProject(const Workspace& ws) { if (ws.project.dir.empty()) throw std::runtime_error("no game is open: call open_game first"); }
Real num(const Json& v, const char* what) {
    if (!v.isNumber()) throw std::runtime_error(std::string(what) + ": a number");
    return v.fx();
}
Vec2 pt(const Json& v, const char* what) {
    if (!v.isArray() || v.size() < 2) throw std::runtime_error(std::string(what) + ": [x, z] or [x, z, height]");
    return {num(v[size_t(0)], what), num(v[size_t(1)], what)};
}
Json summary(const RoadNetwork& n, const std::vector<RoadTypeDef>& T, const RoadGeometry& g) {
    Json j = roadNetworkToJson(n);
    Json info = Json::array();
    for (size_t i = 0; i < n.edges.size(); ++i) {
        Json e = Json::object();
        e.set("id", Json::number(int64_t(n.edges[i].id)));
        e.set("length", Json::number(g.edges[i].length));
        int bridges = 0, tunnels = 0;
        for (auto& sp : g.edges[i].spans) (sp.tunnel ? tunnels : bridges)++;
        if (bridges) e.set("bridges", Json::number(int64_t(bridges)));
        if (tunnels) e.set("tunnels", Json::number(int64_t(tunnels)));
        e.set("lanes", Json::string(std::to_string(T[size_t(n.edges[i].typeIndex)].lanes(1)) + "+" + std::to_string(T[size_t(n.edges[i].typeIndex)].lanes(-1))));
        info.push(e);
    }
    j.set("edgeInfo", info);
    Json js = Json::array();
    for (auto& J : g.junctions) {
        Json o = Json::object();
        o.set("node", Json::number(int64_t(J.node)));
        o.set("arms", Json::number(int64_t(J.arms.size())));
        o.set("signal", Json::fromBool(J.signal));
        if (J.split) o.set("split", Json::fromBool(true));
        js.push(o);
    }
    j.set("junctions", js);
    Json is = Json::array();
    for (auto& s : g.issues) is.push(Json::string(s));
    j.set("issues", is);
    return j;
}
} // namespace

void registerRoadOps(Workspace& ws) {
    Workspace* w = &ws;
    auto add = [&ws](const char* name, const char* desc, const char* schema, Workspace::OpFn fn) {
        ws.registerOp({name, desc, Json::parse(schema), std::move(fn), false});
    };
    auto commit = [w](RoadNetwork& n, const std::vector<RoadTypeDef>& T, const std::string& text) {
        // validate by parsing what we write
        Json j = roadNetworkToJson(n);
        parseRoadNetwork(j, T);
        roads::write(w->map, n);
        w->map.touched();
        w->note({Change::Map, 0, 0, -1, -1, -1, text});
    };
    add("road_types",
        "Road types for spline roads (docs/roads.md): the built-in library (city streets, avenues, boulevard, one-way, "
        "highways and ramps, rural roads, gravel / dirt roads, paths) plus rules \"roadTypes\". Each: id, name, category, "
        "lanes per direction (use, width in cells), median, curbs / sidewalks / barriers per side, surface, width, props.",
        "{}", [w](const Json&) {
            needProject(*w);
            Json r = Json::object();
            r.set("cellMeters", Json::number(roadCellMeters(w->project.rulesJson["roadTypes"])));
            try { r.set("types", roadTypesToJson(w->project.rulesJson["roadTypes"])); }
            catch (const std::exception&) { r.set("types", roadTypesToJson(Json())); }
            return r;
        });
    add("road_type_set",
        "Add or change a road type in rules \"roadTypes\" (metres, km/h). 'id', 'type': {\"extends\": \"street_2\", "
        "\"name\", \"lanes\": {\"forward\": 2 | [\"car\", \"bus\", \"parking\"], \"backward\": .., \"width\": 3.5}, "
        "\"median\": {\"width\", \"surface\", \"barrier\", \"curb\"}, \"sides\" / \"left\" / \"right\": {\"curb\": none|low|high|sloped|shoulder, "
        "\"sidewalk\", \"shoulder\", \"shoulderSurface\", \"barrier\": none|guardrail|concrete|fence|wall|hedge}, \"surface\", "
        "\"centre\": none|dashed|solid|double|yellow, \"speed\", \"props\": [{\"shape\": lamp|tree|bush|flowerbed|bollard|pole|bench|sign "
        "or \"model\" or \"type\", \"side\": -1|0|1|2, \"spacing\", \"phase\", \"offset\"}]}. null removes the game's type.",
        R"({"properties": {"id": {"type": "string"}, "type": {}}, "required": ["id"]})",
        [w](const Json& p) {
            needProject(*w);
            const std::string id = p.getStr("id");
            if (id.empty() || id[0] == '_') throw std::runtime_error("id: a name like \"my_street\"");
            Json all = w->project.rulesJson["roadTypes"].isObject() ? w->project.rulesJson["roadTypes"] : Json::object();
            if (p["type"].isNull()) all.erase(id); else all.set(id, p["type"]);
            loadRoadTypes(all);   // throws a readable error before anything is written
            Json q = Json::object();
            q.set("path", Json::string("roadTypes"));
            q.set("value", all);
            return w->call("rules_set", q);
        });
    add("road_network",
        "The open map's spline road network (map \"roadNetwork\"): nodes (id, x, z, y = metres over the ground), edges "
        "(id, a, b, type, c1 / c2 Bezier control points [x, z, height], attachA / attachB = lanes of another edge the "
        "end leaves from), per-edge length / bridges / tunnels, junctions (arms, signal) and problems.",
        "{}", [w](const Json&) {
            needProject(*w);
            const auto T = roads::types(*w);
            const RoadNetwork n = roads::read(w->map, T);
            return summary(n, T, buildRoadGeometry(n, T));
        });
    add("road_add",
        "Draw a road: 'points' [[x, z] or [x, z, height], ...] (2 or more; heights in metres over the ground: > 1.5 "
        "makes a bridge, < -2.5 a tunnel) or node ids; 'type' (road_types); 'curve': \"straight\" (a polyline, default), "
        "\"smooth\" (one smooth spline through the points) or \"bezier\" (exactly [a, c1, c2, b]). Ends snap to nodes "
        "and edges within 'snap' cells (default 1.5): a road ending on an edge splits it into a junction. 'fromLanes' "
        "{\"edge\": id, \"lanes\": [first, last], \"dir\": 1|-1} starts the road on those lanes of a road (a ramp / "
        "branch, the first point on that road); 'toLanes' likewise for the end (a merge). 'reversed' for one-way types.",
        R"({"properties": {"points": {"type": "array"}, "type": {"type": "string"}, "curve": {"type": "string"},
            "snap": {"type": "number"}, "fromLanes": {"type": "object"}, "toLanes": {"type": "object"}, "reversed": {"type": "boolean"}},
            "required": ["points", "type"]})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            const Json& pts = p["points"];
            if (!pts.isArray() || pts.size() < 2) throw std::runtime_error("points: at least two");
            const std::string curve = p.getStr("curve", "straight");
            const std::string type = p.getStr("type");
            const int kind = findRoadType(T, type);
            if (kind < 0) throw std::runtime_error("unknown road type '" + type + "' (road_types)");
            const int way = curve == "straight" ? 0 : curve == "smooth" ? 1 : curve == "bezier" ? 2 : -1;
            if (way < 0) throw std::runtime_error("curve: straight | smooth | bezier");
            if (way == 2 && pts.size() != 4) throw std::runtime_error("curve \"bezier\": points [a, c1, c2, b]");
            roads::Order order(roads::Order::Draw);
            order.count(kind);
            order.count(way);
            order.count(p.getBool("reversed", false));
            order.put(p.has("snap") ? p.getFx("snap") : Real::fromRatio(3, 2));
            order.put(Real::fromInt(16) / roadCellMeters(w->project.rulesJson["roadTypes"]));   // metres of a bridge beside the water
            for (const char* end : {"fromLanes", "toLanes"}) {
                const Json& j = p[end];
                const Json& l = j["lanes"];
                const bool given = j.isObject(), list = l.isArray();
                const auto first = int8_t(!given ? 0 : list ? l[size_t(0)].integer() : l.integer());
                order.count(given ? int64_t(int32_t(j.getInt("edge", -1))) : roads::kNone);
                order.count(given && j.getInt("dir", 1) < 0 ? -1 : 1);
                order.count(first);
                order.count(given && list && l.size() > 1 ? int8_t(l[size_t(1)].integer()) : first);
            }
            order.count(int64_t(pts.size()));
            for (const Json& v : pts.items()) {
                const bool node = v.isNumber();
                order.count(node ? int64_t(int32_t(v.integer())) : roads::kNone);
                order.put(node ? Vec2{} : pt(v, "points"));
                order.put(!node && v.size() > 2 ? num(v[size_t(2)], "height") : Real{});
            }
            w->map.beginEdit();
            const std::vector<int32_t> made = roads::change(n, T, order, w->map);
            commit(n, T, "Дорога: " + type);
            Json out = summary(n, T, buildRoadGeometry(n, T));
            Json ids = Json::array();
            for (int32_t id : made) ids.push(Json::number(int64_t(id)));
            out.set("added", ids);
            return out;
        });
    add("road_node_set",
        "Move a road node: 'node' id, 'x', 'z' (cells), 'y' (metres over the ground: bridges / tunnels). The control "
        "points next to it follow.",
        R"({"properties": {"node": {"type": "integer"}, "x": {"type": "number"}, "z": {"type": "number"}, "y": {"type": "number"}}, "required": ["node"]})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            const int32_t id = int32_t(p.getInt("node", -1));
            const int k = n.nodeIndex(id);
            if (k < 0) throw std::runtime_error("no road node " + std::to_string(id));
            const RoadNode d = n.nodes[size_t(k)];
            w->map.beginEdit();
            roads::Order order(roads::Order::Move);
            order.count(id);
            order.put(Vec2{p.has("x") ? p.getFx("x") : d.p.x, p.has("z") ? p.getFx("z") : d.p.y});
            order.put(p.has("y") ? p.getFx("y") : d.y);
            roads::change(n, T, order, w->map);
            commit(n, T, "Узел дороги " + std::to_string(id));
            return summary(n, T, buildRoadGeometry(n, T));
        });
    add("road_edge_set",
        "Change a road edge: 'edge' id; 'type'; 'c1' / 'c2' ([x, z] or [x, z, height]) to bend it, 'straight': true to "
        "straighten; 'y1' / 'y2' heights of the control points; 'reversed'; 'bridge': {\"scheme\", \"material\", \"spans\", "
        "\"open\", \"waterLevel\"} (or null to clear) to assign any of the 16 ARCHON bridge schemes.",
        R"({"properties": {"edge": {"type": "integer"}, "type": {"type": "string"}, "c1": {"type": "array"}, "c2": {"type": "array"},
            "straight": {"type": "boolean"}, "y1": {"type": "number"}, "y2": {"type": "number"}, "reversed": {"type": "boolean"},
            "bridge": {"type": ["object", "null"]}}, "required": ["edge"]})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            const int ei = n.edgeIndex(int32_t(p.getInt("edge", -1)));
            if (ei < 0) throw std::runtime_error("no road edge " + std::to_string(p.getInt("edge", -1)));
            RoadEdge& e = n.edges[size_t(ei)];
            w->map.beginEdit();
            if (p.has("type")) {
                e.type = p.getStr("type");
                e.typeIndex = findRoadType(T, e.type);
                if (e.typeIndex < 0) throw std::runtime_error("unknown road type '" + e.type + "'");
            }
            if (p.getBool("straight", false)) e.curved = false;
            if (p.has("c1") || p.has("c2")) {
                Vec2 A, c1, c2, B;
                A = n.nodes[size_t(n.nodeIndex(e.a))].p; B = n.nodes[size_t(n.nodeIndex(e.b))].p;
                c1 = e.curved ? e.c1 : A + (B - A) / Real::fromInt(3); c2 = e.curved ? e.c2 : A + (B - A) * Real::fromRatio(2, 3);
                if (p.has("c1")) { c1 = pt(p["c1"], "c1"); if (p["c1"].size() > 2) e.y1 = p["c1"][size_t(2)].fx(); }
                if (p.has("c2")) { c2 = pt(p["c2"], "c2"); if (p["c2"].size() > 2) e.y2 = p["c2"][size_t(2)].fx(); }
                e.curved = true; e.c1 = c1; e.c2 = c2;
            }
            if (p.has("y1")) e.y1 = p.getFx("y1");
            if (p.has("y2")) e.y2 = p.getFx("y2");
            if (p.has("reversed")) e.reversed = p.getBool("reversed");
            if (p.has("bridge")) {
                const Json& br = p["bridge"];
                if (br.isNull()) {
                    e.bridge = RoadBridgeDef{};
                } else if (br.isObject()) {
                    if (br.has("scheme")) e.bridge.scheme = br.getStr("scheme");
                    if (br.has("material")) e.bridge.material = br.getStr("material", "steel");
                    if (br.has("spans")) e.bridge.spans = uint32_t(std::clamp<int64_t>(br.getInt("spans", 0), 0, 12));
                    if (br.has("open")) e.bridge.openFraction = fxClamp(br.getFx("open"), Real{}, Real::fromInt(1));
                    if (br.has("waterLevel")) e.bridge.waterLevel = fxMax(Real{}, br.getFx("waterLevel"));
                } else {
                    throw std::runtime_error("bridge must be an object or null");
                }
            }
            commit(n, T, "Дорога " + std::to_string(e.id));
            return summary(n, T, buildRoadGeometry(n, T));
        });
    add("road_stop_set",
        "Bus stop bay (\"карман\") on a road edge: the carriageway widens at the kerb, the sidewalk gives way, a "
        "shelter stands behind it. 'edge' id; 'at' (0..1 along the edge) or 'point' [x, z] (its nearest place, and "
        "the side it is on); 'side' 1 right / -1 left of a -> b; 'length' / 'taper' metres (default 18 / 12); "
        "'width' metres (default: the kerb lane); 'shelter' (default true). 'remove': true deletes the bay nearest to "
        "'at' / 'point'. 'parking': true makes a parking zone instead (marked spaces, 'stall' metres each, default 6; "
        "width 2.5 m, taper 5 m, length 24 m): in the parking lane where the road has one on that side, else a bay "
        "cut into the sidewalk.",
        R"({"properties": {"edge": {"type": "integer"}, "at": {"type": "number"}, "point": {"type": "array"}, "side": {"type": "integer"},
            "length": {"type": "number"}, "taper": {"type": "number"}, "width": {"type": "number"}, "shelter": {"type": "boolean"},
            "remove": {"type": "boolean"}, "parking": {"type": "boolean"}, "stall": {"type": "number"}}, "required": ["edge"]})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            const int ei = n.edgeIndex(int32_t(p.getInt("edge", -1)));
            if (ei < 0) throw std::runtime_error("no road edge " + std::to_string(p.getInt("edge", -1)));
            const RoadGeometry g = buildRoadGeometry(n, T);
            Real at = p.getFx("at", Real::fromRatio(1, 2));
            int side = int(p.getInt("side", 1));
            if (p.has("point")) {
                Real along, lat;
                roadProject(g.edges[size_t(ei)], pt(p["point"], "point"), along, lat);
                at = g.edges[size_t(ei)].length > Real{} ? along / g.edges[size_t(ei)].length : Real::fromRatio(1, 2);
                if (!p.has("side")) side = lat < Real{} ? -1 : 1;
            }
            w->map.beginEdit();
            RoadEdge& e = n.edges[size_t(ei)];
            const bool parking = p.getBool("parking", false);
            if (p.getBool("remove", false)) {
                int best = -1;
                for (size_t k = 0; k < e.bays.size(); ++k)
                    if (e.bays[k].parking == parking && (best < 0 || fxAbs(e.bays[k].at - at) < fxAbs(e.bays[size_t(best)].at - at))) best = int(k);
                if (best < 0) throw std::runtime_error(parking ? "this edge has no parking zones" : "this edge has no bus stop bays");
                e.bays.erase(e.bays.begin() + best);
                commit(n, T, parking ? "Парковка удалена" : "Остановка удалена");
            } else if (parking) {
                RoadBay b;
                b.parking = true; b.shelter = false;
                b.at = fxClamp(at, Real{}, Real::fromInt(1));
                b.side = int8_t(side < 0 ? -1 : 1);
                b.length = p.getFx("length", Real::fromInt(24));
                b.taper = p.getFx("taper", Real::fromInt(5));
                b.width = p.getFx("width", Real::fromRatio(5, 2));
                b.stall = p.getFx("stall", Real::fromInt(6));
                e.bays.push_back(b);
                commit(n, T, "Парковочная зона");
            } else {
                RoadBay b;
                b.at = fxClamp(at, Real{}, Real::fromInt(1));
                b.side = int8_t(side < 0 ? -1 : 1);
                if (p.has("length")) b.length = p.getFx("length");
                if (p.has("taper")) b.taper = p.getFx("taper");
                if (p.has("width")) b.width = p.getFx("width");
                b.shelter = p.getBool("shelter", true);
                e.bays.push_back(b);
                commit(n, T, "Остановка с карманом");
            }
            return summary(n, T, buildRoadGeometry(n, T));
        });
    add("road_driveway_set",
        "Driveway (\"заезд во двор\") on a road edge: the kerb and sidewalk come down over short flares, an asphalt "
        "apron crosses the sidewalk and runs on into the yard. 'edge' id; 'at' (0..1) or 'point' [x, z] (its nearest "
        "place, and the side it is on); 'side' 1 right / -1 left of a -> b; 'width' metres (default 3.5); 'depth' "
        "metres into the yard behind the sidewalk (default 6). 'remove': true deletes the driveway nearest to 'at' / 'point'.",
        R"({"properties": {"edge": {"type": "integer"}, "at": {"type": "number"}, "point": {"type": "array"}, "side": {"type": "integer"},
            "width": {"type": "number"}, "depth": {"type": "number"}, "remove": {"type": "boolean"}}, "required": ["edge"]})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            const int ei = n.edgeIndex(int32_t(p.getInt("edge", -1)));
            if (ei < 0) throw std::runtime_error("no road edge " + std::to_string(p.getInt("edge", -1)));
            const RoadGeometry g = buildRoadGeometry(n, T);
            Real at = p.getFx("at", Real::fromRatio(1, 2));
            int side = int(p.getInt("side", 1));
            if (p.has("point")) {
                Real along, lat;
                roadProject(g.edges[size_t(ei)], pt(p["point"], "point"), along, lat);
                at = g.edges[size_t(ei)].length > Real{} ? along / g.edges[size_t(ei)].length : Real::fromRatio(1, 2);
                if (!p.has("side")) side = lat < Real{} ? -1 : 1;
            }
            w->map.beginEdit();
            RoadEdge& e = n.edges[size_t(ei)];
            if (p.getBool("remove", false)) {
                int best = -1;
                for (size_t k = 0; k < e.driveways.size(); ++k)
                    if (best < 0 || fxAbs(e.driveways[k].at - at) < fxAbs(e.driveways[size_t(best)].at - at)) best = int(k);
                if (best < 0) throw std::runtime_error("this edge has no driveways");
                e.driveways.erase(e.driveways.begin() + best);
                commit(n, T, "Заезд удалён");
            } else {
                RoadDriveway d;
                d.at = fxClamp(at, Real{}, Real::fromInt(1));
                d.side = int8_t(side < 0 ? -1 : 1);
                d.width = p.getFx("width", d.width);
                d.depth = p.getFx("depth", d.depth);
                e.driveways.push_back(d);
                commit(n, T, "Заезд во двор");
            }
            return summary(n, T, buildRoadGeometry(n, T));
        });
    add("road_split",
        "Split a road edge into two at a point ('at' [x, z]) or Bezier parameter 't' (0..1); returns the new node.",
        R"({"properties": {"edge": {"type": "integer"}, "at": {"type": "array"}, "t": {"type": "number"}}, "required": ["edge"]})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            roads::Order order(roads::Order::Cut);
            order.count(int32_t(p.getInt("edge", -1)));
            order.count(p.has("at"));
            order.put(p.has("at") ? Real{} : p.getFx("t", Real::fromRatio(1, 2)));
            order.put(p.has("at") ? pt(p["at"], "at") : Vec2{});
            const std::vector<int32_t> made = roads::change(n, T, order, w->map);
            w->map.beginEdit();
            commit(n, T, "Дорога разделена");
            Json out = summary(n, T, buildRoadGeometry(n, T));
            out.set("node", Json::number(int64_t(made.at(0))));
            return out;
        });
    add("road_delete",
        "Delete road edges ('edges': ids) and / or nodes with their edges ('nodes': ids); 'all': true clears the network.",
        R"({"properties": {"edges": {"type": "array"}, "nodes": {"type": "array"}, "all": {"type": "boolean"}}})",
        [w, commit](const Json& p) {
            needProject(*w);
            const auto T = roads::types(*w);
            RoadNetwork n = roads::read(w->map, T);
            w->map.beginEdit();
            if (p.getBool("all", false)) n = RoadNetwork{};
            roads::Order order(roads::Order::Remove);
            order.ids(p["edges"]);
            order.ids(p["nodes"]);
            roads::change(n, T, order, w->map);
            commit(n, T, "Дороги удалены");
            return summary(n, T, buildRoadGeometry(n, T));
        });
}

} // namespace nemi::editor

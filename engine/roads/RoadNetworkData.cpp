// The network of roads of a map and its document "roadNetwork", read and written by engine/fledge/road_data.fdg.
#include "RoadRows.h"
#include "engine/fledge/RoadNet.h"
#include <algorithm>
#include <map>
#include <string_view>

namespace nemi::roads {

namespace {

const std::map<std::string_view, std::vector<std::string>>& keysByPlace() {
    static const std::vector<std::string> side{"curb", "curbHeight", "shoulder", "shoulderSurface", "sidewalk", "sidewalkSurface", "barrier", "barrierHeight"},
        attach{"edge", "dir", "lanes"}, lane{"use", "width"};
    static const std::map<std::string_view, std::vector<std::string>> keys{
        {"nodes", {"id", "x", "z", "y"}},
        {"edges", {"id", "a", "b", "type", "c1", "c2", "y1", "y2", "attachA", "attachB", "reversed", "driveways", "stops", "parking", "bridge"}},
        {"attachA", attach}, {"attachB", attach},
        {"driveways", {"at", "side", "width", "depth"}},
        {"stops", {"at", "side", "length", "taper", "width", "stall", "shelter"}},
        {"parking", {"at", "side", "length", "taper", "width", "stall", "inside"}},
        {"bridge", {"scheme", "material", "spans", "open", "waterLevel"}},
        {"kind", {"extends", "abstract", "name", "category", "lanes", "median", "sides", "left", "right", "surface", "centre", "laneLines", "crossings",
                  "speed", "props", "look"}},
        {"lanes", {"forward", "backward", "width"}}, {"forward", lane}, {"backward", lane},
        {"median", {"width", "surface", "barrier", "curb"}},
        {"sides", side}, {"left", side}, {"right", side},
        {"props", {"shape", "model", "type", "side", "spacing", "phase", "offset", "scale", "onBridges"}},
    };
    return keys;
}

void ask(const Json& j, std::string_view place) {
    for (const Json& x : j.items()) ask(x, place);
    if (!j.isObject()) return;
    const auto keys = keysByPlace().find(place);
    if (keys == keysByPlace().end()) (void)j.members();
    else for (const std::string& k : keys->second) ask(j[k], k);
}

} // namespace

void detail::markRead(const Json& roads) {
    if (!Json::accessLog()) return;
    for (const auto& [k, v] : roads.members()) ask(v, keysByPlace().count(k) ? std::string_view(k) : "kind");
}

int RoadNetwork::nodeIndex(int32_t id) const {
    for (size_t i = 0; i < nodes.size(); ++i) if (nodes[i].id == id) return int(i);
    return -1;
}
int RoadNetwork::edgeIndex(int32_t id) const {
    for (size_t i = 0; i < edges.size(); ++i) if (edges[i].id == id) return int(i);
    return -1;
}
int32_t RoadNetwork::nextNodeId() const { int32_t m = 0; for (auto& n : nodes) m = std::max(m, n.id); return m + 1; }
int32_t RoadNetwork::nextEdgeId() const { int32_t m = 0; for (auto& e : edges) m = std::max(m, e.id); return m + 1; }

RoadNetwork parseRoadNetwork(const Json& j, const std::vector<RoadTypeDef>& types) {
    RoadNetwork n;
    if (j.isNull()) return n;
    detail::markRead(j);
    std::vector<std::string_view> kinds;
    std::vector<std::string> texts;
    std::vector<int32_t> lanes;
    kinds.reserve(types.size());
    lanes.reserve(types.size() * 2);
    for (const RoadTypeDef& t : types) {
        kinds.push_back(t.id);
        for (const int dir : {1, -1}) lanes.push_back(t.lanes(dir));
    }
    JsonRows network;
    const size_t parts = j["nodes"].size() + j["edges"].size();
    network.rows.reserve(parts * 16 + 16);
    network.texts.reserve(parts * 64 + 64);
    network.add(j);
    const std::vector<Real> row = fledge::roadNetworkRow<Real>(network, kinds, lanes, texts);
    n.extra = Json::object();
    for (const auto& [k, v] : j.members()) if (k != "nodes" && k != "edges") n.extra.set(k, v);
    n.signals = n.extra.getBool("signals", true);
    detail::Reader read{row};
    n.nodes.resize(size_t(read.count()));
    for (RoadNode& d : n.nodes) {
        d.id = read.count();
        d.p = read.place();
        d.y = read.real();
    }
    int left = read.count();
    n.edges.reserve(size_t(left));
    for (; left > 0; --left) {
        n.edges.push_back(read.edge());
        n.edges.back().type = kinds[size_t(n.edges.back().typeIndex)];
    }
    size_t word = 0;
    for (RoadEdge& e : n.edges) {
        if (!read.yes()) continue;
        RoadBridgeDef& b = e.bridge;
        b.scheme = std::move(texts[word++]);
        b.material = std::move(texts[word++]);
        b.spans = uint32_t(read.count());
        b.openFraction = read.real();
        b.waterLevel = read.real();
    }
    return n;
}

Json roadNetworkToJson(const RoadNetwork& n) {
    detail::Row row(n);
    const std::string extra = n.extra.isObject() && n.extra.size() ? n.extra.dump(-1) : "";
    std::vector<std::string_view> texts{extra};
    for (const RoadEdge& e : n.edges) {
        texts.push_back(e.type);
        row.count(e.bridge.hasScheme());
        if (!e.bridge.hasScheme()) continue;
        texts.insert(texts.end(), {e.bridge.scheme, e.bridge.material});
        row.count(e.bridge.spans);
        row.put(e.bridge.openFraction);
        row.put(e.bridge.waterLevel);
    }
    return Json::parse(fledge::roadNetworkText<Real>(row.items, texts));
}

} // namespace nemi::roads

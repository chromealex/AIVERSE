// Spline road network: map "roadNetwork" parsing and the shared geometry (RoadNet.h, docs/roads.md).
#include "RoadNet.h"
#include <stdexcept>
#include "RoadRows.h"
#include "engine/fledge/RoadNet.h"
#include "engine/roads/fledge/RoadLines.h"

namespace nemi::roads {

using namespace detail;

namespace {

static_assert(sizeof(RoadSample) == 7 * sizeof(Real));
std::span<const Real> numbers(const RoadEdgeGeom& g) { return {reinterpret_cast<const Real*>(g.pts.data()), g.pts.size() * 7}; }

} // namespace

RoadSample roadSampleAt(const RoadEdgeGeom& g, Real s) {
    const std::vector<Real> at = fledge::roadAt(numbers(g), s);
    return {{at[0], at[1]}, {at[2], at[3]}, at[4], at[5], at[6]};
}

void roadProject(const RoadEdgeGeom& g, Vec2 p, Real& s, Real& lateral) {
    const std::vector<Real> at = fledge::roadNearest(numbers(g), p);
    s = at[0];
    lateral = at[1];
}

RoadGeometry buildRoadGeometry(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, const RoadGround& ground, Real step, Real cellMetres) {
    const Row net(n, types, fxMax(step, Real::fromRatio(1, 8)), cellMetres);
    std::vector<std::string> issues;
    const std::vector<Real> row = fledge::roadShapeRow<Real>(net.items, net.kinds, ground, issues);
    if (row.empty()) throw std::runtime_error("roads: the shape of the network could not be made");
    return readShape(row, std::move(issues));
}

std::vector<uint8_t> rasterizeRoads(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, int w, int h) {
    const Row net(n, types, Real::fromRatio(1, 2), Real::fromInt(4));
    return fledge::roadCells<Real>(net.items, net.kinds, w, h);
}

Json roadDecks(const RoadNetwork& n, const std::vector<RoadTypeDef>& types, const RoadGeometry& G) {
    Json list = Json::array();
    for (size_t i = 0; i < n.edges.size(); ++i) {
        const RoadEdgeGeom& g = G.edges[i];
        const RoadTypeDef& t = types[size_t(n.edges[i].typeIndex)];
        int k = 0;
        for (auto& sp : g.spans) {
            // Open movable drawbridges are not drivable decks (vehicles must stop before the lifted/swung span).
            if (!sp.tunnel && !n.edges[i].bridge.passable()) { ++k; continue; }
            const std::vector<Real> way = fledge::roadDeck(numbers(g), sp.s0, sp.s1, g.length);
            Json d = Json::object();
            d.set("id", Json::string("road_" + std::to_string(n.edges[i].id) + "_" + std::to_string(k++)));
            d.set("width", Json::number((t.carriageway(1) + t.carriageway(-1)) + Real::fromRatio(1, 2)));
            if (!sp.tunnel && n.edges[i].bridge.hasScheme()) {
                d.set("bridgeScheme", Json::string(n.edges[i].bridge.scheme));
                d.set("bridgeMaterial", Json::string(n.edges[i].bridge.material));
            }
            if (way.size() < 6) continue;
            Json path = Json::array();
            for (size_t at = 0; at < way.size(); at += 3) {
                Json p = Json::array();
                for (size_t c = at; c < at + 3; ++c) p.push(Json::number(way[c]));
                path.push(p);
            }
            d.set("path", path);
            if (sp.tunnel) d.set("tunnel", Json::fromBool(true));
            list.push(d);
        }
    }
    return list;
}

} // namespace nemi::roads

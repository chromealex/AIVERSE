// Traffic on spline roads (docs/traffic.md § Spline roads): the traffic network built from the map's "roadNetwork" (engine/roads/RoadNet.h) instead of road
// tiles, by engine/fledge/traffic_net.fdg. Fixed math only: the same network on every machine.
#include "TrafficRoads.h"
#include "engine/fledge/TrafficNet.h"
#include "engine/roads/RoadRows.h"
#include <stdexcept>

namespace nemi::game {
namespace tl = lib::mechanics;

tl::TrafficNet buildTrafficNetFromRoads(int w, int h, const roads::RoadNetwork& n, const std::vector<roads::RoadTypeDef>& types, const tl::TrafficNetConfig& cfg,
                                        std::vector<uint8_t>& sidewalk, const std::vector<std::vector<Vec2>>& decks) {
    tl::TrafficNet net;
    net.w = w; net.h = h; net.cfg = cfg;
    const size_t cells = size_t(std::max(0, w)) * size_t(std::max(0, h));
    net.pieceAt.assign(cells, -1);
    net.junctionAt.assign(cells, -1);
    sidewalk.assign(cells, 0);
    if (cells == 0) return net;
    const roads::detail::Row given(n, types, Real::fromRatio(1, 2), Real::fromInt(4));
    std::vector<Real> lines;
    for (const auto& path : decks) {
        lines.push_back(Real::fromInt(int64_t(path.size())));
        for (const Vec2 p : path) lines.insert(lines.end(), {p.x, p.y});
    }
    const std::vector<Real> row = fledge::roadStreets(given.items, given.kinds, w, h, cfg.laneWidth, cfg.parkingLanes, lines, net.pieceAt, net.junctionAt, sidewalk);
    if (row.empty()) throw std::runtime_error("traffic: the streets of the road network could not be made");
    roads::detail::Reader from{row, 0};
    net.pieces.resize(size_t(from.count()));
    net.junctions.resize(size_t(from.count()));
    for (tl::TrafficPiece& p : net.pieces) {
        p.axis = tl::TrafficAxis(from.count());
        p.along1 = from.count();
        p.dirLanes[1] = int8_t(from.count());
        p.dirLanes[0] = int8_t(from.count());
        p.lanes = std::max(p.dirLanes[0], p.dirLanes[1]);
        p.across1 = from.count() - 1;
        for (int& j : p.junction) j = from.count();
        for (int8_t& side : p.side) side = int8_t(from.count());
        p.line.resize(size_t(from.count()));
        p.laneW = from.real();
        p.median = from.real();
        for (Vec2& q : p.line) q = from.place();
        for (size_t i = 0; i < p.line.size(); ++i) p.at.push_back(from.real());
        p.len = p.at.back();
    }
    for (tl::TrafficJunction& j : net.junctions) {
        for (int* x : {&j.x0, &j.z0, &j.x1, &j.z1}) *x = from.count();
        for (int& p : j.piece) p = from.count();
        j.signal = from.yes();
    }
    return net;
}

} // namespace nemi::game

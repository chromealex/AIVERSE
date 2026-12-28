// The shape of networks of roads (engine/fledge/RoadNet.h through engine/roads/RoadNet.h). The recorded result is that of the
// C++ that the Fledge code took the place of: it must not change with the platform.
#include "engine/roads/RoadNet.h"
#include <cstdio>
#include <random>
#include <type_traits>
using namespace nemi;
using namespace nemi::roads;

static uint64_t hash = 1469598103934665603ull;
static void add(uint64_t v) { hash = (hash ^ v) * 1099511628211ull; }
static void add(int v) { add(uint64_t(int64_t(v))); }
static void add(bool v) { add(uint64_t(v)); }
static void add(Real v) { add(v.bits()); }
static void add(Vec2 v) { add(v.x), add(v.y); }
static void add(const std::string& v) { for (const char c : v) add(uint64_t(uint8_t(c))); }
static void add(const RoadSample& p) { add(p.p), add(p.t), add(p.s), add(p.y), add(p.e); }
static void add(const std::pair<Real, Real>& p) { add(p.first), add(p.second); }
static void add(const RoadSpan& s) { add(s.s0), add(s.s1), add(s.tunnel); }
static void add(const RoadBayGeom& b) {
    for (const Real v : {b.s0, b.s1, b.s2, b.s3, b.width, b.laneWidth, b.stall}) add(v);
    add(int(b.side)), add(b.shelter), add(b.parking), add(b.inLane);
}
static void add(const RoadDrivewayGeom& d) {
    for (const Real v : {d.s, d.half, d.flare, d.depth}) add(v);
    add(int(d.side));
}
template <class T> static void add(const std::vector<T>& list) {
    add(uint64_t(list.size()));
    for (const auto& v : list) add(v);
}

static void add(const RoadEdgeGeom& g) {
    add(g.pts), add(g.length), add(g.trim0), add(g.trim1), add(g.spans), add(g.bays), add(g.driveways);
    for (const Vec2 v : g.lateral) add(v);
    for (const auto& side : g.gaps) add(side);
    for (const int end : {0, 1}) add(g.wear[end]), add(int(g.wearInto[end])), add(bool(g.worn[end]));
}
static void add(const RoadJunctionGeom& j) {
    add(j.node), add(j.centre), add(j.y), add(j.outline), add(j.signal), add(j.split);
    for (const auto& corner : j.corners) add(corner);
    for (size_t i = 0; i < j.arms.size(); ++i) add(int(j.arms[i])), add(int(j.armEnd[i]));
    for (const auto& pair : j.cornerArms) add(int(pair.first)), add(int(pair.second));
}

int main() {
    std::mt19937 random(7);
    const auto below = [&](int n) { return int(random() % unsigned(n)); };
    const auto between = [&](int low, int high) { return Real::fromRatio(low * 64 + below((high - low) * 64 + 1), 64); };
    const std::vector<RoadTypeDef> types = loadRoadTypes(Json());
    size_t points = 0, junctions = 0, spans = 0, issues = 0, covered = 0;
    for (int round = 0; round < 120; ++round) {
        RoadNetwork net;
        const int size = 16 + below(48), nodes = 3 + below(10);
        for (int i = 0; i < nodes; ++i) {
            RoadNode node;
            node.id = i * 3 + 1;
            node.p.x = between(0, size);
            node.p.y = between(0, size);
            if (below(3) == 0) node.y = between(-6, 8);
            net.nodes.push_back(node);
        }
        const int edges = 2 + below(nodes * 2);
        for (int i = 0; i < edges; ++i) {
            const int from = below(nodes), to = (from + 1 + below(nodes - 1)) % nodes;
            const RoadNode &a = net.nodes[size_t(from)], &b = net.nodes[size_t(to)];
            RoadEdge edge;
            edge.id = i * 2 + 1;
            edge.a = a.id;
            edge.b = b.id;
            edge.typeIndex = below(int(types.size()));
            edge.type = types[size_t(edge.typeIndex)].id;
            edge.reversed = below(4) == 0;
            edge.curved = below(2) == 0;
            if (edge.curved)
                for (Real* v : {&edge.c1.x, &edge.c1.y, &edge.c2.x, &edge.c2.y}) *v = between(0, size);
            edge.y1 = a.y + (b.y - a.y) * Real::fromRatio(1, 3);
            edge.y2 = a.y + (b.y - a.y) * Real::fromRatio(2, 3);
            if (below(3) == 0) {
                RoadBay bay;
                bay.at = between(0, 1);
                bay.side = below(2) ? 1 : -1;
                bay.parking = below(2) != 0;
                bay.inside = bay.parking && below(2) != 0;
                bay.length = between(1, 30);
                edge.bays.push_back(bay);
            }
            if (below(3) == 0) {
                RoadDriveway way;
                way.at = between(0, 1);
                way.side = below(2) ? 1 : -1;
                edge.driveways.push_back(way);
            }
            net.edges.push_back(edge);
        }
        for (RoadEdge& edge : net.edges)
            for (const RoadEdge& other : net.edges) {
                if (other.id == edge.id || (other.a != edge.a && other.b != edge.a) || below(6)) continue;
                const int dir = below(2) ? 1 : -1, lanes = types[size_t(other.typeIndex)].lanes(dir);
                if (!lanes) continue;
                edge.attach[0].edge = other.id;
                edge.attach[0].dir = int8_t(dir);
                edge.attach[0].lane0 = edge.attach[0].lane1 = int8_t(below(lanes));
                break;
            }
        RoadGround ground;
        if (below(2)) ground = [](Vec2 p) { return p.x * Real::fromRatio(1, 5) - p.y * Real::fromRatio(1, 9); };
        const RoadGeometry shape = buildRoadGeometry(net, types, ground, Real::fromRatio(1, 2), Real::fromInt(4));
        for (const RoadEdgeGeom& edge : shape.edges) add(edge);
        for (const RoadJunctionGeom& junction : shape.junctions) add(junction);
        for (const auto& cut : shape.cuts) add(cut);
        add(shape.issues), add(shape.cutEdge), add(shape.nodeJunction);
        const std::vector<uint8_t> cells = rasterizeRoads(net, types, size, size + 3);
        for (const uint8_t cell : cells) add(uint64_t(cell)), covered += cell != 0;
        for (const RoadEdgeGeom& edge : shape.edges) points += edge.pts.size(), spans += edge.spans.size();
        junctions += shape.junctions.size();
        issues += shape.issues.size();
    }
    std::printf("road net: %zu points, %zu junctions, %zu bridges and tunnels, %zu issues, %zu cells, %016llx\n", points, junctions,
                spans, issues, covered, (unsigned long long)hash);
    return std::is_same_v<Real, Fixed> && hash != 0x7ac602e72802e9e9ull ? 1 : 0;
}

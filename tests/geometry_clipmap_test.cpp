#include "engine/render/GeometryClipmap.h"
#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace aiverse::render;

namespace {
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
using Point = std::pair<int64_t, int64_t>;
using Edge = std::pair<Point, Point>;
using Edges = std::set<Edge>;
struct Boundary {
    Edges outer, inner;
};
Edge edge(Point a, Point b) {
    return a < b ? Edge{a, b} : Edge{b, a};
}

Boundary verifyTopology(const GeometryClipmapTemplates& t, GeometryClipmapTopology topology) {
    const auto v = t.vertices();
    const auto ind = t.indices(topology);
    const int64_t q = t.quarterCells(), m = 4 * q;
    const auto variant = static_cast<unsigned>(topology);
    const int64_t dx = variant ? (variant - 1) & 1u : 0;
    const int64_t dz = variant ? (variant - 1) >> 1u : 0;
    require(v.size() == size_t(m + 1) * (m + 1), "lattice size");
    require(ind.size() % 3 == 0, "triangle index count");
    struct Use { int count = 0, direction = 0; };
    std::map<Edge, Use> uses;
    int64_t area2 = 0;
    for (size_t i = 0; i < ind.size(); i += 3) {
        std::array<Point, 3> p{};
        for (size_t j = 0; j < 3; ++j) {
            require(ind[i + j] < v.size(), "index range");
            const auto xy = v[ind[i + j]];
            p[j] = {xy.x, xy.z};
        }
        const int64_t area = (p[1].first - p[0].first) * (p[2].second - p[0].second)
                           - (p[1].second - p[0].second) * (p[2].first - p[0].first);
        require(area < 0, "non-degenerate Y-up triangle");
        area2 -= area;
        for (size_t j = 0; j < 3; ++j) {
            auto a = p[j], b = p[(j + 1) % 3];
            auto& u = uses[edge(a, b)];
            ++u.count;
            u.direction += a < b ? 1 : -1;
        }
    }
    require(area2 == 2 * (m * m - (variant ? 4 * q * q : 0)), "exact covered area");
    Boundary result;
    for (const auto& [e, use] : uses) {
        if (use.count == 2) {
            require(use.direction == 0, "opposite internal edge orientation");
            continue;
        }
        require(use.count == 1, "manifold edge multiplicity");
        const auto [a, b] = e;
        const auto [x, z] = a;
        const auto [xx, zz] = b;
        const bool outer = (x == xx && (x == 0 || x == m)) ||
                           (z == zz && (z == 0 || z == m));
        const int64_t x0 = q + dx, x1 = 3 * q + dx, z0 = q + dz, z1 = 3 * q + dz;
        const bool inner = variant &&
            ((x == xx && (x == x0 || x == x1) && z >= z0 && zz <= z1) ||
             (z == zz && (z == z0 || z == z1) && x >= x0 && xx <= x1));
        require(outer != inner, "only perimeter or hole boundary");
        require((xx - x) + (zz - z) == (outer ? 2 : 1), "exact boundary interval");
        (outer ? result.outer : result.inner).insert(e);
    }
    require(result.outer.size() == size_t(2 * m), "outer edge count");
    require(result.inner.size() == (variant ? size_t(8 * q) : 0), "inner edge count");
    return result;
}

Edges worldEdges(const Edges& input, const GeometryClipmapLevel& l) {
    Edges out;
    auto transform = [&](Point p) -> Point {
        return {l.originXcm + p.first * l.spacingCm, l.originZcm + p.second * l.spacingCm};
    };
    for (const auto& [a,b] : input) out.insert(edge(transform(a), transform(b)));
    return out;
}

void verifyPlans() {
    GeometryClipmapSettings s{8, 8, 73};
    const GeometryClipmapTemplates topology(s.quarterCells);
    std::array<Boundary, 5> b;
    for (unsigned i = 0; i < b.size(); ++i)
        b[i] = verifyTopology(topology, static_cast<GeometryClipmapTopology>(i));
    const auto* vertexAddress = topology.vertices().data();
    const auto* centreAddress = topology.indices(GeometryClipmapTopology::Centre).data();
    std::set<unsigned> variants;
    for (int64_t x : {-123456LL,-1170LL,-293LL,-292LL,-147LL,-146LL,-145LL,-1LL,0LL,1LL,145LL,146LL,147LL,292LL,293LL,123456LL}) {
        for (int64_t z : {-234567LL,-293LL,-146LL,-1LL,0LL,1LL,146LL,292LL,234567LL}) {
            const auto p = planGeometryClipmap(s, x, z);
            require(p.active().size() == s.levels, "level count");
            require(p == planGeometryClipmap(s, x, z), "deterministic plan");
            for (size_t i = 0; i < p.active().size(); ++i) {
                const auto& l = p.levels[i];
                require(l.spacingCm == (int64_t(s.baseSpacingCm) << i), "spacing doubles");
                require(l.originXcm % (2 * l.spacingCm) == 0 &&
                        l.originZcm % (2 * l.spacingCm) == 0, "aligned perimeter");
                require(l.originXcm <= x && x < l.originXcm + l.extentCm &&
                        l.originZcm <= z && z < l.originZcm + l.extentCm, "camera inside outer extent");
                if (!i) {
                    require(l.topology == GeometryClipmapTopology::Centre, "centre variant");
                    continue;
                }
                auto v = static_cast<unsigned>(l.topology);
                require(v > 0 && v < b.size(), "ring variant");
                variants.insert(v);
                const auto& previous = p.levels[i - 1];
                require(worldEdges(b[static_cast<unsigned>(previous.topology)].outer, previous) ==
                        worldEdges(b[v].inner, l), "exact world-space seam across LOD");
                require(previous.originXcm > l.originXcm && previous.originZcm > l.originZcm &&
                        previous.originXcm + previous.extentCm < l.originXcm + l.extentCm &&
                        previous.originZcm + previous.extentCm < l.originZcm + l.extentCm,
                        "ring does not collapse");
            }
        }
    }
    require(variants.size() == 4, "all ring placements exercised");
    require(topology.vertices().data() == vertexAddress &&
            topology.indices(GeometryClipmapTopology::Centre).data() == centreAddress, "template lifetime");
    require(planGeometryClipmap(s, 0, 0) == planGeometryClipmap(s, 145, 145), "sub-snap movement");
    auto a = planGeometryClipmap(s, -1, 0), c = planGeometryClipmap(s, 0, 0);
    require(c.levels[0].originXcm - a.levels[0].originXcm == 146, "negative snap");
    require(planGeometryClipmap(s, -1, 0) == a, "independent observer plan");
    auto single = planGeometryClipmap({4, 1, 1}, -1, 1);
    require(single.count == 1 && single.levels[0].topology == GeometryClipmapTopology::Centre, "single level");
}

template<class F> void reject(F&& f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    catch (const std::out_of_range&) { return; }
    throw std::runtime_error("invalid input accepted");
}
}

int main() {
    try {
        for (uint32_t q : {4u, 8u, 16u, 32u, 64u}) {
            GeometryClipmapTemplates t(q);
            for (unsigned i = 0; i < 5; ++i)
                verifyTopology(t, static_cast<GeometryClipmapTopology>(i));
        }
        verifyPlans();
        reject([] { GeometryClipmapTemplates t(0); });
        reject([] { GeometryClipmapTemplates t(6); });
        reject([] { GeometryClipmapTemplates t(128); });
        reject([] { (void)planGeometryClipmap({16, 0, 100}, 0, 0); });
        reject([] { (void)planGeometryClipmap({16, 17, 100}, 0, 0); });
        reject([] { (void)planGeometryClipmap({16, 8, 0}, 0, 0); });
        reject([] { (void)planGeometryClipmap({64, 16, 1000000}, 0, 0); });
        reject([] { (void)planGeometryClipmap({}, kGeometryClipmapLimitCm, 0); });
        reject([] { (void)planGeometryClipmap({}, -kGeometryClipmapLimitCm, 0); });
        reject([] { (void)geometryClipmapFloorSnap(0, 0); });
        std::cout << "GeometryClipmap topology and multi-camera plans PASS\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "GeometryClipmap FAIL: " << e.what() << '\n';
        return 1;
    }
}

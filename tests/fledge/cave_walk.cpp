// Where bodies stand and go in caves (engine/fledge/cave_walk.fdg): places, steps, ways, cells and columns against digests of the C++ that was here before.
#include <cstdio>
#include <cstring>
#include <random>

#include "engine/world/TerraWeaveCavernsGraphSolvers.h"
#include "engine/world/TerraWeaveCavernsNavigationAdapters.h"

using namespace nemi;
using namespace nemi::terraweave::caverns;

namespace {
uint64_t sum = 14695981039346656037ull;
int bad = 0;
void add(uint64_t v) {
    sum = (sum ^ v) * 1099511628211ull;
    sum ^= sum >> 29;
}
void check(const char* name, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llxull\n", name, static_cast<unsigned long long>(sum)), ++bad;
    sum = 14695981039346656037ull;
}
struct Dice {
    std::mt19937_64 next;
    int64_t operator()(int64_t a, int64_t b) { return a + int64_t(next() % uint64_t(b - a + 1)); }
} R{std::mt19937_64(8)};

std::shared_ptr<const CaveSnapshotSpatialIndex> cave() {
    auto w = std::make_shared<CaveVolumeSnapshot>();
    Settings& s = w->settings;
    s.seed = R.next();
    s.cellCm = int(R(400, 3000));
    s.tunnelRadiusCm = s.cellCm / int(R(3, 6));
    s.chamberRadiusCm = s.cellCm / int(R(2, 4));
    s.tunnelChance = uint32_t(R(400, 1000));
    s.chamberChance = uint32_t(R(100, 1000));
    s.minYcm = -20000;
    s.maxYcm = R(-900, 500);
    for (int i = 0; i < 40; ++i) {
        const int64_t at[] = {R(-6000, 6000), R(-6000, 300), R(-6000, 6000), R(50, 700)};
        w->stamps.push_back({uint64_t(i), {at[0], at[1], at[2]}, int32_t(at[3]), i % 3 ? CaveStampMode::Carve : CaveStampMode::Fill});
    }
    for (int i = 0; i < 6; ++i) {
        const int64_t at[] = {R(-6000, 6000), R(-6000, 6000), R(-6000, -1000), R(80, 400)};
        w->entrances.push_back({uint64_t(i), at[0], at[1], 100, at[2], int32_t(at[3])});
    }
    canonicalizeCaveSnapshot(*w);
    return std::make_shared<const CaveSnapshotSpatialIndex>(w);
}
CaveAgentProfile body() {
    CaveAgentProfile a;
    a.traversal = CaveTraversal(R(0, 9) < 5 ? 0 : R(1, 4));
    a.radiusCm = int(R(0, 60));
    a.heightCm = int(R(30, 220));
    a.maxStepCm = int(R(0, 150));
    a.groundProbeCm = int(R(1, 200));
    a.sampleCm = int(R(10, 80));
    a.areaMask = R(0, 3) ? 0xffffffffu : uint32_t(R.next());
    return a;
}
// What the game knows: `mask` says what of it. Ups turn slowly with the place.
CaveNavigationCallbacks game(int mask, int turn) {
    CaveNavigationCallbacks c;
    if (mask & 1) c.submerged = [](PointCm p) { return p.y < -3000; };
    if (mask & 2) c.climbable = [](PointCm p, PointCm q) { return ((p.x >> 8) + q.y) % 3 != 0; };
    if (mask & 4) c.traversalCost = [](PointCm p, CaveTraversal t) { return uint32_t(((p.x ^ p.z) >> 7 & 63) * (1 + int(t)) * (p.z > 5000 ? 100000000 : 1)); };
    if (mask & 8) c.customLink = [](PointCm a, PointCm b, const CaveAgentProfile&) { return (a.x + b.z) % 5 != 0; };
    if (mask & 16) c.areaAt = [](PointCm p) { return uint16_t((p.x >> 9 & 7) * (p.y > -200 ? 9 : 1)); };
    if (mask & 32) c.groundSupportAllowed = [](PointCm p) { return (p.z >> 8) % 7 != 0; };
    if (mask & 64)
        c.groundUp = [turn](PointCm p) -> std::optional<Vec3> {
            if (((p.x >> 10) + turn) % 11 == 0) return {};
            const int64_t k = (p.x / 40 + p.y / 30 + turn * 97) % 256;
            // (1-t^2, 2t) / (1+t^2) is a direction without a sine
            const int64_t down = 65536 + k * k, along = 65536 - k * k, side = 512 * k;
            const Real y = Real::fromRatio(turn % 3 == 0 ? along : side, down), x = Real::fromRatio(turn % 3 == 0 ? side : along, down);
            if ((p.z >> 9) % 13 == 0) return Vec3{x * Real::fromRatio(9, 8), y, Real{}};  // too long
            return turn % 2 ? Vec3{x, y, Real{}} : Vec3{Real{}, y, x};
        };
    return c;
}
CaveNavigationDataProvider provider(int k) {
    const int mask = k % 3 == 0 ? 0 : int(R(0, 127)) | (k % 3 == 2 ? 64 : 0);
    CaveResidencyCheck there;
    if (R(0, 1)) there = [](PointCm a, PointCm b) { return a.x > -5000 && b.x < 5500 && b.y < 5000; };
    const auto known = game(mask, int(R(0, 50)));
    return CaveNavigationDataProvider(cave(), known, 3, there, 4);
}
PointCm place() {
    const int64_t at[] = {R(-6000, 6000), R(-6000, 600), R(-6000, 6000)};
    return R(0, 200) ? PointCm{at[0], at[1], at[2]} : PointCm{at[0] + (at[2] > 0 ? kLimitCm : -kLimitCm), at[1], at[2]};
}
// Places near free ones, else hardly any step can be taken.
PointCm open(const CaveNavigationDataProvider& d, const CaveAgentProfile& a) {
    PointCm p = place();
    for (int i = 0; i < 60 && !d.sample(p, a).traversable; ++i) p = place();
    return p;
}
}  // namespace

int main() {
    for (int k = 0; k < 90; ++k) {
        const auto d = provider(k);
        for (int i = 0; i < 300; ++i) {
            const CaveAgentProfile a = body();
            const PointCm p = place();
            const auto c = d.sample(p, a);
            add(uint64_t(c.traversable) << 2 | uint64_t(c.hasFloor) << 1 | uint64_t(c.flooded));
            add(c.area);
            add(c.cost);
            add(uint64_t(c.centre.x));
            add(uint64_t(d.clearAt(p, a)) << 3 | uint64_t(d.hasSupport(p, a)) << 2 | uint64_t(d.chartYCompatible(p, a)) << 1 |
                uint64_t(d.residentSegment(p, place(), a)));
        }
    }
    check("places", 0x201491d96692d4a7ull);
    for (int k = 0; k < 90; ++k) {
        const auto d = provider(k);
        for (int i = 0; i < 60; ++i) {
            const CaveAgentProfile a = body();
            const PointCm p = open(d, a);
            for (int j = 0; j < 4; ++j) {
                const int64_t far = j == 3 ? 400 : 60;
                const int64_t by[] = {R(-far, far), R(-far, far) / 2, R(-far, far)};
                add(d.canTraverse(p, {p.x + by[0], p.y + by[1], p.z + by[2]}, a, j == 1));
            }
        }
        const CaveAgentProfile a = body();
        const PointCm p = open(d, a);
        add(d.canTraverse(p, {p.x + 40000000, p.y, p.z}, a));
    }
    check("steps", 0xa1be220deb76ec0dull);
    for (int k = 0; k < 120; ++k) {
        const auto d = provider(k);
        const CaveAgentProfile a = body();
        CavePathQuery q;
        q.agent = a;
        q.start = open(d, a);
        q.goal = q.start;
        CavePathResult r;
        r.reached = true;
        for (int j = int(R(0, 4)); j; --j) {
            const int64_t by[] = {R(-30, 30), R(-20, 20), R(-30, 30)};
            q.goal = {q.goal.x + by[0], q.goal.y + by[1], q.goal.z + by[2]};
            r.waypoints.push_back(q.goal);
        }
        for (int up = 0; up < 2; ++up) add(caveRouteSegmentsValid(q, r, d, up));
    }
    check("ways", 0x0de77a00c6696ad7ull);
    for (int k = 0; k < 60; ++k) {
        const auto d = std::make_shared<const CaveNavigationDataProvider>(provider(k));
        const CaveAgentProfile a = body();
        const PointCm p = open(*d, a);
        CaveGraphGrid g;
        g.cellCm = int(R(30, 200));
        g.width = uint32_t(R(3, 12));
        g.height = uint32_t(R(1, 7));
        g.depth = uint32_t(R(3, 12));
        g.origin = {std::clamp(p.x - 3 * g.cellCm, -kLimitCm, kLimitCm - 3000), p.y - g.cellCm, p.z - 3 * g.cellCm};
        const CaveNavigationGridView view(d, g, a);
        std::vector<CaveGraphEdge> edges;
        for (uint32_t i = 0; i < view.size(); ++i) {
            view.neighbors(i, edges);
            add(edges.size());
            for (const auto e : edges) add(uint64_t(e.to) << 32 | e.cost);
        }
        const auto gates = view.portals(uint32_t(R(1, 5)));
        add(gates.size());
        for (const auto& x : gates) {
            add(uint64_t(x.firstNode) << 32 | x.secondNode);
            add(x.cost);
            add(uint64_t(x.first.x * 10000 + x.first.y * 100 + x.first.z));
            add(uint64_t(x.second.x * 10000 + x.second.y * 100 + x.second.z));
        }
    }
    check("cells", 0xc03d3e942eb710a8ull);
    for (int k = 0; k < 80; ++k) {
        const auto d = std::make_shared<const CaveNavigationDataProvider>(provider(k));
        CavePathQuery q;
        q.agent = body();
        q.sourceRevision = 1;
        q.maxVisits = 3000;
        q.start = open(*d, q.agent);
        const int64_t by[] = {R(-500, 500), R(-200, 200), R(-500, 500)};
        q.goal = {q.start.x + by[0], q.start.y + by[1], q.start.z + by[2]};
        CaveGraphSolverSettings s;
        s.cellCm = int(R(40, 120));
        s.maxNodes = uint32_t(R(500, 6000));
        s.regionMarginCells = int(R(0, 3));
        CavePathResult r;
        try {
            r = solveCaveGraph(q, d, CavePathBackend(R(0, 3) == 3 ? 4 : R(0, 2)), s);
        } catch (const std::exception&) {
            add(77);
        }
        add(r.reached);
        add(r.totalCost);
        add(r.waypoints.size());
        for (const auto& p : r.waypoints) add(uint64_t(p.x + p.y * 7 + p.z * 11));
    }
    check("routes", 0xeefda82792b62da5ull);
    for (int k = 0; k < 60; ++k) {
        CaveAgentProfile a = body();
        a.traversal = R(0, 2) ? CaveTraversal::Ground : CaveTraversal::Climbing;
        CaveNavConfig c;
        c.originXcm = R(-5000, 3000);
        c.originZcm = R(-5000, 3000);
        c.minYcm = -6000;
        c.maxYcm = R(-3000, 100);
        c.width = c.depth = 4;
        c.verticalStepCm = int(R(20, 90));
        c.maxSpansPerColumn = uint32_t(R(1, 12));
        const CaveSharedNavSource source(std::make_shared<const CaveNavigationDataProvider>(provider(k)), c, a);
        for (int x = 0; x < 4; ++x)
            for (int z = 0; z < 4; ++z) {
                std::vector<nav::Span> spans;
                try {
                    source.spans(x, z, spans);
                } catch (const std::length_error&) {
                    add(5);
                }
                add(spans.size());
                for (const auto& s : spans) {
                    add(uint64_t(q16(s.y)));
                    add(s.area);
                }
                for (uint32_t i = 0; i < 2; ++i) try {
                        add(source.link(x, z, i, x + 1, z, 0));
                    } catch (const std::length_error&) {
                        add(6);
                    }
            }
    }
    check("columns", 0x9cd4096134d1f903ull);
    if (!bad) std::puts("ok");
    return bad != 0;
}

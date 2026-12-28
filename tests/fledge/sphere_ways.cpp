// Ways over a sphere (engine/fledge/SphereWays.h): costs against a plain Dijkstra over the cells of spatial::GeodesicSphere, ways walked
// step by step, and a digest: the old C++ (engine/nav, 5.x) gave the same results.
#include "engine/fledge/SphereWays.h"
#include "engine/spatial/SphereTopology.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <queue>
#include <stdexcept>

using namespace nemi;
using namespace nemi::fledge;

namespace {

int failures = 0;
void check(bool ok, const char* what) {
    if (!ok && ++failures < 40) std::printf("FAIL %s\n", what);
}

struct Rng {
    uint64_t s;
    uint32_t operator()(uint32_t n) { s = s * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(s >> 33) % n; }
};

struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t x) {
        for (int i = 0; i < 8; ++i) value = (value ^ uint8_t(uint64_t(x) >> (8 * i))) * 1099511628211ull;
    }
    template <class T> void add(const std::vector<T>& list) { for (T x : list) add(int64_t(x)); }
};

struct Scene {
    spatial::GeodesicSphere sphere;
    SphereCosts costs;
    std::vector<std::map<int32_t, int64_t>> steps; // the cheapest from each cell to each other

    Scene(Rng& r, int32_t frequency, uint32_t blocked, uint32_t joins) : sphere(frequency), steps(size_t(sphere.cellCount())) {
        costs.frequency = frequency;
        for (int c = 0; c < sphere.cellCount(); ++c) costs.cost.push_back(r(100) < blocked ? 0 : uint8_t(1 + (r(5) ? 0 : r(4))));
        for (uint32_t i = 0; i < joins; ++i) {
            const int32_t a = open(r), b = open(r);
            if (a != b) costs.joins.push_back({a, b, 50 + r(40000), r(2), 1, r(5) != 0});
        }
        const auto all = spatial::bakeSphereSteps(sphere);
        for (size_t c = 0; c < steps.size(); ++c)
            for (uint32_t j = all.first[c]; costs.cost[c] && j < all.first[c + 1]; ++j)
                if (costs.cost[all.to[j]]) steps[c][int32_t(all.to[j])] = int64_t(all.cost[j] + 1) * costs.cost[all.to[j]];
        const auto add = [&](int64_t a, int64_t b, int64_t cost) {
            const auto at = steps[size_t(a)].try_emplace(int32_t(b), cost).first;
            at->second = std::min(at->second, cost);
        };
        for (const GridJoin& j : costs.joins) {
            if (j.open) add(j.from, j.to, j.cost);
            if (j.open && j.bothWays) add(j.to, j.from, j.cost);
        }
    }
    int32_t open(Rng& r) const { for (;;) { const uint32_t c = r(uint32_t(costs.cost.size())); if (costs.cost[c]) return int32_t(c); } }

    std::vector<int64_t> from(int32_t start) const {
        std::vector<int64_t> far(steps.size(), -1);
        std::priority_queue<std::pair<int64_t, int32_t>> open;
        open.push({0, start});
        while (!open.empty()) {
            const auto [cost, c] = open.top();
            open.pop();
            if (far[size_t(c)] >= 0) continue;
            far[size_t(c)] = -cost;
            for (const auto& [to, step] : steps[size_t(c)]) if (far[size_t(to)] < 0) open.push({cost - step, to});
        }
        return far;
    }
    int64_t walked(const GridWay& way) const {
        int64_t sum = 0;
        for (size_t i = 1; i < way.cells.size(); ++i) {
            const auto step = steps[size_t(way.cells[i - 1])].find(way.cells[i]);
            if (step == steps[size_t(way.cells[i - 1])].end()) return -1;
            sum += step->second;
        }
        return sum;
    }
};

double length(const SphereVector& v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }

void routes(const Scene& s, const GridWay& way, size_t& turns) {
    std::vector<double> distances;
    for (int i = -1; i < 60; ++i) distances.push_back(i / 10.0);
    const SphereRoute sharp = sphereRoute(s.costs, way, 0), round = sphereRoute(s.costs, way, 0.15, distances);
    check(round.cells.front() == way.cells.front() && round.cells.back() == way.cells.back(), "a route has the ends of its way");
    check(round.length <= sharp.length * 1.0001, "turns make a route shorter");
    for (int32_t c : round.cells) check(s.costs.cost[size_t(c)] != 0, "a route stays on open cells");
    double at = 0;
    for (const SpherePiece& p : round.pieces) { check(std::abs(p.start - at) < 1e-9, "pieces follow each other"); at += p.length; }
    check(std::abs(at - round.length) < 1e-9, "the length is that of the pieces");
    for (size_t i = 0; i < distances.size(); ++i) {
        const SpherePlace& p = round.places[i];
        const double along = p.place[0] * p.heading[0] + p.place[1] * p.heading[1] + p.place[2] * p.heading[2];
        check(std::abs(length(p.place) - 1) < 1e-9 && std::abs(length(p.heading) - 1) < 1e-9 && std::abs(along) < 1e-6, "places and headings");
        check(p.end == (distances[i] >= round.length), "the end of a route");
    }
    turns += size_t(std::count_if(round.radii.begin(), round.radii.end(), [](double x) { return x > 0; }));
}

void refused(const SphereCosts& costs, const char* what) {
    const GridEnds ends{0, 1};
    try { sphereWays(costs, {&ends, 1}); check(false, what); } catch (const std::invalid_argument&) {}
}

} // namespace

int main() {
    Rng r{2026};
    Digest digest;
    size_t ways = 0, turns = 0, dearer = 0;
    for (int round = 0; round < 24; ++round) {
        const Scene s(r, (round % 8 == 7 ? 36 : 3) + int32_t(r(12)), r(35), round % 2 ? r(12) : 0);
        std::vector<GridEnds> ends;
        for (int i = 0; i < 12; ++i) { const int32_t a = s.open(r); ends.push_back({a, s.open(r)}); }
        const auto found = sphereWays(s.costs, ends), coarse = sphereWays(s.costs, ends, true);
        const auto walks = sphereWalks(s.costs, ends);
        for (size_t i = 0; i < ends.size(); ++i) {
            const auto far = s.from(ends[i].start);
            const int64_t least = far[size_t(ends[i].goal)];
            const SphereWay& way = found[i];
            check(way.reached == (least >= 0) && coarse[i].reached == way.reached, "a way is found when there is one");
            check(s.walked(way) == way.cost && (!way.reached || way.cost == least), "the cheapest way");
            check(s.walked(coarse[i]) == coarse[i].cost && (!way.reached || coarse[i].cost >= least), "a way with a coarse search first");
            dearer += way.reached && coarse[i].cost > least;
            digest.add(way.cells); digest.add(way.cost); digest.add(way.looked);
            digest.add(walks[i].clear); digest.add(walks[i].stop); digest.add(walks[i].cost); digest.add(walks[i].entered);
            check(!walks[i].clear || walks[i].stop == ends[i].goal, "a clear walk gets to its end");
            if (!way.reached || way.cells.size() < 2) continue;
            const GridWay pulled = spherePull(s.costs, way, 24);
            check(pulled.cost <= way.cost && pulled.cells.size() <= way.cells.size(), "a pulled way is not dearer");
            digest.add(pulled.cells); digest.add(pulled.cost);
            routes(s, pulled, turns);
            ++ways;
        }
        const std::vector<int32_t> goals{s.open(r), s.open(r)};
        const GridField field = sphereField(s.costs, goals);
        for (size_t c = 0; c < field.next.size(); ++c) {
            if (field.next[c] < 0) continue;
            const auto step = s.steps[c].find(field.next[c]);
            check(step != s.steps[c].end() && field.cost[size_t(field.next[c])] + step->second == field.cost[c], "a field leads to its goals");
        }
        digest.add(field.cost); digest.add(field.next);
        for (const SphereLevel& l : sphereLevels(s.costs)) { digest.add(l.costs.cost); digest.add(l.above); }
        for (auto which : {SphereSteps::Ground, SphereSteps::All, SphereSteps::Back}) digest.add(sphereSteps(s.costs, which));
        digest.add(sphereBounds(s.costs, goals));
    }
    check(ways > 150 && turns > 200 && dearer > 0, "enough ways, turns and coarse searches");
    check(digest.value == 0x34e422972583bc46ull, "the results are the same as before");
    SphereCosts wrong;
    refused(wrong = {4, std::vector<uint8_t>(161, 1), {}}, "a wrong number of cells is refused");
    refused(wrong = {0, std::vector<uint8_t>(2, 1), {}}, "frequency 0 is refused");
    refused(wrong = {4, std::vector<uint8_t>(162, 1), {{0, 500, 1, 0, 1, 1}}}, "a join to nowhere is refused");
    std::printf("%zu ways, %zu turns, %zu dearer with a coarse search first, digest %016llx\n", ways, turns, dearer, (unsigned long long)digest.value);
    if (failures) { std::printf("%d failures\n", failures); return 1; }
    std::printf("sphere ways PASS\n");
}

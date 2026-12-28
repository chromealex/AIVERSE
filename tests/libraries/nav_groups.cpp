#include "tests/NumericCheck.h"
// NAV stage 2d: formations and flocking (moved, bit-identical to the former engine / bots code) and multi-agent
// ways that never meet (one after the other, and the cheapest together) with off-mesh links.
#include "engine/nav/Flocking.h"
#include "engine/nav/Formations.h"
#include "engine/nav/GridPathfinding.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

using namespace nemi;
using namespace nemi::nav;

namespace {
int failures = 0;
void check(bool ok, const std::string& what) {
    if (!ok) { ++failures; std::printf("FAIL %s\n", what.c_str()); }
}
struct Rng { uint64_t s; uint32_t next() { s = s * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(s >> 33); } };

// The former engine/game shapeOffsets (MechGroups.cpp), verbatim.
std::vector<Vec3> formerShapeOffsets(int shape, int n, Real spacing) {
    std::vector<Vec3> out;
    if (shape == 2) {
        int row = 0, inRow = 0;
        for (int i = 0; i < n; ++i) {
            const int width = 2 * row + 1;
            out.push_back({spacing * (inRow - row), Real{}, spacing * row});
            if (++inRow == width) { ++row; inRow = 0; }
        }
        return out;
    }
    int cols = shape == 0 ? n : std::max(1, int(std::ceil(std::sqrt(double(n)))));
    if (shape == 3) spacing = spacing * 2;
    for (int i = 0; i < n; ++i) {
        const int r = i / cols, c = i % cols;
        const int inRow = std::min(cols, n - r * cols);
        out.push_back({spacing * (2 * c - (inRow - 1)) / 2, Real{}, spacing * r});
    }
    return out;
}

bool validPath(const NavGrid& g, const GridLinks* links, const fledge::GridEnds& a, const fledge::GridWay& p) {
    if (p.cells.empty() || p.cells.front() != a.start || p.cells.back() != a.goal) return false;
    int64_t cost = 0;
    for (size_t t = 0; t + 1 < p.cells.size();) {
        const uint32_t u = uint32_t(p.cells[t]);
        size_t t1 = t + 1;
        while (t1 < p.cells.size() && p.cells[t1] < 0) ++t1;
        if (t1 >= p.cells.size()) return false;
        const uint32_t v = uint32_t(p.cells[t1]);
        bool ok = false;
        if (t1 == t + 1) {
            if (u == v) { ok = true; cost += 10; }
            for (int k = 0; k < 8 && !ok; ++k) { uint32_t c = 0; if (g.step(u, k, c) == int32_t(v)) { ok = true; cost += c; } }
        }
        if (!ok && links) links->forOut(u, [&](uint32_t e) {
            if (!ok && links->enabled(e) && links->edge(e).to == v && links->ticks(e) == t1 - t) { ok = true; cost += links->edge(e).cost; }
        });
        if (!ok) return false;
        t = t1;
    }
    // trailing waits on the goal are free only when the search stopped there, so recompute must match
    return cost == p.cost;
}

bool apart(const fledge::GridTogether& found) {
    std::vector<std::vector<int32_t>> tracks;
    for (const auto& t : found.tracks) tracks.push_back(t.cells);
    return fledge::gridMeeting(tracks).tick < 0;
}
int64_t costOf(const fledge::GridTogether& found) {
    int64_t sum = 0;
    for (const auto& t : found.tracks) sum += t.cost;
    return sum;
}
} // namespace

int main() {
    // ---- formations: moved offsets equal the former code; slots
    {
        size_t compared = 0;
        for (int shape = 0; shape < 4; ++shape)
            for (int n = 1; n <= 300; ++n)
                for (Real sp : {Real::fromRatio(12, 5), Real::fromRatio(-7, 3), Real::fromInt(1)}) {
                    const auto a = formationOffsets(shape, n, sp), b = formerShapeOffsets(shape, n, sp);
                    bool same = a.size() == b.size();
                    for (size_t i = 0; same && i < a.size(); ++i) same = a[i] == b[i];
                    check(same, "formation offsets shape " + std::to_string(shape) + " n " + std::to_string(n));
                    compared += a.size();
                }
        for (int n = 0; n < 2000000; n += (n < 5000 ? 1 : 997))
            check(formationColumns(n) == std::max(0, int(std::ceil(std::sqrt(double(n))))), "columns " + std::to_string(n));
        // frame / slot against the former inline code (MechGroups.cpp)
        Rng r{7};
        for (int i = 0; i < 2000; ++i) {
            auto rf = [&] { return fromQ16(int64_t(r.next() % 4000000) - 2000000); };
            Vec3 d{rf(), Real{}, rf()}; if (i % 50 == 0) d = Vec3{};
            const Vec3 point{rf(), rf(), rf()}, off{rf(), Real{}, rf()};
            Vec3 dir = d; const Real dl = dir.length(); dir = dl > Real{} ? dir / dl : Vec3{Real{}, Real{}, Real::fromInt(1)};
            const Vec3 right{-dir.z, Real{}, dir.x};
            const Vec3 former = point + right * off.x - dir * off.z;
            check(formationSlot(point, formationMarchFrame(d), off) == former, "formation slot " + std::to_string(i));
        }
        const Vec3 s = formationSlot3D({}, Real::fromRatio(1, 4), Real{}, {Real{}, Real{}, Real::fromInt(2)});
        check(nemi::test::realNear(s.x, Real::fromInt(2), 1e-12) && nemi::test::realNear(s.z, Real{}, 1e-12), "3D slot quarter-turn yaw");
        std::printf("formations: %zu offsets equal the former engine code; slots equal\n", compared);
    }
    // ---- flocking
    {
        FlockConfig fc;
        std::vector<FlockAgent> flock{{1, {Real::fromInt(0), {}, {}}, {}}, {2, {Real::fromInt(1), {}, {}}, {}}, {3, {Real::fromInt(0), {}, Real::fromInt(1)}, {}}};
        auto none = [](Vec3) { return Vec3{}; };
        auto a = flockSteer(fc, flock[0], flock, {Real::fromInt(0), {}, Real::fromInt(50)}, none);
        check(a.x < Real{} && a.lengthSq() <= fc.maxAccel * fc.maxAccel + Real::fromInt(1), "flock separation pushes away and stays bounded");
        // coincident agents separate by id order; a lone agent seeks its goal
        std::vector<FlockAgent> two{{5, {}, {}}, {9, {}, {}}};
        const auto s0 = flockSteer(fc, two[0], two, Vec3{}, none), s1 = flockSteer(fc, two[1], two, Vec3{}, none);
        check(s0.x < Real{} && s1.x > Real{}, "coincident agents split by id");
        std::vector<FlockAgent> one{{1, {}, {}}};
        const auto g = flockSteer(fc, one[0], one, {Real{}, Real{}, Real::fromInt(10)}, none);
        check(g.z == fc.seek && g.x == Real{}, "lone agent seeks");
        // batch equals per-agent calls
        Rng r{3};
        std::vector<FlockAgent> many;
        std::vector<Vec3> goals, pushes;
        for (int i = 0; i < 200; ++i) {
            auto rf = [&](int span) { return fromQ16(int64_t(r.next() % uint32_t(span * 65536)) - int64_t(span) * 32768); };
            many.push_back({int64_t(i * 7 % 200), {rf(40), rf(10), rf(40)}, {rf(4), rf(1), rf(4)}});
            goals.push_back({rf(60), Real{}, rf(60)});
            pushes.push_back(i % 3 ? Vec3{} : Vec3{rf(1), Real{}, rf(1)});
        }
        const auto all = flockSteerAll(fc, many, goals, pushes);
        bool same = true;
        for (size_t i = 0; i < many.size(); ++i) {
            const Vec3 p = pushes[i];
            same = same && all[i] == flockSteer(fc, many[i], many, goals[i], [&](Vec3) { return p; });
            same = same && all[i].length() <= fc.maxAccel + Real::fromRatio(1, 100);
        }
        check(same, "flockSteerAll equals flockSteer and stays bounded");
        std::printf("flocking: 200 agents, batch equals per-agent steering\n");
    }
    // ---- multi-agent paths
    {
        // corridor with one alcove: two agents swap ends
        NavGrid g(9, 3, 0);
        for (uint32_t x = 0; x < 9; ++x) g.cost[9 + x] = 1;
        g.cost[4] = 1;   // alcove above the middle
        const std::vector<fledge::GridEnds> ag{{9, 17}, {17, 9}};
        const auto best = fledge::gridTogether(gridCosts(g), ag, true);
        check(best.complete && apart(best), "corridor swap solved");
        for (size_t i = 0; best.complete && i < ag.size(); ++i) check(validPath(g, nullptr, ag[i], best.tracks[i]), "corridor path valid");
        std::printf("corridor swap: cost %lld\n", (long long)costOf(best));

        // random rooms: nobody meets, ways are valid, cost >= each agent alone, best <= one after the other when both solve
        Rng r{11};
        int solved = 0, turnsSolved = 0, cheaper = 0, scenes = 0;
        for (int sc = 0; sc < 40; ++sc) {
            const uint32_t w = 12 + r.next() % 8, h = 10 + r.next() % 6;
            NavGrid gg(w, h);
            for (auto& c : gg.cost) c = (r.next() % 100) < 18 ? 0 : uint8_t(1 + (r.next() % 9 == 0));
            std::vector<fledge::GridEnds> agents;
            int64_t lower = 0;
            std::vector<uint8_t> usedS(gg.cells()), usedG(gg.cells());
            const uint32_t n = 3 + r.next() % 6;
            for (int tries = 0; agents.size() < n && tries < 1000; ++tries) {
                const uint32_t s = r.next() % gg.cells(), t = r.next() % gg.cells();
                if (!gg.cost[s] || !gg.cost[t] || usedS[s] || usedG[t] || s == t) continue;
                const auto alone = gridAStar(gg, s, t);
                if (!alone.found()) continue;
                lower += alone.cost;
                usedS[s] = usedG[t] = 1;
                agents.push_back({int32_t(s), int32_t(t)});
            }
            ++scenes;
            fledge::GridLimits limits; limits.tries = 2000;
            const auto best = fledge::gridTogether(gridCosts(gg), agents, true, limits);
            const auto turns = fledge::gridTogether(gridCosts(gg), agents, false, limits);
            const std::string at = std::to_string(sc);
            if (turns.complete) {
                ++turnsSolved;
                check(apart(turns), "nobody meets, one after the other " + at);
                for (size_t i = 0; i < agents.size(); ++i) check(validPath(gg, nullptr, agents[i], turns.tracks[i]), "way valid, one after the other " + at);
            }
            if (!best.complete) continue;
            ++solved;
            check(apart(best), "nobody meets " + at);
            for (size_t i = 0; i < agents.size(); ++i) check(validPath(gg, nullptr, agents[i], best.tracks[i]), "way valid " + at);
            check(costOf(best) >= lower, "cost >= each alone " + at);
            if (turns.complete) { check(costOf(best) <= costOf(turns), "best <= one after the other " + at); cheaper += costOf(best) < costOf(turns); }
            const auto again = fledge::gridTogether(gridCosts(gg), agents, true, limits);
            bool same = again.tracks.size() == best.tracks.size();
            for (size_t i = 0; same && i < agents.size(); ++i) same = again.tracks[i].cells == best.tracks[i].cells;
            check(same, "same again " + at);
        }
        check(solved >= scenes * 3 / 4, "most random scenes solved");
        std::printf("random scenes: %d, best solved %d, one after the other solved %d, best cheaper in %d\n", scenes, solved, turnsSolved, cheaper);

        // links: a two-way teleport (3 ticks) across a wall; both agents need it in opposite directions
        NavGrid lg(11, 5);
        for (uint32_t y = 0; y < 5; ++y) lg.cost[y * 11 + 5] = 0;
        GridLinks links(lg.cells(), {GridLink{2 * 11 + 3, 2 * 11 + 7, 20, true, true, 3}});
        const std::vector<fledge::GridEnds> la{{2 * 11 + 1, 2 * 11 + 9}, {2 * 11 + 9, 2 * 11 + 1}, {1 * 11 + 2, 3 * 11 + 8}};
        const auto lc = fledge::gridTogether(gridCosts(lg, &links), la, true);
        check(lc.complete && apart(lc), "links scene solved");
        uint32_t transit = 0;
        for (size_t i = 0; lc.complete && i < la.size(); ++i) {
            check(validPath(lg, &links, la[i], lc.tracks[i]), "links path valid");
            for (int32_t c : lc.tracks[i].cells) transit += c < 0;
        }
        check(transit >= 6, "every agent crosses through the link");
        links.setEnabled(0, false);
        check(!fledge::gridTogether(gridCosts(lg, &links), la, true).complete, "no route without the link");
        std::printf("links: cost %lld, %u transit ticks\n", (long long)costOf(lc), transit);
    }
    if (failures) { std::printf("nav groups: %d failures\n", failures); return 1; }
    std::printf("nav groups PASS\n");
    return 0;
}

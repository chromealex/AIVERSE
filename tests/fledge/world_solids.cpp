// Random worlds of boxes and triangles that come, move and go, with ways through them. The digests are those of the C++ that
// engine/fledge/world_solids.fdg replaced; they are for whole numbers.
#include <cstdio>
#include <map>

#include "engine/mechanics/world/SpatialWorld.h"
using namespace nemi;
using namespace nemi::world;
static uint64_t S, H;
static int64_t roll(int64_t n) {
    S += 0x9E3779B97F4A7C15ull;
    uint64_t z = S;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    return int64_t(z % uint64_t(n));
}
static void add(int64_t v) { H = (H ^ uint64_t(v)) * 0x100000001B3ull + (H >> 29); }
static Vec3 vec(int64_t r) {
    auto x = roll(2 * r + 1) - r;
    auto y = roll(2 * r + 1) - r;
    auto z = roll(2 * r + 1) - r;
    return {fromQ16(x), fromQ16(y), fromQ16(z)};
}
static int64_t digits(Real x) { return q16(x * int64_t(1048576)); }
static void tell(const Hit& h) {
    if (h.hit) {
        add(h.id);
        add(digits(h.fraction));
        add(digits(h.normal.x));
        add(digits(h.normal.y));
        add(digits(h.normal.z));
    } else
        add(-1);
}
static int64_t side(int64_t k) { return k == 0 ? 65536 * 4 : k == 1 ? 65536 * 300 : 9000; }
static Vec3 ab(Vec3 v) { return {fxAbs(v.x), fxAbs(v.y), fxAbs(v.z)}; }
static const uint64_t want[60] = {
    3819811602240638899ull,  7047324805422425596ull,  8778502717437423017ull,  10325757106785160514ull, 1917297265991856730ull,
    199038680109593469ull,   16338093907547217238ull, 2678766901927422410ull,  11396494741612123085ull, 1759061626538250443ull,
    1617930895253614054ull,  5499423293037857171ull,  5358736374701037180ull,  14272722870395908796ull, 10440032350721915334ull,
    10764522742451921816ull, 6052817282822955769ull,  10096956046118477649ull, 892190732759762859ull,   14271986304456115332ull,
    7678581894310167642ull,  6487725138698803347ull,  15468822333256620738ull, 14910645084283877344ull, 1870758654829815689ull,
    12886639607359212375ull, 14080391630693558094ull, 2590322496507291698ull,  14819247393409772352ull, 6657122125206209741ull,
    11478306202250807102ull, 8464421029187371460ull,  7804349163959145632ull,  3469613756918913438ull,  5834733238507757068ull,
    16991669125416224223ull, 17103846653481340062ull, 7380841092433837022ull,  14112496796429261251ull, 2946138341345081618ull,
    5887107376060018946ull,  8294800082565417ull,     3440342868687511361ull,  9002933463303433765ull,  17401441356338230890ull,
    14328838750956037717ull, 7211719073952179373ull,  15536546291084586856ull, 9562637398443446581ull,  1759317909531448595ull,
    8594946858450488485ull,  11948197671043743135ull, 2240826366400229918ull,  10691266198229411541ull, 2635812441976894503ull,
    16089332480336940291ull, 15292095335990421317ull, 14024886206920423116ull, 13704827280754469037ull, 15100491146500986401ull,
};
static Vec3 p0(int64_t r) { return {fromQ16(-r), fromQ16(-r), fromQ16(-r)}; }
int main() {
    std::vector<uint64_t> digests;
    for (int n = 0; n < 60; ++n) {
        S = uint64_t(n) * 77 + 5;
        H = 1;
        SpatialWorld w(4 + n % 5 * 9);
        int64_t wide = n % 3 == 0 ? 65536 * 60 : 65536 * 600;
        std::map<uint32_t, uint64_t> born;
        uint64_t number = 1;
        for (int i = 0; i < 900; ++i) {
            uint32_t id = uint32_t(roll(700));
            auto what = roll(10);
            auto at = vec(wide);
            if (what < 4) {
                auto s = vec(side(roll(3)));
                bool ok = w.add({id, {at, at + ab(s)}});
                add(ok);
                if (ok) born[id] = number++;
            } else if (what < 8) {
                auto r = side(roll(3));
                auto b = vec(r);
                auto c = vec(r);
                Triangle f{at, at + b, at + c};
                if (what == 7) {
                    f.b.y = at.y;
                    f.c.y = at.y;
                }
                bool ok = w.addTriangle(id, f);
                add(ok);
                if (ok) born[id] = number++;
            } else {
                bool ok = w.colliders().contains(id);
                w.remove(id);
                born.erase(id);
                add(ok);
            }
            if (i % 3 == 0) {
                auto p = vec(wide);
                auto v = i % 2 == 0 ? vec(65536 * 3) : vec(65536 * 400);
                bool still = roll(4) == 0;
                auto go = v;
                if (still) go.y = Real{};
                auto half = ab(vec(65536 * 2));
                tell(w.cast(p, go, half));
                tell(w.cast(p, go, {}));
                for (int k = 0; k < 3; ++k) tell(w.castCollider(uint32_t(roll(700)), p, go, half));
                Bounds b{p - half, p + half};
                add(w.blocked(b));
                for (auto x : w.query({p, p + v})) add(x);
                for (auto x : w.query(b)) add(x);
            }
            if (i % 50 == 49) {
                std::vector<BoxUpdate> u;
                auto k = roll(6) + 1;
                for (int j = 0; j < k; ++j) {
                    uint32_t m = uint32_t(roll(700));
                    auto g = w.colliderGeneration(m);
                    auto a = vec(wide);
                    auto s = vec(65536 * 5);
                    u.push_back({m, g, {a, a + ab(s)}});
                }
                bool ok = w.applyBoxBatch(u);
                if (ok) {
                    std::map<uint32_t, int> o;
                    for (auto& x : u) o[x.id] = 1;
                    for (auto& [x, _] : o) born[x] = number++;
                }
                add(ok);
            }
        }
        for (auto& [id, c] : w.colliders()) {
            add(id);
            add(int64_t(born[id]));
            add(!w.isBoxCollider(id));
            for (Vec3 v : {c.bounds.min, c.bounds.max}) {
                add(digits(v.x));
                add(digits(v.y));
                add(digits(v.z));
            }
        }
        for (uint32_t id : {0u, 5u, 333u, 690u, 4000000000u}) {
            auto it = w.colliders().lower_bound(id);
            add(it == w.colliders().end() ? -1 : int64_t(it->first));
            add(w.colliders().find(id) != w.colliders().end());
        }
        // a copy goes its own way, and takes the place of the first one only while that is as it was
        SpatialWorld copy = w;
        const auto version = w.mutationVersion();
        const auto size = w.colliders().size();
        add(copy.mutationVersion() == version);
        copy.remove(uint32_t(roll(700)));
        copy.add({4000000000u, {{}, {1_fx, 1_fx, 1_fx}}});
        for (auto x : copy.query({{}, {2_fx, 2_fx, 2_fx}})) add(x);
        for (int k = 0; k < 40; ++k) {
            auto p = vec(wide);
            auto go = vec(65536 * 200);
            auto half = vec(65536);
            half = ab(half);
            tell(w.cast(p, go, half));
            tell(copy.cast(p, go, half));
        }
        add(w.colliders().size() == size);
        add(copy.colliders().size());
        add(w.publishCopyIfCurrent(SpatialWorld(copy), version + 1));
        add(w.publishCopyIfCurrent(std::move(copy), version));
        add(w.publishCopyIfCurrent(SpatialWorld(w), version));
        add(w.colliders().contains(4000000000u));
        add(w.isBoxCollider(4000000000u));
        add(w.mutationVersion() != version);
        for (int k = 0; k < 60; ++k) {
            auto r = side(roll(3));
            Triangle t{vec(r), vec(r), vec(r)};
            if (k % 5 == 0) t.c = t.b;
            if (k % 7 == 0) t.a.x = Real::fromInt(999999 + k);
            add(SpatialWorld::validTriangle(t));
            Bounds b{vec(r), {}};
            b.max = b.min + ab(vec(r));
            Real f{};
            Vec3 normal{};
            auto p = vec(r);
            auto go = vec(r * 2);
            if (k % 3 == 0) go.x = {};
            bool hit = intersect(p, go, b, f, normal);
            add(hit);
            if (hit) {
                add(digits(f));
                add(digits(normal.x) * 4 + digits(normal.y) * 2 + digits(normal.z));
            }
            auto c = w.cell(p);
            add(c.x);
            add(c.y);
            add(c.z);
        }
        w.clear();
        add(w.colliders().empty());
        add(w.query({p0(wide), p0(-wide)}).size());
        add(w.cast({}, {1_fx, {}, {}}).hit);
        digests.push_back(H);
    }
    int bad = 0;
    for (size_t n = 0; n < digests.size(); ++n)
        if (kDeterministicSimulation && digests[n] != want[n]) {
            ++bad;
            printf("scene %zu: %lluull\n", n, (unsigned long long)digests[n]);
        }
    if (!bad) puts("world_solids: ok");
    return bad;
}

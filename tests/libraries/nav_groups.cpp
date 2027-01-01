#include "tests/NumericCheck.h"
// NAV stage 2d: formations (as the former engine code) and flocks (engine/fledge/Crowd.h).
#include "engine/fledge/Crowd.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

using namespace nemi;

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
} // namespace

int main() {
    // ---- formations: moved offsets equal the former code; slots
    {
        size_t compared = 0;
        for (int shape = 0; shape < 4; ++shape)
            for (int n = 1; n <= 300; ++n)
                for (Real sp : {Real::fromRatio(12, 5), Real::fromRatio(-7, 3), Real::fromInt(1)}) {
                    const auto a = fledge::formation<Real>(fledge::Formation(shape), n, sp), b = formerShapeOffsets(shape, n, sp);
                    bool same = a.size() == b.size();
                    for (size_t i = 0; same && i < a.size(); ++i) same = a[i] == b[i];
                    check(same, "formation offsets shape " + std::to_string(shape) + " n " + std::to_string(n));
                    compared += a.size();
                }
        // frame / slot against the former inline code (MechGroups.cpp)
        Rng r{7};
        for (int i = 0; i < 2000; ++i) {
            auto rf = [&] { return fromQ16(int64_t(r.next() % 4000000) - 2000000); };
            Vec3 d{rf(), Real{}, rf()}; if (i % 50 == 0) d = Vec3{};
            const Vec3 point{rf(), rf(), rf()}, off{rf(), Real{}, rf()};
            Vec3 dir = d; const Real dl = dir.length(); dir = dl > Real{} ? dir / dl : Vec3{Real{}, Real{}, Real::fromInt(1)};
            const Vec3 right{-dir.z, Real{}, dir.x};
            const Vec3 former = point + right * off.x - dir * off.z;
            check(fledge::formationSlots<Real>(point, d, {&off, 1})[0] == former, "formation slot " + std::to_string(i));
        }
        const Vec3 s = fledge::formationSlot3D<Real>({}, Real::fromRatio(1, 4), Real{}, {Real{}, Real{}, Real::fromInt(2)});
        check(nemi::test::realNear(s.x, Real::fromInt(2), 1e-12) && nemi::test::realNear(s.z, Real{}, 1e-12), "3D slot quarter-turn yaw");
        std::printf("formations: %zu offsets equal the former engine code; slots equal\n", compared);
    }
    // ---- flocking
    {
        using Bird = fledge::FlockBird<Real>;
        fledge::FlockRules<Real> rules;
        const auto first = [&](const std::vector<Bird>& birds, Vec3 goal) { return fledge::flock<Real>(rules, birds, {&goal, 1})[0]; };
        const Vec3 a = first({{1, {Real::fromInt(0), {}, {}}, {}}, {2, {Real::fromInt(1), {}, {}}, {}}, {3, {Real::fromInt(0), {}, Real::fromInt(1)}, {}}},
                             {Real::fromInt(0), {}, Real::fromInt(50)});
        check(a.x < Real{} && a.lengthSq() <= rules.maxAccel * rules.maxAccel + Real::fromInt(1), "flock separation pushes away and stays bounded");
        // birds in one place part by id; a lone one seeks its goal
        check(first({{5, {}, {}}, {9, {}, {}}}, {}).x < Real{} && first({{9, {}, {}}, {5, {}, {}}}, {}).x > Real{}, "birds in one place part by id");
        const Vec3 g = first({{1, {}, {}}}, {Real{}, Real{}, Real::fromInt(10)});
        check(g.z == rules.seek && g.x == Real{}, "a lone bird seeks its goal");
        // the order of the others does not count
        Rng r{3};
        std::vector<Bird> many;
        std::vector<Vec3> goals, pushes;
        for (int i = 0; i < 200; ++i) {
            auto rf = [&](int span) { return fromQ16(int64_t(r.next() % uint32_t(span * 65536)) - int64_t(span) * 32768); };
            many.push_back({int64_t(i * 7 % 200), {rf(40), rf(10), rf(40)}, {rf(4), rf(1), rf(4)}});
            goals.push_back({rf(60), Real{}, rf(60)});
            pushes.push_back(i % 3 ? Vec3{} : Vec3{rf(1), Real{}, rf(1)});
        }
        const auto all = fledge::flock<Real>(rules, many, goals, pushes);
        std::vector<Bird> turned(many.rbegin(), many.rend());
        const auto back = fledge::flock<Real>(rules, turned, std::vector<Vec3>(goals.rbegin(), goals.rend()), std::vector<Vec3>(pushes.rbegin(), pushes.rend()));
        bool same = all.size() == many.size();
        for (size_t i = 0; same && i < many.size(); ++i) same = nemi::test::vecNear(all[i], back[many.size() - 1 - i], 1e-9) && all[i].length() <= rules.maxAccel + Real::fromRatio(1, 100);
        check(same, "a flock in another order gives the same and stays bounded");
        std::printf("flocking: 200 birds in two orders\n");
    }
    if (failures) { std::printf("nav groups: %d failures\n", failures); return 1; }
    std::printf("nav groups PASS\n");
    return 0;
}

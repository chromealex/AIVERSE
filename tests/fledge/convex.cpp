// Convex bodies (engine/fledge/Convex.h): boxes against their exact gap, clouds of points against their corners. The
// recorded result must not change with the platform.
#include "engine/fledge/Convex.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace nemi::fledge;
using Point = std::array<double, 3>;
using Body = std::vector<Point>;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static double unit() { return double(next() % 2097152) / 1048576.0 - 1; }

static uint32_t hash = 2166136261u;
static void add(double v) {
    const uint64_t bits = std::bit_cast<uint64_t>(v + 0.0); // one zero
    hash = (hash ^ uint32_t(bits)) * 16777619u;
    hash = (hash ^ uint32_t(bits >> 32u)) * 16777619u;
    hash ^= hash >> 15u;
}

static int failures = 0;
static void check(bool ok, const char* what) {
    if (ok) return;
    std::printf("FAIL %s\n", what);
    if (++failures > 20) std::exit(1);
}

static Point point(double scale, double base) {
    Point p;
    for (double& x : p) x = base + unit() * scale;
    return p;
}
static double length(const Point& a, const Point& b) {
    return std::hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
}
static ConvexPair pair(const Body& a, const Body& b) {
    const ConvexPair found = convexPair(a, b);
    add(double(int(found.state)));
    add(found.distance);
    for (const Point& p : {found.a, found.b, found.normal})
        for (double x : p) add(x);
    return found;
}

int main() {
    int counts[4]{};
    for (int round = 0; round < 4000; ++round) {
        const Point ca = point(2.5, 0);
        const Point cb = point(2.5, 0);
        const Point ea = point(0.9, 1.1);
        const Point eb = point(0.9, 1.1);
        Body a, b;
        for (int k = 0; k < 8; ++k) {
            a.push_back({ca[0] + (k & 1 ? ea[0] : -ea[0]), ca[1] + (k & 2 ? ea[1] : -ea[1]), ca[2] + (k & 4 ? ea[2] : -ea[2])});
            b.push_back({cb[0] + (k & 1 ? eb[0] : -eb[0]), cb[1] + (k & 2 ? eb[1] : -eb[1]), cb[2] + (k & 4 ? eb[2] : -eb[2])});
        }
        double gap = 0, depth = 1e9;
        for (size_t i = 0; i < 3; ++i) {
            const double g = std::fabs(ca[i] - cb[i]) - ea[i] - eb[i];
            if (g > 0) gap = std::hypot(gap, g);
            depth = std::min(depth, -g);
        }
        const ConvexPair boxes = pair(a, b);
        ++counts[int(boxes.state)];
        if (gap > 1e-4) {
            check(boxes.state == Convex::Apart, "boxes are apart");
            check(std::fabs(boxes.distance - gap) <= 1e-6, "the gap of two boxes");
            check(std::fabs(length(boxes.a, boxes.b) - gap) <= 1e-6, "the nearest points of two boxes");
        }
        if (depth > 1e-4) {
            // Rounding ends the search for the depth of a few.
            check(boxes.state == Convex::Together || boxes.state == Convex::Uncertain, "boxes are together");
        }
        if (depth > 1e-4 && boxes.state == Convex::Together) {
            check(std::fabs(boxes.distance - depth) <= 1e-6, "the depth of two boxes");
            // Moved by the normal they only touch.
            for (Point& p : b)
                for (size_t i = 0; i < 3; ++i) p[i] += boxes.normal[i] * (depth + 1e-3);
            const ConvexPair moved = convexPair(a, b);
            check(moved.state == Convex::Apart && std::fabs(moved.distance - 1e-3) < 1e-6, "the normal parts them");
        }

        Body p, q;
        for (int k = 0; k < 12; ++k) {
            const Point u = point(1, 0);
            const Point v = point(1, 0);
            p.push_back({ca[0] + u[0] * ea[0], ca[1] + u[1] * ea[1], ca[2] + u[2] * ea[2]});
            q.push_back({cb[0] + v[0] * eb[0], cb[1] + v[1] * eb[1], cb[2] + v[2] * eb[2]});
        }
        const ConvexPair clouds = pair(p, q);
        double least = 1e300;
        for (const Point& x : p)
            for (const Point& y : q) least = std::min(least, length(x, y));
        if (clouds.state == Convex::Apart) check(clouds.distance <= least + 1e-9, "never farther than two corners");
        check(gap <= 1e-4 || clouds.state == Convex::Apart, "clouds in boxes that are apart");
    }
    check(counts[1] > 1000 && counts[2] > 500 && counts[3] < 10, "both kinds of pairs");

    const Body one{{0, 0, 0}}, far{{2e9, 0, 0}};
    check(convexPair({}, one).state == Convex::Invalid, "no corners");
    check(convexPair(one, far).state == Convex::Invalid, "too far out");
    check(convexPair(one, one, 0).state == Convex::Invalid, "no tolerance");
    check(convexPair(one, one, 1e-9, 1e-7, 0).state == Convex::Invalid, "no rounds");

    std::printf("convex: %d apart, %d together, %d uncertain boxes, digest %08x\n", counts[1], counts[2], counts[3], hash);
    check(hash == 0xa24d4037u, "digest");
    return failures != 0;
}

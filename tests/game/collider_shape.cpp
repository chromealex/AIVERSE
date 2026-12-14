// ColliderShape (engine/game/ColliderShape.h): gaps to circles and capsules, the hash query, layers, save round trip.
#include "engine/game/ColliderShape.h"
#include <cmath>
#include <cstdio>

using namespace aiverse;
using namespace aiverse::game;

static int g_checks = 0, g_failed = 0;
#define CHECK(cond) do { ++g_checks; if (!(cond)) { ++g_failed; std::printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)
static bool near(Real a, double b, double eps = 1e-3) { return std::abs(a.toDouble() - b) < eps; }
static Real r(double v) { return Real::fromRatio(int64_t(std::llround(v * 1000)), 1000); }

int main() {
    // circle: gap from a point to the edge, negative inside
    ColliderShape circle; circle.radius = r(.5);
    CHECK(near(colliderGap(circle, Vec3{r(10), {}, r(10)}, Vec3{r(12), {}, r(10)}), 1.5));
    CHECK(near(colliderGap(circle, Vec3{r(10), {}, r(10)}, Vec3{r(10.2), {}, r(10)}), -.3));
    // capsule along +x, half length 2: beside the segment and beyond its end
    ColliderShape log; log.kind = ColliderShape::Capsule; log.radius = r(.25); log.halfLength = r(2);
    CHECK(near(colliderGap(log, Vec3{r(10), {}, r(10)}, Vec3{r(11.5), {}, r(11)}), .75));
    CHECK(near(colliderGap(log, Vec3{r(10), {}, r(10)}, Vec3{r(13), {}, r(10)}), .75));
    // turned to +z
    log.dir = Vec2{Real{}, Real::fromInt(1)};
    CHECK(near(colliderGap(log, Vec3{r(10), {}, r(10)}, Vec3{r(10), {}, r(13)}), .75));
    CHECK(near(colliderGap(log, Vec3{r(10), {}, r(10)}, Vec3{r(11), {}, r(11)}), .75));
    CHECK(near(colliderReach(log), 2.25));

    // hash query: entities with shapes, one on another layer, one without a shape
    World w;
    SpatialHash hash;
    hash.reset(64, 64, 4);
    auto put = [&](double x, double z, ColliderShape c) {
        const Entity e = w.create();
        w.add<Transform>(e, Transform{Vec3{r(x), {}, r(z)}, Vec3{r(x), {}, r(z)}, Real{}});
        if (c.radius > Real{}) w.add<ColliderShape>(e, c);
        hash.insert(e, Vec3{r(x), {}, r(z)});
        return e;
    };
    const Entity a = put(20, 20, circle);
    ColliderShape far = log; far.dir = Vec2{Real::fromInt(1), Real{}};
    const Entity b = put(26, 20, far);                     // its west end reaches x = 23.75
    ColliderShape other = circle; other.layer = 2;
    put(21, 21, other);
    put(20.5, 20, ColliderShape{});                        // no shape: ignored
    int found = 0; bool sawA = false, sawB = false;
    forEachColliderNear(w, hash, Vec3{r(22), {}, r(20)}, r(2), r(2.25), 1, [&](Entity e, const ColliderShape&, const Transform&, Real gap) {
        ++found; if (e == a) sawA = near(gap, 1.5); if (e == b) sawB = near(gap, 1.75);
    });
    CHECK(found == 2 && sawA && sawB);
    CHECK(near(nearestColliderGap(w, hash, Vec3{r(22), {}, r(20)}, r(4), r(2.25), 1), 1.5));
    CHECK(near(nearestColliderGap(w, hash, Vec3{r(22), {}, r(20)}, r(4), r(2.25), 2), .914, 2e-3));   // only the layer-2 circle
    CHECK(near(nearestColliderGap(w, hash, Vec3{r(50), {}, r(50)}, r(4), r(2.25)), 4));               // none: reach

    // save round trip
    ColliderShape c0 = log; c0.height = r(1.7); c0.layer = 5;
    std::string bytes;
    { Archive out(&bytes); io(out, c0); }
    ColliderShape c1;
    { Archive in(bytes); io(in, c1); CHECK(in.ok()); }
    CHECK(c1.kind == c0.kind && c1.radius == c0.radius && c1.halfLength == c0.halfLength && c1.dir.x == c0.dir.x &&
          c1.dir.y == c0.dir.y && c1.height == c0.height && c1.layer == c0.layer);

    std::printf("collider_shape: %d checks, %d failed\n", g_checks, g_failed);
    return g_failed ? 1 : 0;
}

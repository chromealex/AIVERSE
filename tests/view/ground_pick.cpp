// A tap on relief picks the drawn ground under the finger, and a drag anchored at the camera target keeps the view level.
#include <cassert>
#include <cmath>
#include <cstdio>
#include "engine/view/game/GroundPick.h"

using namespace aiverse;
using namespace aiverse::render;

namespace {
constexpr float w = 1280, h = 720;

// A plateau of three metres with sheer sides, a ramp of one in two up to it from the west.
float relief(float x, float z) {
    if (z < -6 || z > 6) return 0;
    if (x >= 0 && x <= 12) return 3;
    return x > -6 && x < 0 ? (x + 6) * .5f : 0;
}
float flat(float, float) { return 0; }
float hollow(float, float) { return -1; }

template <class Ground> float3 tap(const Camera& cam, float2 at, Ground&& ground) {
    float3 plane, o, d;
    const bool hit = cam.screenToGround(at.x, at.y, w, h, plane) && cam.screenRay(at.x, at.y, w, h, o, d);
    assert(hit);
    return pickGround(o, d, plane, ground);
}
bool near(const float3& a, const float3& b, float far) { return length(a - b) < far; }
} // namespace

int main() {
    Camera cam;
    cam.target = {4, 0, 0};
    // Points of the ground that this camera sees come back from their own pixels.
    int checked = 0;
    for (const float3 p : {float3{6, 3, 0}, float3{2, 3, 4}, float3{10, 3, -4}, float3{-3, 1.5f, 1}, float3{-10, 0, 8}, float3{4, 0, 10}}) {
        assert(std::abs(relief(p.x, p.z) - p.y) < 1e-4f);
        float2 at;
        const bool seen = cam.worldToScreen(p, w, h, at);
        assert(seen);
        const float3 got = tap(cam, at, relief);
        std::printf("ground %.2f %.2f %.2f picked %.2f %.2f %.2f\n", p.x, p.y, p.z, got.x, got.y, got.z);
        assert(near(got, p, .06f));
        // The plane alone misses raised ground: the fault this test is for.
        float3 plane;
        cam.screenToGround(at.x, at.y, w, h, plane);
        assert(p.y < .1f || !near(plane, p, .5f));
        // Flat and sunken ground keep the point of the plane.
        assert(near(tap(cam, at, flat), plane, 1e-5f) && near(tap(cam, at, hollow), plane, 1e-5f));
        ++checked;
    }
    // A drag over the cliff: both ends on the plane of the target, so the target keeps its height.
    cam.target.y = 3;
    float3 a, b;
    const bool ends = cam.screenToGround(300, 400, w, h, a, cam.target.y) && cam.screenToGround(900, 420, w, h, b, cam.target.y);
    assert(ends && std::abs((a - b).y) < 1e-4f);
    std::printf("%d points picked on relief\n", checked);
}

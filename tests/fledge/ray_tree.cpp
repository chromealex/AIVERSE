// Rays and triangles (engine/spatial/fledge/RayTree.h) against a look at all triangles.
#include "engine/spatial/fledge/RayTree.h"
#include <cmath>
#include <cstdio>
#include <random>
using namespace nemi::fledge;
using nemi::render::float3;

static std::mt19937 rng(13);
static float any(float most) { return most * (float(rng() % 200001) / 100000.0f - 1.0f); }
static float3 anywhere(float most) { const float x = any(most), y = any(most); return {x, y, any(most)}; }

// How far a triangle is along a way, or a negative number.
static float meets(const RayTri& t, float3 from, float3 way) {
    const float3 p = cross(way, t.e2), s = from - t.v0, q = cross(s, t.e1);
    const float det = dot(t.e1, p);
    if (std::fabs(det) < 1e-12f) return -1;
    const float k = 1.0f / det, u = dot(s, p) * k, v = dot(way, q) * k;
    return u < 0 || u > 1 || v < 0 || u + v > 1 ? -1 : dot(t.e2, q) * k;
}

int main() {
    int wrong = 0, hits = 0;
    for (const int count : {0, 1, 5, 300, 3000}) {
        std::vector<RayTri> tris;
        for (int i = 0; i < count; ++i) {
            const float3 at = i % 7 ? anywhere(1) : float3{0.5f, 0.5f, 0.5f};   // many at one place
            tris.push_back({at, anywhere(0.1f), anywhere(0.1f), i});
        }
        RayTree tree;
        tree.build(tris);
        for (int q = 0; q < 3000; ++q) {
            const float3 from = anywhere(1), way = normalize(anywhere(1));
            const float least = q % 2 ? 0.01f : 0.0f, most = 0.05f + any(0.05f) + float(q % 3);
            float best = most;
            for (const RayTri& t : tris)
                if (const float d = meets(t, from, way); d > least && d < best) best = d;
            const RayHit hit = tree.first(from, way, most, least);
            wrong += (hit.id >= 0) != (best < most) || (hit.id >= 0 && hit.t != best) || tree.any(from, way, most, least) != (best < most);
            hits += hit.id >= 0;
        }
    }
    if (wrong || hits < 500) std::fprintf(stderr, "FAIL: %d rays of 15000 differ, %d hit\n", wrong, hits);
    return wrong || hits < 500;
}

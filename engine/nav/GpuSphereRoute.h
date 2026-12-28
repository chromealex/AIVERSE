#pragma once
#include "engine/compute/shaders/generated/sphere_route.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuCubeSphere.h"
#include "engine/spatial/GpuGeodesicSphere.h"
#include "SphereRoute.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of the smooth planet routes (SphereRoute.h), bit-identical with the CPU (engine/compute/shaders/sphere_route.fdg over
// number.fdg, the same operations in the same order):
//  - Sample: one thread per distance s: binary search of the piece (last start <= s), f = (s - start) / length,
//    t = t0 + (t1 - t0) f, dir = normalize(X(t)), heading as sphereRoutePose. Results 4 x uvec4 per sample:
//    {dir.x, dir.y}, {dir.z, heading.x}, {heading.y, heading.z}, {piece, end | kind << 1, 0, 0} == sampleSmoothRoute.
//  - WalkCube / WalkGeodesic: one thread per candidate chain of a SphereRoutePlan (fillet clearance walks and plain
//    legs): every piece sampled at n = floor(chord * samplesPerStep / minStepChord) + 1 parameters, the
//    unnormalised point mapped with cell_of of cube_sphere.fdg / geodesic_sphere.fdg,
//    every new cell entered by a surfaceTable() step (GpuCellData packing at word 0). Results uvec4 (clear, stop,
//    cost, entered) == walkSmoothCandidates. assembleSmoothRoute over these flags gives smoothRouteTurns' route.
// Pieces: kGpuSphereRouteWords words each (packGpuSphereRoute): p0, p1, p2, normal (3 x Fixed each), w, t0, t1,
// start, length (Fixed), kind, corner. Walk queries follow the pieces: {first, count, startCell, endCell}.

using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;

inline constexpr uint32_t kGpuSphereRouteWords = 36;

struct alignas(16) GpuSphereRouteParams {
    std::array<uint32_t, 4> info{};    // sample: count, pieces; walk: queries, query word offset, minStepChord, samples per step
    std::array<uint32_t, 4> extra{};   // sample: total length lo, hi; walk: cube face size or geodesic cell count
};

inline void packGpuFixed(std::vector<uint32_t>& w, Real v) { const uint64_t b = uint64_t(q16(v));  /* Q16 words of the integer twin */ w.push_back(uint32_t(b)); w.push_back(uint32_t(b >> 32)); }
inline void packGpuSphereRoutePiece(std::vector<uint32_t>& w, const SphereRoutePiece& p) {
    for (const Vec3* v : {&p.p0, &p.p1, &p.p2, &p.normal}) { packGpuFixed(w, v->x); packGpuFixed(w, v->y); packGpuFixed(w, v->z); }
    for (Real f : {p.w, p.t0, p.t1, p.start, p.length}) packGpuFixed(w, f);
    w.push_back(p.kind); w.push_back(uint32_t(p.corner));
}
inline std::vector<uint32_t> packGpuSphereRoute(const std::vector<SphereRoutePiece>& pieces) {
    std::vector<uint32_t> w;
    for (const auto& p : pieces) packGpuSphereRoutePiece(w, p);
    return w;
}
inline GpuSphereRouteParams gpuSphereRouteSampleParams(const SphereSmoothRoute& r, uint32_t samples) {
    GpuSphereRouteParams p;
    const uint64_t b = uint64_t(q16(r.length));
    p.info = {samples, uint32_t(r.pieces.size()), 0, 0};
    p.extra = {uint32_t(b), uint32_t(b >> 32), 0, 0};
    return p;
}
// Pieces + one query per candidate of the plan; params for the walk kernels.
inline std::vector<uint32_t> packGpuSphereRouteWalks(const SphereNavigation& nav, const SphereRoutePlan& plan, GpuSphereRouteParams& p) {
    std::vector<uint32_t> w = packGpuSphereRoute(plan.pieces);
    const uint32_t at = uint32_t(w.size());
    for (const auto& c : plan.candidates) { w.push_back(c.first); w.push_back(c.count); w.push_back(uint32_t(c.startCell)); w.push_back(uint32_t(c.endCell)); }
    uint32_t topo = uint32_t(nav.cellCount());
    if (const auto* cube = dynamic_cast<const spatial::CubeSphereTopology*>(&nav.topology())) topo = uint32_t(cube->cubeSphere().faceSize());
    p.info = {uint32_t(plan.candidates.size()), at, nav.minStepChord(), kSphereLineSamplesPerStep};
    p.extra = {topo, 0, 0, 0};
    return w;
}

class GpuSphereRoutes {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Sample, WalkCube, WalkGeodesic };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 7); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::sphere_route::places(), compute::sphere_route::walkCube(), compute::sphere_route::walkGeodesic()}, "NAV GPU sphere routes"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // route: packGpuSphereRoute(r.pieces) (at least one piece); queries: uvec4 {s lo, s hi, 0, 0}; results: 64 bytes each.
    bool encodeSample(gfx::Device& d, gfx::BufferHandle route, gfx::BufferHandle queries, gfx::BufferHandle results, const GpuSphereRouteParams& p) {
        if (!p.info[0] || !p.info[1] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({route, queries, results})) return false;
        return set_.encode(d, Sample, {route, queries, results}, &p, sizeof p, p.info[0]);
    }
    // route: packGpuSphereRouteWalks; surface: surfaceTable() packed with GpuCellData at word 0; warp:
    // spatial::packGpuCubeSphereWarp; results: candidates x 16 bytes.
    bool encodeWalkCube(gfx::Device& d, gfx::BufferHandle route, gfx::BufferHandle surface, gfx::BufferHandle warp, gfx::BufferHandle results,
                        const GpuSphereRouteParams& p) {
        if (!p.info[0] || !p.info[2] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({route, surface, warp, results})) return false;
        return set_.encode(d, WalkCube, {route, surface, warp, results}, &p, sizeof p, p.info[0]);
    }
    // Geodesic: centres (packGpuSphereCentres == packGpuGeodesicSphere centres), faces / first / adj from
    // spatial::packGpuGeodesicSphere.
    bool encodeWalkGeodesic(gfx::Device& d, gfx::BufferHandle centres, gfx::BufferHandle route, gfx::BufferHandle surface, gfx::BufferHandle faces,
                            gfx::BufferHandle first, gfx::BufferHandle adj, gfx::BufferHandle results, const GpuSphereRouteParams& p) {
        if (!p.info[0] || !p.info[2] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({centres, route, surface, faces, first, adj, results}))
            return false;
        return set_.encode(d, WalkGeodesic, {centres, route, surface, faces, first, adj, results}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav

#pragma once
#include "CubeSphere.h"
#include "engine/fledge/Geodesic.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <utility>
#include <vector>

namespace nemi::spatial {

// Spherical cell topologies (SPATIUM stage 49): one interface for cell grids on a sphere, so searches, fields
// and queries work on any of them. Two implementations:
//  - CubeSphereTopology: the engine default (CubeSphere: six warped N x N faces, 8 neighbours, 7 at the eight
//    cube-corner cells). World, rendering and editors use it.
//  - GeodesicSphere: icosahedral geodesic grid (frequency n: 10 n^2 + 2 cells, hexagons and twelve pentagons,
//    6 / 5 neighbours at nearly equal distances), for projects that want isotropic steps over a regular N x N grid.
// All values are integer and identical on every platform:
//  - directions: Q16 raw unit vectors (Fixed raw), centres exactly as the topology defines them;
//  - cellFromDir: GeodesicSphere picks the centre with the largest dot product (ties: lowest id); CubeSphere keeps
//    its own face / warp-table rule;
//  - cellArea: Q32 steradians (raw / 2^32), from the planar areas of the cell's triangles (dual triangles split
//    in three for the geodesic grid, the quad's two triangles for the cube-sphere), summing to slightly under 4 pi
//    (planar triangles; 0.995 of 4 pi at frequency 8, coarser grids less);
//  - stepChord: chord between two cell centres in Q16 raw units (floor of the exact length).
// bakeSphereSteps turns a topology into a CSR step table (neighbours in the topology's order, cost = chord), the
// form NAV cell searches and their GPU twins read.
class SphereCellTopology {
public:
    virtual ~SphereCellTopology() = default;
    virtual int cellCount() const = 0;
    virtual int maxNeighbors() const = 0;
    virtual int cellFromDir(Vec3 dir) const = 0;
    virtual std::array<int32_t, 3> cellCentre(int cell) const = 0;     // Q16 raw
    virtual int neighbors(int cell, int out[8]) const = 0;             // returns the count
    virtual int64_t cellArea(int cell) const = 0;                      // Q32 steradians
    int64_t stepChord(int a, int b) const;
};

// floor of the exact chord between two Q16 centres
int64_t sphereCentreChord(const std::array<int32_t, 3>& p, const std::array<int32_t, 3>& q);
inline int64_t SphereCellTopology::stepChord(int a, int b) const { return sphereCentreChord(cellCentre(a), cellCentre(b)); }

class CubeSphereTopology final : public SphereCellTopology {
    CubeSphere cs_;
    std::vector<int64_t> area_;
public:
    explicit CubeSphereTopology(int faceSize = 16) : cs_(faceSize) {
        std::vector<std::array<int32_t, 3>> corners;
        corners.reserve(size_t(cs_.cellCount()) * 4);
        for (int id = 0; id < cs_.cellCount(); ++id) {
            const SphereCell c = cs_.cell(id);
            for (const auto& [i, j] : {std::pair{0, 0}, {1, 0}, {1, 1}, {0, 1}}) {
                const Vec3 d = cs_.cornerDir(c.face, c.x + i, c.y + j);
                corners.push_back({int32_t(q16(d.x)), int32_t(q16(d.y)), int32_t(q16(d.z))});
            }
        }
        area_ = fledge::sphereQuadAreas(corners);
    }
    const CubeSphere& cubeSphere() const { return cs_; }
    int cellCount() const override { return cs_.cellCount(); }
    int maxNeighbors() const override { return 8; }
    int cellFromDir(Vec3 dir) const override { return cs_.cellFromDir(dir); }
    std::array<int32_t, 3> cellCentre(int cell) const override {
        const Vec3 d = cs_.cellCenterDir(cell);
        return {int32_t(q16(d.x)), int32_t(q16(d.y)), int32_t(q16(d.z))};
    }
    int neighbors(int cell, int out[8]) const override { return cs_.neighbors8(cell, out); }
    int64_t cellArea(int cell) const override { return area_[size_t(cell)]; }
};

// Icosahedral geodesic grid. Cells are the vertices of the icosahedron subdivided at frequency n (lattice points
// i A + j B + k C, i + j + k = n, of every face, exact integers, shared points merged), projected to the sphere.
// cellFromDir: the face whose centroid is closest (largest dot, lowest face), then a greedy walk from that face's
// middle vertex to the neighbour with the largest dot until none is larger (ties: lowest id). Directions are
// shifted right until every component is below 2^24, so dots are exact in int64 (GPU twin: GpuGeodesicSphere.h).
// The walk takes at most walkLimit(cellCount) steps (about 0.67 n are needed, the limit is about 1.6 n + 16), so the
// GPU twin runs loops with fixed bounds.
class GeodesicSphere final : public SphereCellTopology {
public:
    static constexpr int kMaxFrequency = 2048;
private:
    int n_;
    fledge::Geodesic made_;                                    // built in Fledge (engine/fledge/geodesic.fdg)
public:
    explicit GeodesicSphere(int frequency = 8)
        : n_(std::clamp(frequency, 1, kMaxFrequency)), made_(fledge::geodesicSphere(n_)) {}
    int frequency() const { return n_; }
    int cellCount() const override { return int(made_.centres.size()); }
    int maxNeighbors() const override { return 6; }
    std::array<int32_t, 3> cellCentre(int cell) const override { return made_.centres[size_t(cell)]; }
    int neighbors(int cell, int out[8]) const override {
        int c = 0;for (uint32_t j = made_.first[size_t(cell)]; j < made_.first[size_t(cell) + 1]; ++j) out[c++] = int(made_.next[j]);
        return c;
    }
    int64_t cellArea(int cell) const override { return made_.areas[size_t(cell)]; }
    // Any length: it is halved until every component is below 2^24 (exact dots); the GPU twin does the same.
    int cellFromDir(Vec3 dir) const override { return fledge::sphereCellUnder(made_, {q16(dir.x), q16(dir.y), q16(dir.z)}); }
    const std::vector<std::array<int32_t, 3>>& centres() const { return made_.centres; }
    const std::vector<uint32_t>& neighbourFirst() const { return made_.first; }
    const std::vector<uint32_t>& neighbourList() const { return made_.next; }
    const std::array<std::array<int32_t, 3>, 20>& faceCentres() const { return made_.faceCentres; }
    const std::array<uint32_t, 20>& faceStarts() const { return made_.faceStarts; }
};

struct SphereSteps {
    std::vector<uint32_t> first;   // cellCount + 1
    std::vector<uint32_t> to;
    std::vector<uint32_t> cost;    // chord, Q16 raw
};
// Centres are computed once per cell (cellCentre can be costly, e.g. the cube-sphere's warped direction), so the
// table equals stepChord for every step at a fraction of the cost.
inline SphereSteps bakeSphereSteps(const SphereCellTopology& t) {
    const int cells = t.cellCount();
    std::vector<std::array<int32_t, 3>> centre(static_cast<size_t>(cells));
    for (int c = 0; c < cells; ++c) centre[size_t(c)] = t.cellCentre(c);
    SphereSteps s;
    s.first.reserve(size_t(cells) + 1);s.to.reserve(size_t(cells) * size_t(t.maxNeighbors()));
    s.first.push_back(0);
    for (int c = 0; c < cells; ++c) {
        int nb[8];const int n = t.neighbors(c, nb);
        for (int k = 0; k < n; ++k) s.to.push_back(uint32_t(nb[k]));
        s.first.push_back(uint32_t(s.to.size()));
    }
    s.cost = fledge::sphereChords(centre, s.first, s.to);
    return s;
}

} // namespace nemi::spatial

// TerraWeave Arbor CPU render-mesh builder (presentation only).
// Converts deterministic local-space tree skeletons to bark tubes + leaf cards.
// The work is engine/fledge/tree_mesh.fdg and tree_curves.fdg.
// GPU resources, shaders, LOD impostor baking and RHI uploads belong to adapters.
#pragma once
#include "engine/world/fledge/TreeMesh.h"
#include "engine/world/TerraWeaveArbor.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct ArborVertex {
    float x = 0, y = 0, z = 0;
    float nx = 0, ny = 1, nz = 0;
    float u = 0, v = 0;
    int32_t material = 0; // 0 bark, 1 leaves
    int32_t owner = -1;   // structural branch (TreeSkeleton::branches index); wind rigs, -1 unknown
    uint32_t color = 0xffffffffu; // RGBA8 tint (ArborGrowthView colours; white = untinted)
};

struct ArborMesh {
    std::vector<ArborVertex> vertices;
    std::vector<uint32_t> indices;
};

struct ArborMeshSettings {
    uint32_t radialSegments = 6; // 3..16
    bool doubleSidedLeaves = true;
    uint32_t leafPlanes = 2; // 1: one card, 2: crossed cards
    bool naturalConifer = false; // opt-in 2x2 needle-spray atlas, cosmetic only
    uint32_t longitudinalSegments = 6; // 1..12, curved tube tessellation
    float sprayDroop = .18f; // downward shoot angle, presentation only
    bool compactConifer = false; // bounded volumetric sprays and trunk flare
    uint32_t sprayPairs = 7; // 2..12, retained branch silhouette at every LOD
    bool naturalBroadleaf = false; // connected2x2 spray atlas on owned twigs
    uint32_t leafCoveragePermille = 1000; // existing ecology/phenology input
    bool trunkFlare = true, includeLeader = true; // isolated branch adapters set these explicitly
    bool organicRootFlare = false; // continuous seeded basal buttresses, not exposed-root simulation
    bool organicBranches = false; // shared curved wood/child/foliage attachment
    uint32_t curveSegments = 4; // 2..8 structural rings retained across independently selected LODs
    // Opt-in natural broadleaf limbs (organicBranches + naturalBroadleaf): seeded
    // kinks at every growth node, a gravitropic belly with an upturned
    // (phototropic) tip and curved twigs. 0 keeps the legacy chord + shoulder.
    uint32_t limbCurvaturePermille = 0; // 0..1000
    // Opt-in senescence (see senescentTree): sheds twigs, breaks limbs, snags
    // the trunk. Applied to the skeleton before meshing; 0 = living tree.
    uint32_t deadwoodPermille = 0; // 0..1000
};

// Continuous life presentation over ONE fixed topology (TerraWeaveArborLife.h
// builds it). The reference skeleton (the mature tree) supplies topology and
// presentation curves; each branch shows only the first `visible` fraction of
// its reference curve (growth extends the tip along the mature path, breakage
// truncates it), with explicit float radii, and every leaf cluster is placed
// at `leafAt` (absolute parameter on its owner's reference curve) and scaled
// by `leafScale`. Nothing is ever skipped because of the current age, so two
// meshes of the same view layout have identical vertex/index layouts and can
// be blended vertex by vertex. Natural broadleaf (organicBranches) only.
struct ArborGrowthView {
    const TreeSkeleton* reference = nullptr;
    std::vector<float> visible;                 // per branch, 0..1
    std::vector<float> startRadius, endRadius;  // per branch, cm
    std::vector<float> tipTaper;                // per branch, 0..0.95 (0.95 pointed growing tip, ~0.4 blunt break)
    std::vector<float> leafAt, leafScale;       // per leaf cluster
    std::vector<uint32_t> branchColor, leafColor; // optional RGBA8 tints (empty = white)
    uint32_t mossColor = 0xffffffffu;           // tint blended onto upward-facing bark
    float moss = 0;                             // 0..1
};

namespace arbor_detail {
struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float f) { return {a.x * f, a.y * f, a.z * f}; }
inline V3 cross(V3 a, V3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x};
}
inline V3 normalize(V3 v) {
    const float len2 = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len2 < 1.0e-12f) return {0, 1, 0};
    return v * (1.0f / std::sqrt(len2));
}
inline float leafBranchStation(const LeafCluster& leaf,const TreeBranch& branch) {
    const V3 delta{float(branch.x1-branch.x0),float(branch.y1-branch.y0),float(branch.z1-branch.z0)};
    const V3 offset{float(leaf.xCm-branch.x0),float(leaf.yCm-branch.y0),float(leaf.zCm-branch.z0)};
    const float length2=delta.x*delta.x+delta.y*delta.y+delta.z*delta.z;
    return length2>.001f?(offset.x*delta.x+offset.y*delta.y+offset.z*delta.z)/length2:1.f;
}
// One presentation curve per structural owner. Logical integer skeletons stay unchanged. A curve is the ACTUAL tessellated
// centreline, so a child never starts above a coarse parent's chord when the LOD reduces its ring count.
struct BranchCurve {
    V3 start;
    uint32_t rings=1;
    uint32_t spacing=0;        // 0 uniform,1 scaffold shoulder,2 basal trunk
    std::vector<float> points; // of every ring its parameter, x, y and z
};
inline float curveRingT(const BranchCurve& c,float step) {
    return c.spacing==2?step*step*step:c.spacing==1?step*step:step;
}
inline V3 curveSample(const BranchCurve& c,float t) { return fledge::treeCurvePoint(c.points,c.spacing,t); }
inline V3 curveTangent(const BranchCurve& c,float t) {
    return normalize(curveSample(c,std::min(1.f,t+.001f))-curveSample(c,std::max(0.f,t-.001f)));
}
inline std::vector<BranchCurve> branchCurves(const TreeSkeleton& tree,const ArborMeshSettings& settings) { return fledge::treeCurves(tree,settings); }
inline void addTriangle(ArborMesh& mesh, uint32_t a, uint32_t b, uint32_t c) {
    mesh.indices.push_back(a);
    mesh.indices.push_back(b);
    mesh.indices.push_back(c);
}
} // namespace arbor_detail

inline ArborMesh buildArborMesh(const TreeSkeleton& livingTree,
                               ArborMeshSettings settings = {},
                               int32_t branchOnly = -1,bool outerLeafOnly = false) {
    return fledge::treeMesh(livingTree,settings,branchOnly,outerLeafOnly);
}
// Fixed-layout mesh of a growth view (see ArborGrowthView): identical vertex and
// index layout for every view of the same reference and settings.
inline ArborMesh buildArborGrowthMesh(const ArborGrowthView& growth,ArborMeshSettings settings) {
    if(!growth.reference)throw std::invalid_argument("TerraWeave Arbor growth view reference");
    settings.leafCoveragePermille=1000;
    return fledge::treeMeshAtAge(growth,settings);
}

} // namespace nemi::terraweave

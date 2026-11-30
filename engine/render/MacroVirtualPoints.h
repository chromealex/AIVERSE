#pragma once
// Meshless virtual points on an analytic grain surface. No vertex/index buffers,
// no per-point ECS state. All coordinates here are grain-centre-relative double
// metres so a submicron view never loses its detail to a large world origin.
#include "Macro.h"
#include <cstdint>
#include <vector>
#include <string>

namespace aiverse::render::macro {

constexpr uint32_t maxPointDepth=24;
constexpr uint32_t maxPointFrontier=1u<<22; // hard cap; caller usually uses much less
constexpr uint32_t maxPointVisits=1u<<24;

struct PointD3 {double x=0,y=0,z=0;};
struct PointShape {
    double radiusU=.00025,radiusN=.0002,radiusV=.00025;
    double rotationRadians=0; // in the grain's U/V plane
};
PointShape pointShape(const Grain& grain);

// Six cube-sphere charts. Face/cell/level plus the parent grain's canonical
// surface identity is the key. Centres are deterministic and never camera-seeded.
// Refinement samples are not the same points as their parents; crossfade later.
struct PointCell {
    uint32_t face=0,level=0,u=0,v=0;
    bool operator==(const PointCell&)const=default;
};
struct VirtualPoint {
    PointD3 offset,normal;
};
bool sampleVirtualPoint(const PointShape& shape,const PointCell& cell,VirtualPoint& out);
uint64_t virtualPointCount(uint32_t level); // six faces, 0 on invalid depth

struct PointView {
    // All vectors in the same grain-centred coordinate frame.
    PointD3 eye{0,0,.001},forward{0,0,-1},right{1,0,0},up{0,1,0};
    // Perspective slopes or orthographic half extents (metres).
    double halfX=.5,halfY=.5;
    bool orthographic=false;
    double nearMetres=1e-8,farMetres=1.;
    uint32_t viewportWidth=1920,viewportHeight=1080;
    double targetPixels=1.5;
    // Do not refine below this authored physical detail scale.
    double minSpacingMetres=1e-8;
    uint32_t maxDepth=20,maxPoints=65536,maxVisitedNodes=262144;
};

struct VirtualPointPlan {
    std::vector<PointCell> frontier; // implicit point IDs, not explicit vertices
    uint64_t logicalPointsAtMaxDepth=0;
    uint32_t visitedNodes=0,culledNodes=0;
    bool budgetLimited=false,scaleLimited=false;
};

// Bounded hierarchical frustum selection; conservative sphere per chart cell.
// Keeps coarse leaves when budget is insufficient. A leaf is a candidate,
// not a guarantee of screen coverage: analytic base remains fallback until
// the renderer proves coverage. No scanning of the full logical cloud.
// Transactional on invalid input. Caller shares limits across visible grains.
bool planVirtualPoints(const PointShape& shape,const PointView& view,
                       VirtualPointPlan& out,std::string* error=nullptr);

} // namespace aiverse::render::macro

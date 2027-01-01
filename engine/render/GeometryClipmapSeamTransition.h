// Presentation-only seam replacement geometry. No skirts, no overlap with
// the original blocks. Every boundary breakpoint remains an actual vertex.
#pragma once
#include "engine/render/GeometryClipmapBlocks.h"
#include "engine/render/GeometryClipmapCoverage.h"

namespace nemi::render {
struct GeometryClipmapTransitionSettings {
    bool enabled=false;
    float morphCells=0.f; // masked spatial morph, pinned at all tile boundaries
    int32_t maxHeightDeltaCm=200; // refuse large corrections
    uint32_t maxTransitionTriangles=65536;
};

struct GeometryClipmapTransitionVertex {
    // Split integer world cm into two exactly representable float parts.
    // The shader reconstructs int32 X/Z BEFORE camera-relative subtraction.
    float xHigh=0,zHigh=0,xLow=0,zLow=0,heightMetres=0,padding=0;
    bool operator==(const GeometryClipmapTransitionVertex&)const=default;
};
static_assert(sizeof(GeometryClipmapTransitionVertex)==24);
struct GeometryClipmapTransitionMesh {
    std::vector<GeometryClipmapTransitionVertex> vertices;
    std::vector<uint32_t> indices;
    bool empty()const noexcept{return indices.empty();}
    bool operator==(const GeometryClipmapTransitionMesh&)const=default;
};
struct GeometryClipmapSeamPoint {
    int64_t x=0,z=0;
    float heightMetres=0;
};
GeometryClipmapTransitionVertex geometryClipmapTransitionVertex(GeometryClipmapSeamPoint p);

namespace clipmap_transition_detail {
// The height at x and z in the layer of a spacing, cm.
using LevelHeightAt=std::function<int64_t(int64_t,int64_t,int64_t)>;
constexpr float heightMetres(int32_t cm){return float(cm)*0.01f;}
constexpr int64_t area2(const GeometryClipmapSeamPoint& a,const GeometryClipmapSeamPoint& b,
                        const GeometryClipmapSeamPoint& c) {
    return (b.x-a.x)*(c.z-a.z)-(b.z-a.z)*(c.x-a.x);
}

// Split a triangle along each original edge, preserving its winding and
// every edge breakpoint. No centroid, no degenerate collinear fan.
// The current triangle incident on that original edge is uniquely found
// before splitting; adjacent original edges remain intact.
bool splitTriangle(const std::array<GeometryClipmapSeamPoint,3>& original,
        const std::array<std::vector<GeometryClipmapSeamPoint>,3>& inserted,
        std::vector<std::array<GeometryClipmapSeamPoint,3>>& out,size_t maxTriangles);

// One CPU reference for the actual shared VS spatial morph. Sample receives
// the atlas layer spacing explicitly so a parent tap is read from the same
// canonical page domain used by the GPU upload. Zero span is a whole ring.
// Invariant means the shader's output is independent of interpolation/FMA
// rounding: no active blend, a shared parent vertex, a pinned tile edge,
// or all parent heights exactly equal the fine height. A generic CPU
// reference match is NOT an exact native raster parity certificate.
struct MorphHeightSample {
    float metres=0;
    bool invariant=false;
};
MorphHeightSample vertexMorphHeight(const GeometryClipmapPlan& p,uint32_t level,
        GeometryClipmapVertex v,int64_t span,float morphCells,const LevelHeightAt& sample);
// The same from pages, without a call into C++ for heights that they have.
MorphHeightSample vertexMorphHeight(const GeometryClipmapPlan& p,uint32_t level,
        GeometryClipmapVertex v,int64_t span,float morphCells,GeometryClipmapHeightPages& pages);

// Preserve the existing coverage/transition planner API and arithmetic.
// Its canonical sampler is independent of cache spacing.
float maskedVertexHeight(const GeometryClipmapPlan& p,uint32_t level,
        GeometryClipmapVertex v,int64_t span,float morphCells,const GeometryClipmapHeightAt& sample);
} // namespace clipmap_transition_detail
} // namespace nemi::render

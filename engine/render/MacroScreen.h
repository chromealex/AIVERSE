#pragma once
// MACRO screen-driven point sampling of the CURRENT base geometry.
// No additional Model, mesh, vertex/index buffers, or persistent point cloud.
// A renderer supplies the frontmost eligible LOD0/STRATA surface at each
// sample. This CPU reference also evaluates an individual projected triangle.
#include "Macro.h"
#include <cstdint>

namespace aiverse::render::macro {

constexpr uint32_t maxScreenDimension=16384;
constexpr uint64_t maxScreenSamples=uint64_t(maxScreenDimension)*maxScreenDimension*16;

// The actual render target, not the display or authored texture resolution.
// Default density: Macro1 = 1 sample / 2x2 pixels; Macro2 = 1/pixel;
// Macro3 = 2x2/pixel. Quality may override with 1, 2 or 4 samples per axis.
// Budget can lower density, never allocate a partial rectangular cloud.
struct ScreenConfig {
    uint32_t width=1920,height=1080;
    DetailLevel detail=DetailLevel::Macro3;
    uint32_t samplesPerAxis=0; // 0 = tier default; 1,2,4 = explicit
    uint64_t sampleBudget=64ull*1024*1024;
    bool clipDepthZeroToOne=true;
};

struct ScreenGrid {
    uint32_t width=0,height=0; // render target extent
    uint32_t columns=0,rows=0; // sample lattice extent
    uint32_t stridePixels=1,samplesPerAxis=1;
    DetailLevel detail=DetailLevel::Base;
    uint64_t sampleCount=0;
    bool budgetLimited=false,clipDepthZeroToOne=true;
};

// O(1) descriptor; no point or per-pixel allocation.
bool makeScreenGrid(const ScreenConfig& config,ScreenGrid& out);
struct ScreenLocation {
    double x=0,y=0; // pixel coordinates; top-left origin
    double halfWidth=0,halfHeight=0; // clipped footprint half extent, pixels
};
// Random access by GPU-style linear invocation ID. Last coarse cell is
// clipped to the actual viewport, so odd dimensions never lose edge coverage.
bool screenLocation(const ScreenGrid& grid,uint64_t sample,ScreenLocation& out);

struct ScreenSurfaceVertex {
    // All positions use one camera-relative/rebased world frame.
    float3 position{};
    float3 normal{0,0,1};
    float4 tangent{1,0,0,1}; // xyz tangent, w bitangent sign
    float2 uv{}; // actual material UV (post transform)
    float4 clip{}; // exact current base pass homogeneous position
};

struct VisibleSurfaceSample {
    float3 position{},normal{0,0,1},tangent{1,0,0},bitangent{0,1,0};
    float2 uv{};
    // World position derivatives per screen pixel. Used to scale the
    // footprint, so magnifying one triangle does not limit the sample count.
    float3 dPositionDx{},dPositionDy{};
    double depth01=0;
};

// Reference evaluation of one already eye-plane-clipped base triangle.
// Supports perspective interpolation, top-left shared edge ownership and
// depth-range rejection. The source must have positive clip.w at all vertices;
// the renderer remains responsible for homogeneous clipping and frontmost
// visibility, including occluders that do not use MACRO. No full CPU raster.
bool sampleProjectedTriangle(const ScreenGrid& grid,const ScreenLocation& location,
                             const ScreenSurfaceVertex (&vertices)[3],
                             VisibleSurfaceSample& out);

struct ScreenPoint {
    float3 position{},normal{0,0,1};
    float2 uv{};
    // World-space half-footprint vectors. Not stored in a persistent cloud.
    float3 halfAxisX{},halfAxisY{};
    DetailLevel detail=DetailLevel::Base;
};

// The caller samples the existing normal texture at surface.uv and passes
// the decoded unit tangent normal (linear data, +Z hemisphere, normalScale
// already applied). Optional signed relief is in metres. Displaced points
// need real depth/coverage tests by the renderer; base depth stays available.
// Screen locations are ephemeral sampling sites, not grain/ECS identities.
bool makeScreenPoint(const ScreenGrid& grid,const ScreenLocation& location,
                     const VisibleSurfaceSample& surface,float3 tangentNormal,
                     float heightMetres,ScreenPoint& out);

} // namespace aiverse::render::macro

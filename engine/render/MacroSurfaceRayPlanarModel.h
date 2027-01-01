#pragma once
// Stage 20O1: capture the exact small planar affine UV chart before
// uploadModel releases CPU geometry. Opt-in diagnostic provenance;
// no new GPU resources, Model lifetime pin, or temporal authorization.
#include "Model.h"
#include "MacroSurfaceRayBinding.h"
#include "MacroSurfaceRayHistory.h"
#include "MacroSurfaceRayClusterIndices.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayPlanarCharts=32;
inline constexpr uint32_t maxSurfaceRayPlanarPrimitiveVisits=256;
inline constexpr uint32_t maxSurfaceRayTrianglePatchFaces=16,maxSurfaceRayTriangleCatalogFaces=128;
inline constexpr uint32_t maxSurfaceRayTriangleVirtualPatchFaces=128,maxSurfaceRayTriangleVirtualCatalogFaces=512;
inline bool surfaceRayStrataReplayOptIn()noexcept{
    const char* flag=std::getenv("NEMI_MACRO_SURFACE_RAY_STRATA_REPLAY");
    return flag&&std::strcmp(flag,"1")==0;
}
inline bool surfaceRayTriangleVirtualOptIn()noexcept{
    const char* flag=std::getenv("NEMI_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE");
    return flag&&std::strcmp(flag,"1")==0;
}
inline bool surfaceRayTriangleReplayOptIn()noexcept{
    const char* flag=std::getenv("NEMI_MACRO_SURFACE_RAY_TRIANGLE_REPLAY");
    return flag&&std::strcmp(flag,"1")==0;
}
inline bool surfaceRayPlanarOptIn()noexcept{
    const char* flag=std::getenv("NEMI_MACRO_SURFACE_RAY_REINTERSECTION");
    return flag&&std::strcmp(flag,"1")==0;
}
// Separate runtime permission; capture/staging alone cannot enable temporal
// reuse. Require the exact point->paired triangle route at both ends.
inline bool surfaceRayStrataTemporalOptIn()noexcept{
    if(!surfaceRayStrataReplayOptIn()||!surfaceRayPlanarOptIn()||!surfaceRayTriangleReplayOptIn())return false;
    for(const auto* name:{"NEMI_MACRO_SURFACE_RAY_STRATA_TEMPORAL",
            "NEMI_MACRO_SURFACE_RAY_POINT_HISTORY","NEMI_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE",
            "NEMI_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE"}){
        const auto* flag=std::getenv(name);
        if(!flag||std::strcmp(flag,"1")!=0)return false;
    }
    return true;
}



struct SurfaceRayPlanarChart {
    float3 origin{},u{},v{},n{}; // mesh-space orthonormal metric basis
    float2 originUv{},tileMetres{};
    std::array<float2,6> corners{}; // original UNWRAPPED indexed triangle UVs
    uint32_t mesh=0,primitive=0,firstIndex=0,indexCount=0;
};
// A complete bounded indexed primitive, not a selection of its visible
// triangles. Keep per-face affine metrics and original smooth normals.
// No copy of unrelated vertex streams or ownership of GPU buffers.
struct SurfaceRayTriangleFacet {
    SurfaceRayPlanarChart chart{};
    std::array<float3,3> normals{};
    SurfaceRayIndexTriangle vertexIndices{}; // actual uploaded model-relative indices, original winding
};
struct SurfaceRayTrianglePatch {
    uint32_t mesh=0,primitive=0,firstIndex=0,indexCount=0;
    std::vector<SurfaceRayTriangleFacet> faces;
};
struct SurfaceRayPlanarCatalog {
    uint64_t geometryRevision=0;
    gfx::BufferHandle vertex{},index{};
    uint32_t gpuFirstIndex=0,gpuBaseVertex=0;
    std::vector<SurfaceRayPlanarChart> charts;
    std::vector<SurfaceRayTrianglePatch> trianglePatches;
    // Source inventories may exceed a single replay page. Never directly
    // publish one as a draw certificate; derive exact selected-node patches.
    std::vector<SurfaceRayTrianglePatch> strataSources;
};
inline bool surfaceRayIdentityUv(const Material& m)noexcept{
    // Do not guess the composed GPU texture transform or a displaced
    // vertex source. Only the exact identity UV transform is admitted.
    return m.uvOffset.x==0.f&&m.uvOffset.y==0.f&&m.uvScale.x==1.f&&
        m.uvScale.y==1.f&&m.uvRotation==0.f;
}
bool certifySurfaceRayPlanarChart(const Model& model,uint32_t mesh,uint32_t primitive,
        SurfaceRayPlanarChart& out)noexcept;
bool certifySurfaceRayTrianglePatch(const Model& model,uint32_t mesh,uint32_t primitive,
        SurfaceRayTrianglePatch& out,uint32_t faceLimit=maxSurfaceRayTrianglePatchFaces)noexcept;
bool validSurfaceRayTrianglePatch(const SurfaceRayTrianglePatch& patch)noexcept;
// Whether one repeat of the relief has the size on all triangles that its program was made for.
bool sameSurfaceRayTiles(std::span<const SurfaceRayTriangleFacet> faces,const SurfaceRayProgram& program)noexcept;
std::shared_ptr<const SurfaceRayPlanarCatalog> captureSurfaceRayPlanarCatalog(const Model& m)noexcept;
std::shared_ptr<const SurfaceRayPlanarChart> selectedSurfaceRayPlanarChart(const Model& m,const Material& material,
        uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
        gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)noexcept;

std::shared_ptr<const SurfaceRayTrianglePatch> selectedSurfaceRayTrianglePatch(const Model& m,const Material& material,
        uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
        gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)noexcept;
} // namespace nemi::render::macro

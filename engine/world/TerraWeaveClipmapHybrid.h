// Opt-in native diagnostic routing, not a second renderer or ECS owner.
// A complete source-occupancy roster and actual exterior mesh profiles
// come from the host at the same committed terrain/scene barrier.
#pragma once
#include "engine/render/GeometryClipmapCoverage.h"
#include "engine/render/GeometryClipmapRenderer3DBridge.h"
#include "engine/world/TerraWeaveTerrainRuntime.h"

namespace aiverse::terraweave {

struct TerraWeaveClipmapDiagnosticScope {
    // False by default. Existing code cannot silently enable diagnostic
    // rendering in a production scene or omit another render owner's mesh.
    bool diagnosticScene=false;
    bool exclusiveTerrainPresentation=false;
    bool opaqueAndSunOnly=false; // no GI/RT/motion/capture/spot receiver requirements
};

enum class TerraWeaveClipmapDiagnosticResult:uint8_t {
    Fallback, ClipmapAndFallback
};

// Call once for this view, after beginScene and successful GPU prepare;
// not inside the active render pass. This replaces the ordinary runtime.draw
// call, never supplements it. Only certified whole tiles are suppressed.
// Other scene-owned authored ground must already be excluded by the existing
// WorldScene binding; caller must also prove no other pass/STRATA owner
// will draw the suppressed ground. No changes to authoritative residency.
//
// If no atlas, stale revisions, protected surfaces or uncertain boundaries:
// submit the complete ordinary runtime draw. A GPU execution failure after
// callbacks have been registered is a diagnostic frame failure, not a
// successful production fallback. The production renderer remains unchanged.
inline TerraWeaveClipmapDiagnosticResult drawTerraWeaveClipmapDiagnostic(
        TerrainMutationCoordinator& terrain,render::Renderer3D& renderer,
        const std::shared_ptr<render::GeometryClipmapGpuRenderer>& gpu,
        const render::GeometryClipmapGpuLease& view,
        render::GeometryClipmapHeightStamp stamp,uint64_t coverageVersion,
        std::span<const render::GeometryClipmapCoverageTile> roster,
        TerraWeaveClipmapDiagnosticScope scope={},
        render::GeometryClipmapRouteSettings settings={},
        TerrainPatchRenderOriginCm origin={},
        gfx::PixelFormat mainPassFormat=gfx::PixelFormat::RGBA8) {
    const auto fallback=[&] {
        terrain.draw(renderer,origin);
        return TerraWeaveClipmapDiagnosticResult::Fallback;
    };
    if(!scope.diagnosticScene||!scope.exclusiveTerrainPresentation||!scope.opaqueAndSunOnly||
       !gpu||!gpu->owns(view)||gpu->colourFormat()!=mainPassFormat||
       gpu->sourceIdentity()!=&terrain.clipmapHeightSource()||
       terrain.soilRevision()!=stamp.revision||terrain.surfaceEpoch()||
       terrain.pendingTiles()!=0||!terrain.surfaceGroupReady())
        return fallback();
    auto route=render::planGeometryClipmapCoverage(view->window,stamp,coverageVersion,
        int64_t(terrain.terrainCellSizeMetres())*100,roster,
        [&](int64_t x,int64_t z){return terrain.clipmapHeightSource().sampleHeightCm(x,z);},settings);
    if(!route.selected())return fallback();
    std::vector<world::Cell> suppress;
    suppress.reserve(route.suppressed.size());
    for(const auto& key:route.suppressed)suppress.push_back({key.x,0,key.z});
    if(!terrain.canSuppressClipmapPresentation(suppress,stamp.revision))
        return fallback();
    // Registration and filtered fallback use a single immutable selection
    // at this barrier. Never modify WorldScene's global replacement roster;
    // another LENS observer may still be using the original meshes.
    if(!render::submitGeometryClipmapDiagnostic(renderer,gpu,view,
            {origin.x,origin.y,origin.z},mainPassFormat,true))
        return fallback();
    terrain.drawClipmapFallback(renderer,origin,suppress,stamp.revision);
    return TerraWeaveClipmapDiagnosticResult::ClipmapAndFallback;
}

} // namespace aiverse::terraweave

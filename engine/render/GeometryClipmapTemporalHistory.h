// Exact bounded CPU continuity stamp for static terrain camera reprojection.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"
#include "engine/render/StaticSurfaceHistory.h"

namespace nemi::render {
// Words of all that the picture of the ground depends on (land_passes.fdg). None when it is not still or has too many words.
std::optional<StaticSurfaceHistoryKey> makeGeometryClipmapTemporalKey(
        const std::shared_ptr<GeometryClipmapGpuRenderer>& owner,
        const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
        GeometryClipmapRenderOriginCm origin,float morphCells,std::array<float,3> colour,
        bool castSunShadow,uint64_t coverageVersion,int64_t tileSpanCm,
        const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask={});
} // namespace nemi::render

// PHYSIS Stage 18 — pure world-space geometry for editor/diagnostic overlays.
// All coordinates are authoritative Fixed metres. Renderers choose projection.
// No camera, ImGui, RHI, game, Box3D, NEREID or Terra dependency.
#pragma once
#include "PhysisDebugPalette.h"
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::physis {

struct SceneDiagnosticTile {
    std::int32_t cellX = 0, cellZ = 0;
    Vec3 corners[4]{};      // X/Z rectangle, Y = Cell.elevation + lift
    DebugColor color{};
};

std::vector<SceneDiagnosticTile> makeSceneDiagnosticTiles(
    const World& world, const DiagnosticRaster& raster,
    DebugPalette palette = DebugPalette::Thermal,
    Real lift = Real::fromRatio(1, 20));

} // namespace nemi::physis

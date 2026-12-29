// PHYSIS Stage 14: read-only, renderer-agnostic environmental debug heatmaps.
// CPU diagnostics only. Never advances simulation or creates authoritative ECS.
#pragma once
#include "PhysisSpatialIndex.h"
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace nemi::physis {

enum class DiagnosticLayer : std::uint8_t {
    TemperatureCelsius, RelativeHumidity, PressureHpa, Rain, Snow,
    SurfaceWetness, SnowpackMeters, SurfaceIce, WindSpeedMetersPerSecond,
    VerticalWindMetersPerSecond, GravityMagnitude, Fire, Quake,
    LocalFloodMeters
};

struct DiagnosticRequest {
    // PHYSIS cell coordinates, not world metres.
    std::int32_t originX = 0, originZ = 0;
    std::int32_t width = 16, height = 16;
    std::int32_t stride = 1; // one sample per stride cells
    DiagnosticLayer layer = DiagnosticLayer::TemperatureCelsius;
};

struct DiagnosticRaster {
    std::int32_t originX = 0, originZ = 0, stride = 1;
    std::int32_t width = 0, height = 0;
    std::uint64_t tick = 0;
    DiagnosticLayer layer = DiagnosticLayer::TemperatureCelsius;
    std::vector<std::int64_t> rawValues; // Fixed::raw for each sample
    std::vector<std::uint8_t> valid; // 1 inside PHYSIS, 0 outside
    std::int64_t minRaw = 0, maxRaw = 0;
    std::uint32_t sampleCount = 0;
};

// 0 for the lowest value of the picture, 65535 for the highest.
std::uint16_t diagnosticNormalized(const DiagnosticRaster& raster, std::size_t index);

// Whether a layer comes from a field in space (wind, gravity), not from the cells.
inline bool diagnosticNeeds3DField(DiagnosticLayer layer) {
    return layer >= DiagnosticLayer::WindSpeedMetersPerSecond && layer <= DiagnosticLayer::GravityMagnitude;
}
Real diagnosticValue(const NatureFieldSample& sample, DiagnosticLayer layer);

// What a layer in space (wind, gravity) has at some places at once.
using DiagnosticField = std::function<void(DiagnosticLayer, std::span<const Vec3> places, std::span<Vec3> out)>;

// False if there is no weather or nobody can draw that; `output` stays as it was then.
bool sampleDiagnosticRasterWithField(const World& world, const DiagnosticRequest& request, DiagnosticRaster& output, const DiagnosticField& field);

bool sampleDiagnosticRaster(const World& world, const DiagnosticRequest& request, DiagnosticRaster& output);
bool sampleDiagnosticRasterIndexed(const FieldSpatialIndex& index, const DiagnosticRequest& request, DiagnosticRaster& output);

} // namespace nemi::physis

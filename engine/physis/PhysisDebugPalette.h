// PHYSIS debug-view palette: pure CPU data-to-color mapping.
// Non-authoritative; intended for editor heatmaps and external diagnostic tools.
// No renderer, game, Box3D, NEREID, Terra or GPU dependency.
#pragma once
#include "PhysisDiagnostics.h"
#include <cstdint>

namespace nemi::physis {

struct DebugColor {
    std::uint8_t r = 0, g = 0, b = 0, a = 0;
    constexpr bool operator==(const DebugColor&) const = default;
};

enum class DebugPalette : std::uint8_t {
    Thermal = 0,       // dark blue -> cyan -> yellow -> red
    Monochrome = 1,    // near black -> bright white
    Ocean = 2          // dark blue -> light turquoise
};

// Integer-only interpolation for deterministic, platform-independent previews.
std::uint8_t blendDebugChannel(std::uint8_t start, std::uint8_t end, std::uint16_t t);

inline DebugColor debugGradient(DebugColor low, DebugColor high, std::uint16_t t) {
    return {blendDebugChannel(low.r, high.r, t),
            blendDebugChannel(low.g, high.g, t),
            blendDebugChannel(low.b, high.b, t),
            255};
}

DebugColor debugColor(std::uint16_t normalized, DebugPalette palette = DebugPalette::Thermal);

// Transparent for missing cells; no false zero-valued readings outside PHYSIS.
inline DebugColor diagnosticColor(const DiagnosticRaster& raster, std::size_t index,
                                  DebugPalette palette = DebugPalette::Thermal) {
    if (index >= raster.valid.size() || index >= raster.rawValues.size() ||
        !raster.valid[index]) return {};
    return debugColor(diagnosticNormalized(raster, index), palette);
}

} // namespace nemi::physis

#pragma once
// Material-owned MACRO authoring block. Only physical parameters, no GPU resources.
#include <cmath>
#include <cstdint>
#include <string_view>

namespace aiverse::render::macro {

struct GrainProfile {
    uint64_t seed = 0;
    float cellMetres = .0005f;
    float minDiameter = .00015f;
    float maxDiameter = .00045f;
    float maxHeight = .0002f;
    float minAspect = .65f;
    bool operator==(const GrainProfile&) const = default;
};

enum class MaterialMode : uint8_t { Off, Normal, NormalHeight, Granular };

constexpr std::string_view materialModeName(MaterialMode mode) noexcept {
    switch (mode) {
        case MaterialMode::Off: return "off";
        case MaterialMode::Normal: return "normal";
        case MaterialMode::NormalHeight: return "normalHeight";
        case MaterialMode::Granular: return "granular";
    }
    return "invalid";
}

struct MaterialProfile {
    MaterialMode mode = MaterialMode::Off; // unchanged rendering by default
    uint8_t maxDetail = 3;                  // macro1..macro3
    // Physical extent of ONE texture repeat, after authored UV transforms.
    // The host must supply/validate the metric; UV coordinates alone are not metres.
    float tileMetresU = 1.f, tileMetresV = 1.f;
    float maxDisplacementMetres = .002f; // maximum signed relief magnitude
    int heightTex = -1; // existing Model::images index, only for NormalHeight
    GrainProfile grain{};
    float density = 1.f; // granular coverage, not authoritative mass
};

inline bool validGrainProfile(const GrainProfile& p) noexcept {
    return std::isfinite(p.cellMetres) && p.cellMetres >= 1e-6f &&
        p.cellMetres <= 1e3f &&
        std::isfinite(p.minDiameter) && std::isfinite(p.maxDiameter) &&
        p.minDiameter > 0 && p.minDiameter <= p.maxDiameter &&
        p.maxDiameter <= 2.f*p.cellMetres &&
        std::isfinite(p.maxHeight) && p.maxHeight >= 0 && p.maxHeight <= 2.f*p.cellMetres &&
        std::isfinite(p.minAspect) && p.minAspect > 0 && p.minAspect <= 1;
}

inline bool validMaterialProfile(const MaterialProfile& p) noexcept {
    if (p.mode == MaterialMode::Off) return true;
    if (p.mode != MaterialMode::Normal && p.mode != MaterialMode::NormalHeight &&
        p.mode != MaterialMode::Granular) return false;
    const auto metric=[](float x){ return std::isfinite(x) && x>=1e-5f && x<=1e4f; };
    return p.maxDetail>=1 && p.maxDetail<=3 &&
        metric(p.tileMetresU) && metric(p.tileMetresV) &&
        std::isfinite(p.maxDisplacementMetres) && p.maxDisplacementMetres>0 &&
        p.maxDisplacementMetres<=10.f &&
        (p.mode==MaterialMode::NormalHeight ? p.heightTex>=0 : p.heightTex==-1) &&
        validGrainProfile(p.grain) && std::isfinite(p.density) && p.density>=0 && p.density<=1;
}

} // namespace aiverse::render::macro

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
    // Live analytical grain layout. 1 preserves existing authored images;
    // 2 uses expanded jitter, varying heights and in-plane orientation.
    // 3 keeps layout 2 sites but clips the ellipsoids into rounded facets.
    // 4 uses size-biased, cell-contained rotated faceted grains.
    // 5 uses dense overlapping faceted grains, wider depth and view envelope.
    uint8_t layoutVersion = 1;
    // Optional short-range directional visibility, not baked AO or albedo.
    float microShadowStrength = 0.f;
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

// Optional synthetic high-frequency colour. BaseColor remains the material's
// low-frequency reference; defaults preserve legacy appearance. All scales
// are physical metres in canonical material/chart or grain-local space.
struct AppearanceProfile {
    float strength=0.f;            // 0..1, bounded linear-albedo contrast
    float chroma=0.25f;             // 0 achromatic, 1 independent RGB variation
    float firstScaleMetres=.002f;   // coarsest procedural colour band
    float minScaleMetres=1e-7f;      // authored minimum meaningful detail scale
    float persistence=.75f;         // amplitude ratio between octave bands
    uint8_t maxOctaves=16;           // independent of macro1/2/3 naming
    // Granular hits only; strength remains the master opt-in.
    float grainMix=.65f;            // blend chart field toward grain-local colour
    float grainTint=.5f;            // blend local bands toward constant grain pigment
    bool operator==(const AppearanceProfile&) const = default;
};

inline bool validAppearanceProfile(const AppearanceProfile& p) noexcept {
    const auto unit=[](float v){return std::isfinite(v)&&v>=0&&v<=1;};
    return unit(p.strength)&&unit(p.chroma)&&unit(p.persistence)&&
        unit(p.grainMix)&&unit(p.grainTint)&&
        std::isfinite(p.firstScaleMetres)&&std::isfinite(p.minScaleMetres)&&
        p.minScaleMetres>=1e-12f&&p.firstScaleMetres>=p.minScaleMetres&&
        p.firstScaleMetres<=1e3f&&p.maxOctaves>=1&&p.maxOctaves<=24;
}

// Optional sub-texel procedural height lattice over an explicit height chart.
// No extra image/geometry allocation. Both axes remain in material metres.
struct FineReliefProfile {
    uint8_t subdivisionsU=1,subdivisionsV=1;
    float amplitudeMetres=0.f;
    bool twoSided=false;
    bool operator==(const FineReliefProfile&) const = default;
};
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
    AppearanceProfile appearance{};
    FineReliefProfile fineRelief{};
};

inline bool validGrainProfile(const GrainProfile& p) noexcept {
    return std::isfinite(p.cellMetres) && p.cellMetres >= 1e-6f &&
        p.cellMetres <= 1e3f &&
        std::isfinite(p.minDiameter) && std::isfinite(p.maxDiameter) &&
        p.minDiameter > 0 && p.minDiameter <= p.maxDiameter &&
        p.maxDiameter <= 2.f*p.cellMetres &&
        std::isfinite(p.maxHeight) && p.maxHeight >= 0 && p.maxHeight <= 2.f*p.cellMetres &&
        std::isfinite(p.minAspect) && p.minAspect > 0 && p.minAspect <= 1 &&
        (p.layoutVersion>=1&&p.layoutVersion<=5)&&
        (p.layoutVersion!=4||p.maxDiameter<=p.cellMetres)&&
        std::isfinite(p.microShadowStrength)&&p.microShadowStrength>=0.f&&p.microShadowStrength<=1.f;
}

inline bool validMaterialProfile(const MaterialProfile& p) noexcept {
    if (p.mode == MaterialMode::Off) return true;
    if (p.mode != MaterialMode::Normal && p.mode != MaterialMode::NormalHeight &&
        p.mode != MaterialMode::Granular) return false;
    const auto metric=[](float x){ return std::isfinite(x) && x>=1e-5f && x<=1e4f; };
    const auto& fine=p.fineRelief;
    const auto subdiv=[](uint8_t x){return x==1||x==2||x==4||x==8;};
    if(!subdiv(fine.subdivisionsU)||!subdiv(fine.subdivisionsV)||
       !std::isfinite(fine.amplitudeMetres)||fine.amplitudeMetres<0.f||
       fine.amplitudeMetres>p.maxDisplacementMetres*.5f||
       (fine.amplitudeMetres>0.f&&fine.subdivisionsU==1&&fine.subdivisionsV==1)||
       (p.mode!=MaterialMode::NormalHeight&&fine!=FineReliefProfile{}))return false;
    return p.maxDetail>=1 && p.maxDetail<=3 &&
        metric(p.tileMetresU) && metric(p.tileMetresV) &&
        std::isfinite(p.maxDisplacementMetres) && p.maxDisplacementMetres>0 &&
        p.maxDisplacementMetres<=10.f &&
        (p.mode==MaterialMode::NormalHeight ? p.heightTex>=0 : p.heightTex==-1) &&
        validGrainProfile(p.grain) && validAppearanceProfile(p.appearance) && std::isfinite(p.density) && p.density>=0 && p.density<=1;
}

} // namespace aiverse::render::macro

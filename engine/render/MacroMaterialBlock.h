#pragma once
// Material-owned MACRO authoring block. Only physical parameters, no GPU resources.
#include <cmath>
#include <cstdint>
#include <string_view>

namespace nemi::render::macro {

struct ParticleMix {
    int material = -1; // second material in the same model
    uint32_t seed = 0;
    float fraction = 1.f, cellMetres = .00055f;
    bool vertexAlpha = false;
    bool operator==(const ParticleMix&) const = default;
};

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
    // 5/6 are cell-contained, rounded fibre segments aligned with U/V;
    // diameter is their long axis and minAspect sets transverse width.
    // 7: cell-contained porous rim, upper ellipsoid minus a central cavity.
    // 8: hexagonal prism, 9: sixfold branched snowflake prism union.
    // 10 uses dense overlapping faceted grains, wider depth and view envelope.
    uint8_t layoutVersion = 1;
    // Optional short-range directional visibility, not baked AO or albedo.
    float microShadowStrength = 0.f;
    bool operator==(const GrainProfile&) const = default;
};

constexpr bool fibreLayout(uint8_t layout) noexcept {return layout==5||layout==6;}
constexpr bool facetedLayout(uint8_t layout) noexcept {return layout==3||layout==4||layout==10;}
constexpr bool poreLayout(uint8_t layout) noexcept {return layout==7;}
constexpr bool crystalLayout(uint8_t layout) noexcept {return layout==8||layout==9;}
constexpr bool analyticOnlyLayout(uint8_t layout) noexcept {return poreLayout(layout)||crystalLayout(layout);}
constexpr float snowflakeFeatureRatio=.075f; // narrowest branch half-width / outer radius
constexpr float poreRadiusRatio=.45f; // normalized elliptical bore
constexpr float poreRimWidthRatio=(1.f-poreRadiusRatio)*.5f;
constexpr float fibreAspectUpper(float minimum) noexcept {
    return 2.f*minimum<.25f?2.f*minimum:.25f;
}
constexpr float grainAspectUpper(const GrainProfile& p) noexcept {
    return fibreLayout(p.layoutVersion)?fibreAspectUpper(p.minAspect):1.f;
}
constexpr float grainMaximumTransverseMetres(const GrainProfile& p) noexcept {
    return p.maxDiameter*grainAspectUpper(p)*(poreLayout(p.layoutVersion)?poreRimWidthRatio:p.layoutVersion==9?snowflakeFeatureRatio:1.f);
}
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

// A morphology is independent of the geometric evaluator and the PBR
// optical model. Direction follows canonical metric chart axes, never
// screen axes or a transient triangle. These are colour fields, not BRDFs.
enum class AppearancePattern : uint8_t { Isotropic=0,FibresU=1,FibresV=2,BrushedU=3,BrushedV=4,SedimentLight=5,SedimentDark=6 };
constexpr std::string_view appearancePatternName(AppearancePattern p) noexcept {
    switch(p){
        case AppearancePattern::Isotropic:return "isotropic";
        case AppearancePattern::FibresU:return "fibresU";
        case AppearancePattern::FibresV:return "fibresV";
        case AppearancePattern::BrushedU:return "brushedU";
        case AppearancePattern::BrushedV:return "brushedV";
        case AppearancePattern::SedimentLight:return "sedimentLight";
        case AppearancePattern::SedimentDark:return "sedimentDark";
    }
    return "invalid";
}
struct AppearanceAxisScale {double u=1.,v=1.;};
constexpr AppearanceAxisScale appearanceAxisScale(AppearancePattern p) noexcept {
    switch(p){
        case AppearancePattern::FibresU:return {1./8.,1.};
        case AppearancePattern::FibresV:return {1.,1./8.};
        case AppearancePattern::BrushedU:return {1./32.,1.};
        case AppearancePattern::BrushedV:return {1.,1./32.};
        default:return {};
    }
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
    AppearancePattern pattern=AppearancePattern::Isotropic;
    float roughnessVariation=0.f; // signed coherent micro-roughness contrast, 0..1
    float anisotropy=0.f; // tangent-directed direct-sun microfacet lobe, 0..1
    float dielectricIor=0.f; // 0 legacy; [1,2.5] resolved dielectric interface
    float diffuseCoupling=0.f; // bounded incident/exit Fresnel attenuation of direct diffuse, 0..1
    bool operator==(const AppearanceProfile&) const = default;
};

// Optional sub-texel procedural height lattice over an explicit height chart.
// No extra image/geometry allocation. Both axes remain in material metres.
struct FineReliefProfile {
    uint8_t subdivisionsU=1,subdivisionsV=1;
    float amplitudeMetres=0.f;
    bool twoSided=false;
    bool operator==(const FineReliefProfile&) const = default;
};
// Independent optical-layer contract. Alpha remains geometric coverage;
// transmission strength selects the slab model, not material opacity.
struct TransmissionProfile {
    float strength=0.f;
    float ior=1.5f;
    float thicknessMetres=.005f;
    float absorptionR=0.f,absorptionG=0.f,absorptionB=0.f; // linear extinction m^-1
    bool operator==(const TransmissionProfile&) const = default;
};
// One independent surface coating, not a second geometry owner or a
// volumetric layer. Thickness controls optical hiding power only.
enum class CoatingKind : uint8_t { None=0,Wet=1,Dust=2,Rust=3,Snow=4 };
constexpr std::string_view coatingKindName(CoatingKind kind) noexcept {
    switch(kind){
        case CoatingKind::None:return "none";
        case CoatingKind::Wet:return "wet";
        case CoatingKind::Dust:return "dust";
        case CoatingKind::Rust:return "rust";
        case CoatingKind::Snow:return "snow";
    }
    return "invalid";
}
struct CoatingProfile {
    CoatingKind kind=CoatingKind::None;
    float coverage=0.f; // nominal coverage, not measured covered area
    float thicknessMetres=.001f;
    float scaleMetres=.01f; // independent metric coverage-patch scale
    bool operator==(const CoatingProfile&) const = default;
};
constexpr float coatingMaxThickness=.05f,coatingMinScale=1.f/65536.f,coatingMaxScale=1.f;
inline bool coatingAuthored(const CoatingProfile& p) noexcept {
    return p.kind!=CoatingKind::None&&p.coverage>0.f&&p.thicknessMetres>0.f;
}

struct MaterialProfile {
    MaterialMode mode = MaterialMode::Off; // unchanged rendering by default
    uint8_t maxDetail = 3;                  // macro1..macro3
    // Physical extent of ONE texture repeat, after authored UV transforms.
    // The host must supply/validate the metric; UV coordinates alone are not metres.
    float tileMetresU = 1.f, tileMetresV = 1.f;
    float maxDisplacementMetres = .002f; // maximum signed relief magnitude
    int heightTex = -1; // existing Model::images index, required for NormalHeight, optional substrate for Granular
    GrainProfile grain{};
    float density = 1.f; // granular coverage, not authoritative mass
    AppearanceProfile appearance{};
    FineReliefProfile fineRelief{};
    TransmissionProfile transmission{};
    CoatingProfile coating{};
};

// Authoring defaults, not automatic classification or measured material
// constants. Preserve the existing geometry and PBR owners; presets only
// choose a MACRO route and metric detail parameters. All are editable.
enum class MicrostructurePreset : uint8_t { Sand,Stone,Wood,BrushedMetal,PolishedMetal,Glass,Concrete,Fabric,Rust,PorousStone,PorousConcrete,Leather,Snow,PackedSnow,Frost,Ice,IceCrystals,Snowflakes,FrostedGlass,ClearGlassSlab,ClearIceSlab,FineSand,Soil };
MaterialProfile microstructurePreset(MicrostructurePreset preset);

// What is possible: engine/fledge/macro_profile.fdg. A disabled profile always is.
bool validMaterialProfile(const MaterialProfile& p) noexcept;
bool validTransmissionProfile(const TransmissionProfile& p) noexcept;
bool validGrainLayoutShape(const GrainProfile& p) noexcept;

inline bool transmissionEnabled(const MaterialProfile& p) noexcept {
    return p.mode==MaterialMode::Normal&&p.maxDetail==1&&p.transmission.strength>0.f&&validMaterialProfile(p);
}
inline bool equivalentTransmission(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=transmissionEnabled(a),y=transmissionEnabled(b);
    return x==y&&(!x||a.transmission==b.transmission);
}

} // namespace nemi::render::macro

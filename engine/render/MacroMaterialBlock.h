#pragma once
// Material-owned MACRO authoring block. Only physical parameters, no GPU resources.
#include <cmath>
#include <cstdint>
#include <string_view>

namespace aiverse::render::macro {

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
inline bool validGrainLayoutShape(const GrainProfile& p) noexcept {
    return p.layoutVersion>=1&&p.layoutVersion<=10&&
        (p.layoutVersion<4||p.layoutVersion==10||p.maxDiameter<=p.cellMetres)&&
        (!fibreLayout(p.layoutVersion)||(p.minAspect>=.02f&&p.minAspect<=.25f))&&
        (!crystalLayout(p.layoutVersion)||p.minAspect==1.f);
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
constexpr bool parseAppearancePattern(std::string_view name,AppearancePattern& out) noexcept {
    for(unsigned i=0;i<=uint8_t(AppearancePattern::SedimentDark);++i){
        const auto p=static_cast<AppearancePattern>(i);
        if(appearancePatternName(p)==name){out=p;return true;}
    }
    return false;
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

inline bool validAppearanceProfile(const AppearanceProfile& p) noexcept {
    const auto unit=[](float v){return std::isfinite(v)&&v>=0&&v<=1;};
    return uint8_t(p.pattern)<=uint8_t(AppearancePattern::SedimentDark)&&
        unit(p.strength)&&unit(p.chroma)&&unit(p.persistence)&&
        unit(p.grainMix)&&unit(p.grainTint)&&unit(p.roughnessVariation)&&unit(p.anisotropy)&&
        unit(p.diffuseCoupling)&&std::isfinite(p.dielectricIor)&&
        (p.dielectricIor==0.f||(p.dielectricIor>=1.f&&p.dielectricIor<=2.5f))&&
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
// Independent optical-layer contract. Alpha remains geometric coverage;
// transmission strength selects the slab model, not material opacity.
struct TransmissionProfile {
    float strength=0.f;
    float ior=1.5f;
    float thicknessMetres=.005f;
    float absorptionR=0.f,absorptionG=0.f,absorptionB=0.f; // linear extinction m^-1
    bool operator==(const TransmissionProfile&) const = default;
};
inline bool validTransmissionProfile(const TransmissionProfile& p) noexcept {
    const auto coefficient=[](float v){return std::isfinite(v)&&v>=0.f&&v<=10000.f;};
    return std::isfinite(p.strength)&&p.strength>=0.f&&p.strength<=1.f&&
        std::isfinite(p.ior)&&p.ior>=1.f&&p.ior<=2.5f&&
        std::isfinite(p.thicknessMetres)&&p.thicknessMetres>=0.f&&p.thicknessMetres<=1.f&&
        coefficient(p.absorptionR)&&coefficient(p.absorptionG)&&coefficient(p.absorptionB);
}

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
constexpr bool parseCoatingKind(std::string_view name,CoatingKind& out) noexcept {
    for(unsigned i=0;i<=uint8_t(CoatingKind::Snow);++i){
        const auto kind=static_cast<CoatingKind>(i);
        if(coatingKindName(kind)==name){out=kind;return true;}
    }
    return false;
}
struct CoatingProfile {
    CoatingKind kind=CoatingKind::None;
    float coverage=0.f; // nominal coverage, not measured covered area
    float thicknessMetres=.001f;
    float scaleMetres=.01f; // independent metric coverage-patch scale
    bool operator==(const CoatingProfile&) const = default;
};
constexpr float coatingMaxThickness=.05f,coatingMinScale=1.f/65536.f,coatingMaxScale=1.f;
inline bool validCoatingProfile(const CoatingProfile& p) noexcept {
    return uint8_t(p.kind)<=uint8_t(CoatingKind::Snow)&&
        std::isfinite(p.coverage)&&p.coverage>=0.f&&p.coverage<=1.f&&
        std::isfinite(p.thicknessMetres)&&p.thicknessMetres>=0.f&&p.thicknessMetres<=coatingMaxThickness&&
        std::isfinite(p.scaleMetres)&&p.scaleMetres>=coatingMinScale&&p.scaleMetres<=coatingMaxScale;
}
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
constexpr std::string_view microstructurePresetName(MicrostructurePreset p) noexcept {
    switch(p){
        case MicrostructurePreset::Sand:return "sand";
        case MicrostructurePreset::Stone:return "stone";
        case MicrostructurePreset::Wood:return "wood";
        case MicrostructurePreset::BrushedMetal:return "brushedMetal";
        case MicrostructurePreset::PolishedMetal:return "polishedMetal";
        case MicrostructurePreset::Glass:return "glass";
        case MicrostructurePreset::Concrete:return "concrete";
        case MicrostructurePreset::Fabric:return "fabric";
        case MicrostructurePreset::Rust:return "rust";
        case MicrostructurePreset::PorousStone:return "porousStone";
        case MicrostructurePreset::PorousConcrete:return "porousConcrete";
        case MicrostructurePreset::Leather:return "leather";
        case MicrostructurePreset::Snow:return "snow";
        case MicrostructurePreset::PackedSnow:return "packedSnow";
        case MicrostructurePreset::Frost:return "frost";
        case MicrostructurePreset::Ice:return "ice";
        case MicrostructurePreset::IceCrystals:return "iceCrystals";
        case MicrostructurePreset::Snowflakes:return "snowflakes";
        case MicrostructurePreset::FrostedGlass:return "frostedGlass";
        case MicrostructurePreset::ClearGlassSlab:return "clearGlassSlab";
        case MicrostructurePreset::ClearIceSlab:return "clearIceSlab";
        case MicrostructurePreset::FineSand:return "fineSand";
        case MicrostructurePreset::Soil:return "soil";
    }
    return "invalid";
}
constexpr bool parseMicrostructurePreset(std::string_view name,MicrostructurePreset& out) noexcept {
    for(unsigned i=0;i<=uint8_t(MicrostructurePreset::Soil);++i){
        const auto p=static_cast<MicrostructurePreset>(i);
        if(microstructurePresetName(p)==name){out=p;return true;}
    }
    return false;
}
inline MaterialProfile microstructurePreset(MicrostructurePreset preset) noexcept {
    MaterialProfile p;
    auto& a=p.appearance;auto& g=p.grain;
    switch(preset){
        case MicrostructurePreset::Sand:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.00025f;
            g.cellMetres=.00045f;g.minDiameter=.00014f;g.maxDiameter=.00042f;g.maxHeight=.00018f;
            g.minAspect=.5f;g.layoutVersion=4;g.microShadowStrength=.45f;p.density=.96f;
            a.strength=.65f;a.chroma=.22f;a.firstScaleMetres=.0015f;a.grainMix=.8f;break;
        case MicrostructurePreset::FineSand:
            // Dense overlapping grains of .15 to .3 mm (dune sand): one body with grains at uneven heights, where
            // `sand` lays separate rounded caps of a coarse river sand on a plane.
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0025f;p.density=1.f;
            g.cellMetres=.00018f;g.minDiameter=.00015f;g.maxDiameter=.0003f;g.maxHeight=.00017f;
            g.minAspect=.78f;g.layoutVersion=10;g.microShadowStrength=.86f;
            a.pattern=AppearancePattern::SedimentLight;a.strength=.42f;a.chroma=.06f;a.firstScaleMetres=.037f;
            a.persistence=.72f;a.grainMix=.93f;a.grainTint=.84f;a.roughnessVariation=.18f;break;
        case MicrostructurePreset::Soil:
            // Loam between stones: crumbs near the limit of the eye, .08 to .2 mm, darker and less even than sand.
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0025f;p.density=1.f;
            g.cellMetres=.00012f;g.minDiameter=.00008f;g.maxDiameter=.0002f;g.maxHeight=.00012f;
            g.minAspect=.55f;g.layoutVersion=10;g.microShadowStrength=.86f;
            a.pattern=AppearancePattern::SedimentDark;a.strength=.5f;a.chroma=.1f;a.firstScaleMetres=.037f;
            a.persistence=.72f;a.grainMix=.93f;a.grainTint=.84f;a.roughnessVariation=.18f;break;
        case MicrostructurePreset::Stone:
            p.mode=MaterialMode::Normal;p.maxDetail=2;p.maxDisplacementMetres=.0015f;
            a.strength=.48f;a.chroma=.18f;a.firstScaleMetres=.004f;break;
        case MicrostructurePreset::Wood:
            p.mode=MaterialMode::Granular;p.maxDetail=3;p.maxDisplacementMetres=.00035f;
            g.cellMetres=.0012f;g.minDiameter=.0008f;g.maxDiameter=.00114f;g.maxHeight=.00009f;
            g.minAspect=.10f;g.layoutVersion=5;g.microShadowStrength=.25f;p.density=.96f;
            a.pattern=AppearancePattern::FibresU;a.strength=.48f;a.chroma=.12f;a.firstScaleMetres=.0007f;
            a.roughnessVariation=.22f;a.anisotropy=.3f;break;
        case MicrostructurePreset::BrushedMetal:
            p.mode=MaterialMode::Normal;p.maxDetail=1;p.maxDisplacementMetres=.00001f;
            a.pattern=AppearancePattern::BrushedU;a.strength=.06f;a.chroma=0.f;a.firstScaleMetres=.00008f;
            a.roughnessVariation=.45f;a.anisotropy=.8f;break;
        case MicrostructurePreset::PolishedMetal:
        case MicrostructurePreset::Glass:
        case MicrostructurePreset::Ice:
            // No invented relief on a smooth or transmitting surface.
            // Base PBR owns roughness/metalness/refraction/transmission.
            break;
        case MicrostructurePreset::Concrete:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0008f;
            g.cellMetres=.0012f;g.minDiameter=.0003f;g.maxDiameter=.00105f;g.maxHeight=.00042f;
            g.minAspect=.48f;g.layoutVersion=4;p.density=.72f;
            a.strength=.5f;a.chroma=.12f;a.firstScaleMetres=.003f;break;
        case MicrostructurePreset::Fabric:
            // Appearance-only direction, not actual woven yarn geometry.
            p.mode=MaterialMode::Normal;p.maxDetail=1;p.maxDisplacementMetres=.0002f;
            a.pattern=AppearancePattern::FibresV;a.strength=.36f;a.chroma=.12f;a.firstScaleMetres=.0003f;
            a.roughnessVariation=.15f;a.anisotropy=.2f;break;
        case MicrostructurePreset::Rust:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0005f;
            g.cellMetres=.00064f;g.minDiameter=.00018f;g.maxDiameter=.00059f;g.maxHeight=.00027f;
            g.minAspect=.42f;g.layoutVersion=3;p.density=.67f;
            a.strength=.72f;a.chroma=.42f;a.firstScaleMetres=.002f;break;
        case MicrostructurePreset::PorousStone:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0012f;
            g.cellMetres=.002f;g.minDiameter=.001f;g.maxDiameter=.0019f;g.maxHeight=.00065f;
            g.minAspect=.65f;g.layoutVersion=7;g.microShadowStrength=.5f;p.density=.88f;
            a.strength=.4f;a.chroma=.13f;a.firstScaleMetres=.003f;a.grainMix=.25f;break;
        case MicrostructurePreset::PorousConcrete:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0008f;
            g.cellMetres=.0012f;g.minDiameter=.00065f;g.maxDiameter=.00115f;g.maxHeight=.00033f;
            g.minAspect=.75f;g.layoutVersion=7;g.microShadowStrength=.5f;p.density=.75f;
            a.strength=.3f;a.chroma=.08f;a.firstScaleMetres=.0016f;a.grainMix=.25f;break;
        case MicrostructurePreset::Leather:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0002f;
            g.cellMetres=.00038f;g.minDiameter=.0002f;g.maxDiameter=.00036f;g.maxHeight=.00009f;
            g.minAspect=.7f;g.layoutVersion=7;g.microShadowStrength=.25f;p.density=.82f;
            a.strength=.23f;a.chroma=.08f;a.firstScaleMetres=.0007f;a.grainMix=.2f;break;
        case MicrostructurePreset::Snow:
            // Loose ice-grain aggregate proxy, not resolved dendrites
            // or multiple scattering. PBR still owns base optical values.
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0008f;
            g.cellMetres=.00065f;g.minDiameter=.00018f;g.maxDiameter=.00061f;g.maxHeight=.00025f;
            g.minAspect=.45f;g.layoutVersion=4;g.microShadowStrength=.18f;p.density=.82f;
            a.strength=.17f;a.chroma=0.f;a.firstScaleMetres=.0012f;a.grainTint=.3f;
            a.dielectricIor=1.31f;a.diffuseCoupling=.35f;a.roughnessVariation=.18f;break;
        case MicrostructurePreset::PackedSnow:
            p.mode=MaterialMode::Normal;p.maxDetail=2;p.maxDisplacementMetres=.0003f;
            a.strength=.10f;a.chroma=0.f;a.firstScaleMetres=.0006f;
            a.dielectricIor=1.31f;a.diffuseCoupling=.45f;break;
        case MicrostructurePreset::Frost:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.00018f;
            g.cellMetres=.00024f;g.minDiameter=.00008f;g.maxDiameter=.00022f;g.maxHeight=.000075f;
            g.minAspect=1.f;g.layoutVersion=8;g.microShadowStrength=.12f;p.density=.65f;
            a.strength=.10f;a.chroma=0.f;a.firstScaleMetres=.00035f;
            a.dielectricIor=1.31f;a.diffuseCoupling=.45f;break;
        case MicrostructurePreset::IceCrystals:
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0006f;
            g.cellMetres=.0012f;g.minDiameter=.0006f;g.maxDiameter=.0011f;g.maxHeight=.00042f;
            g.minAspect=1.f;g.layoutVersion=8;g.microShadowStrength=.15f;p.density=.78f;
            a.strength=.09f;a.chroma=0.f;a.firstScaleMetres=.0012f;
            a.dielectricIor=1.31f;a.diffuseCoupling=.65f;break;
        case MicrostructurePreset::Snowflakes:
            // Individual settled flakes; snow aggregate remains a different preset.
            p.mode=MaterialMode::Granular;p.maxDisplacementMetres=.0002f;
            g.cellMetres=.0024f;g.minDiameter=.0014f;g.maxDiameter=.00225f;g.maxHeight=.000075f;
            g.minAspect=1.f;g.layoutVersion=9;g.microShadowStrength=.12f;p.density=.75f;
            a.strength=.10f;a.chroma=0.f;a.firstScaleMetres=.0018f;a.grainMix=.25f;
            a.dielectricIor=1.31f;a.diffuseCoupling=.55f;break;
        case MicrostructurePreset::FrostedGlass:
            // Explicit opaque frosted-surface approximation, NOT transmission.
            p.mode=MaterialMode::Normal;p.maxDetail=1;p.maxDisplacementMetres=.00001f;
            a.chroma=0.f;a.firstScaleMetres=.00012f;a.roughnessVariation=.28f;
            a.dielectricIor=1.50f;a.diffuseCoupling=.6f;break;
        case MicrostructurePreset::ClearGlassSlab:
        case MicrostructurePreset::ClearIceSlab:
            // Explicit alpha-blended, thin-slab presentation. The host
            // material must separately opt into Blend and no depth write.
            p.mode=MaterialMode::Normal;p.maxDetail=1;p.maxDisplacementMetres=.00001f;
            p.transmission.strength=1.f;
            p.transmission.ior=preset==MicrostructurePreset::ClearIceSlab?1.31f:1.5f;
            p.transmission.thicknessMetres=preset==MicrostructurePreset::ClearIceSlab?.02f:.005f;
            break;
    }
    return p;
}

inline bool validGrainProfile(const GrainProfile& p) noexcept {
    return std::isfinite(p.cellMetres) && p.cellMetres >= 1e-6f &&
        p.cellMetres <= 1e3f &&
        std::isfinite(p.minDiameter) && std::isfinite(p.maxDiameter) &&
        p.minDiameter > 0 && p.minDiameter <= p.maxDiameter &&
        p.maxDiameter <= 2.f*p.cellMetres &&
        std::isfinite(p.maxHeight) && p.maxHeight >= 0 && p.maxHeight <= 2.f*p.cellMetres &&
        std::isfinite(p.minAspect) && p.minAspect > 0 && p.minAspect <= 1 &&
        validGrainLayoutShape(p)&&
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
        (p.mode==MaterialMode::NormalHeight ? p.heightTex>=0 : p.mode==MaterialMode::Granular ? p.heightTex>=-1 : p.heightTex==-1) &&
        validGrainProfile(p.grain) && validAppearanceProfile(p.appearance) &&
        validTransmissionProfile(p.transmission)&&validCoatingProfile(p.coating)&&
        !(p.transmission.strength>0.f&&coatingAuthored(p.coating))&&
        (p.transmission.strength==0.f||(p.mode==MaterialMode::Normal&&p.maxDetail==1))&&std::isfinite(p.density) && p.density>=0 && p.density<=1;
}

inline bool transmissionEnabled(const MaterialProfile& p) noexcept {
    return p.mode==MaterialMode::Normal&&p.maxDetail==1&&p.transmission.strength>0.f&&validMaterialProfile(p);
}
inline bool equivalentTransmission(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=transmissionEnabled(a),y=transmissionEnabled(b);
    return x==y&&(!x||a.transmission==b.transmission);
}

} // namespace aiverse::render::macro

#pragma once
// Existing Model/Material owns image slots and procedural generation pins.
// This adapter is import/bake-time only; no texture readback or per-frame solve.
#include "Model.h"
#include "MacroNormal.h"
#include "Macro.h"
#include "../data/Json.h"
#include <charconv>
#include <limits>
#include <span>

namespace aiverse::render::macro {

// heightImage has already been resolved by the owning asset importer.
inline bool parseMaterialProfile(const Json& j,int heightImage,MaterialProfile& out,
                                 std::string* error=nullptr) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!j.isObject())return fail("aiverseMacro must be an object");
    const auto& version=j["version"];
    if(!version.isNumber()||version.toDouble()!=1.0)return fail("aiverseMacro version must be 1");
    MaterialProfile p;
    if(j.has("mode")&&!j["mode"].isString())return fail("MACRO mode must be a string");
    const auto mode=j.getStr("mode","normal");
    if(mode=="off"){out=p;if(error)error->clear();return true;}
    if(mode=="normal")p.mode=MaterialMode::Normal;
    else if(mode=="normalHeight")p.mode=MaterialMode::NormalHeight;
    else if(mode=="granular")p.mode=MaterialMode::Granular;
    else return fail("unknown MACRO material mode");
    const auto readFloat=[](const Json& value,float& dst){
        if(!value.isNumber())return false;
        const double x=value.toDouble();
        if(!std::isfinite(x)||std::abs(x)>std::numeric_limits<float>::max())return false;
        dst=float(x);return std::isfinite(dst);
    };
    const auto& tile=j["tileMetres"];
    if(!tile.isArray()||tile.size()!=2||!readFloat(tile[size_t(0)],p.tileMetresU)||
        !readFloat(tile[size_t(1)],p.tileMetresV))return fail("MACRO requires metric tileMetres [u,v]");
    if(j.has("maxDisplacementMetres")&&!readFloat(j["maxDisplacementMetres"],p.maxDisplacementMetres))
        return fail("invalid MACRO displacement");
    if(j.has("maxDetail")){
        const auto& level=j["maxDetail"];
        if(!level.isNumber())return fail("MACRO maxDetail must be 1, 2 or 3");
        const double value=level.toDouble();
        if(value!=1.0&&value!=2.0&&value!=3.0)return fail("MACRO maxDetail must be 1, 2 or 3");
        p.maxDetail=uint8_t(value);
    }
    if(j.has("density")&&!readFloat(j["density"],p.density))return fail("invalid MACRO density");
    if(j.has("grain")){
        const auto& g=j["grain"];
        if(!g.isObject())return fail("MACRO grain must be an object");
        if(g.has("seed")){
            const auto& seed=g["seed"];
            if(!seed.isNumber()&&!seed.isString())return fail("invalid MACRO grain seed");
            const auto value=seed.isString()?seed.str():seed.numberLiteral();
            const auto result=std::from_chars(value.data(),value.data()+value.size(),p.grain.seed);
            if(result.ec!=std::errc{}||result.ptr!=value.data()+value.size())
                return fail("MACRO seed must be an unsigned 64-bit integer");
        }
        const auto field=[&](const char* name,float& dst){return !g.has(name)||readFloat(g[name],dst);};
        if(!field("cellMetres",p.grain.cellMetres)||!field("minDiameter",p.grain.minDiameter)||
            !field("maxDiameter",p.grain.maxDiameter)||!field("maxHeight",p.grain.maxHeight)||
            !field("minAspect",p.grain.minAspect))return fail("invalid MACRO grain parameters");
    }
    if(p.mode==MaterialMode::NormalHeight)p.heightTex=heightImage;
    else if(j.has("heightTexture"))return fail("heightTexture requires normalHeight mode");
    if(!validMaterialProfile(p))return fail("MACRO profile outside physical bounds or missing height texture");
    out=p;if(error)error->clear();return true;
}

inline bool materialMacroEnabled(const Material& m) noexcept {
    return m.macro.mode!=MaterialMode::Off;
}

inline std::span<const uint8_t> macroImagePixels(const Image& image) noexcept {
    if(image.sharedRgba)return std::span<const uint8_t>(*image.sharedRgba);
    return std::span<const uint8_t>(image.rgba);
}

// Currently supports already-decoded periodic RGBA8 sources; procedural graph
// output pins are resolved through the Model owner. A material shader graph
// that changes the normal cannot yet be baked by this reference.
// Caller must run before CPU source eviction, not on the render thread.
inline bool prepareMaterialRelief(const Model& model,const Material& m,NormalHeightTile& out,
                                  std::string* error=nullptr,uint32_t maxIterations=256) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!materialMacroEnabled(m)||!validMaterialProfile(m.macro))
        return fail("MACRO material disabled or invalid");
    if(m.alpha!=AlphaMode::Opaque||m.transparent||m.shading!=ShadingModel::Pbr||m.shaderGraph)
        return fail("MACRO reference requires a rigid opaque PBR material without a material shader graph");
    const auto* normal=resolveMaterialImage(model,m,&Material::normalTex);
    if(!normal||!normal->repeat||normal->width<2||normal->height<2)
        return fail("MACRO requires a resident CPU periodic normal image");
    NormalTileInput in;
    in.width=uint32_t(normal->width);in.height=uint32_t(normal->height);
    in.normalRgba=macroImagePixels(*normal);
    in.normalXY=normal->gpuNormalXY||
        (normal->compressed&&normal->compressed->format==BlockFormat::BC5);
    in.normalScale=m.normalScale;
    in.tileMetresU=m.macro.tileMetresU;in.tileMetresV=m.macro.tileMetresV;
    in.maxDisplacementMetres=m.macro.maxDisplacementMetres;in.maxIterations=maxIterations;
    if(m.macro.mode==MaterialMode::NormalHeight){
        const auto* height=resolveMaterialImageIndex(model,m.macro.heightTex);
        if(!height||height->gpuNormalXY||!height->repeat||height->width!=normal->width||
           height->height!=normal->height)return fail("MACRO height map must match the normal tile");
        in.heightRgba=macroImagePixels(*height);
        if(in.heightRgba.empty())return fail("MACRO height CPU pixels unavailable");
    }
    return buildNormalHeightTile(in,out,error);
}

// The existing renderer remains responsible for base mesh selection.
// Limit only MACRO's reference tier; this does not authorize a draw.
inline ViewConfig materialViewConfig(const Material& material,ViewConfig view) {
    if(!materialMacroEnabled(material)||!validMaterialProfile(material.macro)) {
        view.maxDetail=DetailLevel::Base;
    } else if(uint8_t(view.maxDetail)>material.macro.maxDetail) {
        view.maxDetail=static_cast<DetailLevel>(material.macro.maxDetail);
    }
    return view;
}

// Prepare one granular patch using material-owned physical scale. The surface
// owner supplies a stable chart origin/identity before calling. Bounds include
// the maximum displacement so reference frustum rejection stays conservative.
inline bool configureGranularPatch(const MaterialProfile& profile,Patch& patch) {
    if(profile.mode!=MaterialMode::Granular||!validMaterialProfile(profile))return false;
    Patch next=patch;next.profile=profile.grain;
    next.maxSurfaceDisplacementMetres=profile.maxDisplacementMetres;
    if(!validatePatch(next))return false;
    patch=next;return true;
}
enum class GrainSampleStatus : uint8_t { Invalid, Absent, Present };
struct MaterialGrainSample {
    Grain grain;
    float3 tangentNormal{0,0,1};
};
// uv must be the canonical post-transform texture coordinate of this grain's
// sampled centre, supplied by the existing surface/UV owner. The normal is
// expressed in tangent XYZ, where +Z is the source normal; grain local Y is
// displacement along the patch normal. No camera-dependent random input.
// The caller must pass the tile baked from this exact material generation.
inline GrainSampleStatus sampleMaterialGrain(const MaterialProfile& profile,
        const Patch& patch,uint32_t u,uint32_t v,const NormalHeightTile& tile,
        float2 uv,MaterialGrainSample& out) {
    if(profile.mode!=MaterialMode::Granular||!validMaterialProfile(profile)||
       patch.profile!=profile.grain||patch.maxSurfaceDisplacementMetres<profile.maxDisplacementMetres)
        return GrainSampleStatus::Invalid;
    Grain grain;
    if(!sampleGrain(patch,u,v,grain))return GrainSampleStatus::Invalid;
    if(grain.variation>=profile.density)return GrainSampleStatus::Absent;
    ReliefSample surface;
    if(!sampleNormalHeight(tile,uv,surface)||
       std::abs(surface.heightMetres)>patch.maxSurfaceDisplacementMetres)
        return GrainSampleStatus::Invalid;
    grain.localCentre.y+=surface.heightMetres;
    out={grain,surface.tangentNormal};
    return GrainSampleStatus::Present;
}

} // namespace aiverse::render::macro

#pragma once
// Existing Model/Material owns image slots and procedural generation pins.
// This adapter is import/bake-time only; no texture readback or per-frame solve.
#include "Model.h"
#include "MacroNormal.h"
#include "Macro.h"
#include "MacroSurface.h"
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
    p.mode=MaterialMode::Normal; // legacy v1 default
    if(j.has("preset")){
        MicrostructurePreset preset{};
        if(!j["preset"].isString()||!parseMicrostructurePreset(j["preset"].str(),preset))
            return fail("unknown MACRO microstructure preset");
        p=microstructurePreset(preset);
    }
    if(j.has("mode")&&!j["mode"].isString())return fail("MACRO mode must be a string");
    const auto mode=j.getStr("mode",std::string(materialModeName(p.mode)));
    if(mode=="off"){out=MaterialProfile{};if(error)error->clear();return true;}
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
        if(g.has("layoutVersion")){
            const auto& layout=g["layoutVersion"];const double v=layout.toDouble();
            if(!layout.isNumber()||(v!=1.0&&v!=2.0&&v!=3.0&&v!=4.0&&v!=5.0&&v!=6.0&&v!=7.0&&v!=8.0&&v!=9.0&&v!=10.0))return fail("MACRO grain layoutVersion must be 1..10");
            p.grain.layoutVersion=uint8_t(v);
        }
        const auto field=[&](const char* name,float& dst){return !g.has(name)||readFloat(g[name],dst);};
        if(!field("cellMetres",p.grain.cellMetres)||!field("minDiameter",p.grain.minDiameter)||
            !field("maxDiameter",p.grain.maxDiameter)||!field("maxHeight",p.grain.maxHeight)||
            !field("minAspect",p.grain.minAspect)||!field("microShadowStrength",p.grain.microShadowStrength))
            return fail("invalid MACRO grain parameters");
        // Legacy Sand & Grass assets used 5 before the fibre layouts were assigned.
        // Overlapping wide grains are disjoint from all legal U-fibre dimensions.
        if (g.has("layoutVersion") && !j.has("preset") && p.grain.layoutVersion==5 &&
            p.grain.maxDiameter>p.grain.cellMetres && p.grain.minAspect>.25f)
            p.grain.layoutVersion=10;
    }
    if(j.has("appearance")){
        const auto& a=j["appearance"];
        if(!a.isObject())return fail("MACRO appearance must be an object");
        if(a.has("pattern")&&(!a["pattern"].isString()||!parseAppearancePattern(a["pattern"].str(),p.appearance.pattern)))
            return fail("unknown MACRO appearance pattern");
        const auto field=[&](const char* name,float& dst){return !a.has(name)||readFloat(a[name],dst);};
        if(!field("strength",p.appearance.strength)||!field("chroma",p.appearance.chroma)||
           !field("firstScaleMetres",p.appearance.firstScaleMetres)||
           !field("minScaleMetres",p.appearance.minScaleMetres)||
           !field("persistence",p.appearance.persistence)||
           !field("grainMix",p.appearance.grainMix)||!field("grainTint",p.appearance.grainTint)||
           !field("roughnessVariation",p.appearance.roughnessVariation)||!field("anisotropy",p.appearance.anisotropy)||
           !field("dielectricIor",p.appearance.dielectricIor)||!field("diffuseCoupling",p.appearance.diffuseCoupling))
            return fail("invalid MACRO appearance parameters");
        if(a.has("maxOctaves")){
            const auto& level=a["maxOctaves"];
            const double v=level.toDouble(-1);
            if(!level.isNumber()||!std::isfinite(v)||v<1||v>24||v!=std::floor(v))
                return fail("MACRO maxOctaves must be an integer from 1 to 24");
            p.appearance.maxOctaves=uint8_t(v);
        }
    }
    if(j.has("fineRelief")){
        const auto& f=j["fineRelief"];
        if(!f.isObject()||p.mode!=MaterialMode::NormalHeight)return fail("fineRelief requires normalHeight");
        const auto subdiv=[&](const char* key,uint8_t& dst){
            if(!f.has(key))return true;
            const auto v=f[key].toDouble(-1);
            if(!f[key].isNumber()||(v!=1&&v!=2&&v!=4&&v!=8))return false;
            dst=uint8_t(v);return true;
        };
        if(!subdiv("subdivisionsU",p.fineRelief.subdivisionsU)||
           !subdiv("subdivisionsV",p.fineRelief.subdivisionsV)||
           (f.has("amplitudeMetres")&&!readFloat(f["amplitudeMetres"],p.fineRelief.amplitudeMetres))||
           (f.has("twoSided")&&f["twoSided"].type()!=Json::Type::Bool))return fail("invalid MACRO fineRelief");
        p.fineRelief.twoSided=f.getBool("twoSided",false);
    }
    if(j.has("transmission")){
        const auto& t=j["transmission"];
        if(!t.isObject())return fail("MACRO transmission must be an object");
        for(const auto& [key,value]:t.members()){
            (void)value;
            if(key!="strength"&&key!="ior"&&key!="thicknessMetres"&&key!="absorptionR"&&key!="absorptionG"&&key!="absorptionB")
                return fail("unknown MACRO transmission parameter");
        }
        const auto field=[&](const char* name,float& dst){return !t.has(name)||readFloat(t[name],dst);};
        auto& optical=p.transmission;
        if(!field("strength",optical.strength)||!field("ior",optical.ior)||
           !field("thicknessMetres",optical.thicknessMetres)||!field("absorptionR",optical.absorptionR)||
           !field("absorptionG",optical.absorptionG)||!field("absorptionB",optical.absorptionB))
            return fail("invalid MACRO transmission parameters");
    }
    if(j.has("coating")){
        const auto& c=j["coating"];
        if(!c.isObject())return fail("MACRO coating must be an object");
        for(const auto& [key,value]:c.members()){
            (void)value;
            if(key!="kind"&&key!="coverage"&&key!="thicknessMetres"&&key!="scaleMetres")
                return fail("unknown MACRO coating parameter");
        }
        auto& layer=p.coating;
        if(c.has("kind")&&(!c["kind"].isString()||!parseCoatingKind(c["kind"].str(),layer.kind)))
            return fail("unknown MACRO coating kind");
        const auto field=[&](const char* name,float& dst){return !c.has(name)||readFloat(c[name],dst);};
        if(!field("coverage",layer.coverage)||!field("thicknessMetres",layer.thicknessMetres)||
           !field("scaleMetres",layer.scaleMetres))return fail("invalid MACRO coating parameters");
    }
    if(p.mode==MaterialMode::NormalHeight)p.heightTex=heightImage;
    else if(j.has("heightTexture")){
        if(p.mode!=MaterialMode::Granular||heightImage<0)return fail("invalid MACRO substrate height texture");
        p.heightTex=heightImage;
    }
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
    if(m.macro.heightTex>=0){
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

} // namespace aiverse::render::macro

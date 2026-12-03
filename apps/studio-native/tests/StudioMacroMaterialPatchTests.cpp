#include "apps/studio-native/StudioMacroMaterialPatch.h"
#include "engine/render/MacroAppearanceShared.h"
#include "tests/AlwaysCheck.h"
#include <iostream>

using namespace aiverse;
using namespace aiverse::studio;
using namespace aiverse::render::macro;

int main(){
    unsigned resolves=0;
    const auto texture=[&](const Json& value){
        ++resolves;
        if(value.str()!="0123456789abcdef0123456789abcdef")
            throw std::runtime_error("Unresolved asset GUID");
        return Json::string("content/textures/sand_h.png");
    };
    const auto edit=[&](const Json& base,const char* patch){
        return mergeStudioMacroPatch(base,Json::parse(patch),texture);
    };
    const auto rejects=[&](const Json& base,const char* patch){
        bool failed=false;try{(void)edit(base,patch);}catch(const std::runtime_error&){failed=true;}
        AIVERSE_TEST_CHECK(failed);
    };
    const auto granular=edit(Json(),R"({"mode":"granular","tileMetres":"0.125,0.25","grain.seed":"18446744073709551615","appearance.strength":0.4})");
    MaterialProfile profile;std::string error;
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(granular,profile,&error));
    AIVERSE_TEST_CHECK(profile.mode==MaterialMode::Granular&&profile.grain.seed==UINT64_MAX&&profile.tileMetresV==.25f);
    AIVERSE_TEST_CHECK(resolves==0);
    AIVERSE_TEST_CHECK(profile.grain.layoutVersion==1);
    const auto varied=edit(granular,R"({"grain.layoutVersion":2})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(varied,profile,&error)&&profile.grain.layoutVersion==2);
    const auto faceted=edit(varied,R"({"grain.layoutVersion":3})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(faceted,profile,&error)&&profile.grain.layoutVersion==3);
    const auto shaded=edit(faceted,R"({"grain.microShadowStrength":0.65})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(shaded,profile,&error)&&profile.grain.layoutVersion==3&&profile.grain.microShadowStrength==.65f);
    rejects(granular,R"({"grain.microShadowStrength":-0.01})");
    rejects(granular,R"({"grain.microShadowStrength":1.01})");
    rejects(granular,R"({"grain.microShadowStrength":"0.5"})");
    const auto packed=edit(granular,R"({"grain.layoutVersion":4})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(packed,profile,&error)&&profile.grain.layoutVersion==4);
    rejects(packed,R"({"grain.maxDiameter":0.0006})");
    rejects(granular,R"({"grain.layoutVersion":5})"); // default aspect is too wide
    const auto fibre=edit(granular,R"({"grain.layoutVersion":5,"grain.minAspect":0.12,"appearance.pattern":"fibresU"})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(fibre,profile,&error)&&profile.grain.layoutVersion==5&&profile.appearance.pattern==AppearancePattern::FibresU);
    const auto fibreV=edit(fibre,R"({"grain.layoutVersion":6,"appearance.pattern":"fibresV"})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(fibreV,profile,&error)&&profile.grain.layoutVersion==6&&profile.appearance.pattern==AppearancePattern::FibresV);
    const auto pore=edit(packed,R"({"grain.layoutVersion":7})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(pore,profile,&error)&&profile.grain.layoutVersion==7);
    rejects(fibre,R"({"grain.layoutVersion":8})"); // crystals require circular metric radius
    const auto hex=edit(pore,R"({"grain.layoutVersion":8,"grain.minAspect":1})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(hex,profile,&error)&&profile.grain.layoutVersion==8);
    const auto flake=edit(hex,R"({"grain.layoutVersion":9})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(flake,profile,&error)&&profile.grain.layoutVersion==9);
    rejects(flake,R"({"grain.layoutVersion":11})");
    rejects(flake,R"({"grain.minAspect":0.8})");
    rejects(pore,R"({"grain.maxDiameter":0.001})");
    for(const auto* name:{"sedimentLight","sedimentDark"}){
        const std::string patch="{\"appearance.pattern\":\""+std::string(name)+"\"}";
        const auto sediment=edit(granular,patch.c_str());
        AIVERSE_TEST_CHECK(sediment["appearance"].getStr("pattern")==name);
    }
    rejects(fibre,R"({"appearance.pattern":"unknown"})");
    const auto optical=edit(fibreV,R"({"appearance.roughnessVariation":0.5,"appearance.anisotropy":0.8})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(optical,profile,&error)&&
        profile.appearance.roughnessVariation==.5f&&profile.appearance.anisotropy==.8f);
    rejects(optical,R"({"appearance.anisotropy":1.1})");
    rejects(optical,R"({"appearance.roughnessVariation":-0.01})");
    rejects(optical,R"({"appearance.anisotropy":"0.5"})");
    const auto dielectric=edit(optical,R"({"appearance.dielectricIor":1.31,"appearance.diffuseCoupling":0.65})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(dielectric,profile,&error)&&
        profile.appearance.dielectricIor==1.31f&&profile.appearance.diffuseCoupling==.65f);
    rejects(dielectric,R"({"appearance.dielectricIor":0.9})");
    rejects(dielectric,R"({"appearance.dielectricIor":2.6})");
    rejects(dielectric,R"({"appearance.diffuseCoupling":1.1})");
    rejects(dielectric,R"({"appearance.dielectricIor":"1.31"})");
    const auto slab=edit(Json(),R"({"mode":"normal","maxDetail":1,"transmission.strength":1,"transmission.ior":1.31,"transmission.thicknessMetres":0.02,"transmission.absorptionR":20})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(slab,profile,&error)&&transmissionEnabled(profile)&&profile.transmission.ior==1.31f&&profile.transmission.absorptionR==20.f);
    rejects(slab,R"({"transmission.ior":0.9})");
    rejects(slab,R"({"transmission.thicknessMetres":1.1})");
    rejects(slab,R"({"transmission.absorptionR":-1})");
    rejects(slab,R"({"maxDetail":3})");
    const auto coated=edit(fibreV,R"({"coating.kind":"snow","coating.coverage":0.65,"coating.thicknessMetres":0.005,"coating.scaleMetres":0.01})");
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(coated,profile,&error)&&coatingEnabled(profile)&&
        profile.coating.kind==CoatingKind::Snow&&profile.coating.coverage==.65f&&profile.grain.layoutVersion==6);
    rejects(coated,R"({"coating.kind":"unknown"})");
    rejects(coated,R"({"coating.coverage":1.1})");
    rejects(coated,R"({"coating.thicknessMetres":0.06})");
    rejects(coated,R"({"coating.scaleMetres":0})");
    rejects(slab,R"({"coating.kind":"dust","coating.coverage":1})");
    rejects(granular,R"({"grain.layoutVersion":1.5})");
    rejects(granular,R"({"grain.layoutVersion":"2"})");
    const auto changed=edit(granular,R"({"grain.cellMetres":0.001,"grain.minDiameter":0.0007,"grain.maxDiameter":0.001})");
    AIVERSE_TEST_CHECK(changed["grain"].getStr("seed")=="18446744073709551615");
    AIVERSE_TEST_CHECK(changed["appearance"]["strength"].toDouble()==.4);
    AIVERSE_TEST_CHECK(granular["grain"]["cellMetres"].isNull());
    rejects(granular,R"({"grain.maxDiameter":0.003})");
    rejects(granular,R"({"grain.seed":"18446744073709551616"})");
    rejects(granular,R"({"tileMetres":"0,1"})");
    rejects(granular,R"({"maxDetail":2.5})");
    rejects(granular,R"({"version":2})");
    rejects(granular,R"({"appearance.maxOctaves":25})");
    rejects(granular,R"({"appearance.unknown":0})");
    rejects(granular,R"({"heightTexture":"content/textures/sand_h.png"})");
    rejects(granular,R"({"mode":"normalHeight"})");
    const auto height=edit(granular,R"({"mode":"normalHeight","heightTexture":"0123456789abcdef0123456789abcdef"})");
    AIVERSE_TEST_CHECK(height.getStr("heightTexture")=="content/textures/sand_h.png");
    const auto earth=edit(height,R"({"mode":"granular"})");
    AIVERSE_TEST_CHECK(earth.getStr("heightTexture")==height.getStr("heightTexture"));
    AIVERSE_TEST_CHECK(!edit(earth,R"({"heightTexture":""})").has("heightTexture"));
    rejects(height,R"({"heightTexture":""})");
    const auto off=edit(height,R"({"mode":"off"})");
    AIVERSE_TEST_CHECK(off.getStr("heightTexture")==height.getStr("heightTexture"));
    AIVERSE_TEST_CHECK(validateLibraryMacroProfile(off,profile,&error)&&profile.mode==MaterialMode::Off);
    const auto normal=edit(off,R"({"mode":"normal"})");
    AIVERSE_TEST_CHECK(!normal.has("heightTexture"));
    rejects(normal,R"({"mode":"normal","heightTexture":"0123456789abcdef0123456789abcdef"})");
    const auto minimal=edit(Json::parse(R"({"version":1,"mode":"off"})"),R"({"mode":"normal"})");
    AIVERSE_TEST_CHECK(minimal["tileMetres"].size()==2);
    const auto library=Json::parse(R"({"sand":{"aiverseMacro":{"version":1,"mode":"granular","grain":{"seed":18446744073709551615}}}})");
    const auto browser=studioMacroLibraryForBrowser(library);
    AIVERSE_TEST_CHECK(browser["sand"]["aiverseMacro"]["grain"].getStr("seed")=="18446744073709551615");
    AIVERSE_TEST_CHECK(library["sand"]["aiverseMacro"]["grain"]["seed"].isNumber());
    std::cout<<"Studio MACRO material patch PASS\n";
}

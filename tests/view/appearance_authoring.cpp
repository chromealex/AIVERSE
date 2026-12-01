// Stage 108 deferred: generic material inheritance and animated graph
// source policy are not defined in RTS or FPS gameplay code.
#include "engine/view/AppearanceAuthoringService.h"
#include "../AlwaysCheck.h"
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::platform {
bool readContentFile(const std::string&,std::string&){return false;}
}
int main() {
    using namespace aiverse;
    using view::AppearanceAuthoringService;
    const Json library=Json::parse(R"({
        "base":{"color":[0.2,0.3,0.4,1],"metallic":0.4,
                "roughness":0.9,"thinTransmission":0.35,"shadowDiffusion":0.125,"sssStrength":0.6,
                "sssScale":0.4,"sssThickness":0.06,"sssColor":[1,0.4,0.2],"alpha":"opaque"},
        "paint":{"base":"base","roughness":0.25,"team":"tint"}
    })");
    std::vector<std::string> warnings;
    auto warn=[&](const std::string& message){warnings.push_back(message);};
    Json variant=Json::object();
    variant.set("use",Json::string("paint"));
    variant.set("roughness",Json::number(0.5));
    variant.set("texture",Json::string("textures/paint.png"));
    const auto flat=AppearanceAuthoringService::resolveMaterial(
        library,variant,warn);
    AIVERSE_TEST_CHECK(flat.getStr("team")=="tint");
    AIVERSE_TEST_CHECK(flat["metallic"].toDouble()==0.4);
    AIVERSE_TEST_CHECK(flat["roughness"].toDouble()==0.5);
    render::Material material;
    material.name="body";
    int textureCalls=0;
    AppearanceAuthoringService::applyMaterial(
        material,library,variant,
        [&](const std::string& path) {
            AIVERSE_TEST_CHECK(path=="textures/paint.png");
            ++textureCalls;
            return 7;
        },warn);
    AIVERSE_TEST_CHECK(material.name=="body");
    AIVERSE_TEST_CHECK(material.baseTex==7);
    AIVERSE_TEST_CHECK(textureCalls==1);
    AIVERSE_TEST_CHECK(material.roughness==0.5f);
    AIVERSE_TEST_CHECK(material.shadowDiffusion==0.125f);
    AIVERSE_TEST_CHECK(material.thinTransmission==0.35f);
    AIVERSE_TEST_CHECK(material.sssStrength==0.6f && material.sssScale==0.4f);
    AIVERSE_TEST_CHECK(material.sssThickness==0.06f);
    AIVERSE_TEST_CHECK(material.sssColor.y==0.4f);
    AIVERSE_TEST_CHECK(material.team==render::TeamMode::Tint);
    AIVERSE_TEST_CHECK(warnings.empty());
    {   // Universal subsurface block from library JSON: preset + overrides + thickness map.
        render::Material candle;
        const Json lib=Json::parse(R"({"wax":{"subsurface":{"preset":"wax","thickness":0.05,"thicknessMap":"t/wax.png"}}})");
        AppearanceAuthoringService::applyMaterial(candle,lib,Json::string("wax"),
            [&](const std::string& path){return path=="t/wax.png"?3:-1;},warn);
        AIVERSE_TEST_CHECK(candle.subsurface.mode==render::SubsurfaceMode::Volume);
        AIVERSE_TEST_CHECK(candle.subsurface.preset=="wax" && candle.subsurface.thickness==0.05f);
        AIVERSE_TEST_CHECK(candle.subsurface.thicknessTex==3);
        AIVERSE_TEST_CHECK(warnings.empty());
    }
    {
        // Same project material path for every genre. Preserve explicit
        // physical units, lossless seeds, inherited block and ordinary
        // material fallback. No GPU texture/bake work in the adapter.
        const Json lib=Json::parse(R"({"sand":{"normalMap":"content/sand_n.png","aiverseMacro":{"version":1,"mode":"granular","tileMetres":[0.125,0.25],"maxDetail":3,"grain":{"seed":"18446744073709551615"},"appearance":{"strength":0.4}}},"wet":{"base":"sand","roughness":0.25}})");
        render::Material m;unsigned loads=0;
        AppearanceAuthoringService::applyMaterial(m,lib,Json::string("wet"),
            [&](const std::string& path){AIVERSE_TEST_CHECK(path=="content/sand_n.png");++loads;return 2;},warn);
        AIVERSE_TEST_CHECK(m.normalTex==2&&loads==1&&m.macro.mode==render::macro::MaterialMode::Granular);
        AIVERSE_TEST_CHECK(m.macro.grain.seed==UINT64_MAX&&m.macro.tileMetresU==.125f&&m.macro.appearance.strength==.4f);
        AIVERSE_TEST_CHECK(m.macroDerivedHeightTex==-1&&warnings.empty());
        auto loadHeight=[&](const std::string& path){AIVERSE_TEST_CHECK(path=="content/sand_h.png");++loads;return 3;};
        const auto height=Json::parse(R"({"version":1,"mode":"normalHeight","tileMetres":[1,1],"heightTexture":"content/sand_h.png"})");
        std::string error;
        AIVERSE_TEST_CHECK(render::macro::applyLibraryMacroProfile(m,height,loadHeight,&error));
        AIVERSE_TEST_CHECK(m.macro.heightTex==3&&loads==2);
        auto bad=height;bad.set("heightTexture",Json::string("../invalid.png"));
        AIVERSE_TEST_CHECK(!render::macro::applyLibraryMacroProfile(m,bad,loadHeight,&error));
        AIVERSE_TEST_CHECK(m.macro.heightTex==3&&loads==2&&!error.empty());
        const auto off=Json::parse(R"({"version":1,"mode":"off"})");
        AIVERSE_TEST_CHECK(render::macro::applyLibraryMacroProfile(m,off,loadHeight,&error));
        AIVERSE_TEST_CHECK(m.macro.mode==render::macro::MaterialMode::Off&&m.macro.heightTex==-1&&loads==2);
        auto malformed=off;malformed.set("appearance",Json::parse(R"({"maxOctaves":25})"));
        render::macro::MaterialProfile p;
        AIVERSE_TEST_CHECK(!render::macro::validateLibraryMacroProfile(malformed,p,&error));
        AIVERSE_TEST_CHECK(!render::macro::validateLibraryMacroProfile(Json::parse(R"({"version":2,"mode":"off"})"),p,&error));
    }
    {
        const auto lib=Json::parse(R"({"sand":{"normalMap":"textures/n.png","aiverseMacro":{"version":1,"mode":"granular","tileMetres":[0.2,0.3],"grain":{"seed":"18446744073709551615"},"appearance":{"strength":0.45}}},"wet":{"base":"sand","roughness":0.25},"off":{"base":"wet","aiverseMacro":{"version":1,"mode":"off"}}})");
        render::Material mt;
        auto load=[](const std::string& path){return path=="textures/n.png"?7:path=="textures/h.png"?8:-1;};
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::string("wet"),load,warn);
        AIVERSE_TEST_CHECK(mt.normalTex==7&&mt.roughness==.25f&&mt.macro.mode==render::macro::MaterialMode::Granular);
        AIVERSE_TEST_CHECK(mt.macro.grain.seed==UINT64_MAX&&mt.macro.appearance.strength==.45f);
        mt.macroDerivedHeightTex=12;
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::parse(R"({"roughness":0.4})"),load,warn);
        AIVERSE_TEST_CHECK(mt.macroDerivedHeightTex==12);
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::string("wet"),load,warn);
        AIVERSE_TEST_CHECK(mt.macroDerivedHeightTex==12);
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::parse(R"({"aiverseMacro":{"version":1,"mode":"normalHeight","tileMetres":[0.2,0.3],"heightTexture":"textures/h.png"}})"),load,warn);
        AIVERSE_TEST_CHECK(mt.macro.heightTex==8&&mt.macroDerivedHeightTex==-1);
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::string("off"),load,warn);
        AIVERSE_TEST_CHECK(mt.macro.mode==render::macro::MaterialMode::Off&&mt.macro.heightTex==-1);
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::string("wet"),load,warn);
        const auto warningCount=warnings.size();
        AppearanceAuthoringService::applyMaterial(mt,lib,Json::parse(R"({"aiverseMacro":{"version":9,"mode":"granular"}})"),load,warn);
        AIVERSE_TEST_CHECK(mt.macro.mode==render::macro::MaterialMode::Off&&warnings.size()==warningCount+1);
        warnings.clear();
    }
    const auto missing=AppearanceAuthoringService::resolveMaterial(
        library,Json::string("not_found"),warn);
    AIVERSE_TEST_CHECK(missing.isObject());
    AIVERSE_TEST_CHECK(!warnings.empty());

    // A file override clears only its channel, even at the same index.
    // The original immutable appearance remains pinned.
    render::Material generated;
    auto colorPin=std::make_shared<const render::ProceduralImagePin>();
    auto normalPin=std::make_shared<const render::ProceduralImagePin>();
    generated.baseTex=7;generated.normalTex=8;
    generated.proceduralGraphPins=render::withGraphMaterialPin({},0,colorPin);
    generated.proceduralGraphPins=render::withGraphMaterialPin(generated.proceduralGraphPins,1,normalPin);
    auto previous=generated;
    AppearanceAuthoringService::applyMaterial(generated,library,Json::parse(R"({"roughness":0.4})"));
    AIVERSE_TEST_CHECK(generated.proceduralGraphPins==previous.proceduralGraphPins);
    AppearanceAuthoringService::applyMaterial(generated,library,Json::parse(R"({"texture":"file.png"})"),
        [](const std::string&){return 7;});
    AIVERSE_TEST_CHECK(generated.baseTex==7&&!(*generated.proceduralGraphPins)[0]);
    AIVERSE_TEST_CHECK((*generated.proceduralGraphPins)[1]==normalPin);
    AIVERSE_TEST_CHECK((*previous.proceduralGraphPins)[0]==colorPin);
    AppearanceAuthoringService::applyMaterial(generated,library,Json::parse(R"({"normalMap":"missing.png"})"),
        [](const std::string&){return -1;});
    AIVERSE_TEST_CHECK(generated.normalTex==-1&&!generated.proceduralGraphPins);
    previous=render::Material{};
    AIVERSE_TEST_CHECK(render::graphImageUnpinned(colorPin)&&render::graphImageUnpinned(normalPin));

    render::Model model;
    bool failed=false;
    try {
        AppearanceAuthoringService::compileGraph(model,
            Json::string("graphs/missing.json"),
            [](const std::string&,std::string&) {return false;});
    }catch(const std::runtime_error&) {failed=true;}
    AIVERSE_TEST_CHECK(failed);
}

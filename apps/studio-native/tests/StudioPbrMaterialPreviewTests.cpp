#include "apps/studio-native/StudioPbrMaterialPreview.h"
#include "apps/studio-native/StudioMacroMaterialPatch.h"
#include "apps/studio-native/StudioMacroMaterialPreview.h"
#include "tests/AlwaysCheck.h"
#include <cmath>
#include <iostream>
#include "apps/editor/core/MaterialOps.h"
#include "apps/editor/core/Workspace.h"
#include <filesystem>
#include <chrono>
#include <limits>
using namespace aiverse;
using namespace aiverse::studio;
int main() {
    auto material=studioPbrPreviewMaterial(Json::parse(R"({
        "color":[0.25,0.5,0.9,0.8],"metallic":0.95,"roughness":0.15,
        "emissive":[1,0.1,0.0],"emissiveStrength":2.5,"alpha":"blend",
        "doubleSided":true,"castShadow":false,"shadowDiffusion":0.125,
        "thinTransmission":0.35,"sssStrength":0.6,"sssScale":0.4,"sssThickness":0.06,"sssColor":[1,0.4,0.2]
    })"),"BlueSteel");
    AIVERSE_TEST_CHECK(material.name=="BlueSteel");
    AIVERSE_TEST_CHECK(material.shadowDiffusion==.125f);
    AIVERSE_TEST_CHECK(material.thinTransmission==.35f);
    AIVERSE_TEST_CHECK(material.sssStrength==.6f && material.sssScale==.4f);
    AIVERSE_TEST_CHECK(material.sssThickness==.06f);
    AIVERSE_TEST_CHECK(material.sssColor.z==.2f);
    AIVERSE_TEST_CHECK(material.metallic>.9f && material.roughness<.2f);
    AIVERSE_TEST_CHECK(material.baseColor.x==.25f && material.baseColor.w==.8f);
    AIVERSE_TEST_CHECK(material.emissiveStrength==2.5f);
    AIVERSE_TEST_CHECK(material.alpha==render::AlphaMode::Blend && material.transparent);
    AIVERSE_TEST_CHECK(material.doubleSided && !material.castShadow);
    material=studioPbrPreviewMaterial(Json::parse(R"({
      "metallic":500,"roughness":-2,"emissiveStrength":9999,"alpha":"mask","cutoff":0.34
    })"),"Clamped");
    AIVERSE_TEST_CHECK(material.metallic==1 && material.roughness>=.04f);
    AIVERSE_TEST_CHECK(material.emissiveStrength==100);
    AIVERSE_TEST_CHECK(material.alpha==render::AlphaMode::Mask);
    AIVERSE_TEST_CHECK(std::abs(material.alphaCutoff-.34f)<.001f);
    material=studioPbrPreviewMaterial(Json::object(),"Default");
    AIVERSE_TEST_CHECK(material.shading==render::ShadingModel::Pbr);
    AIVERSE_TEST_CHECK(material.shadowDiffusion==0);
    AIVERSE_TEST_CHECK(material.sssStrength==0);
    AIVERSE_TEST_CHECK(material.sssThickness==0);
    AIVERSE_TEST_CHECK(material.thinTransmission==0);
    AIVERSE_TEST_CHECK(material.vertexColors==false);
    AIVERSE_TEST_CHECK(material.roughness>=0 && material.roughness<=1);
    AIVERSE_TEST_CHECK(editor::checkMaterial(Json::parse(R"({"shadowDiffusion":0.125})")).empty());
    AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"shadowDiffusion":-0.1})")).empty());
    AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"shadowDiffusion":1.1})")).empty());
    AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"shadowDiffusion":"soft"})")).empty());
    AIVERSE_TEST_CHECK(editor::checkMaterial(Json::parse(R"({"sssStrength":0.6,"sssScale":0.4,"sssThickness":0.06,"sssColor":[1,0.4,0.2]})")).empty());
    AIVERSE_TEST_CHECK(editor::checkMaterial(Json::parse(R"({"thinTransmission":0.35,"sssStrength":0.6,"sssScale":0.4,"sssColor":[1,0.4,0.2]})")).empty());
    AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"sssColor":"red"})")).empty());
    AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"thinTransmission":1.1})")).empty());
    const auto folder=std::filesystem::temp_directory_path()/("aiverse_diffusion_material_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::filesystem::create_directories(folder);
    {
        editor::Workspace workspace;
        workspace.project.dir=folder.string();
        editor::saveMaterialLibrary(workspace,Json::parse(R"({"fabric":{"shadowDiffusion":0.125,"roughness":0.9,"thinTransmission":0.35,"sssStrength":0.6,"sssScale":0.4,"sssThickness":0.06,"sssColor":[1,0.4,0.2]}})"),"test SSS save");
        const auto reloaded=editor::loadMaterialLibrary(workspace);
        AIVERSE_TEST_CHECK(reloaded["fabric"]["shadowDiffusion"].toDouble()==.125);
        AIVERSE_TEST_CHECK(studioPbrPreviewMaterial(reloaded["fabric"],"fabric").shadowDiffusion==.125f);
        AIVERSE_TEST_CHECK(reloaded["fabric"]["sssStrength"].toDouble()==.6);
        AIVERSE_TEST_CHECK(reloaded["fabric"]["sssThickness"].toDouble()==.06);
        AIVERSE_TEST_CHECK(studioPbrPreviewMaterial(reloaded["fabric"],"fabric").thinTransmission==.35f);
        AIVERSE_TEST_CHECK(studioPbrPreviewMaterial(reloaded["fabric"],"fabric").sssColor.y==.4f);
    }
    {
        const auto patch=Json::parse(R"({"mode":"granular","tileMetres":"0.2,0.4","grain.seed":"18446744073709551615","grain.cellMetres":0.001,"grain.minDiameter":0.0001,"grain.maxDiameter":0.0012,"appearance.minScaleMetres":0.000000000001,"appearance.strength":0.7})");
        unsigned loads=0;
        const auto resolver=[&](const Json& value){
            ++loads;
            if(value.str()!="fixture-guid")throw std::runtime_error("invalid GUID");
            return Json::string("content/textures/height.png");
        };
        auto profile=mergeStudioMacroPatch(Json{},patch,resolver);
        AIVERSE_TEST_CHECK(!loads&&profile["grain"].getStr("seed")=="18446744073709551615");
        AIVERSE_TEST_CHECK(profile["tileMetres"][size_t(0)].toDouble()==.2);
        Json material=Json::object();material.set("normalMap",Json::string("content/textures/normal.png"));material.set("aiverseMacro",profile);
        AIVERSE_TEST_CHECK(editor::checkMaterial(material).empty());
        auto bad=[&](const char* json){
            bool rejected=false;try{(void)mergeStudioMacroPatch(profile,Json::parse(json),resolver);}
            catch(const std::runtime_error&){rejected=true;}return rejected;
        };
        AIVERSE_TEST_CHECK(bad(R"({"grain.seed":"18446744073709551616"})"));
        AIVERSE_TEST_CHECK(bad(R"({"grain.maxDiameter":0.003})"));
        AIVERSE_TEST_CHECK(bad(R"({"appearance.maxOctaves":2.5})"));
        AIVERSE_TEST_CHECK(bad(R"({"tileMetres":"0,1"})"));
        AIVERSE_TEST_CHECK(bad(R"({"version":2})"));
        AIVERSE_TEST_CHECK(bad(R"({"mode":"normalHeight"})"));
        AIVERSE_TEST_CHECK(bad(R"({"mode":"normalHeight","heightTexture":"../../secret.png"})"));
        auto height=mergeStudioMacroPatch(profile,Json::parse(R"({"mode":"normalHeight","heightTexture":"fixture-guid"})"),resolver);
        AIVERSE_TEST_CHECK(height.getStr("heightTexture")=="content/textures/height.png");
        auto off=mergeStudioMacroPatch(height,Json::parse(R"({"mode":"off"})"),resolver);
        AIVERSE_TEST_CHECK(off.has("heightTexture"));
        auto normal=mergeStudioMacroPatch(off,Json::parse(R"({"mode":"normal"})"),resolver);
        AIVERSE_TEST_CHECK(!normal.has("heightTexture")&&normal["grain"]==profile["grain"]);
        auto raw=Json::parse(R"({"sand":{"aiverseMacro":{"version":1,"mode":"off","grain":{"seed":18446744073709551615}}}})");
        const auto browser=studioMacroLibraryForBrowser(raw);
        AIVERSE_TEST_CHECK(raw["sand"]["aiverseMacro"]["grain"]["seed"].isNumber());
        AIVERSE_TEST_CHECK(browser["sand"]["aiverseMacro"]["grain"].getStr("seed")=="18446744073709551615");
        editor::Workspace workspace;workspace.project.dir=folder.string();
        Json library=Json::object();library.set("sand",material);
        editor::saveMaterialLibrary(workspace,library,"MACRO fixture");
        const auto saved=editor::loadMaterialLibrary(workspace);
        AIVERSE_TEST_CHECK(saved["sand"]["aiverseMacro"]==profile);
        // Actual CPU metric chart, normal bake and unchanged base geometry.
        render::Model model;model.materials.resize(1);model.vertices.resize(4);
        model.indices={0,1,2,0,2,3};
        model.vertices[0].pos={-.2f,0,-.4f};model.vertices[1].pos={-.2f,0,.4f};
        model.vertices[2].pos={.2f,0,.4f};model.vertices[3].pos={.2f,0,-.4f};
        for(auto& v:model.vertices)v.nrm={0,1,0};
        std::string note;
        prepareStudioMacroPreview(model,material,[&](const std::string& path){
            AIVERSE_TEST_CHECK(path=="content/textures/normal.png");
            render::Image im;im.name=path;im.width=im.height=2;
            im.rgba={128,128,255,255,128,128,255,255,128,128,255,255,128,128,255,255};
            model.images.push_back(std::move(im));return int(model.images.size()-1);
        },note);
        AIVERSE_TEST_CHECK(note.empty()&&model.vertices.size()==4&&model.indices.size()==6);
        AIVERSE_TEST_CHECK(model.materials[0].macroDerivedHeightTex==1&&model.images[1].macroNormalRelief);
        AIVERSE_TEST_CHECK(std::abs(model.vertices[0].uv.x+1.f)<1e-6f&&std::abs(model.vertices[0].uv.y-1.f)<1e-6f);
        AIVERSE_TEST_CHECK(std::abs(model.vertices[2].uv.x-1.f)<1e-6f&&std::abs(model.vertices[2].uv.y+1.f)<1e-6f);
    }
    std::filesystem::remove_all(folder);
    // Universal subsurface block in the preview and in the shared material checks.
    {
        const auto wax=studioPbrPreviewMaterial(Json::parse(R"({"subsurface":{"preset":"wax","thickness":0.2,"thicknessMap":"t.png"}})"),"wax");
        AIVERSE_TEST_CHECK(wax.subsurface.mode==render::SubsurfaceMode::Volume && wax.subsurface.thickness==.2f && wax.subsurface.thicknessTex<0);
        AIVERSE_TEST_CHECK(studioPbrPreviewMaterial(Json::parse(R"({"subsurface":"foliage"})"),"leaf").subsurface.preset=="foliage");
        AIVERSE_TEST_CHECK(editor::checkMaterial(Json::parse(R"({"subsurface":{"preset":"jade","anisotropy":0.3,"thicknessMap":"t.png"}})")).empty());
        AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"subsurface":{"anisotropy":3}})")).empty());
        AIVERSE_TEST_CHECK(!editor::checkMaterial(Json::parse(R"({"subsurface":"velvet"})")).empty());
        const Json catalog=editor::subsurfaceCatalogJson();
        AIVERSE_TEST_CHECK(catalog["presets"].has("lampshade") && catalog["parameters"].size()>=17);
    }
    std::cout<<"Studio PBR material adapter PASS\n";
    return 0;
}

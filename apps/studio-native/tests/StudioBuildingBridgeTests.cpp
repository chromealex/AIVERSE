// Cross-platform native Studio tests for ARCHON buildings (facadeSign, windowLighting,
// roofParapet, pgsExterior, vertical circulation round-trips) and 16-scheme bridges
// (3D preview CPU model + GLB asset export with LOD0..3 and movable/pontoon metadata).
#include "apps/editor/core/Projects.h"
#include "apps/studio-native/StudioBuildingGeneration.h"
#include "apps/studio-native/StudioBuildingRegeneration.h"
#include "apps/studio-native/StudioSession.h"
#include <cmath>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>

using namespace aiverse;
using namespace aiverse::studio;

#define CHECK(x) do{if(!(x))throw std::runtime_error(std::string(__FILE__)+":"+std::to_string(__LINE__)+": " #x);}while(false)

int main(int argc,char** argv){
    namespace fs=std::filesystem;
    if(argc<2)return 2;
    fs::path temp=fs::temp_directory_path()/(
        "aiverse-studio-building-bridge-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    try{
        fs::create_directory(temp);
        temp=fs::canonical(temp);
        const fs::path engine=argv[1];
        auto invalid=[](const auto& fn){
            try{fn();}catch(const std::exception&){return true;}
            return false;
        };

        // 1. Catalog exposes styles + 16 bridge schemes + 5 bridge material systems.
        const auto catalog=studioBuildingCatalog(engine);
        CHECK(catalog["styles"].isArray()&&catalog["styles"].size()>=12);
        CHECK(catalog["bridgeSchemes"].isArray()&&catalog["bridgeSchemes"].size()==16);
        CHECK(catalog["bridgeMaterials"].isArray()&&catalog["bridgeMaterials"].size()==5);

        // 2. Functional ARCHON building with Cyrillic/Latin signage, L-shape, parapet, glass lift, caged ladder.
        const auto pgsReq=Json::parse(R"({
            "setting":"modern","style":"modern","mode":"features","function":"",
            "width":24,"height":8.2,"depth":16,"seed":107,
            "floors":2,"roomsX":3,"roomsZ":2,
            "floorFootprints":[["111","111"],["110","111"]],
            "roofProfile":"flat","roofRise":0,"pgsExterior":true,"roofParapet":true,
            "facadeSign":"ПОЛИЦИЯ","footingDepth":1.5,
            "features":[
                {"kind":"personnel-door","side":"front","floor":0,"position":4,"width":2,"height":2.4,"open":0.5},
                {"kind":"small-gate","side":"front","floor":0,"position":20,"width":3.4,"height":2.8,"open":0.35},
                {"kind":"stairs","stairKind":"switchback","stairMaterial":"rc","position":4,"positionZ":12,"width":2.8,"depth":6,"landingDepth":1.25},
                {"kind":"elevator","shaftKind":"glass","position":12,"positionZ":12,"width":2.2,"depth":2.2},
                {"kind":"ladder","side":"right","position":12,"width":0.52,"safetyCage":true,"roofAccess":true}
            ]
        })");
        auto pgsPreview=studioBuildingPreviewCpuModel(engine,temp,pgsReq);
        CHECK(pgsPreview!=nullptr&&!pgsPreview->meshes.empty());
        const auto pgsOut=studioBuildingGenerate(engine,temp,pgsReq);
        CHECK(!pgsOut.getStr("guid").empty()&&pgsOut["triangles"].integer()>0);
        CHECK(fs::is_regular_file(temp/"content"/pgsOut.getStr("path")));
        const auto pgsRead=studioBuildingReadRecipe(engine,temp,pgsOut.getStr("recipePath"));
        CHECK(pgsRead["request"].getStr("facadeSign")=="ПОЛИЦИЯ");
        CHECK(pgsRead["request"].getBool("pgsExterior"));
        CHECK(pgsRead["request"].getBool("roofParapet"));
        CHECK(pgsRead["request"]["features"][2].getStr("stairKind")=="switchback");
        CHECK(pgsRead["request"]["features"][3].getStr("shaftKind")=="glass");
        CHECK(pgsRead["request"]["features"][4].getBool("safetyCage"));
        CHECK(pgsRead["request"]["features"][4].getBool("roofAccess"));

        // 2b. Octagonal masonry watchtower (cornerChamfers, spiral stone stairs, no facadeSign, no fake frame).
        const auto towerReq=Json::parse(R"({
            "setting":"medieval-fantasy","style":"medieval-fantasy","mode":"features","function":"",
            "width":10,"height":16,"depth":10,"seed":42,
            "floors":4,"roomsX":1,"roomsZ":1,
            "floorFootprints":[["1"],["1"],["1"],["1"]],
            "cornerChamfers":[2.9,2.9,2.9,2.9],
            "roofProfile":"flat","roofRise":0,"interiorProfile":"none",
            "pgsExterior":true,"roofParapet":true,"footingDepth":1.5,
            "features":[
                {"kind":"personnel-door","side":"front","floor":0,"position":5,"width":1.4,"height":2.3,"open":0.5},
                {"kind":"window","side":"front","floor":1,"position":5,"width":1.4,"height":1.4,"sill":0.9},
                {"kind":"stairs","stairKind":"spiral","stairMaterial":"stone","position":5,"positionZ":5,"width":3.4,"depth":3.4},
                {"kind":"ladder","side":"right","position":5,"width":0.52,"safetyCage":true,"roofAccess":true}
            ]
        })");
        const auto towerOut=studioBuildingGenerate(engine,temp,towerReq);
        CHECK(!towerOut.getStr("guid").empty()&&towerOut["triangles"].integer()>0);
        const auto towerRead=studioBuildingReadRecipe(engine,temp,towerOut.getStr("recipePath"));
        CHECK(!towerRead["request"].has("facadeSign")||towerRead["request"].getStr("facadeSign").empty());

        // 3. Preset building with windowLighting + facadeSign round-trip and validation.
        const auto eveningPreset=Json::parse(R"({
            "setting":"modern","style":"modern","mode":"preset","function":"hotel-renaissance",
            "width":28,"height":17,"depth":16,"seed":101,
            "windowLighting":"evening","facadeSign":"RENAISSANCE","footingDepth":1.5
        })");
        const auto eveningOut=studioBuildingGenerate(engine,temp,eveningPreset);
        const auto eveningRead=studioBuildingReadRecipe(engine,temp,eveningOut.getStr("recipePath"));
        CHECK(eveningRead["request"].getStr("windowLighting")=="evening");
        CHECK(eveningRead["request"].getStr("facadeSign")=="RENAISSANCE");
        const auto mallPreset=Json::parse(R"({
            "setting":"modern","style":"modern","mode":"preset","function":"commercial-mall",
            "width":30,"height":12.5,"depth":20,"seed":202,"facadeSign":"ТОРГОВЫЙ ЦЕНТР","footingDepth":1.5
        })");
        const auto mallOut=studioBuildingGenerate(engine,temp,mallPreset);
        CHECK(!mallOut.getStr("guid").empty()&&mallOut["triangles"].integer()>0);
        CHECK(invalid([&]{studioBuildingInspect(engine,Json::parse(R"({"setting":"modern","style":"modern","mode":"preset","function":"hotel-renaissance","width":28,"height":17,"depth":16,"seed":101,"windowLighting":"neon"})"));}));
        CHECK(invalid([&]{studioBuildingInspect(engine,Json::parse(R"({"setting":"modern","style":"modern","mode":"preset","function":"hotel-renaissance","width":28,"height":17,"depth":16,"seed":101,"facadeSign":"012345678901234567890123456789012345678901234567890123456789012345"})"));}));

        // 4. Bridge 3D preview + GLB export (cable-stayed with unified LOD0..3).
        const auto bridgeReq=Json::parse(R"({
            "style":"modern","scheme":"cable-stayed","material":"steel",
            "length":100,"width":12,"deckHeight":10,"waterLevel":2.5,"footingDepth":2.0,
            "spans":3,"sidewalks":true,"streetLamps":true,"seed":42,"generateVisualLods":true
        })");
        auto bridgePreview=studioBridgePreviewCpuModel(engine,temp,bridgeReq);
        CHECK(bridgePreview!=nullptr&&!bridgePreview->meshes.empty());
        const auto bridgeOut=studioBridgeGenerate(engine,temp,bridgeReq);
        CHECK(!bridgeOut.getStr("guid").empty()&&bridgeOut["triangles"].integer()>0);
        CHECK(bridgeOut["piers"].integer()>0&&bridgeOut.getBool("trafficPassable"));
        CHECK(bridgeOut["visualLods"].integer()>0);
        CHECK(fs::is_regular_file(temp/"content"/bridgeOut.getStr("path")));

        // 5. Movable bascule (open 65%) + pontoon + non-overwriting asset export + validation.
        const auto basculeReq=Json::parse(R"({
            "style":"industrial-steel","scheme":"movable-bascule","material":"steel",
            "length":76,"width":12,"deckHeight":8.5,"waterLevel":2.5,"footingDepth":2.0,
            "spans":3,"openFraction":0.65,"sidewalks":true,"streetLamps":true,"seed":77
        })");
        const auto basculeOut=studioBridgeGenerate(engine,temp,basculeReq);
        CHECK(!basculeOut.getStr("guid").empty()&&!basculeOut.getBool("trafficPassable"));
        CHECK(basculeOut["clearNavigationHeight"].toDouble()>0.0);
        const auto basculeOut2=studioBridgeGenerate(engine,temp,basculeReq);
        CHECK(basculeOut2.getStr("path")!=basculeOut.getStr("path"));
        CHECK(basculeOut2.getStr("guid")!=basculeOut.getStr("guid"));

        const auto pontoonReq=Json::parse(R"({
            "style":"industrial-steel","scheme":"pontoon","material":"steel",
            "length":64,"width":8,"deckHeight":4.2,"waterLevel":2.8,"footingDepth":1.5,
            "spans":0,"sidewalks":true,"streetLamps":false,"seed":99
        })");
        const auto pontoonOut=studioBridgeGenerate(engine,temp,pontoonReq);
        CHECK(!pontoonOut.getStr("guid").empty()&&pontoonOut["pontoons"].integer()>0);

        CHECK(invalid([&]{studioBridgeGenerate(engine,temp,Json::parse(R"({"style":"modern","scheme":"nonexistent","material":"steel","length":60,"width":10,"deckHeight":8,"seed":1})"));}));
        CHECK(invalid([&]{studioBridgeGenerate(engine,temp,Json::parse(R"({"style":"../hack","scheme":"beam","material":"steel","length":60,"width":10,"deckHeight":8,"seed":1})"));}));
        CHECK(invalid([&]{studioBridgeGenerate(engine,temp,Json::parse(R"({"style":"modern","scheme":"beam","material":"steel","length":60,"width":10,"deckHeight":8,"seed":1,"detailMode":"strata","generateVisualLods":true})"));}));

        // 8. End-to-end Empty project workflow via StudioSession: create "empty" project,
        // generate a building + bridge, and Place in Scene at map center with nothing selected
        // (both with built-in "prop" and auto-registering "prop" on older projects lacking it).
        {
            const fs::path projectsDir = temp / "empty_projects";
            fs::create_directories(projectsDir);
            std::string createErr;
            const std::string projDir = editor::createProject(engine.string(), "empty", "EmptyArchTest", projectsDir.string(), "", &createErr);
            CHECK(!projDir.empty() && createErr.empty());
            StudioSession session(engine.string());
            session.openProject(projDir);
            auto req = [&](const char* method, const Json& params) {
                Json r = Json::object();
                r.set("id", Json::number(int64_t(1)));
                r.set("method", Json::string(method));
                r.set("params", params);
                return session.dispatch(r);
            };
            CHECK(session.workspace().project.rules.findType("prop") >= 0);
            const Json genB = req("studio.buildingGenerate", Json::parse(R"({
                "setting":"modern","style":"modern","mode":"features","function":"",
                "width":12,"height":7.6,"depth":10,"floors":2,"roomsX":2,"roomsZ":2,"seed":7,
                "roofProfile":"flat","roofRise":0,"roofParapet":true,"pgsExterior":true,"facadeSign":"ШТАБ",
                "features":[{"kind":"small-gate","side":"front","floor":0,"position":6,"width":2.4,"height":2.6}]
            })"));
            if(genB.has("error")) throw std::runtime_error("genB error: "+genB.getStr("error"));
            CHECK(!genB["result"].getStr("path").empty());
            const std::string bAsset = "content/" + genB["result"].getStr("path");
            Json placeB = Json::object();
            placeB.set("asset", Json::string(bAsset));
            placeB.set("center", Json::fromBool(true));
            CHECK(!req("studio.assetPlace", placeB).has("error"));
            const auto& entities = session.workspace().map.data.entities;
            CHECK(!entities.empty() && entities.back().type == "prop" &&
                  entities.back().extra["components"]["StaticModel"].getStr("asset") == bAsset);
            CHECK(std::abs(entities.back().x - double(session.workspace().map.data.w) * 0.5) <= 1.0 &&
                  std::abs(entities.back().z - double(session.workspace().map.data.h) * 0.5) <= 1.0);

            const Json genBr = req("studio.bridgeGenerate", Json::parse(R"({
                "style":"modern","scheme":"arch-under","material":"steel",
                "length":48,"width":10,"deckHeight":8,"waterLevel":0,"spans":2,"seed":3
            })"));
            if(genBr.has("error")) throw std::runtime_error("genBr error: "+genBr.getStr("error"));
            CHECK(!genBr["result"].getStr("path").empty());
            const std::string brAsset = "content/" + genBr["result"].getStr("path");

            // Simulate an older project with no "prop" type in rules.json and nothing selected:
            CHECK(!req("studio.select", Json::parse(R"({"id":null})")).has("error"));
            CHECK(!req("studio.rulesSet", Json::parse(R"({"path":"types.prop","value":null})")).has("error"));
            CHECK(session.workspace().project.rules.findType("prop") < 0);
            Json placeBr = Json::object();
            placeBr.set("asset", Json::string(brAsset));
            placeBr.set("center", Json::fromBool(true));
            CHECK(!req("studio.assetPlace", placeBr).has("error"));
            CHECK(session.workspace().project.rules.findType("prop") >= 0);
            CHECK(entities.back().type == "prop" &&
                  entities.back().extra["components"]["StaticModel"].getStr("asset") == brAsset);
        }

        fs::remove_all(temp);
        std::puts("studio building bridge PASS");
        return 0;
    }catch(const std::exception& e){
        std::fprintf(stderr,"studio building bridge FAILED: %s\n",e.what());
        std::error_code ec;fs::remove_all(temp,ec);
        return 1;
    }
}

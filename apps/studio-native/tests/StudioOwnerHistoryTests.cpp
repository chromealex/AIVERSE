#include "apps/editor/core/ProjectHistory.h"
#include "apps/studio-native/StudioAgentHistoryPolicy.h"
#include "apps/studio-native/StudioHistoryCoordinator.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace nemi::editor;
int main(){
    ProjectHistory a,b;
    NEMI_TEST_CHECK(a.versionToken()!=b.versionToken());
    std::cout<<"PASS distinct owner epochs\n";
    a.record({{"f.json","a","b"}},"first");
    const auto id=a.next(false).id;
    NEMI_TEST_CHECK(id==a.versionToken());
    a.advance(false);NEMI_TEST_CHECK(a.canRedo()&&a.next(true).id==id);
    a.advance(true);NEMI_TEST_CHECK(a.next(false).id==id);
    std::cout<<"PASS stable step IDs across undo/redo\n";
    a.advance(false);const auto version=a.version();a.record({{"f.json","a","a"}},"no-op");
    NEMI_TEST_CHECK(a.canRedo()&&a.version()==version);
    a.record({{"f.json","a","c"}},"branch");NEMI_TEST_CHECK(!a.canRedo()&&a.next(false).id!=id);
    std::cout<<"PASS no-op and redo branch fencing\n";
    for(size_t i=0;i<100;++i)a.record({{"f.json","a","b"}},"edit");
    NEMI_TEST_CHECK(a.steps().size()==64&&a.position()==64);
    std::cout<<"PASS bounded eviction\n";
    ProjectHistory::MovePlan m;m.quarantine=true;m.created=true;
    m.files.push_back({"asset","trash","","digest",false});
    a.recordMove(std::move(m),"import");
    NEMI_TEST_CHECK(a.next(false).move->created&&a.next(false).id==a.versionToken());
    std::cout<<"PASS typed move recording\n";
    a.record({{"f.json",std::string(ProjectHistory::MaxBytes,'x'),"b"}},"oversize");
    NEMI_TEST_CHECK(a.steps().empty()&&a.bytes()==0);
    std::cout<<"PASS oversized history barrier\n";
    {
        std::string label;for(int i=0;i<200;++i)label+="\xD1\x8F"; // Cyrillic letter, 2 bytes
        ProjectHistory c;c.record({{"f.json","a","b"}},"x"+label);ProjectHistory::MovePlan move;move.files.push_back({"a","b","","digest",false});c.recordMove(std::move(move),label);
        NEMI_TEST_CHECK(c.steps().size()==2&&c.steps()[0].label=="x"+label.substr(0,254));
        NEMI_TEST_CHECK(c.steps()[1].label==label.substr(0,256));
    }
    std::cout<<"PASS labels cut at whole UTF-8 characters\n";
    using nemi::studio::studioAgentHistoryPolicy;
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("fake_get"))=="unverified");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("heightmap_export"))=="unverified");
    for(const auto* op:{"world_entity","world_entities","world_regions_status","rules_get"})
        NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy(op))=="read");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("studio_asset_move_commit"))=="assets");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("studio_owner_history"))=="read");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("studio_asset_history_reset_review"))=="read");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("studio_save_documents"))=="unverified");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("studio_owner_history_step"))=="unverified");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("planet_forest_get"))=="read");
    // Tools ported from the removed ImGui editor: reads, Game window runtime input and view-only previews.
    for(const auto* op:{"play_units","region_ownership_diagnostics","device_list","shader_graph_preview_status",
                        "graph_live_owner_snapshot","graph_live_owner_watch","graph_live_owner_profile","graph_gpu_owner_profile"})
        NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy(op))=="read");
    NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy("play_command"))=="runtime");
    for(const auto* op:{"device_set","view_lighting","fx_preview","material_preview","shader_graph_preview","animation_assets_open"})
        NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy(op))=="view");
    for(const auto* op:{"planet_forest_set","planet_forest_plant","planet_forest_move","planet_forest_remove"})
        NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy(op))=="map");
    for(const auto* op:{"view_ground","view_pick","studio_planet_forest_live","studio_planet_scene_get"})
        NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy(op))=="read"&&nemi::studio::studioSceneViewAgentOperation(op));
    for(const auto* op:{"view_gizmos","view_focus","studio_planet_scene_body_set","studio_planet_scene_camera_set"})
        NEMI_TEST_CHECK(std::string(studioAgentHistoryPolicy(op))=="view"&&nemi::studio::studioSceneViewAgentOperation(op));
    NEMI_TEST_CHECK(!nemi::studio::studioSceneViewAgentOperation("studio.planetForestSet"));
    std::cout<<"PASS explicit agent policy\n";
    using namespace nemi::studio;
    using nemi::Json;
    auto asked=Json::parse(R"({"project":"p","map":"m","safe":true,"tracked":true,"assetSteps":{},"owners":{
        "map":{"ids":["user","m1","m2"],"position":3,"version":"a"},"project":{"ids":["p1"],"position":1,"version":"b"},
        "assets":{"ids":["a1"],"position":1,"version":"c"}}})");
    Json changes=Json::array();
    for(const auto& [scope,id]:{std::pair{"map","m1"},{"project","p1"},{"assets","a1"},{"map","m2"}}){
        Json c=Json::parse(R"({"op":"x","ok":true,"sourceProject":"p","sourceMap":"m"})");
        c.set("scope",Json::string(scope));c.set("historyId",Json::string(id));changes.push(std::move(c));
    }
    asked.set("changes",std::move(changes));
    const auto batch=[&](size_t redo){return nemi::fledge::editorStep("agent_session","batch",asked)["result"][redo];};
    const auto undo=batch(0);
    NEMI_TEST_CHECK(undo["steps"].size()==4&&undo["steps"][size_t(0)].getStr("historyId")=="m2"&&undo["steps"][size_t(3)].getStr("historyId")=="m1");
    NEMI_TEST_CHECK(!batch(1).getBool("available"));
    auto& now=asked.member("owners");
    for(const auto& [owner,position]:{std::pair{"map",1},{"project",0},{"assets",0}})now.member(owner).set("position",Json::number(int64_t(position)));
    const auto redo=batch(1);
    NEMI_TEST_CHECK(redo["steps"][size_t(0)].getStr("historyId")=="m1"&&redo["steps"][size_t(3)].getStr("historyId")=="m2");
    now.member("map").set("ids",Json::parse(R"(["user","m1","manual","m2"])"));
    NEMI_TEST_CHECK(batch(1).getStr("reason")=="History contains intervening or evicted edits in map");
    std::cout<<"PASS cross-owner batch boundaries and intervening edit refusal\n";
    namespace fs=std::filesystem;
    const auto root=fs::temp_directory_path()/("studio-batch-chain-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directory(root);
    const auto file=root/"data.json";
    std::ofstream(file)<<"a";
    HistoryFileBatch files;files.append({{file,"a","b"}});files.append({{file,"b","c"}});
    const auto plan=files.plan();
    NEMI_TEST_CHECK(plan.size()==1&&plan[0].before=="a"&&plan[0].after=="c");
    bool rejected=false;
    try{files.append({{file,"wrong","d"}});}catch(const std::runtime_error&){rejected=true;}
    NEMI_TEST_CHECK(rejected);
    std::ofstream(file)<<"external";
    rejected=false;
    try{(void)files.plan();}catch(const std::runtime_error&){rejected=true;}
    NEMI_TEST_CHECK(rejected);
    fs::remove_all(root);
    std::cout<<"PASS merged file chain and external conflict refusal\n";
}

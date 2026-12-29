#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/core/SceneScreenshotOptions.h"
#include "engine/data/Json.h"
#include "engine/pack/ProtectedKey.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <random>
#include <map>
#include <set>
#include <optional>
#include <functional>
#include <algorithm>
using namespace nemi;
namespace base{struct Hist;}namespace nemi::editor{using ProjectHistory=base::Hist;}
namespace base{
inline Json str(const std::string& s){return Json::string(s);} inline Json num(int64_t v){return Json::number(v);}
inline std::string shellQuote(const std::string& s) {std::string o="'";for(char c:s){if(c=='\'')o+="'\\''";else o+=c;}return o+"'";}
inline std::string clipText(const std::string& s,size_t n){return s.size()<=n?s:s.substr(0,n)+"…";}
struct Pres{bool reversiblePresence=false;};
struct Step{std::string id;std::optional<int> move;std::vector<Pres> files;};
struct Hist{std::vector<Step> s;size_t p=0;uint64_t v=1;const auto& steps()const{return s;}size_t position()const{return p;}uint64_t version()const{return v;}void reset(){}};
struct Ent{std::string type;int owner;float x,z;};
struct Map{std::string path="m";std::vector<uint64_t> u,r;uint64_t mark=5;bool dirty=false;struct{std::vector<Ent> entities;}data;size_t undoDepth()const{return u.size();}size_t redoDepth()const{return r.size();}uint64_t undoId(size_t i)const{return u[i];}uint64_t redoId(size_t i)const{return r[i];}uint64_t historyMark()const{return mark;}bool canUndo()const{return !u.empty();}bool canRedo()const{return !r.empty();}};
struct Op{std::string name;bool guiOnly=false,studioLinkOnly=false;};struct Act{bool error;std::string source,text;};
struct Ws{struct{std::string dir="p";bool rulesDirty=false,manifestDirty=false,historyRequiresReload=false;Hist documentHistory;std::string historyVersion()const{return "ph";}Json historyStatus()const{return {};}}project;Map map;std::string engineDir="/e n";std::vector<Act> activity;std::vector<Op> o{{"map_set"},{"x"}};const auto& ops()const{return o;}Json call(const std::string& n,const Json& a,const char*){Json j=Json::object();j.set(n,a);return j;}};
struct Run{bool r=false;bool running()const{return r;}};
struct Asset{std::string guid,path,importer="t";bool directory=false;Json settings;};
struct StudioAssetCatalog{StudioAssetCatalog(const std::string&){}void rebuild(bool=true){}std::vector<Asset> all()const{return {{"g1","a.png"},{"g2","b/c.png"},{"g3","d"}};}std::optional<Asset> byGuid(const std::string& g)const{for(const auto& a:all())if(a.guid==g)return a;return {};}};
inline bool studioValidGuid(const std::string& g){return g.size()==2;}
struct StudioTransferPlan{std::string t="tk";std::string token()const{return t;}Json describe()const{return Json::parse("{\"items\":[1,2]}");}};
inline Json studioRecoveryStorage(const std::string&){return str("storage");}inline Json studioReviewAssetHistoryReset(const std::string&){return Json::object();}
struct Stub{Ws ws_;Hist assetHistory_;Run agentRun_;bool stroking_=false,agentBatchFenced_=false,agentHistoryUnsafe_=false;std::string agentBatchOwnerVersion_="bo",agentHistoryProject_="p",agentHistoryMap_="m",agentSession_,mcpTool_="/t'ool \"x\"",sent;Json agentChanges_=Json::array();
 std::optional<StudioTransferPlan> agentAssetTransfer_,pendingAssetTransfer_;std::string agentAssetTransferVersion_="av";std::map<std::string,std::string> agentAssetTransferGuids_;uint64_t graphDocumentEpoch_=0;
 struct{void annotate(const std::string&,const Json&,Json&){}}spectraReport_;struct Server{Stub& s;int port()const{return 77;}void send(int,const std::string& t){s.sent=t;}}agentServer_{*this};struct{int client=1;}m;Json id=num(1);std::vector<std::string> log;
 std::string batchOwnerVersion()const{return "bo";}std::string historyVersion()const{return "hv";}std::string assetHistoryVersion()const{return "av";}void syncHistoryLabels(){}void resetHierarchyFlags(){}Json historyJson()const{return Json::object();}Json assetHistoryJson()const{return Json::object();}
 Json dispatch(const Json& r){log.push_back(r.dump(-1));Json j=Json::object();j.set("result",Json::parse("{\"files\":[]}"));return j;}Json dispatchImpl(const Json& r){return dispatch(r);}
 std::vector<std::string> sel;std::vector<std::string> selectedObjectIds()const{return sel;}int indexFor(const std::string& s)const{return std::atoi(s.c_str());}
 static Json reply(const Json& id,Json result){Json r=Json::object();r.set("id",id);r.set("result",std::move(result));return r;}static Json error(const std::string& w){Json e=Json::object();e.set("error",str(w));return e;}
};
}
namespace was{using namespace base;
inline bool studioSceneViewAgentOperation(const std::string& op){
    return op=="view_gizmos"||op=="view_ground"||op=="view_pick"||op=="view_focus"||op=="studio_planet_forest_live"||op=="studio_planet_scene_get"||op=="studio_planet_scene_body_set"||op=="studio_planet_scene_camera_set";
}
inline const char* studioAgentHistoryPolicy(const std::string& op){
    static const std::set<std::string> reads={
        "mechanic_list","mechanic_get",
        "transmute_get","world_entity","world_entities","world_regions_status",
        "geometry_stats","editor_windows","editor_ui_state","play_status","studio_runtime_entities","studio_runtime_inspect","studio_runtime_regions","studio_runtime_ai_dataset","studio_play_review_preview","studio_device_telemetry",
        "animation_editor","overlay_preview","overlay_plan_preview","overlay_placement_preview",
        "lightbake_status","lightbake_get","mcp_registry","simulation_budget_plan","game_info","rules_get","rules_list",
        "region_list","map_list","map_info","map_ascii","map_get","map_validate","entity_list","planet_forest_get",
        "view_ground","view_pick","studio_planet_forest_live","studio_planet_scene_get",
        "project_history_status","build_status","studio_asset_history","studio_asset_catalog",
        "studio_history_capabilities","studio_asset_move_preview",
        "studio_asset_dependencies","studio_asset_recovery_storage","studio_asset_trash_list",
        "studio_asset_trash_restore_review","studio_asset_trash_cleanup_review",
        "studio_agent_history_list","studio_agent_batch_preview",
        "studio_owner_history","studio_asset_history_reset_review",
        "ai_graph_list","ai_graph_get","ai_graph_catalog","ai_graph_validate","ai_graph_history_status","ai_policy_train","ai_model_list","ai_model_get","ai_model_validate","strategic_campaign_state","strategic_state",
        // Tools the removed ImGui editor served (read-only)
        "play_units","region_ownership_diagnostics","device_list","shader_graph_preview_status",
        "graph_live_owner_snapshot","graph_live_owner_watch","graph_live_owner_profile","graph_gpu_owner_profile"
    };
    static const std::set<std::string> map={
        "mechanic_set",
        "transmute_set","map_set","map_area","map_heightfield","map_resize","map_mirror","terrain_paint","terrain_level",
        "field_paint","region_name","region_paint","entity_place","entity_update","entity_delete",
        "road_toggle","player_set","player_remove","planet_forest_set","planet_forest_plant","planet_forest_move","planet_forest_remove"
    };
    static const std::set<std::string> project={"rules_set","rules_merge","rules_delete","set_manifest","web_graphics","gpu_preference"};
    static const std::set<std::string> assets={"studio_asset_meta_patch","studio_asset_folder_create","studio_asset_move_commit","studio_asset_delete","ai_graph_set","ai_model_set"};
    if(op=="studio_preview_session")return "view";
    if(op=="studio_play_review_apply")return "map";
    if(op=="play_command")return "runtime";   // like player input in the Game window match; no document change
    if(op=="device_set"||op=="view_lighting"||op=="fx_preview"||op=="material_preview"||op=="shader_graph_preview"||op=="animation_assets_open")return "view";
    if(op=="play_start"||op=="play_stop"||op=="studio_runtime_edit"||op=="studio_runtime_profile"||op=="studio_compute_profile"||op=="physis_nature_preview")return "runtime";
    if(reads.count(op))return "read";
    if(op=="editor_select" || op=="editor_theme" || op=="editor_window" || op=="editor_ui" || op=="view_wind" || op=="view_postfx" || studioSceneViewAgentOperation(op))return "view";
    if(map.count(op))return "map";
    if(project.count(op))return "project";
    if(assets.count(op))return "assets";
    return "unverified";
}
struct HistoryBatchStep {std::string scope,id;};
struct HistoryBatchOwner {std::vector<std::string> ids;size_t position=0;};
inline std::vector<HistoryBatchStep> planHistoryBatch(const std::vector<HistoryBatchStep>& chronological,
    const std::map<std::string,HistoryBatchOwner>& owners,bool redo){
    if(chronological.empty()||chronological.size()>64)throw std::runtime_error("Select 1–64 tracked agent history steps");
    auto cursors=owners;auto ordered=chronological;
    if(!redo)std::reverse(ordered.begin(),ordered.end());
    std::set<std::pair<std::string,std::string>> unique;
    for(const auto& step:ordered){
        auto it=cursors.find(step.scope);
        if(it==cursors.end()||step.id.empty()||!unique.emplace(step.scope,step.id).second)
            throw std::runtime_error("Untracked or duplicate history step");
        auto& owner=it->second;
        if(owner.position>owner.ids.size()||(redo?owner.position==owner.ids.size():owner.position==0))
            throw std::runtime_error("History boundary unavailable");
        const auto index=redo?owner.position:owner.position-1;
        if(owner.ids[index]!=step.id)throw std::runtime_error("History contains intervening or evicted edits in "+step.scope);
        if(redo)++owner.position;else --owner.position;
    }
    return ordered;
}
struct StudioSession:Stub{Json agentBatchPreview(bool)const;Json agentBatchPreviews()const;Json agentHistoryLink(Json)const;Json agentHistoryFacts(Json)const;Json agentHistoryLinks(Json)const;Json agentLinkedCall(const std::string&,const Json&);Json shot(const Json&);Json start(const std::string&,bool,const std::string&,const std::filesystem::path&);Json after(const std::string&,const Json&,const Json&,bool,bool,bool,std::vector<std::pair<std::string,std::string>>,uint64_t,uint64_t,uint64_t);};
Json StudioSession::agentLinkedCall(const std::string& name,const Json& args){
    try{
        if(name=="studio_history_capabilities"){
            Json out=Json::object(),rows=Json::array();
            for(const auto& op:ws_.ops()){
                Json row=Json::object();row.set("name",str(op.name));row.set("policy",str(studioAgentHistoryPolicy(op.name)));
                row.set("guiOnly",Json::fromBool(op.guiOnly));
                row.set("studioLinkOnly",Json::fromBool(op.studioLinkOnly));rows.push(std::move(row));
            }
            out.set("operations",std::move(rows));out.set("bulkUndo",str("map-only"));
            out.set("coordinatedBatch",str("map-project-assets-validated-relocation-chains"));
            out.set("atomicSave",Json::fromBool(true));out.set("assetCursorJournal",num(6));out.set("modelFolder",Json::fromBool(true));
            out.set("mapCheckpointVersion",num(2));out.set("nativeOnlyRecoveryReset",Json::fromBool(true));
            out.set("nativeOnlyPermanentPurge",Json::fromBool(true));return out;
        }
        if(name=="studio_owner_history"||name=="studio_owner_history_step"||
           name=="studio_save_documents"||name=="studio_asset_history_reset_review"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            if(name=="studio_owner_history"){
                syncHistoryLabels();
                Json out=Json::object();
                out.set("project",str(ws_.project.dir));out.set("mapPath",str(ws_.map.path));
                out.set("ownerVersion",str(batchOwnerVersion()));
                auto map=historyJson();
                map.set("canUndo",Json::fromBool(ws_.map.canUndo()&&!stroking_));
                map.set("canRedo",Json::fromBool(ws_.map.canRedo()&&!stroking_));
                out.set("map",std::move(map));out.set("projectHistory",ws_.project.historyStatus());
                out.set("assets",assetHistoryJson());
                out.set("mapDirty",Json::fromBool(ws_.map.dirty));
                out.set("rulesDirty",Json::fromBool(ws_.project.rulesDirty));
                out.set("manifestDirty",Json::fromBool(ws_.project.manifestDirty));
                out.set("saveAvailable",Json::fromBool(!ws_.map.path.empty()&&!stroking_));
                out.set("hostedAgentRunning",Json::fromBool(agentRun_.running()));
                return out;
            }
            if(name=="studio_asset_history_reset_review"){
                auto out=studioReviewAssetHistoryReset(ws_.project.dir);
                out.set("version",str(assetHistoryVersion()));out.set("applyNativeOnly",Json::fromBool(true));return out;
            }
            if(!args.getBool("confirmed")||stroking_)throw std::runtime_error("Confirm the operation outside an active Scene stroke");
            Json request=Json::object();request.set("id",num(1));request.set("params",args);
            if(name=="studio_save_documents"){
                if(ws_.map.path.empty()||args.getStr("expectedMap")!=ws_.map.path||
                   args.getStr("expectedOwnerVersion")!=batchOwnerVersion())
                    throw std::runtime_error("Linked map or owner version changed; refresh owner history");
                request.set("method",str("studio.save"));
            }else{
                if(agentRun_.running())throw std::runtime_error("Stop the hosted agent before history navigation");
                const auto scope=args.getStr("scope"),direction=args.getStr("direction");
                if(direction!="undo"&&direction!="redo")throw std::runtime_error("Invalid history direction");
                if(args.has("modelFolder")&&scope!="assets")throw std::runtime_error("Model and folder navigation requires asset history");
                if(scope=="map"){
                    if(args.getStr("expectedVersion")!=historyVersion())throw std::runtime_error("Map history changed");
                    request.set("method",str(direction=="redo"?"studio.redo":"studio.undo"));
                }else if(scope=="project"||scope=="assets"){
                    request.set("method",str(scope=="project"?"studio.projectHistoryStep":"studio.assetHistoryStep"));
                }else throw std::runtime_error("Invalid history owner");
            }
            const auto result=dispatch(request);
            if(result.has("error"))throw std::runtime_error(result.getStr("error"));
            if(name=="studio_owner_history_step"){agentHistoryUnsafe_=true;agentBatchFenced_=true;}
            Json out=Json::object();out.set("ok",Json::fromBool(true));
            out.set("ownerVersion",str(batchOwnerVersion()));return out;
        }
        if(name=="studio_agent_history_list"||name=="studio_agent_history_step"||
           name=="studio_agent_batch_preview"||name=="studio_agent_batch_apply"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            if(name=="studio_agent_history_list"){
                const auto read=[&](const char* key,int64_t fallback,int64_t min,int64_t max){
                    if(!args.has(key))return fallback;
                    const auto value=args.getInt(key,-1);
                    if(!args[key].isNumber()||args[key].numberLiteral()!=std::to_string(value)||value<min||value>max)
                        throw std::runtime_error("Invalid history page");
                    return value;
                };
                const auto offset=read("offset",0,0,2000),limit=read("limit",50,1,100);
                Json out=Json::object(),rows=Json::array();
                for(size_t i=size_t(offset);i<agentChanges_.size()&&rows.size()<size_t(limit);++i)
                    rows.push(agentHistoryLink(agentChanges_[i]));
                out.set("items",std::move(rows));out.set("total",num(int64_t(agentChanges_.size())));
                out.set("project",str(ws_.project.dir));out.set("hostedAgentRunning",Json::fromBool(agentRun_.running()));
                return out;
            }
            const auto direction=args.getStr("direction");
            if(direction!="undo"&&direction!="redo")throw std::runtime_error("Invalid history direction");
            if(name=="studio_agent_batch_preview")return agentBatchPreview(direction=="redo");
            if(!args.getBool("confirmed"))throw std::runtime_error("Confirm history navigation explicitly");
            // Reuse the exact browser navigation boundary; hosted agents cannot
            // navigate their own live transaction while still running.
            Json request=Json::object();request.set("id",num(int64_t(1)));
            request.set("method",str(name=="studio_agent_history_step"?"studio.agentHistoryStep":"studio.agentBatchApply"));
            request.set("params",args);
            const auto result=dispatch(request);
            if(result.has("error"))throw std::runtime_error(result.getStr("error"));
            Json out=Json::object();out.set("ok",Json::fromBool(true));
            out.set("ownerVersion",str(batchOwnerVersion()));
            return out;
        }
        // Explicit allowlist; never translate arbitrary tool names to browser RPC.
        if(name=="studio_asset_dependencies"||name=="studio_asset_recovery_storage"||
           name=="studio_asset_trash_list"||name=="studio_asset_trash_restore_review"||
           name=="studio_asset_trash_restore"||name=="studio_asset_delete"||
           name=="studio_asset_recovery_quota_set"||name=="studio_asset_trash_cleanup_review"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            const auto integer=[&](const char* key,int64_t fallback,int64_t min,int64_t max){
                if(!args.has(key))return fallback;
                const auto value=args.getInt(key,-1);
                if(!args[key].isNumber()||args[key].numberLiteral()!=std::to_string(value)||value<min||value>max)
                    throw std::runtime_error(std::string("Invalid integer argument: ")+key);
                return value;
            };
            Json params=Json::object();params.set("expectedProject",str(ws_.project.dir));
            const auto invoke=[&](const char* method,const Json& input){
                Json request=Json::object();request.set("id",num(int64_t(1)));
                request.set("method",str(method));request.set("params",input);
                const auto response=dispatchImpl(request);
                if(response.has("error"))throw std::runtime_error(response.getStr("error"));
                return response["result"];
            };
            const auto selected=[&]{
                if(!args["guid"].isString()||!studioValidGuid(args.getStr("guid")))
                    throw std::runtime_error("Select an existing asset GUID");
                StudioAssetCatalog catalog(ws_.project.dir);catalog.rebuild(false);
                const auto entry=catalog.byGuid(args.getStr("guid"));
                if(!entry)throw std::runtime_error("Asset GUID not found");
                return *entry;
            };
            if(name=="studio_asset_dependencies"){
                const auto entry=selected();
                const auto offset=integer("offset",0,0,65536),limit=integer("limit",50,1,100);
                params.set("path",str(entry.path));params.set("offset",num(offset));params.set("limit",num(limit));
                params.set("depth",num(args.has("depth")?integer("depth",1,1,16):0));
                if(args.has("direction"))params.set("direction",args["direction"]);
                if(args.has("expectedToken"))params.set("expectedToken",args["expectedToken"]);
                auto out=invoke("studio.assetDependencyPage",params);
                out.set("guid",str(entry.guid));out.set("path",str(entry.path));
                out.set("version",str(assetHistoryVersion()));
                return out;
            }
            if(name=="studio_asset_recovery_storage")return studioRecoveryStorage(ws_.project.dir);
            if(name=="studio_asset_trash_list"){
                params.set("offset",num(integer("offset",0,0,10000)));
                params.set("limit",num(integer("limit",50,1,100)));
                return invoke("studio.assetTrashList",params);
            }
            if(name=="studio_asset_trash_cleanup_review"){
                params.set("ids",args["ids"]);return invoke("studio.assetTrashBatchReview",params);
            }
            if(name=="studio_asset_recovery_quota_set"){
                if(!args.has("expectedMiB")||!args.has("quotaMiB"))throw std::runtime_error("Both quota values are required");
                params.set("expectedMiB",num(integer("expectedMiB",0,0,1048576)));
                params.set("quotaMiB",num(integer("quotaMiB",0,0,1048576)));
                return invoke("studio.assetRecoveryQuota",params);
            }
            if(name=="studio_asset_trash_restore_review"){
                params.set("id",args["id"]);params.set("action",str("restore"));
                return invoke("studio.assetTrashReview",params);
            }
            if(!args.getBool("confirmed")||args.getStr("expectedVersion")!=assetHistoryVersion())
                throw std::runtime_error("Explicit confirmation and current asset history version required");
            params.set("confirmed",Json::fromBool(true));params.set("expectedVersion",args["expectedVersion"]);
            if(name=="studio_asset_delete"){
                const auto entry=selected();
                params.set("guid",str(entry.guid));params.set("path",str(entry.path));
                const auto result=invoke("studio.assetDelete",params);
                agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();
                return result;
            }
            params.set("id",args["id"]);params.set("token",args["token"]);params.set("action",str("restore"));
            const auto result=invoke("studio.assetTrashApply",params);
            agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();
            return result;
        }
        if(name=="studio_asset_move_preview"||name=="studio_asset_move_commit"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir||
               args.getStr("expectedVersion")!=assetHistoryVersion())
                throw std::runtime_error("Linked asset project or version changed");
            StudioAssetCatalog catalog(ws_.project.dir);catalog.rebuild(false);
            Json params=args,request=Json::object();request.set("id",num(int64_t(1)));
            const bool preview=name=="studio_asset_move_preview";
            if(preview){
                agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();
                const auto& guids=args["guids"];
                if(!guids.isArray()||guids.size()<1||guids.size()>64||!args["destination"].isString())
                    throw std::runtime_error("Select 1–64 existing asset GUIDs and a destination");
                Json paths=Json::array();
                for(const auto& guid:guids.items()){
                    if(!guid.isString())throw std::runtime_error("Invalid asset GUID");
                    const auto entry=catalog.byGuid(guid.str());
                    if(!entry||!agentAssetTransferGuids_.emplace(entry->guid,entry->path).second)
                        throw std::runtime_error("Missing or repeated asset GUID");
                    paths.push(str(entry->path));
                }
                params.set("paths",std::move(paths));
            }else{
                if(!agentAssetTransfer_||agentAssetTransfer_->token()!=args.getStr("token")||
                   agentAssetTransferVersion_!=assetHistoryVersion())throw std::runtime_error("Agent asset preview expired");
                for(const auto& [guid,path]:agentAssetTransferGuids_){
                    const auto entry=catalog.byGuid(guid);
                    if(!entry||entry->path!=path)throw std::runtime_error("Preview asset identity changed");
                }
                const auto& decisions=args["decisions"];
                const auto count=agentAssetTransfer_->describe()["items"].size();
                if(!decisions.isArray()||decisions.size()!=count||count>64)
                    throw std::runtime_error("Explicit decisions required for every preview item");
                std::set<int64_t> decided;
                for(const auto& d:decisions.items()){
                    const auto id=d.getInt("id",-1);
                    if(!d["id"].isNumber()||id<0||size_t(id)>=count||!decided.insert(id).second)
                        throw std::runtime_error("Invalid or repeated move decision");
                    const auto action=d.getStr("action");
                    if(action!="import"&&action!="keep-both"&&action!="skip")throw std::runtime_error("Only non-destructive moves are supported");
                }
            }
            request.set("method",str(preview?"studio.assetMovePreview":"studio.assetTransferCommit"));
            request.set("params",std::move(params));
            // Agent and browser previews never share a token or overwrite each other.
            auto browser=std::move(pendingAssetTransfer_);
            pendingAssetTransfer_=std::move(agentAssetTransfer_);
            Json response;
            try{response=dispatchImpl(request);}
            catch(...){agentAssetTransfer_.reset();pendingAssetTransfer_=std::move(browser);throw;}
            agentAssetTransfer_=std::move(pendingAssetTransfer_);pendingAssetTransfer_=std::move(browser);
            if(response.has("error")){
                agentAssetTransfer_.reset();Json out=Json::object();out.set("error",response["error"]);return out;
            }
            if(preview)agentAssetTransferVersion_=assetHistoryVersion();
            else {
                agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();
                if(response["result"]["files"].size())pendingAssetTransfer_.reset();
            }
            return response["result"];
        }
        if(name=="studio_asset_history"){
            if(ws_.project.dir.empty())throw std::runtime_error("Open a project first");
            auto out=assetHistoryJson();out.set("project",str(ws_.project.dir));return out;
        }
        if(name=="studio_asset_catalog"||name=="studio_asset_meta_patch"||name=="studio_asset_folder_create"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            if(name=="studio_asset_catalog"){
                const auto offset=args.getInt("offset",0),limit=args.getInt("limit",100);
                if(offset<0||limit<1||limit>200)throw std::runtime_error("Invalid asset catalog page");
                StudioAssetCatalog catalog(ws_.project.dir);catalog.rebuild(false);
                const auto assets=catalog.all();Json rows=Json::array(),out=Json::object();
                for(size_t i=size_t(offset);i<assets.size()&&rows.size()<size_t(limit);++i){
                    const auto& e=assets[i];Json row=Json::object();
                    row.set("guid",str(e.guid));row.set("path",str(e.path));row.set("importer",str(e.importer));
                    row.set("directory",Json::fromBool(e.directory));row.set("settings",e.settings);rows.push(std::move(row));
                }
                out.set("items",std::move(rows));out.set("total",num(int64_t(assets.size())));out.set("version",str(assetHistoryVersion()));return out;
            }
            if(args.getStr("expectedVersion")!=assetHistoryVersion())throw std::runtime_error("Asset history changed; refresh first");
            Json request=Json::object();request.set("id",num(int64_t(1)));
            request.set("method",str(name=="studio_asset_meta_patch"?"studio.assetMetaPatch":"studio.assetFolderCreate"));
            request.set("params",args);
            const auto reply=dispatchImpl(request);
            if(reply.has("error")){Json error=Json::object();error.set("error",reply["error"]);return error;}
            return reply["result"];
        }
        // Linked writes must use the live document journal and the reviewed ticket.
        if (name == "project_migrate" && !args.getBool("dryRun", true))
            throw std::runtime_error("Confirm Apply and reopen in the Studio migration review.");
        auto result=ws_.call(name,args,"agent");
        spectraReport_.annotate(name,args,result);
        if(!result.has("error") && (name=="map_open" || name=="map_new")) { ++graphDocumentEpoch_; resetHierarchyFlags(); }
        return result;
    }catch(const std::exception& e){Json out=Json::object();out.set("error",str(e.what()));return out;}
}
Json StudioSession::agentBatchPreview(bool redo) const{
    Json result=Json::object(),rows=Json::array();
    result.set("direction",str(redo?"redo":"undo"));
    result.set("available",Json::fromBool(false));
    try{
        if(ws_.project.dir.empty()||stroking_||agentRun_.running()||agentBatchFenced_||
           agentBatchOwnerVersion_!=batchOwnerVersion())
            throw std::runtime_error("Stop the agent and use a fully tracked conversation");
        std::map<std::string,HistoryBatchOwner> owners;
        auto& map=owners["map"];
        map.position=ws_.map.undoDepth();
        for(size_t i=0;i<ws_.map.undoDepth();++i)map.ids.push_back(std::to_string(ws_.map.undoId(i)));
        for(size_t i=ws_.map.redoDepth();i>0;--i)map.ids.push_back(std::to_string(ws_.map.redoId(i-1)));
        const auto collect=[&](const char* scope,const editor::ProjectHistory& history){
            auto& owner=owners[scope];owner.position=history.position();
            for(const auto& step:history.steps())owner.ids.push_back(step.id);
        };
        collect("project",ws_.project.documentHistory);collect("assets",assetHistory_);
        std::vector<HistoryBatchStep> links;
        for(const auto& change:agentChanges_.items()){
            if(!change.getBool("ok")){
                if(std::string(studioAgentHistoryPolicy(change.getStr("op")))!="read")throw std::runtime_error("Conversation includes a failed potentially mutating call");
                continue;
            }
            const auto scope=change.getStr("scope"),id=change.getStr("historyId");
            const auto resolved=agentHistoryLink(change);
            if(!resolved.getBool("undoable")||change.getStr("sourceProject")!=ws_.project.dir)
                throw std::runtime_error("Conversation includes untracked, evicted or foreign edits");
            if(resolved.getBool("applied")==redo)throw std::runtime_error("All tracked edits must be "+std::string(redo?"undone":"applied")+" before batch navigation");
            if(scope=="project"&&(ws_.project.rulesDirty||ws_.project.manifestDirty||ws_.project.historyRequiresReload))
                throw std::runtime_error("Save project documents before batch navigation");
            if(scope=="assets"){
                const auto it=std::find_if(assetHistory_.steps().begin(),assetHistory_.steps().end(),[&](const auto& e){return e.id==id;});
                if(it==assetHistory_.steps().end()||(!it->move&&it->files.size()!=1))
                    throw std::runtime_error("Unsupported asset history entry");
                if(std::any_of(it->files.begin(),it->files.end(),[](const auto& f){return f.reversiblePresence;}))
                    throw std::runtime_error("AI creation requires individual Asset History navigation");
            }
            links.push_back({scope,id});
        }
        const auto plan=planHistoryBatch(links,owners,redo);
        for(const auto& step:plan){
            Json row=Json::object();row.set("scope",str(step.scope));row.set("historyId",str(step.id));rows.push(std::move(row));
        }
        result.set("steps",rows);
        result.set("mapVersion",str(historyVersion()));
        result.set("projectVersion",str(ws_.project.historyVersion()));
        result.set("assetVersion",str(assetHistoryVersion()));
        result.set("available",Json::fromBool(true));
        const auto bytes=result.dump(-1);const auto hash=pack::sha256(bytes.data(),bytes.size());
        result.set("token",str(pack::toHex(hash.data(),hash.size())));
    }catch(const std::exception& e){result.set("reason",str(e.what()));}
    return result;
}
Json StudioSession::agentHistoryLink(Json c) const{
    const auto scope=c.getStr("scope"),id=c.getStr("historyId");
    bool retained=false,applied=false,undo=false,redo=false;int64_t position=-1;
    std::string version;
    if(c.getBool("ok")&&!id.empty()&&c.getStr("sourceProject")==ws_.project.dir){
        if(scope=="map"&&c.getStr("sourceMap")==ws_.map.path){
            version=historyVersion();
            for(size_t i=0;i<ws_.map.undoDepth();++i)if(std::to_string(ws_.map.undoId(i))==id){
                retained=applied=true;position=int64_t(i+1);undo=i+1==ws_.map.undoDepth();
            }
            for(size_t i=0;i<ws_.map.redoDepth();++i)if(std::to_string(ws_.map.redoId(i))==id){
                retained=true;position=int64_t(ws_.map.undoDepth()+ws_.map.redoDepth()-i);redo=i+1==ws_.map.redoDepth();
            }
        }else if(scope=="project"||scope=="assets"){
            const auto& history=scope=="project"?ws_.project.documentHistory:assetHistory_;
            version=scope=="project"?ws_.project.historyVersion():assetHistoryVersion();
            const bool blocked=scope=="project"&&(ws_.project.rulesDirty||ws_.project.manifestDirty||ws_.project.historyRequiresReload||ws_.project.dir.empty());
            for(size_t i=0;i<history.steps().size();++i)if(history.steps()[i].id==id){
                retained=true;applied=i<history.position();position=int64_t(i+1);
                undo=!blocked&&applied&&i+1==history.position();redo=!blocked&&!applied&&i==history.position();
            }
        }
    }
    const bool safe=!stroking_&&!agentRun_.running();
    c.set("undoable",Json::fromBool(retained));c.set("applied",Json::fromBool(applied));
    c.set("canUndo",Json::fromBool(safe&&undo));c.set("canRedo",Json::fromBool(safe&&redo));
    c.set("position",num(position));c.set("historyVersion",str(version));
    return c;
}
Json StudioSession::shot(const Json& args){sent.clear();for(int once=0;once<1;++once){
            const auto window=args.getStr("window",args.has("device")?"game":"all");
            const bool nature=window=="physis";
            if ((args.has("window") && !args["window"].isString()) ||
                (window!="all" && window!="scene" && window!="game" && !nature)) {
                agentServer_.send(m.client,reply(id,error("Unknown Studio screenshot window")).dump(-1));
                continue;
            }
            if (window=="all" && (args.size()!=size_t(args.has("window")+args.has("clean")) ||
                (args.has("clean") && (args["clean"].type()!=Json::Type::Bool || args.getBool("clean"))))) {
                std::string extra;
                for (const auto& member:args.members()) if (const auto& key=member.first; key!="window" && key!="clean") extra+=(extra.empty()?"":", ")+key;
                agentServer_.send(m.client,reply(id,error("Whole-window capture (window: all, the default) takes no options and uses the current Studio "
                    "window size and layout" + (extra.empty()?std::string("; clean must be false"):"; remove: "+extra) +
                    ". For width, height or a camera use window: \"scene\".")).dump(-1));
                continue;
            }
            if (window=="game") {
                if ((args.has("device") && (!args["device"].isString() || args.getStr("device").empty())) ||
                    (args.has("clean") && (args["clean"].type()!=Json::Type::Bool || args.getBool("clean"))) ||
                    args.size()!=size_t(args.has("window")+args.has("device")+args.has("clean"))) {
                    agentServer_.send(m.client,reply(id,error("Game capture accepts the device preset and current Game viewport only")).dump(-1));
                    continue;
                }
            }
            if(nature && args.size()!=size_t(1 + args.has("x") + args.has("y") + args.has("z") + args.has("distance") + args.has("pitch") + args.has("yaw"))){
                agentServer_.send(m.client,reply(id,error("PHYSIS capture accepts camera coordinates and uses the current viewport size")).dump(-1));
                continue;
            }
            editor::SceneScreenshotOptions scene;
            if(window=="scene" || nature){
                try {
                    if(args.has("device"))throw std::runtime_error("device preset requires Game capture");
                    scene=editor::SceneScreenshotOptions::parse(args,true);
                } catch(const std::exception& e){
                    agentServer_.send(m.client,reply(id,error(e.what())).dump(-1));
                    continue;
                }
            }
            sent="ok "+window+" "+(window=="game"?args.getStr("device"):"");}return str(sent);}
Json StudioSession::after(const std::string& name,const Json& args,const Json& result,bool sameMap,bool dirty,bool wasDirty,std::vector<std::pair<std::string,std::string>> links,uint64_t before,uint64_t projectBefore,uint64_t assetBefore){
bool changed=false;const bool failed=result.has("error");agentChanges_=Json::array();agentHistoryUnsafe_=agentBatchFenced_=false;
        const std::string policy=studioAgentHistoryPolicy(name);
        const bool readOnly=policy=="read"||policy=="view"||policy=="runtime"||(name=="terraweave_caverns_paint"&&args.getStr("mode")=="get");
        // Known native asset no-ops do not invent an untracked mutation.
        const bool nativeNoop=(((name=="ai_graph_set"||name=="ai_model_set")&&result.has("changed")&&!result.getBool("changed"))||name=="studio_asset_meta_patch"||
            (name=="studio_asset_move_commit"&&!result["files"].size()&&!result["issues"].size()))&&
            assetHistory_.version()==assetBefore&&!failed;
        const bool forestNoop=(name=="planet_forest_set"||name=="planet_forest_move")&&
            result.has("changed")&&!result.getBool("changed")&&!failed;
        const bool ownerChanged=ws_.map.historyMark()!=before||ws_.project.documentHistory.version()!=projectBefore||assetHistory_.version()!=assetBefore;
        const bool edit=!failed&&(ownerChanged||dirty!=wasDirty||(!readOnly&&!nativeNoop&&!forestNoop));
        if(edit||ownerChanged)changed=true;
        // Map-only Undo all never crosses untracked or non-map changes.
        if((edit&&(policy!="map"||links.empty()||std::any_of(links.begin(),links.end(),[](const auto& l){return l.first!="map";})))||
           (failed&&(!readOnly||ownerChanged))||!sameMap||ws_.project.dir!=agentHistoryProject_||ws_.map.path!=agentHistoryMap_)
            agentHistoryUnsafe_=true;
        if(!sameMap||(failed&&(!readOnly||ownerChanged))||
           (edit&&(links.empty()||policy=="unverified"||std::any_of(links.begin(),links.end(),[&](const auto& l){return l.first!=policy;}))))agentBatchFenced_=true;
        if(edit||failed){
            const auto add=[&](const std::string& scope,const std::string& historyId){
                Json c=Json::object();c.set("op",str(name));c.set("args",str(clipText(args.dump(-1),160)));
                c.set("ok",Json::fromBool(!failed));c.set("scope",str(scope));c.set("historyId",str(historyId));
                c.set("sourceProject",str(ws_.project.dir));c.set("sourceMap",str(ws_.map.path));
                if(failed)c.set("error",str(clipText(result.getStr("error"),300)));
                agentChanges_.push(std::move(c));
            };
            if(links.empty())add("untracked","");
            else {
                for(const auto& [scope,historyId]:links)add(scope,historyId);
                if(policy=="unverified"||std::any_of(links.begin(),links.end(),[&](const auto& l){return l.first!=policy;}))add("untracked","");
            }
            if(agentChanges_.size()>2000){agentChanges_.eraseAt(0);agentHistoryUnsafe_=true;agentBatchFenced_=true;}
        }
Json out=Json::array();out.push(Json::fromBool(changed));out.push(Json::fromBool(agentHistoryUnsafe_));out.push(Json::fromBool(agentBatchFenced_));out.push(agentChanges_);return out;}
Json StudioSession::start(const std::string& client,bool wizard,const std::string& prompt,const std::filesystem::path& dir){namespace fs=std::filesystem;Json asked=Json::object();asked.set("wizard",Json::fromBool(wizard));asked.set("prompt",str(prompt));asked.set("project",str(ws_.project.dir));
        // nemimcp of this build, pointed at this Studio's port; strict: the user's global "nemi" entry
        // (the ImGui editor's port) is not loaded for this run.
        Json server=Json::object(),argv=Json::array(),servers=Json::object(),config=Json::object();
        server.set("command",str(mcpTool_));
        for(const std::string& a:{std::string("--no-editor"),std::string("--engine"),ws_.engineDir,std::string("--port"),std::to_string(agentServer_.port())})argv.push(str(a));
        server.set("args",argv);servers.set("nemi",server);config.set("mcpServers",servers);
        const fs::path configFile=dir/"mcp.json",taskFile=dir/"task.md",logFile=dir/"run.log";
        {std::ofstream(configFile)<<config.dump(2);}
        {
            std::ofstream task(taskFile);
            if(wizard) task<<"Use the nemi MCP tools connected to this Studio project. Follow its generated game brief and report instructions.\n";
            else if(agentSession_.empty())
                task<<"You are the agent inside Nemi Studio. The user is looking at the open project and map.\n"
                      "Project: "<<ws_.project.dir<<"\nMap: "<<(ws_.map.path.empty()?std::string("(unsaved)"):ws_.map.path)<<"\n"
                      "Change the game only through the nemi MCP tools (mcp__nemi__*): they act on this Studio session, "
                      "every map edit is one undo step in the History panel and shows in the Scene at once. The project is "
                      "already open: do not call open_game, map_open or map_new unless asked. Do not save the map; the user "
                      "decides. Keep edits small and say at the end, in two or three sentences, what you changed.\n\n";
            // What the user is looking at right now: the selection and recent errors of the Console.
            const auto ids=selectedObjectIds();
            if(!ids.empty()){
                task<<"Selected in the Scene:";
                for(size_t i=0;i<ids.size()&&i<20;++i){
                    const int index=indexFor(ids[i]);
                    if(index>=0&&index<int(ws_.map.data.entities.size())){
                        const auto& e=ws_.map.data.entities[size_t(index)];
                        task<<" #"<<index<<" "<<e.type<<" (owner "<<e.owner<<", x "<<e.x<<", z "<<e.z<<")"<<(i+1<ids.size()?";":"");
                    } else task<<" "<<ids[i]<<(i+1<ids.size()?";":"");
                }
                task<<"\n";
            }
            std::vector<std::string> errors;
            for(auto it=ws_.activity.rbegin();it!=ws_.activity.rend()&&errors.size()<8;++it)if(it->error)errors.push_back(it->source+": "+it->text);
            if(!errors.empty()){task<<"Recent errors in the Studio Console (newest first):\n";for(const auto& e:errors)task<<"- "<<clipText(e,300)<<"\n";}
            task<<"Request:\n"<<prompt<<"\n";
        }
        std::string extra="--mcp-config "+shellQuote(configFile.string())+" --strict-mcp-config";
        if(!agentSession_.empty())extra+=" --resume "+shellQuote(agentSession_);
        std::string err;
        if(client=="codex"){
            extra="--ignore-user-config -c "+shellQuote("mcp_servers.nemi.command="+str(mcpTool_).dump())+
                  " -c "+shellQuote("mcp_servers.nemi.args="+argv.dump());
        }

Json out=Json::array();for(const auto& f:{configFile,taskFile}){std::ifstream in(f,std::ios::binary);out.push(str(std::string(std::istreambuf_iterator<char>(in),{})));}out.push(str(extra));return out;}
}
namespace now{using namespace base;
inline Json agentPolicyStep(const char* name,const std::string& op){
    Json asked=Json::object();asked.set("op",Json::string(op));
    return fledge::editorStep("agent_session",name,asked)["result"];
}
inline bool studioSceneViewAgentOperation(const std::string& op){return agentPolicyStep("looks_at_scene",op).boolean();}inline std::string studioAgentHistoryPolicy(const std::string& op){return agentPolicyStep("policy",op).str();}
Json agentStep(const char* name, const Json& params) { return fledge::editorStep("agent_session", name, params)["result"]; }
struct StudioSession:Stub{Json agentBatchPreview(bool)const;Json agentBatchPreviews()const;Json agentHistoryLink(Json)const;Json agentHistoryFacts(Json)const;Json agentHistoryLinks(Json)const;Json agentLinkedCall(const std::string&,const Json&);Json shot(const Json&);Json start(const std::string&,bool,const std::string&,const std::filesystem::path&);Json after(const std::string&,const Json&,const Json&,bool,bool,bool,std::vector<std::pair<std::string,std::string>>,uint64_t,uint64_t,uint64_t);};
Json StudioSession::agentLinkedCall(const std::string& name,const Json& args){
    try{
        if(name=="studio_history_capabilities"){
            Json out=Json::object(),rows=Json::array();
            Json names=Json::array(),asked=Json::object();
            for(const auto& op:ws_.ops())names.push(str(op.name));
            asked.set("ops",std::move(names));
            const Json policies=agentStep("policies",asked);
            size_t at=0;
            for(const auto& op:ws_.ops()){
                Json row=Json::object();row.set("name",str(op.name));row.set("policy",policies[at++]);
                row.set("guiOnly",Json::fromBool(op.guiOnly));
                row.set("studioLinkOnly",Json::fromBool(op.studioLinkOnly));rows.push(std::move(row));
            }
            out.set("operations",std::move(rows));out.set("bulkUndo",str("map-only"));
            out.set("coordinatedBatch",str("map-project-assets-validated-relocation-chains"));
            out.set("atomicSave",Json::fromBool(true));out.set("assetCursorJournal",num(6));out.set("modelFolder",Json::fromBool(true));
            out.set("mapCheckpointVersion",num(2));out.set("nativeOnlyRecoveryReset",Json::fromBool(true));
            out.set("nativeOnlyPermanentPurge",Json::fromBool(true));return out;
        }
        if(name=="studio_owner_history"||name=="studio_owner_history_step"||
           name=="studio_save_documents"||name=="studio_asset_history_reset_review"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            if(name=="studio_owner_history"){
                syncHistoryLabels();
                Json out=Json::object();
                out.set("project",str(ws_.project.dir));out.set("mapPath",str(ws_.map.path));
                out.set("ownerVersion",str(batchOwnerVersion()));
                auto map=historyJson();
                map.set("canUndo",Json::fromBool(ws_.map.canUndo()&&!stroking_));
                map.set("canRedo",Json::fromBool(ws_.map.canRedo()&&!stroking_));
                out.set("map",std::move(map));out.set("projectHistory",ws_.project.historyStatus());
                out.set("assets",assetHistoryJson());
                out.set("mapDirty",Json::fromBool(ws_.map.dirty));
                out.set("rulesDirty",Json::fromBool(ws_.project.rulesDirty));
                out.set("manifestDirty",Json::fromBool(ws_.project.manifestDirty));
                out.set("saveAvailable",Json::fromBool(!ws_.map.path.empty()&&!stroking_));
                out.set("hostedAgentRunning",Json::fromBool(agentRun_.running()));
                return out;
            }
            if(name=="studio_asset_history_reset_review"){
                auto out=studioReviewAssetHistoryReset(ws_.project.dir);
                out.set("version",str(assetHistoryVersion()));out.set("applyNativeOnly",Json::fromBool(true));return out;
            }
            Json asked=Json::object();
            asked.set("name",str(name));asked.set("args",args);asked.set("map",str(ws_.map.path));
            asked.set("ownerVersion",str(batchOwnerVersion()));asked.set("mapVersion",str(historyVersion()));
            asked.set("stroke",Json::fromBool(stroking_));asked.set("running",Json::fromBool(agentRun_.running()));
            Json request=Json::object();request.set("id",num(1));request.set("params",args);
            request.set("method",agentStep("owner_step",asked));
            const auto result=dispatch(request);
            if(result.has("error"))throw std::runtime_error(result.getStr("error"));
            if(name=="studio_owner_history_step"){agentHistoryUnsafe_=true;agentBatchFenced_=true;}
            Json out=Json::object();out.set("ok",Json::fromBool(true));
            out.set("ownerVersion",str(batchOwnerVersion()));return out;
        }
        if(name=="studio_agent_history_list"||name=="studio_agent_history_step"||
           name=="studio_agent_batch_preview"||name=="studio_agent_batch_apply"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            if(name=="studio_agent_history_list"){
                const Json page=agentStep("page",args);
                const auto offset=page["offset"].integer(),limit=page["limit"].integer();
                Json out=Json::object(),rows=Json::array();
                for(size_t i=size_t(offset);i<agentChanges_.size()&&rows.size()<size_t(limit);++i)rows.push(agentChanges_[i]);
                rows=agentHistoryLinks(std::move(rows));
                out.set("items",std::move(rows));out.set("total",num(int64_t(agentChanges_.size())));
                out.set("project",str(ws_.project.dir));out.set("hostedAgentRunning",Json::fromBool(agentRun_.running()));
                return out;
            }
            const bool redo=agentStep("direction",args).str()=="redo";
            if(name=="studio_agent_batch_preview")return agentBatchPreviews()[size_t(redo)];
            if(!args.getBool("confirmed"))throw std::runtime_error("Confirm history navigation explicitly");
            // Reuse the exact browser navigation boundary; hosted agents cannot
            // navigate their own live transaction while still running.
            Json request=Json::object();request.set("id",num(int64_t(1)));
            request.set("method",str(name=="studio_agent_history_step"?"studio.agentHistoryStep":"studio.agentBatchApply"));
            request.set("params",args);
            const auto result=dispatch(request);
            if(result.has("error"))throw std::runtime_error(result.getStr("error"));
            Json out=Json::object();out.set("ok",Json::fromBool(true));
            out.set("ownerVersion",str(batchOwnerVersion()));
            return out;
        }
        // Explicit allowlist; never translate arbitrary tool names to browser RPC.
        if(name=="studio_asset_dependencies"||name=="studio_asset_recovery_storage"||
           name=="studio_asset_trash_list"||name=="studio_asset_trash_restore_review"||
           name=="studio_asset_trash_restore"||name=="studio_asset_delete"||
           name=="studio_asset_recovery_quota_set"||name=="studio_asset_trash_cleanup_review"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            Json asked=Json::object();
            asked.set("name",str(name));asked.set("args",args);asked.set("project",str(ws_.project.dir));asked.set("version",str(assetHistoryVersion()));
            const Json plan=agentStep("files",asked);
            Json params=plan["params"];
            const auto invoke=[&](const char* method,const Json& input){
                Json request=Json::object();request.set("id",num(int64_t(1)));
                request.set("method",str(method));request.set("params",input);
                const auto response=dispatchImpl(request);
                if(response.has("error"))throw std::runtime_error(response.getStr("error"));
                return response["result"];
            };
            if(name=="studio_asset_recovery_storage")return studioRecoveryStorage(ws_.project.dir);
            if(plan.getBool("guid")){
                if(!args["guid"].isString()||!studioValidGuid(args.getStr("guid")))
                    throw std::runtime_error("Select an existing asset GUID");
                StudioAssetCatalog catalog(ws_.project.dir);catalog.rebuild(false);
                const auto entry=catalog.byGuid(args.getStr("guid"));
                if(!entry)throw std::runtime_error("Asset GUID not found");
                if(name=="studio_asset_delete")params.set("guid",str(entry->guid));
                params.set("path",str(entry->path));
            }
            auto result=invoke(plan.getStr("method").c_str(),params);
            if(name=="studio_asset_dependencies"){
                result.set("guid",args["guid"]);result.set("path",params["path"]);
                result.set("version",str(assetHistoryVersion()));
            }
            if(name=="studio_asset_delete"||name=="studio_asset_trash_restore"){agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();}
            return result;
        }
        if(name=="studio_asset_move_preview"||name=="studio_asset_move_commit"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir||
               args.getStr("expectedVersion")!=assetHistoryVersion())
                throw std::runtime_error("Linked asset project or version changed");
            StudioAssetCatalog catalog(ws_.project.dir);catalog.rebuild(false);
            Json params=args,request=Json::object();request.set("id",num(int64_t(1)));
            const bool preview=name=="studio_asset_move_preview";
            if(preview){
                agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();
                const auto& guids=args["guids"];
                if(!guids.isArray()||guids.size()<1||guids.size()>64||!args["destination"].isString())
                    throw std::runtime_error("Select 1–64 existing asset GUIDs and a destination");
                Json paths=Json::array();
                for(const auto& guid:guids.items()){
                    if(!guid.isString())throw std::runtime_error("Invalid asset GUID");
                    const auto entry=catalog.byGuid(guid.str());
                    if(!entry||!agentAssetTransferGuids_.emplace(entry->guid,entry->path).second)
                        throw std::runtime_error("Missing or repeated asset GUID");
                    paths.push(str(entry->path));
                }
                params.set("paths",std::move(paths));
            }else{
                if(!agentAssetTransfer_||agentAssetTransfer_->token()!=args.getStr("token")||
                   agentAssetTransferVersion_!=assetHistoryVersion())throw std::runtime_error("Agent asset preview expired");
                for(const auto& [guid,path]:agentAssetTransferGuids_){
                    const auto entry=catalog.byGuid(guid);
                    if(!entry||entry->path!=path)throw std::runtime_error("Preview asset identity changed");
                }
                Json asked=Json::object();
                asked.set("decisions",args["decisions"]);asked.set("count",num(int64_t(agentAssetTransfer_->describe()["items"].size())));
                agentStep("decided",asked);
            }
            request.set("method",str(preview?"studio.assetMovePreview":"studio.assetTransferCommit"));
            request.set("params",std::move(params));
            // Agent and browser previews never share a token or overwrite each other.
            auto browser=std::move(pendingAssetTransfer_);
            pendingAssetTransfer_=std::move(agentAssetTransfer_);
            Json response;
            try{response=dispatchImpl(request);}
            catch(...){agentAssetTransfer_.reset();pendingAssetTransfer_=std::move(browser);throw;}
            agentAssetTransfer_=std::move(pendingAssetTransfer_);pendingAssetTransfer_=std::move(browser);
            if(response.has("error")){
                agentAssetTransfer_.reset();Json out=Json::object();out.set("error",response["error"]);return out;
            }
            if(preview)agentAssetTransferVersion_=assetHistoryVersion();
            else {
                agentAssetTransfer_.reset();agentAssetTransferGuids_.clear();
                if(response["result"]["files"].size())pendingAssetTransfer_.reset();
            }
            return response["result"];
        }
        if(name=="studio_asset_history"){
            if(ws_.project.dir.empty())throw std::runtime_error("Open a project first");
            auto out=assetHistoryJson();out.set("project",str(ws_.project.dir));return out;
        }
        if(name=="studio_asset_catalog"||name=="studio_asset_meta_patch"||name=="studio_asset_folder_create"){
            if(ws_.project.dir.empty()||args.getStr("expectedProject")!=ws_.project.dir)
                throw std::runtime_error("Linked Studio project changed");
            if(name=="studio_asset_catalog"){
                const auto offset=args.getInt("offset",0),limit=args.getInt("limit",100);
                if(offset<0||limit<1||limit>200)throw std::runtime_error("Invalid asset catalog page");
                StudioAssetCatalog catalog(ws_.project.dir);catalog.rebuild(false);
                const auto assets=catalog.all();Json rows=Json::array(),out=Json::object();
                for(size_t i=size_t(offset);i<assets.size()&&rows.size()<size_t(limit);++i){
                    const auto& e=assets[i];Json row=Json::object();
                    row.set("guid",str(e.guid));row.set("path",str(e.path));row.set("importer",str(e.importer));
                    row.set("directory",Json::fromBool(e.directory));row.set("settings",e.settings);rows.push(std::move(row));
                }
                out.set("items",std::move(rows));out.set("total",num(int64_t(assets.size())));out.set("version",str(assetHistoryVersion()));return out;
            }
            if(args.getStr("expectedVersion")!=assetHistoryVersion())throw std::runtime_error("Asset history changed; refresh first");
            Json request=Json::object();request.set("id",num(int64_t(1)));
            request.set("method",str(name=="studio_asset_meta_patch"?"studio.assetMetaPatch":"studio.assetFolderCreate"));
            request.set("params",args);
            const auto reply=dispatchImpl(request);
            if(reply.has("error")){Json error=Json::object();error.set("error",reply["error"]);return error;}
            return reply["result"];
        }
        // Linked writes must use the live document journal and the reviewed ticket.
        if (name == "project_migrate" && !args.getBool("dryRun", true))
            throw std::runtime_error("Confirm Apply and reopen in the Studio migration review.");
        auto result=ws_.call(name,args,"agent");
        spectraReport_.annotate(name,args,result);
        if(!result.has("error") && (name=="map_open" || name=="map_new")) { ++graphDocumentEpoch_; resetHierarchyFlags(); }
        return result;
    }catch(const std::exception& e){Json out=Json::object();out.set("error",str(e.what()));return out;}
}
Json StudioSession::agentHistoryFacts(Json changes) const{
    Json facts=Json::object(),owners=Json::object();
    const auto owner=[&](const char* name,Json ids,size_t position,const std::string& version){
        Json o=Json::object();o.set("ids",std::move(ids));o.set("position",num(int64_t(position)));o.set("version",str(version));
        owners.set(name,std::move(o));
    };
    Json ids=Json::array();
    for(size_t i=0;i<ws_.map.undoDepth();++i)ids.push(str(std::to_string(ws_.map.undoId(i))));
    for(size_t i=ws_.map.redoDepth();i>0;--i)ids.push(str(std::to_string(ws_.map.redoId(i-1))));
    owner("map",std::move(ids),ws_.map.undoDepth(),historyVersion());
    const auto collect=[&](const char* name,const editor::ProjectHistory& history,const std::string& version){
        Json list=Json::array();
        for(const auto& step:history.steps())list.push(str(step.id));
        owner(name,std::move(list),history.position(),version);
    };
    collect("project",ws_.project.documentHistory,ws_.project.historyVersion());
    collect("assets",assetHistory_,assetHistoryVersion());
    const bool unsaved=ws_.project.rulesDirty||ws_.project.manifestDirty||ws_.project.historyRequiresReload;
    owners.member("project").set("blocked",Json::fromBool(unsaved||ws_.project.dir.empty()));
    facts.set("project",str(ws_.project.dir));facts.set("map",str(ws_.map.path));
    facts.set("safe",Json::fromBool(!stroking_&&!agentRun_.running()));
    facts.set("unsaved",Json::fromBool(unsaved));
    facts.set("owners",std::move(owners));facts.set("changes",std::move(changes));
    return facts;
}
Json StudioSession::agentHistoryLinks(Json changes) const{
    const Json links=agentStep("links",agentHistoryFacts(changes));
    for(size_t i=0;i<links.size();++i)for(const auto& [key,value]:links[i].members())changes.at(i).set(key,value);
    return changes;
}
// Undo and redo of the whole conversation.
Json StudioSession::agentBatchPreviews() const{
    Json facts=agentHistoryFacts(agentChanges_),kinds=Json::object();
    facts.set("tracked",Json::fromBool(!ws_.project.dir.empty()&&!stroking_&&!agentRun_.running()&&!agentBatchFenced_&&
        agentBatchOwnerVersion_==batchOwnerVersion()));
    for(const auto& step:assetHistory_.steps()){
        if(!step.move&&step.files.size()!=1)kinds.set(step.id,str("other"));
        else if(std::any_of(step.files.begin(),step.files.end(),[](const auto& f){return f.reversiblePresence;}))kinds.set(step.id,str("creation"));
    }
    facts.set("assetSteps",std::move(kinds));
    return agentStep("batch",facts);
}
Json StudioSession::shot(const Json& args){sent.clear();for(int once=0;once<1;++once){
            std::string window;
            editor::SceneScreenshotOptions scene;
            try {
                window=agentStep("shot",args).str();
                if(window=="scene" || window=="physis")scene=editor::SceneScreenshotOptions::parse(args,true);
            } catch(const std::exception& e){
                agentServer_.send(m.client,reply(id,error(e.what())).dump(-1));
                continue;
            }
            sent="ok "+window+" "+(window=="game"?args.getStr("device"):"");}return str(sent);}
Json StudioSession::after(const std::string& name,const Json& args,const Json& result,bool sameMap,bool dirty,bool wasDirty,std::vector<std::pair<std::string,std::string>> links,uint64_t before,uint64_t projectBefore,uint64_t assetBefore){
bool changed=false;const bool failed=result.has("error");agentChanges_=Json::array();agentHistoryUnsafe_=agentBatchFenced_=false;
        const bool ownerChanged=ws_.map.historyMark()!=before||ws_.project.documentHistory.version()!=projectBefore||assetHistory_.version()!=assetBefore;
        Json facts=Json::object(),linked=Json::array();
        const auto fact=[&](const char* key,bool value){if(value)facts.set(key,Json::fromBool(true));};
        facts.set("op",str(name));
        for(const auto& [scope,historyId]:links){Json l=Json::array();l.push(str(scope));l.push(str(historyId));linked.push(std::move(l));}
        facts.set("links",std::move(linked));
        fact("failed",failed);fact("ownerChanged",ownerChanged);fact("assetsChanged",assetHistory_.version()!=assetBefore);
        fact("dirtyChanged",dirty!=wasDirty);fact("sameMap",sameMap);
        fact("ownConversation",ws_.project.dir==agentHistoryProject_&&ws_.map.path==agentHistoryMap_);
        fact("asks",args.getStr("mode")=="get");
        fact("unchanged",result.has("changed")&&!result.getBool("changed"));
        fact("nothingMoved",!result["files"].size()&&!result["issues"].size());
        const Json done=agentStep("after",facts);
        if(done.getBool("changed"))changed=true;
        // Map-only Undo all never crosses untracked or non-map changes.
        if(done.getBool("unsafe"))agentHistoryUnsafe_=true;
        if(done.getBool("fenced"))agentBatchFenced_=true;
        if(done["rows"].size()){
            for(const auto& row:done["rows"].items()){
                const auto scope=row[size_t(0)].str(),historyId=row[size_t(1)].str();
                Json c=Json::object();c.set("op",str(name));c.set("args",str(clipText(args.dump(-1),160)));
                c.set("ok",Json::fromBool(!failed));c.set("scope",str(scope));c.set("historyId",str(historyId));
                c.set("sourceProject",str(ws_.project.dir));c.set("sourceMap",str(ws_.map.path));
                if(failed)c.set("error",str(clipText(result.getStr("error"),300)));
                agentChanges_.push(std::move(c));
            }
            if(agentChanges_.size()>2000){agentChanges_.eraseAt(0);agentHistoryUnsafe_=true;agentBatchFenced_=true;}
        }
Json out=Json::array();out.push(Json::fromBool(changed));out.push(Json::fromBool(agentHistoryUnsafe_));out.push(Json::fromBool(agentBatchFenced_));out.push(agentChanges_);return out;}
Json StudioSession::start(const std::string& client,bool wizard,const std::string& prompt,const std::filesystem::path& dir){namespace fs=std::filesystem;Json asked=Json::object();asked.set("wizard",Json::fromBool(wizard));asked.set("prompt",str(prompt));asked.set("project",str(ws_.project.dir));
        // nemimcp of this build, pointed at this Studio's port.
        const fs::path configFile=dir/"mcp.json",taskFile=dir/"task.md",logFile=dir/"run.log";
        asked.set("client",str(client));asked.set("map",str(ws_.map.path));asked.set("goesOn",Json::fromBool(!agentSession_.empty()));
        asked.set("tool",str(mcpTool_));asked.set("engine",str(ws_.engineDir));asked.set("port",str(std::to_string(agentServer_.port())));
        asked.set("configFile",str(configFile.string()));asked.set("resume",str(agentSession_));
        // What the user is looking at right now: the selection and recent errors of the Console.
        Json selected=Json::array(),errors=Json::array();
        const auto ids=selectedObjectIds();
        for(size_t i=0;i<ids.size()&&i<=20;++i){
            const int index=indexFor(ids[i]);
            if(index>=0&&index<int(ws_.map.data.entities.size())){
                const auto& e=ws_.map.data.entities[size_t(index)];
                std::ostringstream line;line<<"#"<<index<<" "<<e.type<<" (owner "<<e.owner<<", x "<<e.x<<", z "<<e.z<<")";
                selected.push(str(line.str()));
            }else selected.push(str(ids[i]));
        }
        for(auto it=ws_.activity.rbegin();it!=ws_.activity.rend()&&errors.size()<8;++it)
            if(it->error)errors.push(str(clipText(it->source+": "+it->text,300)));
        asked.set("selected",std::move(selected));asked.set("errors",std::move(errors));
        const Json start=agentStep("start",asked);
        {std::ofstream(configFile)<<start.getStr("config");}
        {std::ofstream(taskFile)<<start.getStr("task");}
        std::string err;

Json out=Json::array();for(const auto& f:{configFile,taskFile}){std::ifstream in(f,std::ios::binary);out.push(str(std::string(std::istreambuf_iterator<char>(in),{})));}out.push(str(start.getStr("extra")));return out;}
}
int main(){std::mt19937 r(5);auto below=[&](int k){return int(r()%uint32_t(k));};auto pick=[&](std::initializer_list<const char*> l){return std::string(*(l.begin()+below(int(l.size()))));};
 size_t n[6]={},bad[6]={},fine[6]={};const auto odd=[&]{return pick({"null","\"1\"","true","{}","[]","-1","0.5","1.0","1e3"});};
 const char* names[]={"studio_history_capabilities","studio_owner_history_step","studio_save_documents","studio_agent_history_list","studio_agent_history_step","studio_agent_batch_preview","studio_agent_batch_apply","studio_asset_dependencies","studio_asset_recovery_storage","studio_asset_trash_list","studio_asset_trash_restore_review","studio_asset_trash_restore","studio_asset_delete","studio_asset_recovery_quota_set","studio_asset_trash_cleanup_review","studio_asset_move_preview","studio_asset_move_commit","studio_asset_catalog"};
 const char* ops[]={"map_set","rules_set","ai_graph_set","ai_model_set","studio_asset_meta_patch","studio_asset_move_commit","planet_forest_set","planet_forest_move","terraweave_caverns_paint","map_get","view_focus","play_command","unknown","studio_play_review_apply","view_ground","fx_preview"};
 const auto told=[&](int k,const std::string& what,const std::string& a,const std::string& b,bool ok){++n[k];fine[k]+=ok;if(a!=b&&++bad[k]<4)std::cout<<k<<" "<<what.substr(0,900)<<"\n old "<<a.substr(0,700)<<"\n new "<<b.substr(0,700)<<"\n";};
 // policies of all names that are in either text
 for(const auto& f:{"$NEMI_COMPARE/StudioAgentHistoryPolicy.h","$NEMI_COMPARE/sess_before.cpp"}){std::ifstream in(f);std::string t(std::istreambuf_iterator<char>(in),{});std::string w;for(char c:t){if(std::isalnum((unsigned char)c)||c=='_')w+=c;else{if(w.size()>2)told(0,w,was::studioAgentHistoryPolicy(w)+std::to_string(was::studioSceneViewAgentOperation(w)),now::studioAgentHistoryPolicy(w)+std::to_string(now::studioSceneViewAgentOperation(w)),true);w.clear();}}}
 for(int i=0;i<60000;++i){was::StudioSession a;now::StudioSession b;const bool calm=below(3);
  const int depth=below(6),redo=below(4);const auto both=[&](auto f){f(static_cast<base::Stub&>(a));f(static_cast<base::Stub&>(b));};
  std::vector<uint64_t> u,re;for(int k=0;k<depth;++k)u.push_back(k+1);for(int k=0;k<redo;++k)re.push_back(20-k);
  base::Hist ph,ah;for(auto* h:{&ph,&ah}){const int c=below(4);for(int k=0;k<c;++k){base::Step s;s.id=(h==&ph?"p":"a")+std::to_string(k);if(below(2))s.move=1;s.files.resize(size_t(below(8)?1:2));if(!below(12))s.files[0].reversiblePresence=true;h->s.push_back(s);}h->p=size_t(below(c+1));}
  const bool f1=!below(12),f2=!below(12),f3=!below(12),f4=!below(12),f5=!below(12);
  // changes: mostly the true tail of the histories
  Json ch=Json::array();std::vector<std::pair<std::string,std::string>> all;const bool back=below(2);
  const auto tail=[&](const char* scope,const std::vector<std::string>& ids,size_t p){size_t c=size_t(below(3));if(back){c=std::min(c,p);for(size_t k=p-c;k<p;++k)all.emplace_back(scope,ids[k]);}else{c=std::min(c,ids.size()-p);for(size_t k=p;k<p+c;++k)all.emplace_back(scope,ids[k]);}};
  std::vector<std::string> mi,pi,ai;for(auto k:u)mi.push_back(std::to_string(k));for(auto it=re.rbegin();it!=re.rend();++it)mi.push_back(std::to_string(*it));for(auto& s:ph.s)pi.push_back(s.id);for(auto& s:ah.s)ai.push_back(s.id);
  tail("map",mi,u.size());tail("project",pi,ph.p);tail("assets",ai,ah.p);if(!below(6)&&all.size()>1)std::swap(all[0],all[1]);if(!below(10))all.push_back({pick({"map","project","assets","untracked"}),pick({"1","p0","a0","","77"})});
  for(auto& [s,id]:all){Json c=Json::object();c.set("op",base::str(ops[below(16)]));c.set("ok",Json::fromBool(below(30)));c.set("scope",base::str(s));c.set("historyId",base::str(id));c.set("sourceProject",base::str(below(40)?"p":"q"));c.set("sourceMap",base::str(below(40)?"m":"k"));ch.push(c);}
  both([&](base::Stub& s){s.ws_.map.u=u;s.ws_.map.r=re;s.ws_.project.documentHistory=ph;s.assetHistory_=ah;s.stroking_=f1;s.agentRun_.r=f2;s.agentBatchFenced_=f3;s.ws_.project.rulesDirty=f4;s.ws_.project.historyRequiresReload=f5;s.agentChanges_=ch;s.agentAssetTransfer_.emplace();});
  {Json x=Json::array(),y=Json::array();for(const auto& c:ch.items())x.push(a.agentHistoryLink(c));x.push(a.agentBatchPreview(false));x.push(a.agentBatchPreview(true));y=b.agentHistoryLinks(ch);const auto t=b.agentBatchPreviews();y.push(t[size_t(0)]);y.push(t[size_t(1)]);told(1,ch.dump(-1),x.dump(-1),y.dump(-1),t[size_t(0)].getBool("available")||t[size_t(1)].getBool("available"));}
  // a call
  {std::string t="{\"expectedProject\":\""+std::string(below(40)?"p":"q")+"\"";const auto f=[&](const char* k,const std::string& v){if(below(calm?30:4))t+=std::string(",\"")+k+"\":"+(below(calm?60:8)?v:odd());};
   f("confirmed",below(10)?"true":"false");f("scope","\""+pick({"map","project","assets","assets","x"})+"\"");f("direction","\""+pick({"undo","redo","undo","redo","left"})+"\"");if(!below(4))f("modelFolder","true");f("expectedMap","\"m\"");f("expectedOwnerVersion","\"bo\"");
   f("expectedVersion",below(3)?"\"av\"":"\"hv\"");f("offset",std::to_string(below(4)?below(5):below(70000)-3));f("limit",std::to_string(below(4)?1+below(100):below(210)));if(below(2))f("depth",std::to_string(below(18)));if(below(2))f("expectedToken","\"z\"");f("guid","\""+pick({"g1","g2","g3","zz","long"})+"\"");
   f("ids","[1]");f("id","\"i\"");f("token","\"tk\"");f("expectedMiB","5");f("quotaMiB",std::to_string(below(1200000)));f("guids","[\"g1\",\"g2\"]");f("destination","\"d\"");
   std::string d="[";for(int k=0,c=below(6)?2:below(4);k<c;++k)d+=std::string(k?",":"")+"{\"id\":"+(below(12)?std::to_string(k):odd())+",\"action\":\""+pick({"import","keep-both","skip","import","skip","replace"})+"\"}";f("decisions",d+"]");t+="}";
   const auto p=Json::parse(t);const std::string name=names[below(18)];const auto go=[&](auto& s){const auto x=s.agentLinkedCall(name,p);std::string o=x.dump(-1);for(auto& l:s.log)o+="\n"+l;return o+(s.agentAssetTransfer_?"T":"F")+std::to_string(s.agentHistoryUnsafe_);};auto x=go(a),y=go(b);if(name=="studio_asset_dependencies"){if(x.rfind("{\"error",0)==0&&y.rfind("{\"error",0)==0){x=y="{\"error\"";}std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());}told(2,name+t,x,y,x.find("\"error\"")==std::string::npos);}
  {std::string t="{";const auto f=[&](const char* k,const std::string& v,int one){if(!below(one))t+=(t.size()>1?",\"":"\"")+std::string(k)+"\":"+(below(20)?v:odd());};
   f("window","\""+pick({"all","scene","game","physis","x","scene game"})+"\"",2);f("clean",below(3)?"false":"true",4);f("device","\""+pick({"phone",""})+"\"",5);for(auto k:{"width","height"})f(k,std::to_string(200+below(900)),6);for(auto k:{"x","y","z","distance","pitch","yaw"})f(k,std::to_string(below(3)),8);t+="}";
   const auto p=Json::parse(t);const auto x=a.shot(p).str(),y=b.shot(p).str();told(3,t,x,y,x[0]=='o');}
  {std::vector<std::pair<std::string,std::string>> links;for(int k=below(3);k;--k)links.emplace_back(pick({"map","map","project","assets"}),std::to_string(k));const std::string name=ops[below(16)];
   const auto res=Json::parse(pick({"{}","{}","{\"error\":\"why\"}","{\"changed\":false}","{\"changed\":true}","{\"files\":[1]}","{\"changed\":0}"}));const auto args=Json::parse(pick({"{}","{\"mode\":\"get\"}","{\"long\":\"xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\"}"}));
   const bool sm=below(8),d1=below(2),d2=below(4)?d1:!d1;const uint64_t m0=5-uint64_t(!below(2)),p0=1-uint64_t(!below(4)),a0=1-uint64_t(!below(4));if(!below(10))both([](base::Stub& s){s.agentHistoryMap_="other";});
   const auto x=a.after(name,args,res,sm,d1,d2,links,m0,p0,a0).dump(-1),y=b.after(name,args,res,sm,d1,d2,links,m0,p0,a0).dump(-1);told(4,name+res.dump(-1),x,y,true);}
  if(i<4000){std::vector<std::string> sel;for(int k=below(25);k;--k)sel.push_back(std::to_string(below(8)-1));std::vector<base::Act> acts;for(int k=below(14);k;--k)acts.push_back({below(3)>0,"s\"rc",std::string(size_t(below(2)?5:400),'e')+"\n"});const std::string sess=below(2)?"":"se'ss";const bool saved=below(3);
   both([&](base::Stub& s){s.sel=sel;s.ws_.activity=acts;s.agentSession_=sess;if(!saved)s.ws_.map.path.clear();s.ws_.map.data.entities={{"tank",1,1.5f,2.f/3},{"ai\"r",-1,1e7f,-0.f},{"",3,123456.7f,1e-7f},{"x",0,5,6}};});
   const std::string client=below(2)?"codex":"claude-code",prompt="Сделай \"так\"\n\\ $x";const bool wiz=!below(4);std::filesystem::create_directories("out");told(5,client,a.start(client,wiz,prompt,"out").dump(-1),b.start(client,wiz,prompt,"out").dump(-1),true);}
 }
 const char* t[]={"policies","steps and batches","calls","pictures","after a call","starts"};for(int k=0;k<6;++k)std::cout<<t[k]<<": "<<n[k]<<" compared, "<<fine[k]<<" accepted, "<<bad[k]<<" differ\n";}

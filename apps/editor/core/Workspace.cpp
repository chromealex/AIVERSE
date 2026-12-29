#include "ModelingOps.h"
#include "ModelingImageOps.h"
#include "ShellCommand.h"
#include "Workspace.h"
#include "apps/editor/fledge/TimeSeries.h"
#include "PhysisNatureCommandSchema.h"
#include "StudioPlayTools.h"
#include <nemilib/runtime/WorkBudget.h>
#include "ShaderGraphOps.h"
#include "GraphOps.h"
#include "AiGraphOps.h"
#include "FeatureGateOps.h"
#include "PulseOps.h"
#include "AnimationOps.h"
#if NEMI_MOTION_DIRECTOR
#include "MotionDirectorOps.h"
#endif
#if NEMI_VIDEO_MOCAP
#include "MocapOps.h"
#endif
#include "GeometryOps.h"
#include "engine/actor/ActorModule.h"
#include "ScenarioOps.h"
#include "SchemaOps.h"
namespace nemi::editor { void registerActorOps(Workspace& ws); void registerWorldPersistenceOps(Workspace& ws); }
#include "OnlineOps.h"
namespace nemi::editor { void registerTimeTravelOps(Workspace& ws); }  // time-travel debugger
namespace nemi::editor { void registerGroundOps(Workspace& ws); }      // soft ground and soft bodies (engine/world/ground)
namespace nemi::editor { void registerMechanicComposerOps(Workspace& ws); }    // mechanics from a description (engine/playtest/MechanicComposer.h)
namespace nemi::editor { void registerNeuralMaterialOps(Workspace& ws); }   // maps compressed by a network (docs/neural-materials.md)
namespace nemi::editor { void registerWorldShardOps(Workspace& ws); }   // one world on several servers (engine/net/shard)
namespace nemi::editor { void registerLiquaOps(Workspace& ws); }       // liqua-fluids (engine/fluid)
namespace nemi::editor { void registerPlaytestOps(Workspace& ws); }    // agent playtest (docs/playtest.md)
namespace nemi::editor { void registerSoftlockOps(Workspace& ws); }    // "cannot get stuck" map proof (docs/softlock-check.md)
namespace nemi::editor { void registerUiOps(Workspace& ws); }
#include "VideoOps.h"        // video_* (REEL: codecs, file info, picture at a time)
#include "SplatOps.h"        // splat_* (scans: list, info, .aspl convert, preview, place)
#include "SimTools.h"
#include "apps/editor/Devices.h"
#include "TerraWeaveOps.h"
#include "TerrainOps.h"
#include "GenOps.h"
#include "BalanceOps.h"
#include "NumberOps.h"
#include "XrOps.h"
#include "LightOps.h"
namespace nemi::editor { void registerPhysisOps(Workspace&); }
#include "ScriptOps.h"
#include "PostFxOps.h"
#include "LightBakeOps.h"   // agent-lightbake
#include "HumanCreatorOps.h"   // VIVID human_* ops
#include "PlanetOps.h"
#include "OverlayOps.h"
#include "WizardOps.h"
#include "FxOps.h"
#include "FledgeOps.h"
#include "MaterialOps.h"
#include "DeviceLinkOps.h"
#include "NativeBuildOps.h"
#include "Projects.h"
#include "ProjectFile.h"
#include "ProjectFileEdits.h"
#include "ProjectHistoryPersistence.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#if !defined(_WIN32)
#include <sys/wait.h>
#endif
#include "engine/pack/FileCopy.h"
#include "engine/sim/Simulation.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "apps/editor/fledge/BuildSettings.h"
#include "engine/platform/GpuSettings.h"

namespace fs = std::filesystem;

namespace nemi::editor {

// ================================================================= json paths

namespace {
struct PathPart { std::string key; long index = -1; };
std::vector<PathPart> splitPath(const std::string& path) {
    std::vector<PathPart> out;
    std::string cur;
    for (size_t i = 0; i <= path.size(); ++i) {
        char c = i < path.size() ? path[i] : '.';
        if (c == '.' || c == '/') { if (!cur.empty()) out.push_back({cur}); cur.clear(); continue; }
        if (c == '[') {
            if (!cur.empty()) out.push_back({cur});
            cur.clear();
            size_t e = path.find(']', i);
            if (e == std::string::npos) break;
            out.push_back({"", std::atol(path.substr(i + 1, e - i - 1).c_str())});
            i = e;
            continue;
        }
        cur += c;
    }
    return out;
}
} // namespace

Json* jsonPath(Json& j, const std::string& path, bool create) {
    Json* cur = &j;
    for (auto& p : splitPath(path)) {
        if (p.index >= 0) {
            if (!cur->isArray()) { if (!create) return nullptr; *cur = Json::array(); }
            while (create && cur->size() <= size_t(p.index)) cur->push(Json());
            if (size_t(p.index) >= cur->size()) return nullptr;
            cur = &cur->at(size_t(p.index));
        } else {
            if (!cur->isObject()) { if (!create) return nullptr; *cur = Json::object(); }
            Json* n = cur->find(p.key);
            if (!n) { if (!create) return nullptr; n = &cur->set(p.key, Json()); }
            cur = n;
        }
    }
    return cur;
}
const Json* jsonPath(const Json& j, const std::string& path) { return jsonPath(const_cast<Json&>(j), path, false); }

namespace {
Json str(const std::string& s) { return Json::string(s); }
Json num(double v) { return Json::number(v, 3); }
Json schema(const char* text) { return Json::parse(text); }
float pf(const Json& p, const char* k, float def = 0) { return p.has(k) ? float(p[k].toDouble(def)) : def; }
int pi(const Json& p, const char* k, int def = 0) { return p.has(k) ? int(std::lround(p[k].toDouble(def))) : def; }

} // namespace

// ================================================================= project

std::string Project::rulesPath() const { return dir + "/" + manifest.getStr("rules", "rules.json"); }

bool Project::load(const std::string& d, std::string* err) {
    try {
        recoverProjectFileEdits(d);
        if(fs::exists(fs::path(d)/".aiverse-cache"/"studio-history-batch"))
            throw std::runtime_error("Pending coordinated asset history recovery; open in native Studio");
        auto manifestText = readProjectFileBytes(fs::path(d)/"game.json");
        Json m;
        try {m=Json::parse(manifestText);}
        catch(const JsonError& e){throw JsonError(d+"/game.json: "+e.what());}
        JsonOrigin origin;
        Json r = composeJson(d + "/" + m.getStr("rules", "rules.json"), fileReader(), &origin);
        auto rawRulesText=origin.text;
        {   // what saveRules would write for each file now: a save rewrites only the files an edit changed
            auto parts = splitComposed(r, origin);
            for (size_t i = 0; i < parts.size(); ++i) origin.text[i] = parts[i].second.dump() + "\n";
        }
        game::Rules parsed;
        if(m.getStr("module", "game")=="actor")actor::readConfig(r);else parsed=game::loadRules(r);   // == actorSession() of the manifest being loaded
        dir = d; manifest = std::move(m); rulesJson = std::move(r); rulesOrigin = std::move(origin); rules = std::move(parsed);
        savedRulesText=std::move(rawRulesText);savedManifestText=std::move(manifestText);
        rulesError.clear();
        rulesDirty = manifestDirty = false;
        documentHistory=ProjectHistory{};historyRequiresReload=false;
        savedHistoryCheckpoint.reset();historyPersistenceWarning.clear();
        try{
            savedHistoryCheckpoint=readProjectHistoryCheckpoint(dir);
            if(savedHistoryCheckpoint){
                ProjectHistoryBaseline baseline;
                const auto root=fs::canonical(dir);
                baseline.emplace("game.json",*savedManifestText);
                for(size_t i=0;i<rulesOrigin.files.size();++i)
                    baseline.emplace(fs::canonical(rulesOrigin.files[i]).lexically_relative(root).generic_string(),savedRulesText.at(i));
                documentHistory=decodeProjectHistory(dir,*savedHistoryCheckpoint,baseline);
            }
        }catch(const std::exception& e){historyPersistenceWarning=e.what();}
        return true;
    } catch (const std::exception& e) {
        if (err) *err = e.what();
        return false;
    }
}
bool Project::reloadRules() {
    try { if(actorSession()){actor::readConfig(rulesJson);rules=game::Rules{};}else rules = game::loadRules(rulesJson); rulesError.clear(); return true; }
    catch (const std::exception& e) { rulesError = e.what(); return false; }
}
void Project::applyHistoryTransaction(const std::vector<ProjectFileEdit>& edits,ProjectHistory next){
    if(next.versionToken()==documentHistory.versionToken()){
        applyProjectFileEdits(dir,edits);return;
    }
    auto plan=edits;
    auto checkpoint=prepareProjectHistoryCheckpoint(dir,savedHistoryCheckpoint,next);
    // Initialization is a safe empty baseline, even if publication fails.
    if(!savedHistoryCheckpoint)savedHistoryCheckpoint=checkpoint.before;
    auto bytes=checkpoint.after;
    plan.push_back(std::move(checkpoint));
    applyProjectFileEdits(dir,plan);
    documentHistory=std::move(next);savedHistoryCheckpoint=std::move(bytes);
    historyPersistenceWarning.clear();
}
std::vector<ProjectFileEdit> Project::stageDirtySave(){
    if(!rulesDirty&&!manifestDirty)return {};
    if(dir.empty()||!savedManifestText)throw std::runtime_error("Project documents must be loaded before saving");
    const auto previous=Json::parse(*savedManifestText);
    const bool topology=previous.getStr("rules","rules.json")!=manifest.getStr("rules","rules.json")||
                        previous.getStr("module","game")!=manifest.getStr("module","game");
    if(rulesDirty&&(topology||historyRequiresReload))
        throw std::runtime_error("Reopen after changing the rules source or module before saving rules");
    auto manifestBytes=*savedManifestText;
    if(manifestDirty&&previous.dump()!=manifest.dump())manifestBytes=manifest.dump()+"\n";
    std::vector<ProjectFileEdit> edits={{fs::path(dir)/"game.json",*savedManifestText,manifestBytes}};
    if(rulesDirty){
        const auto parts=splitComposed(rulesJson,rulesOrigin);
        if(rulesOrigin.files.empty()||parts.size()!=savedRulesText.size()||
           fs::weakly_canonical(rulesOrigin.files.front())!=fs::weakly_canonical(rulesPath()))
            throw std::runtime_error("Rules file set changed; reopen the project");
        for(size_t i=0;i<parts.size();++i){
            const auto normalized=parts[i].second.dump()+"\n";
            const auto before=savedRulesText.at(i);
            const auto after=rulesOrigin.text.at(i)==normalized?before:normalized;
            edits.push_back({parts[i].first,before,after});
            savedRulesText[i]=after;rulesOrigin.text[i]=normalized;
        }
    }else if(manifestDirty&&!topology){
        for(size_t i=0;i<rulesOrigin.files.size();++i){
            const auto& bytes=savedRulesText.at(i);edits.push_back({rulesOrigin.files[i],bytes,bytes});
        }
    }
    auto next=documentHistory;
    next.record(std::vector<ProjectFileEdit>(edits),{});
    if(next.versionToken()!=documentHistory.versionToken()){
        auto checkpoint=prepareProjectHistoryCheckpoint(dir,savedHistoryCheckpoint,next);
        savedHistoryCheckpoint=checkpoint.after;
        edits.push_back(std::move(checkpoint));
        documentHistory=std::move(next);historyPersistenceWarning.clear();
    }
    savedManifestText=std::move(manifestBytes);
    if(manifestDirty&&topology)historyRequiresReload=true;
    rulesDirty=false;manifestDirty=false;
    return edits;
}
bool Project::saveRules(std::string* err,const std::string& historyLabel,const ProjectFileEdit* newFile) {
    try {
        if(!savedManifestText||rulesOrigin.files.empty())
            throw std::runtime_error("Project documents must be loaded before saving rules");
        const auto parts=splitComposed(rulesJson,rulesOrigin);
        if(parts.size()!=savedRulesText.size() || fs::weakly_canonical(rulesOrigin.files.front())!=fs::weakly_canonical(rulesPath()))
            throw std::runtime_error("Rules file set changed; reopen the project");
        auto nextRaw=savedRulesText;
        auto nextNormalized=rulesOrigin.text;
        std::vector<ProjectFileEdit> edits={{fs::path(dir)/"game.json",*savedManifestText,*savedManifestText}};
        for(size_t i=0;i<parts.size();++i) {
            const auto text=parts[i].second.dump()+"\n";
            const auto& before=savedRulesText.at(i);
            const auto after=rulesOrigin.text.at(i)==text?before:text;
            edits.push_back({parts[i].first,before,after});
            nextRaw[i]=after;nextNormalized[i]=text;
        }
        const std::string noHistory;
        auto history=documentHistory;
        history.record(std::vector<ProjectFileEdit>(edits),historyRequiresReload?noHistory:historyLabel);
        if (newFile) {
            if (!newFile->createOnly) throw std::runtime_error("Expected a new project file");
            edits.push_back(*newFile);
        }
        applyHistoryTransaction(edits,std::move(history));
        savedRulesText=std::move(nextRaw);rulesOrigin.text=std::move(nextNormalized);
        rulesDirty=false;
        return true;
    } catch(const std::exception& e) {if(err)*err=e.what();return false;}
}
std::vector<std::string> Project::rulesFiles() const {
    std::vector<std::string> out;
    for (auto& f : rulesOrigin.files) out.push_back(fs::path(f).lexically_relative(dir).generic_string());
    if (out.empty()) out.push_back(manifest.getStr("rules", "rules.json"));
    return out;
}
bool Project::saveManifest(std::string* err,const std::string& historyLabel) {
    try {
        if(!savedManifestText)throw std::runtime_error("Project manifest must be loaded before saving");
        const auto previous=Json::parse(*savedManifestText);
        const auto normalized=manifest.dump();
        auto next=previous.dump()==normalized?*savedManifestText:normalized+"\n";
        const bool topology=previous.getStr("rules","rules.json")!=manifest.getStr("rules","rules.json")||
                            previous.getStr("module","game")!=manifest.getStr("module","game");
        const bool mapList=previous["maps"].dump()!=manifest["maps"].dump();
        std::vector<ProjectFileEdit> edits={{fs::path(dir)/"game.json",*savedManifestText,next}};
        // A recorded manifest edit must include exact rules dependencies, so
        // history cannot silently restore a manifest against external rule edits.
        const bool tracked=!historyLabel.empty()&&!historyRequiresReload&&!topology&&!mapList;
        if(tracked)for(size_t i=0;i<rulesOrigin.files.size();++i){
            const auto& bytes=savedRulesText.at(i);
            edits.push_back({rulesOrigin.files[i],bytes,bytes});
        }
        const std::string noHistory;
        auto history=documentHistory;
        history.record(std::vector<ProjectFileEdit>(edits),tracked?historyLabel:noHistory);
        applyHistoryTransaction(edits,std::move(history));
        savedManifestText=std::move(next);manifestDirty=false;
        if(topology){historyRequiresReload=true;}
        return true;
    } catch(const std::exception& e){if(err)*err=e.what();return false;}
}
std::string Project::historyVersion() const {
    return dir+"|project|"+documentHistory.versionToken();
}
Json Project::historyStatus() const {
    Json out=Json::object(),steps=Json::array();
    size_t i=0;
    for(const auto& entry:documentHistory.steps()){
        Json row=Json::object();row.set("label",str(entry.label));
        row.set("done",Json::fromBool(i++<documentHistory.position()));steps.push(std::move(row));
    }
    out.set("scope",str("project"));out.set("steps",std::move(steps));
    out.set("persistent",Json::fromBool(true));
    if(!historyPersistenceWarning.empty())out.set("persistenceWarning",str(historyPersistenceWarning));
    out.set("position",Json::number(int64_t(documentHistory.position())));
    out.set("bytes",Json::number(int64_t(documentHistory.bytes())));
    out.set("maxSteps",Json::number(int64_t(ProjectHistory::MaxSteps)));
    out.set("maxBytes",Json::number(int64_t(ProjectHistory::MaxBytes)));
    out.set("version",str(historyVersion()));
    const bool blocked=dir.empty()||rulesDirty||manifestDirty||historyRequiresReload;
    out.set("canUndo",Json::fromBool(!blocked&&documentHistory.canUndo()));
    out.set("canRedo",Json::fromBool(!blocked&&documentHistory.canRedo()));
    if(blocked)out.set("blockedReason",str(historyRequiresReload?"Reopen after changing rules source or module":"Open a project and save pending changes first"));
    return out;
}
std::vector<ProjectFileEdit> Project::stageHistoryStep(bool redo) {
        if(dir.empty()||rulesDirty||manifestDirty||historyRequiresReload||!savedManifestText)
            throw std::runtime_error("Project history requires an open, saved project with unchanged rules source");
        const auto& entry=documentHistory.next(redo);
        auto edits=redo?entry.files:reverseProjectFileEdits(entry.files);
        // Refuse unsaved owner mutations, even if a caller forgot to set a dirty flag.
        if(manifest.dump()!=Json::parse(*savedManifestText).dump())throw std::runtime_error("Unsaved manifest changes");
        const auto current=splitComposed(rulesJson,rulesOrigin);
        if(current.size()!=rulesOrigin.files.size()||edits.size()!=current.size()+1)
            throw std::runtime_error("Project history dependency set changed");
        std::map<fs::path,const ProjectFileEdit*> target;
        for(const auto& edit:edits){
            if(!target.emplace(edit.path.lexically_normal(),&edit).second)
                throw std::runtime_error("Duplicate project history dependency");
        }
        const auto manifestEdit=target.at((fs::path(dir)/"game.json").lexically_normal());
        if(manifestEdit->before!=*savedManifestText)throw std::runtime_error("Manifest history baseline changed");
        for(size_t i=0;i<current.size();++i){
            if(current[i].second.dump()+"\n"!=rulesOrigin.text.at(i)||
                target.at(fs::path(current[i].first).lexically_normal())->before!=savedRulesText.at(i))
                throw std::runtime_error("Rules history baseline changed");
        }
        // Validate the complete target document with the same composition and
        // game/actor loader BEFORE any disk writes, using only the typed plan.
        auto nextManifest=Json::parse(manifestEdit->after);
        if(!nextManifest.isObject()||
           nextManifest.getStr("rules","rules.json")!=manifest.getStr("rules","rules.json")||
           nextManifest.getStr("module","game")!=manifest.getStr("module","game")||
           nextManifest["maps"].dump()!=manifest["maps"].dump())
            throw std::runtime_error("Project history topology changed");
        JsonOrigin nextOrigin;
        auto nextRules=composeJson(rulesPath(),[&](const std::string& path,std::string& out){
            const auto it=target.find(fs::path(path).lexically_normal());
            if(it==target.end()||it->second==manifestEdit)return false;
            out=it->second->after;return true;
        },&nextOrigin);
        if(nextOrigin.files!=rulesOrigin.files)throw std::runtime_error("Project history rules include set changed");
        auto nextRaw=nextOrigin.text;
        const auto parts=splitComposed(nextRules,nextOrigin);
        for(size_t i=0;i<parts.size();++i)nextOrigin.text[i]=parts[i].second.dump()+"\n";
        game::Rules nextParsed;
        if(actorSession())actor::readConfig(nextRules);else nextParsed=game::loadRules(nextRules);
        auto nextManifestText=manifestEdit->after;
        manifest=std::move(nextManifest);rulesJson=std::move(nextRules);
        rulesOrigin=std::move(nextOrigin);savedRulesText=std::move(nextRaw);
        savedManifestText=std::move(nextManifestText);rules=std::move(nextParsed);
        rulesError.clear();documentHistory.advance(redo);
        return edits;
}
bool Project::historyStep(bool redo,const std::string& expectedVersion,std::string* err){
    try{
        if(expectedVersion!=historyVersion())throw std::runtime_error("Project history changed; refresh before navigating");
        Project staged=*this;
        const auto edits=staged.stageHistoryStep(redo);
        applyHistoryTransaction(edits,std::move(staged.documentHistory));
        staged.documentHistory=std::move(documentHistory);
        staged.savedHistoryCheckpoint=std::move(savedHistoryCheckpoint);
        staged.historyPersistenceWarning=std::move(historyPersistenceWarning);
        *this=std::move(staged);
        return true;
    }catch(const std::exception& e){if(err)*err=e.what();return false;}
}

// ================================================================= workspace

Workspace::Workspace() { registerFledgeOps(*this, "lens"); registerGeometryOps(*this); registerModelingOps(*this); registerModelingImageOps(*this); registerAnimationOps(*this);
#if NEMI_MOTION_DIRECTOR
    registerMotionDirectorOps(*this); registerFledgeOps(*this, "motion");   // 4.1.0 preview
#endif
#if NEMI_VIDEO_MOCAP
    registerMocapOps(*this);            // 4.2.0 preview, off by default
#endif
    registerShaderGraphOps(*this); registerActorOps(*this); registerWorldPersistenceOps(*this); registerCoreOps(); registerFledgeOps(*this, "documents"); registerFledgeOps(*this, "projects"); registerFledgeOps(*this, "links"); registerFledgeOps(*this, "map"); registerFledgeOps(*this, "objects"); registerFledgeOps(*this, "port"); registerFledgeOps(*this, "packages"); registerFledgeOps(*this, "tiles"); registerFledgeOps(*this, "terrain"); registerTerraWeaveOps(*this); registerGenOps(*this); registerFledgeOps(*this, "project"); registerBalanceOps(*this); registerNumberOps(*this); registerFledgeOps(*this, "haptics"); registerFledgeOps(*this, "neural"); registerXrInspectors(); registerFledgeOps(*this, "xr"); registerFledgeOps(*this, "sound"); registerFledgeOps(*this, "voice"); registerLightOps(*this); registerPhysisOps(*this); registerFxOps(*this); registerOverlayOps(*this); registerFledgeOps(*this, "overlay"); registerFledgeOps(*this, "branding"); registerDeviceLinkOps(*this); registerPlanetOps(*this); registerFledgeOps(*this, "scenario"); registerSchemaOps(*this); registerMaterialOps(*this); registerPostFxOps(*this); registerFledgeOps(*this, "scripts"); registerFledgeOps(*this, "cloud"); registerNativeBuildOps(*this); registerFledgeOps(*this, "strategic"); registerUiOps(*this); registerFledgeOps(*this, "language"); registerVideoOps(*this); registerSplatOps(*this); registerFledgeOps(*this, "fields"); registerFledgeOps(*this, "raid"); registerFledgeOps(*this, "routes"); registerFledgeOps(*this, "roads"); registerFledgeOps(*this, "fog"); registerFledgeOps(*this, "water"); registerWizardOps(*this); registerLightBakeOps(*this); registerHumanCreatorOps(*this); registerFledgeOps(*this, "building"); registerGraphOps(*this); registerAiGraphOps(*this);
#ifdef NEMI_BATTLE_OPS
    registerFledgeOps(*this, "battle");
#endif
    registerFledgeOps(*this, "net");
    registerOnlineOps(*this);
    registerFledgeOps(*this, "mods");
    registerPlaytestOps(*this);
    registerSoftlockOps(*this);
    registerTimeTravelOps(*this);
    registerLiquaOps(*this);
    registerFledgeOps(*this, "heat");
    registerGroundOps(*this);
    registerMechanicComposerOps(*this);
    registerNeuralMaterialOps(*this);
    registerWorldShardOps(*this);
    // Discoverable, genre-independent SpectraFX native Studio tools.
    // Headless MCP hosts retain the schemas but receive an explicit
    // no-native-viewport error from spectraPreview().
    registerOp({"fx_asset_check",
        "Check an indexed model or texture GUID using native Studio CPU decoding; does not verify GPU upload.",
        Json::parse(R"({"properties":{"guid":{"type":"string"}},"required":["guid"]})"),
        [this](const Json& p)->Json {return spectraAssetCheck(p);}});
    registerOp({"fx_replay_prepare",
        "Prepare a native SpectraFX replay at an exact tick with optional CPU RNG seed, Metal allocation seed or Metal shader seed. Poll fx_replay_status until replayReady.",
        Json::parse(R"({"properties":{"tick":{"type":"integer","minimum":0,"maximum":3600},"parameters":{"type":"object"},"seed":{"type":"integer","minimum":0,"maximum":2147483647},"gpuAllocationSeed":{"type":"integer","minimum":0,"maximum":2147483647},"gpuShaderSeed":{"type":"integer","minimum":0,"maximum":4294967295}},"required":["tick"]})"),
        [this](const Json& p)->Json {
            Json request=p;request.set("action",Json::string("replayPrepare"));
            return spectraPreview(request);
        }});
    registerOp({"fx_checkpoint_file",
        "Transfer SPFT checkpoint in ordered 32 KiB hex chunks; import runs on render owner.",
        Json::parse(R"({"properties":{"action":{"type":"string","enum":["checkpointFileBegin","checkpointFileAppend","checkpointFileExport","checkpointFileRead","checkpointFileImport","checkpointFileCancel"]},"offset":{"type":"integer","minimum":0,"maximum":1048600},"chunk":{"type":"string","maxLength":65536},"transferId":{"type":"integer","minimum":1}},"required":["action"]})"),
        [this](const Json& p)->Json {
            const auto action=p.getStr("action");
            if(action!="checkpointFileBegin"&&action!="checkpointFileAppend"&&action!="checkpointFileExport"&&action!="checkpointFileRead"&&action!="checkpointFileImport"&&action!="checkpointFileCancel")throw std::runtime_error("Invalid checkpoint file action");
            return spectraPreview(p);
        }});
    registerOp({"fx_checkpoint_timeline",
        "Save or restore a paused Metal preview checkpoint; poll fx_replay_status for completion.",
        Json::parse(R"({"properties":{"action":{"type":"string","enum":["checkpointSave","checkpointRestore","checkpointCancel","status"]},"checkpointId":{"type":"integer","minimum":1}},"required":["action"]})"),
        [this](const Json& p)->Json {
            const auto action=p.getStr("action");
            if(action!="checkpointSave"&&action!="checkpointRestore"&&action!="checkpointCancel"&&action!="status")throw std::runtime_error("Invalid checkpoint action");
            return spectraPreview(p);
        }});
    registerOp({"fx_replay_status",
        "Read native SpectraFX replay readiness, tick, GPU seed retry state and backend. Requires a running Studio FX viewport.",
        Json::parse(R"({"properties":{}})"),
        [this](const Json&)->Json {
            Json request=Json::object();request.set("action",Json::string("status"));
            return spectraPreview(request);
        }});
    registerOp({"fx_replay_capture",
        "Queue or poll a bounded native SpectraFX JPEG capture. Use action=capture with requireReplayReady=true; then action=captureStatus. Provenance is request-time, not exact GPU frame completion.",
        Json::parse(R"({"properties":{"action":{"type":"string","enum":["capture","captureStatus","captureCancel"]},"maxSide":{"type":"integer","minimum":64,"maximum":1024},"requireReplayReady":{"type":"boolean"},"captureId":{"type":"integer","minimum":1}},"required":["action"]})"),
        [this](const Json& p)->Json {
            const std::string action=p.getStr("action");
            if(action!="capture"&&action!="captureStatus"&&action!="captureCancel")
                throw std::runtime_error("fx_replay_capture: invalid action");
            return spectraPreview(p);
        }});
}
Workspace::~Workspace() { if (buildThread_.joinable()) buildThread_.join(); }

namespace {
std::string shellQuote(const std::string& s) {
#if defined(_WIN32)
    return "\"" + s + "\"";
#else
    std::string o = "'";
    for (char c : s) { if (c == '\'') o += "'\\''"; else o += c; }
    return o + "'";
#endif
}
} // namespace

static std::string stamp(const char* fmt);

void Workspace::startBuild(const std::string& target, const std::string& config, const std::string& extraArgs, const std::string& outputDir) {
    if (project.dir.empty()) throw std::runtime_error("no game is open");
    if (map.dirty && !map.path.empty() && !building_) map.save(map.path, nullptr);
    const bool estimate = extraArgs.find("--estimate") != std::string::npos;   // the Build window's size estimate: one file, overwritten
    startTool("--target " + target + " --config " + config + (extraArgs.empty() ? "" : " " + extraArgs) +
              (outputDir.empty() ? "" : " --out " + shellQuote(outputDir)), estimate ? "estimate" : "build-" + target, true);
}

namespace {
// Progress lines rewritten with '\r' (sdkmanager, emsdk, curl): keep only what was printed last.
std::string lastSegment(const std::string& line) {
    std::string body = line, nl;
    while (!body.empty() && (body.back() == '\n' || body.back() == '\r')) { if (body.back() == '\n') nl = "\n"; body.pop_back(); }
    size_t cr = body.rfind('\r');
    return (cr == std::string::npos ? body : body.substr(cr + 1)) + nl;
}
} // namespace

void Workspace::startTool(const std::string& args, const std::string& label, bool withProject) {
    if (building_) throw std::runtime_error("a build is already running");
    if (withProject && project.dir.empty()) throw std::runtime_error("no game is open");
    startCommand(shellQuote(buildTool) + (withProject ? " --project " + shellQuote(project.dir) : std::string()) + " --engine " + shellQuote(engineDir) + " " + args,
                 "$ nemibuild " + args, label);
}

static const char* const kCannotCancel = "this run cannot be cancelled here (a command started from a console window)";

bool Workspace::cancelBuild() {
    std::lock_guard<std::mutex> lk(buildMutex_);
    // past EOF the command's own result stands; before it starts, one Cancel is applied when it opens
    if (!building_ || buildReadDone_ || (buildCancelled_ && !buildPipe_)) return false;
    // a second Cancel while it still runs escalates (SIGKILL on macOS/Linux)
    if (buildPipe_ && !shellCancel(buildPipe_, buildCancelled_)) throw std::runtime_error(kCannotCancel);
    buildCancelled_ = true;   // the run ends with === CANCELLED === once its processes are gone
    return true;
}

void Workspace::appendBuildLog(const std::string& line) {
    if (building_) return;
    std::lock_guard<std::mutex> lk(buildMutex_);
    buildLog_ += line + "\n";
}

Json Workspace::buildLogChunk(int64_t requestedFrom, int64_t expectedRun) {
    std::lock_guard<std::mutex> lock(buildMutex_);
    const bool running = building_.load();
    const int runs = runCount_.load();
    const int64_t run = int64_t(runs) + (running ? 1 : 0);
    size_t from = size_t(std::clamp<int64_t>(requestedFrom, 0, int64_t(buildLog_.size())));
    if (expectedRun >= 0 && expectedRun != run) from = 0;
    const auto continuation = [&](size_t at) {
        return (static_cast<unsigned char>(buildLog_[at]) & 0xc0) == 0x80;
    };
    while (from < buildLog_.size() && continuation(from)) ++from;
    size_t end = std::min(buildLog_.size(), from + 256 * 1024);
    while (end < buildLog_.size() && end > from && continuation(end)) --end;
    Json out = Json::object();
    out.set("from", Json::number(int64_t(from)));
    out.set("next", Json::number(int64_t(end)));
    out.set("size", Json::number(int64_t(buildLog_.size())));
    out.set("text", Json::string(buildLog_.substr(from,end-from)));
    out.set("run", Json::number(run));
    out.set("runs", Json::number(int64_t(runs)));
    out.set("running", Json::fromBool(running));
    out.set("exitCode", Json::number(int64_t(buildRc_)));
    out.set("cancelled", Json::fromBool(buildCancelled_));
    out.set("label", Json::string(runLabel_));
    out.set("logFile", Json::string(logFile_));
    return out;
}

void Workspace::startCommand(const std::string& command, const std::string& shown, const std::string& label) {
    if (building_) throw std::runtime_error("a build is already running");
    if (buildThread_.joinable()) buildThread_.join();
    std::string cmd = command + " 2>&1";
#if defined(_WIN32)
    cmd = "\"" + cmd + "\"";   // cmd.exe strips the outer quotes of a command that starts with one
#endif
    const bool keep = label != "estimate";
    const fs::path logFile = fs::path(logsDir()) / (keep ? label + "-" + stamp("%Y%m%d-%H%M%S") + ".log" : "build-estimate.log");
    {
        std::lock_guard<std::mutex> lk(buildMutex_);
        building_ = true;
        buildLog_ = shown + "\n";
        buildRc_ = 0;
        buildCancelled_ = false;
        buildReadDone_ = false;
        runLabel_ = label;
        logFile_ = logFile.string();
    }
    buildThread_ = std::thread([this, cmd, logFile, keep] {
        std::ofstream lf(logFile);
        { std::lock_guard<std::mutex> lk(buildMutex_); lf << buildLog_; }
        FILE* p = shellOpen(cmd);
        if (!p) {
            std::lock_guard<std::mutex> lk(buildMutex_);
            buildLog_ += "cannot start: " + cmd + "\n"; buildRc_ = -1;
            buildCancelled_ = false; buildReadDone_ = true;
        }
        else {
            {
                std::lock_guard<std::mutex> lk(buildMutex_);
                buildPipe_ = p;
                if (buildCancelled_ && !shellCancel(p)) {   // cancelled before it started, and it went to _popen
                    buildCancelled_ = false;
                    buildLog_ += std::string(kCannotCancel) + "\n";
                    lf << kCannotCancel << "\n";
                }
            }
            char buf[1024];
            std::string line;
            while (std::fgets(buf, sizeof buf, p)) {
                line += buf;
                if (line.back() != '\n' && line.size() < 64 * 1024) continue;   // fgets split a long line
                std::string clean = lastSegment(line);
                line.clear();
                std::lock_guard<std::mutex> lk(buildMutex_);
                buildLog_ += clean;
                lf << clean;
                lf.flush();
            }
            if (!line.empty()) { std::lock_guard<std::mutex> lk(buildMutex_); buildLog_ += lastSegment(line); lf << lastSegment(line); }
            { std::lock_guard<std::mutex> lk(buildMutex_); buildPipe_ = nullptr; buildReadDone_ = true; }   // cancelBuild no longer reaches p
            int rc = shellClose(p);
#if !defined(_WIN32)
            if (rc != -1 && WIFEXITED(rc)) rc = WEXITSTATUS(rc);
#endif
            std::lock_guard<std::mutex> lk(buildMutex_);
            // a cancel that came after the command had already succeeded changes nothing
            if (rc == 0) buildCancelled_ = false;
            // cancelled: never 0, so callers that check the exit code do not take it for a finished build
            if (buildCancelled_) rc = 143;
            buildRc_ = rc;
            const char* status = buildCancelled_ ? "\n=== CANCELLED ===\n" : rc == 0 ? "\n=== OK ===\n" : "\n=== FAILED ===\n";
            buildLog_ += status;
            lf << status;
        }
        lf.close();
        std::error_code ec;
        if (keep) nemi::pack::copyFileReplace(logFile, logFile.parent_path() / "build-last.log", ec);
        std::lock_guard<std::mutex> lock(buildMutex_);
        ++runCount_;
        building_ = false;
    });
}

Json Workspace::toolchainCheck(const std::string& target) const {
    for (char c : target) if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '-')) throw std::runtime_error("bad target: " + target);
    std::string cmd = shellQuote(buildTool) + " --check-toolchain " + target + " --json 2>&1";
#if defined(_WIN32)
    cmd = "\"" + cmd + "\"";
    FILE* p = shellOpen(cmd);
#else
    FILE* p = popen(cmd.c_str(), "r");
#endif
    if (!p) throw std::runtime_error("cannot start nemibuild");
    std::string out;
    char buf[1024];
    while (std::fgets(buf, sizeof buf, p)) out += buf;
#if defined(_WIN32)
    shellClose(p);
#else
    pclose(p);
#endif
    size_t brace = out.find('{');
    if (brace == std::string::npos) {
        while (!out.empty() && std::isspace(static_cast<unsigned char>(out.back()))) out.pop_back();
        std::error_code ec;
        if (buildTool.empty() || !std::filesystem::exists(buildTool, ec)) throw std::runtime_error("nemibuild не найден: " + (buildTool.empty() ? std::string("путь не задан") : buildTool));
        throw std::runtime_error(out.empty() ? "nemibuild ничего не ответил (" + buildTool + ")" : "nemibuild: " + out.substr(0, 400));
    }
    return Json::parse(out.substr(brace));
}

void Workspace::registerOp(Op op) {
    for (auto& o : ops_) if (o.name == op.name) { o = std::move(op); return; }
    ops_.push_back(std::move(op));
}

// Every log of the editor and its tools goes to <engine>/logs (git-ignored): editor.log (agent and
// editor actions), build-<target>-<time>.log + build-last.log (nemibuild output).
std::string Workspace::logsDir() const {
    std::error_code ec;
    fs::path d = (engineDir.empty() ? fs::current_path(ec) : fs::path(engineDir)) / "logs";
    fs::create_directories(d, ec);
    return d.string();
}

static std::string stamp(const char* fmt) {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof buf, fmt, &tm);
    return buf;
}

void Workspace::log(const std::string& source, const std::string& text, bool error) {
    activity.push_back({clock(), source, text, error});
    if (std::ofstream f(fs::path(logsDir()) / "editor.log", std::ios::app); f)
        f << stamp("%Y-%m-%d %H:%M:%S") << ' ' << source << (error ? " ERROR " : " ") << text << '\n';
    if (activity.size() > 500) activity.erase(activity.begin(), activity.begin() + 100);
}

std::string Workspace::relative(const std::string& file) const {
    std::error_code ec;
    fs::path rel = fs::relative(fs::path(file), fs::path(project.dir), ec);
    return ec || rel.empty() ? file : rel.generic_string();
}

Json Workspace::toolList() const {
    Json tools = Json::array();
    for (auto& o : ops_) {
        Json t = Json::object();
        t.set("name", str(o.name));
        t.set("description", str(o.description+(o.studioLinkOnly?" Requires authenticated HTML5 Studio link; no local fallback.":"")));
        Json s = o.schema.isObject() ? o.schema : Json::object();
        if (!s.has("type")) s.set("type", str("object"));
        if (!s.has("properties")) s.set("properties", Json::object());
        t.set("inputSchema", s);
        tools.push(t);
    }
    return tools;
}

Json Workspace::call(const std::string& name, const Json& params, const std::string& source) {
    for (auto& o : ops_) {
        if (o.name != name) continue;
        try {
            Json r = o.fn(params.isObject() ? params : Json::object());
            if (source != "editor" && r.has("summary")) log(source, r.getStr("summary"));
            return r;
        } catch (const std::exception& e) {
            if (source != "editor") log(source, name + ": " + e.what(), true);
            Json err = Json::object();
            err.set("error", str(e.what()));
            return err;
        }
    }
    Json err = Json::object();
    err.set("error", str("unknown operation '" + name + "'"));
    return err;
}

std::vector<GameInfo> Workspace::listGames() const {
    std::vector<GameInfo> out;
    std::error_code ec;
    for (auto& e : fs::directory_iterator(gamesDir(), ec)) {
        if (!e.is_directory() || !fs::exists(e.path() / "game.json")) continue;
        GameInfo g;
        g.id = e.path().filename().string();
        g.dir = e.path().string();
        try {
            Json m = Json::parseFile((e.path() / "game.json").string());
            g.name = m.getStr("name", g.id);
            g.maps = int(m["maps"].size());
        } catch (...) { g.name = g.id + " (ошибка game.json)"; }
        out.push_back(g);
    }
    std::sort(out.begin(), out.end(), [](const GameInfo& a, const GameInfo& b) { return a.id < b.id; });
    return out;
}

bool Workspace::isTemplateProject() const {
    // openGame canonicalizes project.dir. Compare ancestors by identity, including on
    // case-insensitive filesystems. A sibling named templates-copy is a user project.
    std::error_code ec;
    const fs::path catalog = gamesDir();
    if (!fs::is_directory(catalog, ec)) return bool(ec) && ec != std::errc::no_such_file_or_directory;
    for (fs::path parent(project.dir); !parent.empty(); parent = parent.parent_path()) {
        if (fs::equivalent(parent, catalog, ec) || ec) return true;
        if (parent == parent.root_path()) break;
    }
    return false;
}

bool Workspace::openGame(const std::string& idOrDir, std::string* err) {
    return openGame(idOrDir, err, DescriptorPolicy::EnsureOnOpen);
}

bool Workspace::openGame(const std::string& idOrDir, std::string* err, DescriptorPolicy policy) {
    // a .nemi (double-click / Open with), a project folder, its game.json, or a template id
    std::string why;
    std::string dir = resolveProjectDir(idOrDir, &why);
    if (dir.empty() && !isProjectFilePath(idOrDir) && fs::exists(fs::path(gamesDir()) / idOrDir / "game.json")) dir = gamesDir() + "/" + idOrDir;
    if (dir.empty()) { if (err) *err = why.empty() ? "no game.json in " + idOrDir : why; return false; }
    std::error_code ec;
    dir = fs::weakly_canonical(dir, ec).string();
    // A standalone asset-history owner can recover the same native journal
    // before Project::load checks for an outstanding coordinated transaction.
    std::unique_ptr<ProjectAssetWriteLock> assetLease;
    if(recoverAssetsBeforeProjectLoad){
        try {
            assetLease=std::make_unique<ProjectAssetWriteLock>(dir);
            recoverAssetsBeforeProjectLoad(dir);
        }catch(const std::exception& e){if(err)*err=e.what();return false;}
    }
    if (!project.load(dir, err)) return false;
    ++projectLifetime_; // includes reopening the same project
    buildingGraphDiagnosticsProvider={}; // never expose the previous project's runtime
    buildingModuleProvider={};
    {   // recent projects (shared with nemimcp); the engine's own templates aren't user projects
        const bool isTemplate = isTemplateProject();
        bool created = false;
        // Keep the legacy editor's create-on-open path. Studio and MCP preview first.
        project.file = isTemplate || policy == DescriptorPolicy::DeferUntilMigration
            ? findProjectFile(dir) : ensureProjectFile(dir, &created);
        if (created) log("editor", "Создан файл проекта " + fs::path(project.file).filename().string() + " (двойной клик по нему открывает проект)");
        if (!isTemplate) rememberProject(dir, project.manifest.getStr("name", fs::path(dir).filename().string()), project.file);
    }
    // open the first map of the game (or a fresh one)
    std::string first = project.manifest["maps"][0].getStr("file");
    std::string merr;
    if (first.empty() || !map.load(dir + "/" + first, &merr)) map.reset(48, 32);
    note({Change::Project, 0, 0, -1, -1, -1, "Открыта игра " + project.manifest.getStr("name", idOrDir)});
    return true;
}

// ================================================================= operations

namespace {
// device_list (any host): the presets of apps/editor/Devices.h, shared with the Studio Game window.
Json deviceListJson(const std::string& filter) {
    auto lower = [](std::string v) { for (auto& c : v) c = char(std::tolower((unsigned char)c)); return v; };
    const std::string f = lower(filter);
    static const char* cutNames[] = {"none", "notch", "island", "punch-center", "punch-left", "waterdrop"};
    auto insets = [](const Insets4& i) {
        Json j = Json::object();
        j.set("left", Json::number(double(i.left), 0)); j.set("top", Json::number(double(i.top), 0));
        j.set("right", Json::number(double(i.right), 0)); j.set("bottom", Json::number(double(i.bottom), 0));
        return j;
    };
    Json arr = Json::array();
    for (const auto& d : kDevices) {
        if (!f.empty() && lower(d.name).find(f) == std::string::npos && lower(d.id).find(f) == std::string::npos &&
            lower(d.group).find(f) == std::string::npos) continue;
        Json j = Json::object();
        j.set("id", Json::string(d.id)); j.set("name", Json::string(d.name)); j.set("group", Json::string(d.group));
        j.set("points", Json::string(std::to_string(d.w) + "x" + std::to_string(d.h)));
        j.set("pixels", Json::string(std::to_string(int(std::lround(d.w * d.scale))) + "x" + std::to_string(int(std::lround(d.h * d.scale)))));
        j.set("scale", Json::number(double(d.scale), 3));
        if (d.w > 0) { j.set("safePortrait", insets(d.portrait)); j.set("safeLandscape", insets(d.landscape)); }
        j.set("cutout", Json::string(cutNames[int(d.cutout)]));
        j.set("touch", Json::fromBool(d.touch));
        j.set("gpuTier", Json::number(int64_t(d.gpuTier)));
        arr.push(j);
    }
    Json r = Json::object();
    r.set("devices", arr);
    return r;
}
} // namespace

void Workspace::registerCoreOps() {
    registerStudioPlayTools(*this);
    registerPulseOps(*this, shellQuote);
    auto add = [this](const char* name, const char* desc, const char* sch, OpFn fn) {
        registerOp({name, desc, schema(sch), std::move(fn)});
    };
    add("time_series_preview", "Validate AITS1 text and replay synchronized physical channels without modifying the project.",
        R"({"type":"object","properties":{"recording":{"type":"string","maxLength":65536}},"required":["recording"],"additionalProperties":false})",
        [](const Json& params) {
            if (params.members().size() != 1 || !params["recording"].isString()) throw std::runtime_error("Expected one AITS1 recording");
            return Json::parse(fledge::timeSeriesPreview(params.getStr("recording")));
        });
    // MCP registry introspection: agents can distinguish registered operations from live/GUI-only support.
    // This is a source-of-truth snapshot of the Workspace, NOT proof that GPU features are operational.
    add("mcp_registry", "Inspect registered MCP operations and GUI-only restrictions; filter by prefix. Registration does not prove runtime support.",
        R"({"type":"object","properties":{"prefix":{"type":"string"}},"additionalProperties":false})",
        [this](const Json& p) {
            const std::string prefix = p.getStr("prefix");
            Json result = Json::object(), entries = Json::array();
            int total = 0, guiOnly = 0;
            for (const auto& op : ops_) {
                if (!prefix.empty() && op.name.rfind(prefix, 0) != 0) continue;
                Json entry = Json::object();
                entry.set("name", str(op.name));
                entry.set("guiOnly", Json::fromBool(op.guiOnly));
                entry.set("studioLinkOnly", Json::fromBool(op.studioLinkOnly));
                entry.set("inputSchema", op.schema.isObject() ? op.schema : Json::object());
                entries.push(entry);
                ++total;
                if (op.guiOnly) ++guiOnly;
            }
            result.set("tools", entries);
            result.set("count", Json::number(int64_t(total)));
            result.set("guiOnlyCount", Json::number(int64_t(guiOnly)));
            result.set("note", str("Registration only. Verify tools/call against the built MCP executable and active editor; compile-time capabilities and runtime dependencies may differ."));
            return result;
        });
    add("building_graph_diagnostics", "Read actual building graph invalidation ACK state from an attached runtime owner. Returns unavailable without a provider; ACK does not mean completed graph rebuild.",
        R"({"type":"object","properties":{"sceneId":{"type":"string","pattern":"^[1-9][0-9]{0,18}$"}},"required":["sceneId"],"additionalProperties":false})",
        [this](const Json& p){
            const auto raw=p.getStr("sceneId");
            if(raw.empty()||raw.size()>19||raw[0]=='0')throw std::runtime_error("Invalid building scene ID");
            uint64_t id=0;
            for(char c:raw){
                if(c<'0'||c>'9'||id>(uint64_t(INT64_MAX)-uint64_t(c-'0'))/10)
                    throw std::runtime_error("Invalid building scene ID");
                id=id*10+uint64_t(c-'0');
            }
            Json out=Json::object();
            if(!buildingGraphDiagnosticsProvider){
                out.set("available",Json::fromBool(false));
                out.set("reason",str("No runtime building diagnostics provider attached"));
                return out;
            }
            const auto snapshot=buildingGraphDiagnosticsProvider(id);
            out.set("available",Json::fromBool(snapshot.isObject()));
            if(snapshot.isObject())out.set("snapshot",snapshot);
            else out.set("reason",str("Building scene diagnostics unavailable"));
            return out;
        });
    add("feature_readiness_get", "Read an existing engine readiness report snapshot; not live verification.",
        R"({"type":"object","additionalProperties":false})",
        [this](const Json&) { return featureReadinessSnapshot(*this); });
    add("feature_readiness_query", "Page feature readiness snapshot sections: features, tasks, dependencies, blockers and schedule.",
        R"({"type":"object","properties":{"section":{"enum":["features","tasks","dependencies","blockers","schedule"]},"owner":{"type":"string"},"feature":{"type":"string"},"kind":{"type":"string"},"offset":{"type":"integer","minimum":0},"limit":{"type":"integer","minimum":1,"maximum":200}},"additionalProperties":false})",
        [this](const Json& p) { return featureReadinessQuery(*this,p); });
    add("feature_readiness_status_get", "Inspect report-generation job status without opening a game.",
        R"({"type":"object","additionalProperties":false})",
        [this](const Json&) {
            Json out=Json::object();
            out.set("busy", Json::fromBool(building()));
            out.set("label",str(runLabel()));
            out.set("runCount",num(int64_t(runCount())));
            out.set("exitCode",num(int64_t(buildResult())));
            return out;
        });
    add("feature_readiness_refresh", "Queue the fixed local feature policy report generator. Does not build, test or mutate a project.",
        R"({"type":"object","additionalProperties":false})",
        [this](const Json&) {
            if (building()) throw std::runtime_error("Another background job is running");
            if (engineDir.empty()) throw std::runtime_error("Engine root is unavailable");
            const auto script=fs::absolute(fs::path(engineDir)/"tools/agents/feature_policy.py");
            const auto output=fs::absolute(fs::path(engineDir)/"logs/feature-readiness.json");
            if (!fs::is_regular_file(script)) throw std::runtime_error("Feature policy script unavailable");
            const char* env=std::getenv("NEMI_PYTHON");
#if defined(_WIN32)
            const std::string python=env&&*env?env:"python";
#else
            const std::string python=env&&*env?env:"python3";
#endif
            auto safeArg=[](const std::string& value) {
                if (value.find_first_of("\r\n")!=std::string::npos) throw std::runtime_error("Unsupported newline in tool argument");
#if defined(_WIN32)
                if (value.find_first_of("\"%!^&|<>")!=std::string::npos) throw std::runtime_error("Unsupported command character");
#endif
                return shellQuote(value);
            };
            const std::string command=safeArg(python)+" "+safeArg(script.string())+" --base origin/main --output "+safeArg(output.string());
            const int count=runCount();
            startCommand(command,"Feature readiness report","feature-readiness");
            Json out=Json::object();
            out.set("queued",Json::fromBool(true));
            out.set("runCount",num(int64_t(count)));
            return out;
        });
    add("simulation_budget_plan", "Calculate deterministic recurring decision visits per tick and maximum revisit latency. Pure planning only; does not change rules or live simulation.",
        R"({"type":"object","properties":{"count":{"type":"integer","minimum":0,"maximum":2000000000},"periodTicks":{"type":"integer","minimum":1,"maximum":36000},"maxVisitsPerTick":{"type":"integer","minimum":0,"maximum":2000000000}},"required":["count","periodTicks"],"additionalProperties":false})",
        [](const Json& p){
            auto read=[&](const char* key,uint32_t maximum,uint32_t minimum,bool required){
                if(!p.has(key)&&!required)return uint32_t(0);
                const auto& v=p[key];
                if(!v.isNumber()||q16(v.fx())%kQ16One||v.integer()<minimum||uint64_t(v.integer())>maximum)
                    throw std::runtime_error(std::string("invalid simulation budget field: ")+key);
                return uint32_t(v.integer());
            };
            const auto count=read("count",2000000000,0,true);
            const auto period=read("periodTicks",36000,1,true);
            const auto cap=read("maxVisitsPerTick",2000000000,0,false);
            const auto plan=lib::runtime::planRecurringWork(count,period,cap);
            Json out=Json::object();
            out.set("visitsPerTick",Json::number(int64_t(plan.visitsPerTick)));
            out.set("maxRevisitTicks",Json::number(int64_t(plan.maxRevisitTicks)));
            out.set("meetsPeriod",Json::fromBool(plan.meetsPeriod));
            return out;
        });
    auto needProject = [this] { if (project.dir.empty()) throw std::runtime_error("no game is open: call open_game first"); };

    // Linked Studio-only asset operations. The standalone MCP registry
    // advertises the schema, but the native session owns the actual mutation.
    auto addLinked=[this](const char* name,const char* desc,const char* sch,OpFn fn){
        registerOp({name,desc,schema(sch),std::move(fn),false,true});
    };
    const auto requireStudioLink=[](const Json&)->Json{throw std::runtime_error("Requires an authenticated HTML5 Studio agent link");};
    addLinked("view_wind","Control forest and nature in the private PHYSIS viewport.",windShowcaseSchema,requireStudioLink);
    // Collaborative editing (docs/collab.md): the agent works inside the linked Studio's session as that
    // Studio's agent (own undo stack, its name on every change, its status shown to everyone).
    addLinked("physis_nature_preview","Inspect or control the PHYSIS nature preview in linked Studio.",
        physisNatureCommandSchema,requireStudioLink);
    // ---------------------------------------------------------------- testing
    registerNativeSimulationCheck(*this, {"match_run", "Run a fast bot-vs-bot match on the open map (headless, deterministic) and report the outcome: winner, duration, "
        "per-player economy/army timeline, event counts and fired triggers; optional event log. Use it to balance and to verify a map is playable.",
        schema(R"({"properties": {"seconds": {"type": "number", "description": "time limit, default 900"}, "seed": {"type": "integer"},
            "difficulty": {"type": "integer", "description": "0 easy, 1 normal, 2 hard"},
            "events": {"description": "true = log every event (with time, players, objects), or a list of event names"},
            "maxEvents": {"type": "integer"},
            "saveCheck": {"type": "number", "description": "at this second: save, load into a fresh simulation and run both 10 s without bots; reports whether they stay identical"}}})"),
        [this, needProject](const Json& p) {
            needProject();
            SimConfig cfg;
            cfg.seed = uint64_t(std::max(0, pi(p, "seed", 1)));
            Simulation sim(cfg, std::make_unique<game::GameCore>());
            const Json simMap = mapForSim(map.toJson(), project.dir);
            sim.setup(project.simRules(simMap), simMap);
            auto& mod = sim.module().as<game::GameCore>();
            game::AIConfig ai;
            int diff = pi(p, "difficulty", 1);
            ai.thinkTicks = diff == 0 ? 20 : diff == 2 ? 6 : 10;
            std::vector<game::ComputerPlayer> bots;
            for (auto& pl : sim.players()) bots.emplace_back(pl.slot, cfg.seed, ai);
            const uint32_t limit = uint32_t(pf(p, "seconds", 900) * float(sim.tickRate()));
            Json timeline = Json::array();
            std::map<std::string, int64_t> events;
            SimRefs refs{sim, mod, mapEntityIds(sim, mod, simMap)};
            std::vector<int> logTypes;
            const bool logAll = (p["events"].type() == Json::Type::Bool) && p["events"].boolean();
            for (auto& e : p["events"].items()) {
                int t = simEventByName(e.str());
                if (t < 0) throw std::runtime_error("events: unknown event '" + e.str() + "' (" + simEventNames() + ")");
                logTypes.push_back(t);
            }
            const size_t maxLog = size_t(std::clamp<int64_t>(p["maxEvents"].integer(300), 1, 5000));
            Json eventLog = Json::array(), triggerLog = Json::array();
            Json saveCheck;
            const uint32_t saveTick = p.has("saveCheck") ? uint32_t(pf(p, "saveCheck", 0) * float(sim.tickRate())) : 0;
            while (sim.tick() < limit && sim.result() == 0) {
                if (saveTick && sim.tick() == saveTick) {   // save state check (agent-mech): load into a twin and compare
                    saveCheck = Json::object();
                    const std::string bytes = sim.serialize();
                    saveCheck.set("bytes", Json::number(int64_t(bytes.size())));
                    Simulation twin(cfg, std::make_unique<game::GameCore>()), copy(cfg, std::make_unique<game::GameCore>());
                    twin.setup(project.rulesJson, simMap);
                    copy.setup(project.rulesJson, simMap);
                    std::string err;
                    bool ok = !bytes.empty() && twin.deserialize(bytes, &err) && copy.deserialize(bytes, &err);
                    int diverged = -1;
                    for (int i = 0; ok && i < int(sim.tickRate()) * 10; ++i) { twin.step(); copy.step(); if (twin.checksum() != copy.checksum()) { diverged = i; break; } }
                    saveCheck.set("ok", Json::fromBool(ok && diverged < 0));
                    if (!err.empty()) saveCheck.set("error", str(err));
                    if (diverged >= 0) saveCheck.set("divergedAfterTicks", Json::number(int64_t(diverged)));
                }
                for (auto& b : bots) b.update(sim);
                sim.step();
                for (auto& ev : sim.events()) {
                    events[simEventName(ev.type)]++;
                    const double t = double(sim.tick()) / sim.tickRate();
                    if (ev.type == game::kEvTriggerFired && triggerLog.size() < 300) {
                        const auto& defs = mod.triggers().defs;
                        Json tj = Json::object();
                        tj.set("t", Json::number(t, 2));
                        tj.set("trigger", str(ev.value >= 0 && size_t(ev.value) < defs.size() && !defs[size_t(ev.value)].id.empty() ? defs[size_t(ev.value)].id : "#" + std::to_string(ev.value)));
                        tj.set("player", Json::number(int64_t(ev.player)));
                        triggerLog.push(tj);
                    }
                    if ((logAll || std::find(logTypes.begin(), logTypes.end(), int(ev.type)) != logTypes.end()) && eventLog.size() < maxLog) {
                        Json ej = eventJson(refs, ev);
                        ej.set("t", Json::number(t, 2));
                        eventLog.push(ej);
                    }
                }
                if (sim.tick() % (sim.tickRate() * 60) == 0) {
                    Json snap = Json::object();
                    snap.set("t", Json::number(int64_t(sim.tick() / sim.tickRate())));
                    Json ps_ = Json::array();
                    for (auto& pl : sim.players()) {
                        Json pj = Json::object();
                        int units = 0, structs = 0;
                        sim.world().each<game::Unit, Owner>([&](Entity, game::Unit& u, Owner& o) { if (o.player == pl.slot) (mod.rules().types[u.type].structure ? structs : units)++; });
                        pj.set("player", Json::number(int64_t(pl.slot)));
                        pj.set("units", Json::number(int64_t(units))); pj.set("structures", Json::number(int64_t(structs)));
                        Json res = Json::object();
                        for (size_t r = 0; r < mod.rules().resources.size(); ++r) res.set(mod.rules().resources[r].id, Json::number(game::sideEconomy(sim.world(), pl.slot).stock[r].toInt()));
                        pj.set("resources", res);
                        pj.set("alive", Json::fromBool(pl.alive));
                        ps_.push(pj);
                    }
                    snap.set("players", ps_);
                    timeline.push(snap);
                }
            }
            Json r = Json::object();
            int res = sim.result();
            std::string winner = res == 0 ? "none (time limit)" : res < 0 ? "draw" : "team " + std::to_string(res);
            for (auto& pl : sim.players()) if (res > 0 && pl.team == res) { winner += " (" + pl.name + ")"; break; }
            r.set("winner", str(winner));
            r.set("seconds", Json::number(int64_t(sim.tick() / sim.tickRate())));
            r.set("timeline", timeline);
            Json ev = Json::object();
            for (auto& [k, v] : events) if (!k.empty()) ev.set(k, Json::number(v));
            r.set("events", ev);
            if (eventLog.size()) r.set("eventLog", eventLog);
            if (triggerLog.size()) r.set("triggers", triggerLog);
            if (saveCheck.isObject()) r.set("saveCheck", saveCheck);
            char cs[32]; std::snprintf(cs, sizeof cs, "%016llx", (unsigned long long)sim.checksum());
            r.set("checksum", str(cs));
            r.set("summary", str("Тестовый матч: победа " + winner + " за " + std::to_string(sim.tick() / sim.tickRate()) + " с"));
            return r;
        }});

    // ---------------------------------------------------------------- editor-only (implemented by the GUI)
    // Play-test and preview tools served by the linked HTML5 Studio (the ImGui editor that served them
    // was removed in 5.0). Shared logic: SimTools (play_*, regions), Devices.h (device_*).
    addLinked("play_units", kPlayUnitsDescription, kPlayUnitsSchema, requireStudioLink);
    registerOp({"play_command", playCommandDescription(), schema(playCommandSchema().c_str()), requireStudioLink, false, true});
    registerOp({"device_list", "Device presets of the Game window simulator: id, name, group, size in points and pixels, scale, "
        "safe-area insets (portrait and landscape), cut-out, touch, GPU tier. Optional 'filter' matches name, id or group.",
        schema(R"({"properties": {"filter": {"type": "string"}}})"), [](const Json& p) { return deviceListJson(p.getStr("filter")); }});
}

} // namespace nemi::editor

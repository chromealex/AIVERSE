// Native AI authoring owner; both Studio and MCP call these operations.
#pragma once
#include "Workspace.h"
#include "GraphAssetTransaction.h"
#include <aiverselib/BehaviorData.h>
#include <aiverselib/BehaviorIdentity.h>
#include <aiverselib/BehaviorModelBinding.h>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <stdexcept>

namespace aiverse::editor {
namespace ai_graph_ops {
namespace fs=std::filesystem;
inline constexpr std::size_t maxBytes=256*1024;
inline bool validName(const std::string& n) {
    return !n.empty() && n.size()<=64 &&
        n.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")==std::string::npos;
}
inline fs::path directory(const Workspace& ws,bool model=false) {
    if (ws.project.dir.empty()) throw std::runtime_error("Open a project first");
    auto dir=fs::weakly_canonical(ws.project.dir)/(model?"ai-models":"ai");
    const auto status=fs::symlink_status(dir);
    if (fs::is_symlink(status) || (fs::exists(status)&&!fs::is_directory(status)))
        throw std::runtime_error("Invalid AI asset directory");
    return dir;
}
inline fs::path path(const Workspace& ws,const std::string& name,bool model=false) {
    if (!validName(name)) throw std::runtime_error("AI graph name: 1..64 letters, digits, underscore or hyphen");
    auto file=directory(ws,model)/(name+".json");
    const auto status=fs::symlink_status(file);
    if (fs::is_symlink(status) || (fs::exists(status)&&!fs::is_regular_file(status)))
        throw std::runtime_error("AI graph must be a regular file");
    return file;
}
inline Json load(const fs::path& file) {
    if (!fs::is_regular_file(fs::symlink_status(file)) || fs::file_size(file)>maxBytes)
        throw std::runtime_error("AI graph missing or exceeds 256 KiB");
    std::ifstream in(file,std::ios::binary);
    if (!in) throw std::runtime_error("Cannot read AI graph");
    std::string bytes;
    char chunk[4096];
    while (in.read(chunk,sizeof(chunk))||in.gcount()) {
        const auto n=static_cast<std::size_t>(in.gcount());
        if (n>maxBytes-bytes.size()) throw std::runtime_error("AI graph exceeds 256 KiB");
        bytes.append(chunk,n);
    }
    if (in.bad()||!in.eof()) throw std::runtime_error("Cannot read AI graph");
    return Json::parse(bytes);
}
inline Json validate(const Json& graph) {
    if (!graph.isObject() || graph.dump(-1).size()>maxBytes)
        throw std::runtime_error("AI graph must be an object within 256 KiB");
    const auto authored=lib::readAiPlanning(graph);
    auto canonical=lib::writeAiPlanning(authored);
    if (canonical.dump(2).size()+1>maxBytes) throw std::runtime_error("Canonical AI graph exceeds 256 KiB");
    Json out=Json::object();out.set("ok",Json::fromBool(true));
    out.set("graph",std::move(canonical));
    out.set("definitions",Json::number(static_cast<int64_t>(authored.definitions.size())));
    Json hashes=Json::object();
    for(const auto& d:authored.definitions)
        hashes.set(std::to_string(d.id),Json::string(std::to_string(
            lib::aiDefinitionHash(std::span<const lib::AiPlanningDefinition>(&d,1)))));
    out.set("definitionHashes",std::move(hashes));
    return out;
}
inline Json validateModel(const Json& doc){
    if(!doc.isObject()||doc.dump(-1).size()>maxBytes)throw std::runtime_error("Invalid AI model document size");
    const auto model=lib::readAiModel(doc);
    Json out=Json::object();out.set("ok",Json::fromBool(true));
    out.set("model",lib::writeAiModel(model));
    out.set("modelHash",Json::string(std::to_string(lib::aiFrozenModelHash(model))));
    return out;
}
inline Json candidate(const Json& p) {
    if (p.has("graph")==p.has("text")) throw std::runtime_error("Provide exactly one graph object or JSON text");
    if (p.has("text")) {
        if (!p["text"].isString() || p.getStr("text").size()>maxBytes)
            throw std::runtime_error("AI graph text exceeds 256 KiB or is not a string");
        return Json::parse(p.getStr("text"));
    }
    return p["graph"];
}
inline Json read(const Workspace& ws,const std::string& name) {
    const auto original=load(path(ws,name));
    auto out=validate(original);
    // Exact semantic original for CAS; canonicalized draft is a separate field.
    out.set("original",original);out.set("name",Json::string(name));return out;
}
inline void requireUntrackedWriteAllowed(const Workspace& ws) {
    // An older/minimal host may still edit a project with no asset timeline,
    // but must not silently invalidate a Studio/headless checkpoint.
    if(ws.aiGraphReplacementPublisher)return;
    const auto cache=fs::path(ws.project.dir)/".aiverse-cache";
    for(const char* name:{"asset-history.json","asset-history.dirty","studio-history-batch","studio-move-journal"}){
        std::error_code ec;
        const auto status=fs::symlink_status(cache/name,ec);
        if(ec&&ec!=std::errc::no_such_file_or_directory)
            throw std::runtime_error("Cannot inspect asset history state");
        if(fs::exists(status))throw std::runtime_error("AI graph writes require the project's Asset History owner; use native Studio or a history-enabled MCP build");
    }
}
inline void projectGuard(const Workspace& ws,const Json& p) {
    if (!p["expectedProjectLifetime"].isString() ||
        p.getStr("expectedProjectLifetime")!=std::to_string(ws.projectLifetime()))
        throw std::runtime_error("AI project changed; reload graph list");
}
} // namespace ai_graph_ops

inline void registerAiGraphOps(Workspace& ws) {
    using namespace ai_graph_ops;
    ws.registerOp({"ai_policy_train","Train a detached frozen integer policy from an explicit dataset offline. Returns model JSON and training-set match counts; never writes files or changes a running model.",
        Json::parse(R"({"type":"object","properties":{"model":{"type":"object"},"dataset":{"type":"object"},"epochs":{"type":"integer","minimum":1,"maximum":16},"rate":{"type":"integer","minimum":1,"maximum":100}},"required":["model","dataset","epochs","rate"],"additionalProperties":false})"),
        [](const Json& p){
            using namespace lib;
            ai_data::keys(p,"train",{"model","dataset","epochs","rate"});
            if(p.dump(-1).size()>1024u*1024u)throw std::runtime_error("AI training request exceeds 1 MiB");
            const auto seed=readAiModel(ai_data::required(p,"train","model"));
            const auto rows=readAiDataset(ai_data::required(p,"train","dataset"),seed);
            const auto epochs=ai_data::field(p,"train","epochs",1,16);
            const auto rate=ai_data::field(p,"train","rate",1,100);
            const auto trained=trainAiImitation(seed,rows,epochs,static_cast<std::int32_t>(rate));
            if(!trained)throw std::runtime_error("AI offline training failed validation");
            const auto matches=[&](const AiFrozenPolicy& model){
                std::size_t n=0;
                for(const auto& row:rows)
                    if(chooseLearnedAction(model,row.features,[](auto){return true;})==row.demonstrated)++n;
                return Json::number(static_cast<std::int64_t>(n));
            };
            Json out=Json::object();out.set("ok",Json::fromBool(true));
            out.set("model",writeAiModel(*trained));
            out.set("samples",Json::number(static_cast<std::int64_t>(rows.size())));
            out.set("beforeMatches",matches(seed));out.set("afterMatches",matches(*trained));
            out.set("scope",Json::string("Training set only; not held-out evaluation or successful gameplay"));
            return out;
        }});
    ws.registerOp({"ai_model_list","List published frozen AI models; includes project lifetime for guarded publication.",
        Json::parse(R"({"type":"object","additionalProperties":false})"),[&ws](const Json&){
            const auto dir=directory(ws,true);std::vector<std::string> names;
            if(fs::exists(dir))for(const auto& entry:fs::directory_iterator(dir))
                if(entry.path().extension()==".json"&&fs::is_regular_file(entry.symlink_status())&&validName(entry.path().stem().string())){
                    if(names.size()>=1024)throw std::runtime_error("AI model list exceeds 1024 assets");
                    names.push_back(entry.path().stem().string());
                }
            std::sort(names.begin(),names.end());
            auto out=Json::object(),rows=Json::array();for(const auto& name:names)rows.push(Json::string(name));
            out.set("ok",Json::fromBool(true));out.set("models",std::move(rows));
            out.set("projectLifetime",Json::string(std::to_string(ws.projectLifetime())));return out;
        }});
    ws.registerOp({"ai_model_get","Read a validated frozen model, canonical identity and original for optimistic publication.",
        Json::parse(R"({"type":"object","properties":{"name":{"type":"string"}},"required":["name"],"additionalProperties":false})"),
        [&ws](const Json& p){
            const auto original=load(path(ws,p.getStr("name"),true));
            auto out=validateModel(original);out.set("original",original);out.set("name",p["name"]);return out;
        }});
    ws.registerOp({"ai_model_validate","Validate a detached frozen model and return its canonical content hash.",
        Json::parse(R"({"type":"object","properties":{"model":{"type":"object"}},"required":["model"],"additionalProperties":false})"),
        [](const Json& p){return validateModel(p["model"]);}});
    ws.registerOp({"ai_model_set","Explicitly publish a validated frozen model to ai-models with shared Asset History; never activates it in a running simulation.",
        Json::parse(R"({"type":"object","properties":{"name":{"type":"string"},"model":{"type":"object"},"expected":{"type":["object","null"]},"expectedProjectLifetime":{"type":"string"},"confirmed":{"type":"boolean"}},"required":["name","model","expected","expectedProjectLifetime","confirmed"],"additionalProperties":false})"),
        [&ws](const Json& p){
            projectGuard(ws,p);
            lib::ai_data::keys(p,"model publication",{"name","model","expected","expectedProjectLifetime","confirmed"});
            if(!p["name"].isString()||!p.has("expected")||p["confirmed"].type()!=Json::Type::Bool||!p.getBool("confirmed"))
                throw std::runtime_error("Explicit confirmed model publication and original (or null) required");
            if(!ws.aiGraphReplacementPublisher)
                throw std::runtime_error("Model publication requires the shared Asset History owner");
            auto out=validateModel(p["model"]);
            const auto file=path(ws,p.getStr("name"),true);
            graph_asset::Transaction tx(file,ws.project.dir);
            const bool exists=tx.checkExpected(p,[&]{return load(file);});
            const auto next=out["model"].dump(2)+"\n";
            if(next.size()>maxBytes)throw std::runtime_error("AI model exceeds byte limit");
            const auto before=exists?readProjectFileBytes(tx.target()):std::string{};
            if(exists&&(before.size()>maxBytes||!graph_asset::sameDocument(Json::parse(before),p["expected"])))
                throw std::runtime_error("AI model changed before publication");
            const bool changed=!exists||before!=next;
            if(changed)ws.aiGraphReplacementPublisher(ProjectFileEdit{tx.target(),before,next,{},0,false,!exists});
            out.set("changed",Json::fromBool(changed));out.set("historyRecorded",Json::fromBool(changed));
            out.set("name",p["name"]);out.set("original",out["model"]);
            if(changed)ws.note({Change::Project,0,0,-1,-1,-1,"AI model published"});
            return out;
        }});
    ws.registerOp({"ai_graph_list","List AI planning assets in the current project; includes project lifetime for guarded writes.",
        Json::parse(R"({"type":"object","additionalProperties":false})"),[&ws](const Json&){
            const auto dir=directory(ws);std::vector<std::string> names;
            if (fs::exists(dir)) for (const auto& entry:fs::directory_iterator(dir)) {
                if (entry.path().extension()==".json" && fs::is_regular_file(entry.symlink_status()) &&
                    validName(entry.path().stem().string())) {
                    if (names.size()>=1024) throw std::runtime_error("AI graph list exceeds 1024 assets");
                    names.push_back(entry.path().stem().string());
                }
            }
            std::sort(names.begin(),names.end());
            auto out=Json::object(),rows=Json::array();
            for (const auto& n:names) rows.push(Json::string(n));
            out.set("ok",Json::fromBool(true));out.set("graphs",std::move(rows));
            out.set("projectLifetime",Json::string(std::to_string(ws.projectLifetime())));return out;
        }});
    ws.registerOp({"ai_graph_get","Read a validated AI planning asset and its original document for optimistic save.",
        Json::parse(R"({"type":"object","properties":{"name":{"type":"string"}},"required":["name"],"additionalProperties":false})"),
        [&ws](const Json& p){return read(ws,p.getStr("name"));}});
    ws.registerOp({"ai_graph_validate","Validate and canonicalize GOAP, HTN, BT and optional Living World setup profiles without writing or executing.",
        Json::parse(R"({"type":"object","properties":{"graph":{"type":"object"},"text":{"type":"string","maxLength":262144}},"oneOf":[{"required":["graph"]},{"required":["text"]}],"additionalProperties":false})"),
        [](const Json& p){return validate(candidate(p));}});
    ws.registerOp({"ai_graph_catalog","Discover native AI graph kinds and BT node kinds; runtime bindings are project-owned.",
        Json::parse(R"({"type":"object","additionalProperties":false})"),[](const Json&){
            return Json::parse(R"({"ok":true,"schema":1,"kinds":["goap","htn","tree"],"nodeKinds":["sequence","selector","condition","intent"],"maxDefinitions":1024,"maxNodes":1024,"maxBytes":262144,"livingProfiles":{"maxProfiles":256,"traits":["caution","sociability","ambition","curiosity","compassion","discipline"],"setupOnly":true},"runtimeBinding":"explicit native project setup"})");
        }});
    ws.registerOp({"ai_graph_history_status","Read the shared Asset History cursor and whether its next undo/redo boundary is an AI graph. Never skips unrelated assets.",
        Json::parse(R"({"type":"object","additionalProperties":false})"),[&ws](const Json&){
            if(ws.project.dir.empty())throw std::runtime_error("Open a project first");
            if(ws.aiGraphHistoryHandler)return ws.aiGraphHistoryHandler(Json::object(),false);
            Json out=Json::object();out.set("ok",Json::fromBool(true));
            out.set("available",Json::fromBool(false));
            out.set("reason",Json::string("Asset History owner is not installed in this host"));
            out.set("projectLifetime",Json::string(std::to_string(ws.projectLifetime())));return out;
        }});
    ws.registerOp({"ai_graph_history_step","Undo or redo the exact current AI graph boundary in the shared Asset History. Requires explicit confirmation and a fresh status version and project lifetime.",
        Json::parse(R"({"type":"object","properties":{"direction":{"type":"string","enum":["undo","redo"]},"expectedVersion":{"type":"string"},"expectedProjectLifetime":{"type":"string"},"confirmed":{"type":"boolean"}},"required":["direction","expectedVersion","expectedProjectLifetime","confirmed"],"additionalProperties":false})"),
        [&ws](const Json& p){
            projectGuard(ws,p);
            if(!p.isObject()||p.size()!=4||p["confirmed"].type()!=Json::Type::Bool||!p.getBool("confirmed")||
               !p["expectedVersion"].isString()||p.getStr("expectedVersion").empty()||
               (p.getStr("direction")!="undo"&&p.getStr("direction")!="redo"))
                throw std::runtime_error("Confirm AI history direction against the current version");
            if(!ws.aiGraphHistoryHandler)throw std::runtime_error("Asset History owner is not installed in this host");
            return ws.aiGraphHistoryHandler(p,true);
        }});
    ws.registerOp({"ai_graph_set","Validate and save AI asset. Requires current project lifetime and original graph (null for create only). Does not apply to live simulation.",
        Json::parse(R"({"type":"object","properties":{"name":{"type":"string"},"graph":{"type":"object"},"text":{"type":"string","maxLength":262144},"expected":{"type":["object","null"]},"expectedProjectLifetime":{"type":"string"}},"required":["name","expected","expectedProjectLifetime"],"oneOf":[{"required":["graph"]},{"required":["text"]}],"additionalProperties":false})"),
        [&ws](const Json& p){
            projectGuard(ws,p);
            if (!p.has("expected")) throw std::runtime_error("Explicit original graph or null required");
            auto out=validate(candidate(p));
            const auto file=path(ws,p.getStr("name"));
            graph_asset::Transaction tx(file,ws.project.dir);
            const bool exists=tx.checkExpected(p,[&]{return load(file);});
            const auto next=out["graph"].dump(2)+"\n";
            bool changed=true,recorded=false;
            if (exists) {
                const auto before=readProjectFileBytes(tx.target());
                if (before.size()>maxBytes ||
                    !graph_asset::sameDocument(Json::parse(before),p["expected"]))
                    throw std::runtime_error("AI graph changed before publication");
                changed=before!=next;
                if (changed && ws.aiGraphReplacementPublisher) {
                    ws.aiGraphReplacementPublisher(ProjectFileEdit{tx.target(),before,next});
                    recorded=true;
                } else if(changed){requireUntrackedWriteAllowed(ws);tx.replace(next,maxBytes);}
            } else if(ws.aiGraphReplacementPublisher){
                ws.aiGraphReplacementPublisher(ProjectFileEdit{tx.target(),{},next,{},0,false,true});
                recorded=true;
            } else {requireUntrackedWriteAllowed(ws);tx.replace(next,maxBytes);}
            out.set("historyRecorded",Json::fromBool(recorded));
            out.set("changed",Json::fromBool(changed));
            out.set("original",out["graph"]);out.set("name",p["name"]);
            if(changed)ws.note({Change::Project,0,0,-1,-1,-1,"AI graph saved"});
            return out;
        }});
}
} // namespace aiverse::editor

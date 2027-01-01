#include "WorldPersistenceOps.h"

#include "Workspace.h"
#include "WorldOperatorJobs.h"
#include "AuthorityPools.h"
#include <chrono>
#include <thread>
#include "engine/world/ActorPersistentSession.h"
#include "engine/actor/Project.h"
#include "engine/game/GameCore.h"
#include "engine/net/authority/Session.h"
#include "engine/platform/ContentReader.h"
#include "engine/world/WorldPersistenceDiagnostics.h"
#include "engine/mechanics/world/SimulationLod.h"
#include "engine/mechanics/world/RegionResidencyConfig.h"
#include <filesystem>
#include <fstream>

namespace nemi::editor {
namespace {
namespace fs=std::filesystem;
namespace wd=nemi::world;
constexpr size_t budget=64u*1024u*1024u;
using Uuid=std::array<uint8_t,16>;
using Control=WorldOperatorJobs::Control;
struct SavedProject {std::string root;actor::Project project;};
// The operation has checked them: decimal text and 32 lowercase hex digits (apps/editor/fledge/world_save_ops.fdg).
uint64_t u64(const Json& p,const char* key){return std::stoull(p.getStr(key,"0"));}
Uuid uuid(const std::string& name){
    Uuid id{};
    for(size_t i=0;i<id.size();++i)id[i]=uint8_t(std::stoul(name.substr(i*2,2),nullptr,16));
    return id;
}
// All maintenance is confined to a project-owned private directory. Do not
// follow symlinks, including lock and manifest entries. This is a cooperating
// local operator API, not a sandbox against concurrent hostile filesystem edits.
fs::path directory(const SavedProject& ws,const std::string& name,bool create){
    const auto root=fs::path(ws.root)/"world-saves";
    const auto dir=root/name;
    auto check=[&](const fs::path& p){
        auto status=fs::symlink_status(p);
        if(status.type()==fs::file_type::not_found&&create){
            if(!fs::create_directory(p))throw std::runtime_error("cannot create private world directory");
            status=fs::symlink_status(p);
        }
        if(!fs::is_directory(status)||fs::is_symlink(status))throw std::runtime_error("world directory missing or unsafe");
    };
    check(root);check(dir);
    for(const auto& entry:fs::directory_iterator(dir)){
        if(!fs::is_regular_file(entry.symlink_status()))throw std::runtime_error("unsafe world directory entry");
    }
    return dir;
}
actor::Project readProject(const Workspace& ws){
    if(ws.project.dir.empty()||ws.project.rulesDirty||ws.map.dirty||ws.project.manifestDirty)
        throw std::runtime_error("save project documents before world maintenance");
    // Match the server CLI: project rules and map are read from saved files;
    // only the external asset reader may resolve content.rpak.
    return actor::readProject([&](const std::string& name,std::string& out){
        if(!wd::safeAssetPath(name))return false;
        const auto root=fs::canonical(ws.project.dir);
        const auto path=fs::weakly_canonical(root/name);
        auto relative=path.lexically_relative(root);
        if(relative.empty()||*relative.begin()==".."||relative.is_absolute())return false;
        std::ifstream input(path,std::ios::binary|std::ios::ate);
        if(!input)return false;
        const auto size=input.tellg();
        if(size<0||uint64_t(size)>32u*1024u*1024u)return false;
        out.resize(size_t(size));input.seekg(0);
        return bool(input.read(out.data(),std::streamsize(out.size())));
    });
}
SavedProject snapshot(const Workspace& ws,bool listOnly=false){
    if(ws.project.dir.empty())throw std::runtime_error("open a project first");
    SavedProject saved;saved.root=ws.project.dir;
    if(!listOnly)saved.project=readProject(ws);
    return saved;
}
void check(Control* job){if(job)job->check();}
void irreversible(Control* job,const char* phase){if(job)job->irreversible(phase);}
struct Offline {
    std::string worldId;
    std::unique_ptr<Simulation> sim;
    std::unique_ptr<actor::ActorPersistentSession> session;
    Offline(const SavedProject& ws,const Json& p,bool create=false,Control* job=nullptr){
        check(job);
        const auto id=p.getStr("world");const auto world=uuid(id);worldId=id;
        const auto& project=ws.project;
        if(!project.rules.has("regionOwnership"))throw std::runtime_error("project has no region ownership capability");
        const auto reader=nemi::platform::makeContentReader(ws.root);
        std::string identity="aiverse.actor.portable.v1:"+std::to_string(net::authority::contentId(project.rules,project.map));
        if(project.map["world"].getBool("async")){
            auto assets=wd::WorldAssets::parse(project.map["world"]);std::string error;
            size_t files=0;
            if(job)job->progress("asset-audit");
            auto observed=[&](const std::string& file,std::string& out){
                if(job&&job->cancelled())return false;
                if(!reader(file,out))return false;
                if(job){Json p=Json::object();p.set("assetsRead",wd::worldCounter(++files));
                    p.set("assetsTotal",wd::worldCounter(assets.hashes.size()));job->progress("asset-audit",std::move(p));}
                return true;
            };
            if(!assets.verifyAll(observed,&error)){check(job);throw std::runtime_error(error);}
            identity=wd::WorldAssets::persistenceIdentity(project.rules,project.map);
        }
        check(job);
        if(job)job->progress("setup");
        sim=std::make_unique<Simulation>(SimConfig{u64(p,"seed"),actor::readConfig(project.rules).tickRate,0,false},
            std::make_unique<game::GameCore>());
        sim->setup(project.rules,project.map);
        auto* host=actor::tryHost(*sim);
        if(!host)throw std::runtime_error("no supported portable persistence adapter");
        session=std::make_unique<actor::ActorPersistentSession>(*sim,*host,identity,budget);
        check(job);
        if(create)irreversible(job,"creating");
        const auto dir=directory(ws,id,create);
        if(job&&!create){
            using R=actor::ActorPersistentSession::RecoveryResult;
            if(session->beginRecovery(dir,world)!=R::Loading)throw std::runtime_error("world busy or recovery refused");
            auto result=R::Loading;
            while(result==R::Loading){
                if(job->cancelled())session->cancelRecovery();
                const auto progress=session->recoveryProgress();
                Json p=Json::object();
                p.set("checkpointBytes",wd::worldCounter(progress.checkpointBytes));
                p.set("checkpointTotal",wd::worldCounter(progress.checkpointTotal));
                p.set("walBytes",wd::worldCounter(progress.walBytes));
                p.set("frames",wd::worldCounter(progress.frames));
                p.set("sequence",wd::worldCounter(progress.sequence));
                using Phase=wd::UnifiedWalSession::RecoveryPhase;
                const char* phase=progress.phase==Phase::Checkpoint?"checkpoint-read":
                    progress.phase==Phase::Replay?"wal-replay":progress.phase==Phase::OpenWriter?"open-writer":"recovery-validation";
                job->progress(phase,std::move(p));
                result=session->pollRecovery();
                if(result==R::Loading)std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
            check(job);
            if(result!=R::Ready)throw std::runtime_error("world recovery failed");
        }else if(!session->start(dir,world,!create,false))throw std::runtime_error("world busy, incompatible, incomplete or recovery required");
        if(job&&!create)job->progress("maintenance");
    }
    Json status()const{
        const auto* state=session->durableState();const auto* manifest=session->durableManifest();
        if(!state||!manifest)throw std::runtime_error("no finalized world");
        auto j=wd::ledgerStatus(state->ledger,state->world);
        j.set("mode",Json::string("offline"));j.set("tick",Json::number(int64_t(sim->tick())));
        j.set("sequence",wd::worldCounter(state->sequence));j.set("generation",wd::worldCounter(manifest->generation));
        j.set("checkpointBytes",wd::worldCounter(manifest->checkpointBytes));
        auto handoff=Json::object();
        handoff.set("worldId",Json::string(worldId));
        handoff.set("seed",wd::worldCounter(sim->config().seed));
        handoff.set("minimumTick",Json::number(int64_t(sim->tick())));
        j.set("handoff",std::move(handoff));
        return j;
    }
};
Json ids(const std::vector<uint64_t>& values){Json j=Json::array();for(auto v:values)j.push(wd::worldCounter(v));return j;}
Json planJson(const wd::RegionRetentionPlan& p){
    Json j=Json::object();j.set("valid",Json::fromBool(p.valid));j.set("overBudget",Json::fromBool(p.overBudget));
    j.set("retainedBytes",wd::worldCounter(p.retainedBytes));j.set("removeGenerations",ids(p.removeGenerations));return j;
}
wd::RegionRetentionPolicy policy(const Json& p){return {size_t(u64(p,"keepPrevious")),u64(p,"maxBytes")};}
const char* backupStatus(wd::UnifiedBackupStatus status){
    using S=wd::UnifiedBackupStatus;
    switch(status){
        case S::MetadataOnly:return "metadata-only";case S::Recoverable:return "recoverable";
        case S::WrongWorld:return "wrong-world";case S::MissingCheckpoint:return "missing-checkpoint";
        case S::RecoveryFailed:return "recovery-failed";default:return "invalid-metadata";
    }
}

// Names of the folders with saves; the operation picks those of worlds.
Json saveNames(const SavedProject& ws){
    Json rows=Json::array();
    const auto root=fs::path(ws.root)/"world-saves";const auto st=fs::symlink_status(root);
    if(st.type()==fs::file_type::not_found)return rows;
    if(!fs::is_directory(st)||fs::is_symlink(st))throw std::runtime_error("unsafe world-saves directory");
    for(const auto& e:fs::directory_iterator(root))
        if(fs::is_directory(e.symlink_status()))rows.push(Json::string(e.path().filename().string()));
    return rows;
}
Json backups(Offline& op,const Json& p){
    const auto catalog=op.session->backups(p.getBool("verify"));Json j=Json::object(),rows=Json::array();
    for(const auto& entry:catalog.entries){
        Json row=Json::object();row.set("generation",wd::worldCounter(entry.generation));row.set("active",Json::fromBool(entry.active));
        row.set("status",Json::string(backupStatus(entry.status)));
        if(entry.status==wd::UnifiedBackupStatus::Recoverable){row.set("sequence",wd::worldCounter(entry.lastSequence));row.set("revision",wd::worldCounter(entry.lastRevision));}
        rows.push(std::move(row));
    }
    j.set("complete",Json::fromBool(catalog.complete));j.set("backups",std::move(rows));return j;
}
Json work(const SavedProject& ws,const Json& p,Control* job){
    check(job);
    if(p.has("wrong"))throw std::runtime_error(p.getStr("wrong"));
    const auto what=p.getStr("do");
    if(what=="list")return saveNames(ws);
    Offline op(ws,p,what=="create",job);
    if(what=="page"){
        const auto* state=op.session->durableState();
        return wd::ledgerPage(state->ledger,u64(p,"after"),size_t(u64(p,"limit")),p.getBool("bootstrap"),u64(p,"expectedRevision"));
    }
    if(what=="checkpoint"){
        irreversible(job,"checkpoint-write");
        if(!op.session->checkpoint(u64(p,"retainRevisions")))throw std::runtime_error("checkpoint refused; recovery required");
    }
    if(what=="backups"){if(job)job->progress("backup-scan");return backups(op,p);}
    if(what=="retention_preview"){if(job)job->progress("retention-preview");return planJson(op.session->retentionPlan(policy(p)));}
    if(what=="retention_apply"){
        std::vector<uint64_t> expected;
        for(const auto& value:p["expectedGenerations"].items())expected.push_back(std::stoull(value.str()));
        irreversible(job,"retention-apply");const auto result=op.session->cleanupRetention(policy(p),expected);auto j=planJson(result.plan);
        j.set("ok",Json::fromBool(result.ok));j.set("removed",ids(result.removed));j.set("failedGeneration",wd::worldCounter(result.failedGeneration));return j;
    }
    if(what=="fork"){
        const auto dest=p.getStr("newWorld");
        irreversible(job,"fork-write");const auto path=directory(ws,dest,true);
        if(op.session->forkGeneration(u64(p,"generation"),path,uuid(dest))!=wd::RegionWalWrite::Ok)throw std::runtime_error("fork refused");
        Json j=Json::object();j.set("ok",Json::fromBool(true));j.set("world",Json::string(dest));return j;
    }
    return op.status();
}
}   // namespace

struct WorldOperators {
    WorldOperatorJobs jobs;
    AuthorityPools pools;
    Json pool(const Workspace& ws,const Json& p){
        const auto what=p.getStr("do");
        if(what=="status")return pools.status(ws.project.dir);
        if(what!="start")return pools.control(ws.project.dir,p.getStr("id"),int(p.getInt("port",0)));
        if(jobs.occupied())throw std::runtime_error("release the outstanding world job first");
        const auto saved=snapshot(ws);const auto world=p.getStr("world");
        return pools.start(saved.root,directory(saved,world,false).string(),world,p.getStr("seed"),uint32_t(p.getInt("minimumTick")),p.getInt("primary"),p.getInt("standby"));
    }
    uint64_t start(const Workspace& ws,const Json& p){
        if(jobs.occupied())throw std::runtime_error("world job slot occupied; release terminal result first");
        auto saved=snapshot(ws,p.getStr("name")=="world_save_list");
        auto root=saved.root;
        return jobs.start(root,p.getStr("name"),[saved=std::move(saved),p](Control& control){return work(saved,p,&control);});
    }
};

std::optional<Json> worldSaveAnswer(Workspace& ws,const std::string& what,const Json& with){
    if(!what.starts_with("worlds."))return {};
    const auto name=what.substr(7);
    if(name=="lod")return world::simulationLodConfigJson(world::readSimulationLod(with["value"]));
    if(name=="residency")
        return world::regionResidencyConfigJson(with.getBool("saved")?world::readRegionResidency(with["value"]):world::readRegionResidencyConfig(with["value"]));
    if(!ws.worldOperators)ws.worldOperators=std::make_shared<WorldOperators>();
    auto& mine=*ws.worldOperators;
    if(name=="pool")return mine.pool(ws,with);
    if(name=="start")return wd::worldCounter(mine.start(ws,with));
    if(name=="status")return mine.jobs.status(std::stoull(with.str()));
    if(name=="cancel")return Json::fromBool(mine.jobs.cancel(std::stoull(with.str())));
    if(name=="release")return Json::fromBool(mine.jobs.release(std::stoull(with.str())));
    if(name!="work"&&name!="free")return {};
    if(mine.jobs.occupied())throw std::runtime_error("world job slot occupied; poll/release it first");
    return name=="work"?work(snapshot(ws,with.getStr("do")=="list"),with,nullptr):Json::fromBool(true);
}
}

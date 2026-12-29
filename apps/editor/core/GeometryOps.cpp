#include "GeometryOps.h"
#include "Workspace.h"
#ifdef NEMI_STRATA_EDITOR_ENABLED
#include "engine/render/StrataModelAdapter.h"
#include "engine/render/StrataCooked.h"
#include "engine/render/StrataDiskPages.h"
#include "engine/render/StrataAutoSelect.h"
#endif
#include "engine/render/GeometryScene.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <map>

namespace nemi::editor {
namespace {
namespace fs=std::filesystem;
fs::path projectPath(const Workspace& ws,const std::string& relative){
    if(ws.project.dir.empty())throw std::runtime_error("open a project first");
    if(relative.empty()||fs::path(relative).is_absolute())throw std::runtime_error("expected project-relative path");
    const auto root=fs::weakly_canonical(ws.project.dir),target=fs::weakly_canonical(root/relative),rel=target.lexically_relative(root);
    if(rel.empty()||*rel.begin()=="..")throw std::runtime_error("path escapes project");
    return target;
}
render::FileReader reader(const Workspace& ws){return [&ws](const std::string& file,std::string& out){const auto path=projectPath(ws,file);std::ifstream f(path,std::ios::binary);if(!f)return false;std::ostringstream s;s<<f.rdbuf();out=s.str();return true;};}
// Same routing and upload preparation as GeometryScene. Only editor operations
// may write archives. The game reads them through the project FileReader.
using SceneModels=std::map<std::string,std::unique_ptr<render::Model>>;
static void cookScene(Workspace& ws, Json& scene, SceneModels* validated=nullptr) {
#ifdef NEMI_STRATA_EDITOR_ENABLED
    if (scene["hlod"].getBool("enabled") || !scene["strata"].getBool("enabled",true)) return;
    Json settings=scene.has("strata") ? scene["strata"] : Json::object();
    const auto dir=settings.getStr("cooked","strata-cooked");
    const auto root=projectPath(ws,dir);
    render::StrataAutoSelectConfig cfg;
    if (settings.getInt("minTriangles")>0) cfg.minTriangles=settings.getInt("minTriangles");
    const auto read=reader(ws);
    // Accumulate the routing policy once, even if a scene references a
    // source thousands of times. The full save already validated its models.
    struct Usage { size_t count=0,forced=0,disabled=0; bool geometry=false; };
    std::map<std::string,Usage> usages;
    for (const auto& i:scene["instances"].items()) {
        auto& use=usages[i.getStr("model")];
        ++use.count;
        const auto policy=render::parseGeometryPolicy(i["geometry"]);
        use.geometry |= policy.clusters || policy.shadowClusters || policy.occluder;
        if (i["strata"].type()==Json::Type::Bool)
            i["strata"].boolean()?++use.forced:++use.disabled;
    }
    size_t vertices=0;
    for (const auto& [file,use]:usages) {
        const auto& [count,forced,disabled,geometry]=use;
        if (disabled==count) continue;
        auto model=validated?std::move(validated->at(file)):render::loadModel(file,read);
        if (!model || (vertices+=model->vertices.size())>2000000)
            throw std::runtime_error("STRATA editor source budget exceeded");
        const bool automatic=settings.getStr("select")=="all" ||
            render::strataPreferred(render::strataSourceFacts(*model,count),cfg);
        if (!forced && !automatic) continue;
        if (geometry) render::prepareGeometry(*model);
        if (!disabled && (automatic || forced==count)) render::strata::prepareStrataOnlySource(*model);
        else render::prepareModelUpload(*model);
        const auto archive=root/render::strata::cookedFilename(file);
        if (fs::is_symlink(archive) || fs::is_symlink(archive.string()+".tmp"))
            throw std::runtime_error("STRATA archive may not be a symlink");
        render::strata::SceneStaging staging;
        staging.setAllowPreparedRootLods(true);
        staging.setTolerateSourceSeamDefects(true);
        render::strata::CookIo io;
        io.read=[&](const std::string& name,std::string& data){return read(dir+"/"+name,data);};
        io.writeDirectory=root.string();
        staging.setCookIo(std::move(io));
        if (!staging.stage(file,*model)) continue; // ineligible sources keep their original model
        const auto& record=staging.cookRecords().back();
        if (!record.writeError.empty()) throw std::runtime_error(record.writeError);
        const auto& stream=settings["streaming"];
        if (stream.isObject() && stream.getBool("enabled",true) && stream.getBool("diskPages",true)) {
            const auto pages=root/render::strata::DiskIndexPages::archiveFilename(file);
            if (fs::is_symlink(pages) || fs::is_symlink(pages.string()+".tmp"))
                throw std::runtime_error("STRATA page archive may not be a symlink");
            if ((record.written || !fs::is_regular_file(pages)) && !staging.writeDiskArchives(root.string()))
                throw std::runtime_error("Unable to publish STRATA disk pages for "+file);
            if(render::strata::DiskIndexPages::vertexBudgetBytes(stream["vertexBudgetMB"].toDouble(0))){
                const auto mesh=root/render::strata::DiskIndexPages::meshArchiveFilename(file,model->vertices);
                if(fs::is_symlink(mesh) || fs::is_symlink(mesh.string()+".tmp"))
                    throw std::runtime_error("STRATA mesh archive may not be a symlink");
                std::string error;
                if((record.written || !fs::is_regular_file(mesh)) &&
                   !staging.writeDiskArchives(root.string(),file,*model,&error))
                    throw std::runtime_error("Unable to publish STRATA mesh pages for "+file+": "+error);
            }
        }
    }
    settings.set("cooked",Json::string(dir));
    settings.set("enabled",Json::fromBool(true));
    scene.set("strata",settings);
#else
    (void)ws; (void)scene; (void)validated;
#endif
}
Json number(uint64_t n){return Json::number(int64_t(n));}

// What the staging of STRATA makes of a model.
Json staging(const Workspace& ws,const std::string& name){
#ifndef NEMI_STRATA_EDITOR_ENABLED
    (void)ws;(void)name;
    throw std::runtime_error("STRATA builder unavailable; rebuild with NEMI_BUILD_STRATA=ON");
#else
    projectPath(ws,name); // validate before invoking loaders, including their dependencies
    size_t remaining=64*1024*1024;
    auto model=render::loadModel(name,[&](const std::string& file,std::string& out){
        const auto path=projectPath(ws,file);
        std::ifstream f(path,std::ios::binary|std::ios::ate);
        if(!f)return false;
        const auto length=f.tellg();
        if(length<0||uint64_t(length)>remaining)throw std::runtime_error("STRATA input exceeds 64 MiB read budget");
        remaining-=size_t(length);out.resize(size_t(length));f.seekg(0);
        return bool(f.read(out.data(),std::streamsize(length)));
    });
    if(model->vertices.size()>250000||model->indices.size()>750000)
        throw std::runtime_error("STRATA analysis exceeds 250000 vertices or 750000 indices");
    render::strata::ModelAsset asset;std::string error;
    if(!render::strata::buildModelAsset(*model,{},asset,&error))throw std::runtime_error("STRATA build: "+error);
    Json r=Json::object(),skipped=Json::array();
    for(const auto& v:asset.skipped){auto j=Json::object();j.set("mesh",Json::number(int64_t(v.mesh)));j.set("primitive",Json::number(int64_t(v.primitive)));j.set("reason",Json::string(v.reason));skipped.push(j);}
    uint64_t nodes=0,meshlets=0,bytes=0,rejected=0,certified=0;
    for(const auto& v:asset.primitives){nodes+=v.geometry.nodes.size();meshlets+=v.geometry.meshlets.size();bytes+=v.geometry.indices.size()*sizeof(uint32_t);rejected+=v.geometry.seamRejectedParents;certified+=v.geometry.seamCertified;}
    r.set("eligiblePrimitives",Json::number(int64_t(asset.primitives.size())));
    r.set("skipped",skipped);r.set("clusterNodes",Json::number(int64_t(nodes)));
    r.set("meshlets",Json::number(int64_t(meshlets)));r.set("auxiliaryIndexBytes",Json::number(int64_t(bytes)));
    r.set("seamCertifiedPrimitives",Json::number(int64_t(certified)));r.set("seamRejectedParents",Json::number(int64_t(rejected)));
    r.set("sourceSeamsCertified",Json::fromBool(asset.sourceSeamsCertified));
    r.set("sharedBoundarySegments",Json::number(int64_t(asset.sharedGeometricBoundarySegments)));
    return r;
#endif
}

Json model(const Workspace& ws,const std::string& name){
    auto model=render::loadModel(name,reader(ws));
    if(model->vertices.size()>2000000)throw std::runtime_error("geometry analyze: exceeds 2 million vertices");
    size_t triangles=0;bool morph=false,opaque=true;
    for(auto& mesh:model->meshes)for(auto& primitive:mesh.primitives){triangles+=primitive.indexCount/3;morph|=primitive.morphTargets>0;}
    for(auto& material:model->materials)opaque&=material.alpha==render::AlphaMode::Opaque&&!material.transparent&&!material.shaderGraph;
    const bool rigid=model->skins.empty()&&model->clips.empty()&&!morph;
    render::prepareGeometry(*model);
    size_t clusters=0,fine=0,coarse=0;
    if(model->geometry)for(auto& group:model->geometry->primitives)for(auto& c:group){++clusters;fine+=c.indexCount/3;coarse+=c.coarseCount/3;}
    Json r=Json::object();
    r.set("triangles",number(triangles));r.set("vertices",number(model->vertices.size()));r.set("materials",number(model->materials.size()));
    r.set("rigid",Json::fromBool(rigid));r.set("opaque",Json::fromBool(opaque));
    r.set("clusters",number(clusters));r.set("clusterFineTriangles",number(fine));r.set("clusterCoarseTriangles",number(coarse));
    return r;
}

// Every model of a scene has to stand still: what moves is an entity of the game.
SceneModels sceneModels(const Workspace& ws,const Json& scene){
    SceneModels validated; size_t vertices=0;
    for(auto& i:scene["instances"].items())for(const auto& file:{i.getStr("model"),i["proxy"].getStr("model")})if(!file.empty()&&!validated.count(file)){
        auto& m=validated[file];
        m=render::loadModel(file,reader(ws));
        if(m->vertices.empty()||m->indices.empty())throw std::runtime_error("geometry scene: source has no triangles");
        vertices+=m->vertices.size();if(vertices>2000000)throw std::runtime_error("geometry scene: exceeds 2 million source vertices");
        if(!m->skins.empty()||!m->clips.empty())throw std::runtime_error("geometry scene: animated assets must remain entities");
        for(auto& mesh:m->meshes)for(auto& primitive:mesh.primitives)if(primitive.morphTargets)throw std::runtime_error("geometry scene: morph assets must remain entities");}
    return validated;
}

Json readScene(const Workspace& ws,const Json& with){
    const auto file=projectPath(ws,with.getStr("file"));
    if(with.getBool("optional") && !fs::exists(file))return {};
    return Json::parseFile(file.string());
}

// The file changes as a whole or not at all. "whole": a new scene, whose models are looked at.
void saveScene(Workspace& ws,const Json& with){
    const std::string name=with.getStr("file");
    const bool whole=with.getBool("whole");
    Json scene=with["scene"];
    render::GeometryScene::validate(scene);
    const auto check=[](const fs::path& p){if(fs::is_symlink(p))throw std::runtime_error("geometry scene: temporary path is symlink");};
    if(whole)check(fs::path(ws.project.dir)/(name+".tmp"));
    const auto file=projectPath(ws,name),tmp=projectPath(ws,name+".tmp");
    const auto text=[&]{
        auto out=scene.dump(whole?2:1)+"\n";
        if(whole&&out.size()>2*1024*1024)throw std::runtime_error("geometry scene: exceeds 2 MiB");
        return out;
    };
    text();
    if(whole){
        auto models=sceneModels(ws,scene);
        cookScene(ws,scene,&models);
    }else cookScene(ws,scene);
    const auto bytes=text();
    check(tmp);
    {std::ofstream f(tmp,std::ios::binary|std::ios::trunc);f<<bytes;f.close();if(!f)throw std::runtime_error("geometry scene: write failed");}
    fs::rename(tmp,file);
}
}
std::string configuredGeometryScene(const Workspace& ws){
    if(ws.map.data.planet())return {};
    return ws.map.data.worldSpace ? ws.map.data.extra.getStr("geometryScene") : ws.project.manifest.getStr("geometryScene");
}

std::optional<Json> geometryAnswer(Workspace& ws,const std::string& what,const Json& with){
    if(what=="geometry.strata"){
#ifdef NEMI_STRATA_EDITOR_ENABLED
        return Json::fromBool(true);
#else
        return Json::fromBool(false);
#endif
    }
    if(what=="geometry.staging")return staging(ws,with.str());
    if(what=="geometry.model")return model(ws,with.str());
    if(what=="geometry.scene")return readScene(ws,with);
    if(what=="geometry.policy"){
        render::parseGeometryPolicy(with["policy"]);
        const auto type=with.getStr("type");
        if(!ws.project.rulesJson["types"][type].isObject())throw std::runtime_error("unknown type '"+type+"'");
        return Json::fromBool(true);
    }
    if(what=="geometry.check"){render::GeometryScene::validate(with);return Json::fromBool(true);}
    if(what=="geometry.save"){saveScene(ws,with);return Json::fromBool(true);}
    return {};
}
}

#include "SurfaceProxyOps.h"
#include "Workspace.h"
#include "BrandingOps.h"
#include "engine/pack/Sha256.h"
#include "tools/branding/BrandImage.h"
#include "tools/modeling/SurfaceProxy.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace nemi::editor {
namespace {
namespace fs=std::filesystem;
fs::path path(const Workspace& ws,const std::string& name){
    if(ws.project.dir.empty())throw std::runtime_error("open a project first");
    if(name.empty()||fs::path(name).is_absolute())throw std::runtime_error("surface proxy: expected project-relative path");
    auto root=fs::weakly_canonical(ws.project.dir),p=fs::weakly_canonical(root/name),rel=p.lexically_relative(root);
    if(rel.empty()||*rel.begin()=="..")throw std::runtime_error("surface proxy: path escapes project");
    return p;
}
render::FileReader reader(const Workspace& ws){return [&ws](const std::string& name,std::string& out){std::ifstream f(path(ws,name),std::ios::binary);if(!f)return false;std::ostringstream s;s<<f.rdbuf();out=s.str();return true;};}
modeling::Build bake(const Workspace& ws,const Json& p){
    std::vector<std::string> warnings;auto source=render::loadModel(p.getStr("model"),reader(ws),&warnings);
    if(!warnings.empty())throw std::runtime_error("surface proxy: resolve source loader warning before baking: "+warnings.front());
    Json options=Json::object();for(const auto key:{"mode","axis","resolution","fit"})if(p.has(key))options.set(key,p[key]);
    return modeling::bakeSurfaceProxy(*source,options);
}
std::string exportProxy(const modeling::Build& baked,const Json& request){
    Json recipe=Json::object();
    recipe.set("source",request["model"]);
    for(const char* key:{"fit","mode","resolution"}) recipe.set(key,baked.report[key]);
    recipe.set("axis",Json::string(request.getStr("axis","auto")));
    Json extras=Json::object();
    extras.set("aiverseSurfaceProxy",recipe);
    return modeling::exportGlb(*baked.model,extras);
}
std::string digest(const std::string& bytes){
    const auto hash=pack::sha256(bytes.data(),bytes.size());
    return pack::toHex(hash.data(),hash.size());
}
Json look(const Workspace& ws,const Json& p){
    auto baked=bake(ws,p);
    baked.report.set("digest",Json::string(digest(exportProxy(baked,p))));
    auto& image=baked.model->images.front();
    branding::Image raster{image.width,image.height,std::move(image.rgba)};
    baked.report.set("png_base64",Json::string(base64Encode(branding::encodePng(raster))));
    baked.report.set("width",Json::number(int64_t(image.width)));
    baked.report.set("height",Json::number(int64_t(image.height)));
    return baked.report;
}
Json bakeInto(const Workspace& ws,const Json& p){
    const auto dest=path(ws,p.getStr("target"));
    if(dest.extension()!=".glb"||fs::exists(dest))throw std::runtime_error("surface proxy: target must be a new .glb file");
    // Serialize cooperating bakers without truncating an existing output or following temp symlinks.
    fs::create_directories(dest.parent_path());const fs::path lock=dest.string()+".lock";
    if(!fs::create_directory(lock))throw std::runtime_error("surface proxy: target is locked");
    struct Guard{fs::path p;~Guard(){std::error_code ec;fs::remove(p/"output.glb",ec);fs::remove(p,ec);}} guard{lock};
    if(fs::exists(dest))throw std::runtime_error("surface proxy: target already exists");
    auto baked=bake(ws,p);const auto bytes=exportProxy(baked,p);
    if (p.has("expectedDigest") && p.getStr("expectedDigest")!=digest(bytes))
        throw std::runtime_error("source changed since preview; analyze the model again");
    const auto tmp=lock/"output.glb";
    {std::ofstream f(tmp,std::ios::binary);f.write(bytes.data(),std::streamsize(bytes.size()));f.close();if(!f)throw std::runtime_error("surface proxy: write failed");}
    // Hard-link publication is atomic and fails if another writer created the destination.
    fs::create_hard_link(tmp,dest);
    return baked.report;
}
// Whether the second model stands in for the first.
Json fits(const Workspace& ws,const std::string& source,const std::string& model){
    auto original=render::loadModel(source,reader(ws)),baked=render::loadModel(model,reader(ws));
    if(!original->skins.empty()||!original->clips.empty())throw std::runtime_error("surface proxy: source is animated");
    for(auto& mesh:original->meshes)for(auto& prim:mesh.primitives)if(prim.morphTargets)throw std::runtime_error("surface proxy: source has morph targets");
    if(baked->materials.size()!=1||baked->materials[0].name!="surfaceProxy"||baked->images.size()!=3||baked->indices.size()>36||!baked->skins.empty()||!baked->clips.empty())throw std::runtime_error("surface proxy: expected a baked surface proxy");
    return Json::fromBool(true);
}
}
std::optional<Json> proxyAnswer(const Workspace& ws,const std::string& what,const Json& with){
    if(what=="proxy.look")return look(ws,with);
    if(what=="proxy.bake")return bakeInto(ws,with);
    if(what=="proxy.view")return ws.project.rulesJson["types"][with.str()]["view"];
    if(what=="proxy.fits")return fits(ws,with[size_t(0)].str(),with[size_t(1)].str());
    return {};
}
}

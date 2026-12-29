#include "ShaderGraphOps.h"
#include "GraphAssetTransaction.h"
#include "engine/render/graph/ShaderGraph.h"
#include <filesystem>
#include <fstream>
#include <random>
#if defined(__APPLE__)
#include <stdio.h>
#include <cerrno>
#elif defined(_WIN32)
#include <windows.h>
#endif

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
fs::path graphPath(const Workspace& ws, const std::string& name) {
    const fs::path root=fs::weakly_canonical(ws.project.dir);
    const fs::path path=root/"shaders"/(name+".json");
    // Preserve the requested leaf for Transaction's symlink check. Resolving
    // it first would turn an in-project alias into an apparently regular file.
    if(fs::is_symlink(fs::symlink_status(path))) throw std::runtime_error("graph path is a symlink");
    const auto relative=fs::weakly_canonical(path).lexically_relative(root);
    if(relative.empty() || relative=="." || *relative.begin()=="..") throw std::runtime_error("graph path escapes project");
    return path;
}
void createGraphFile(const fs::path& file,const std::string& bytes) {
    fs::create_directories(file.parent_path());
    if(fs::exists(file))throw std::runtime_error("Shader Graph already exists");
    std::random_device random;
    fs::path directory;
    do {directory=file.parent_path()/(".shader-write-"+std::to_string(random()));}
    while(!fs::create_directory(directory));
    struct Cleanup {
        fs::path path;
        ~Cleanup(){std::error_code ec;fs::remove(path/"asset",ec);fs::remove(path,ec);}
    } cleanup{directory};
    const auto pending=directory/"asset";
    std::ofstream stream(pending,std::ios::binary);
    stream<<bytes;stream.close();
    if(!stream)throw std::runtime_error("Cannot write Shader Graph");
    // Publish the complete new asset without overwriting a concurrent creator.
#if defined(__APPLE__)
    if(::renamex_np(pending.c_str(),file.c_str(),RENAME_EXCL)!=0)
        throw fs::filesystem_error("Create Shader Graph",file,std::error_code(errno,std::generic_category()));
#elif defined(_WIN32)
    if(!::MoveFileW(pending.c_str(),file.c_str()))
        throw fs::filesystem_error("Create Shader Graph",file,std::error_code(int(::GetLastError()),std::system_category()));
#else
    fs::create_hard_link(pending,file);
#endif
}
Json load(const Workspace& ws,const std::string& name) {
    const auto path=graphPath(ws,name);
    if(fs::file_size(path)>256*1024) throw std::runtime_error("graph file exceeds 256 KiB");
    return Json::parseFile(path.string());
}
Json both(const Json& g) {
    const auto p=render::graph::compile(g,{},render::graph::SourceTarget::Both);
    Json r=Json::object();
    r.set("nodes",Json::number(int64_t(p.nodes)));r.set("samples",Json::number(int64_t(p.samples)));
    r.set("vertexGlsl",Json::string(p.vertexGlsl));r.set("vertexMsl",Json::string(p.vertexMsl));r.set("glsl",Json::string(p.glsl));r.set("msl",Json::string(p.msl));return r;
}
Json catalog() {
    Json ops=Json::array();
    for(auto& op:render::graph::catalog()) {
        Json n=Json::object(),domains=Json::array();
        n.set("id",Json::string(op.id));n.set("inputs",Json::number(int64_t(op.inputs)));n.set("vertex",Json::fromBool(op.vertex));
        for(auto d:{"material","postfx","particle"})if(render::graph::supports(op,d))domains.push(Json::string(d));
        n.set("domains",std::move(domains));ops.push(std::move(n));
    }
    return ops;
}
Json names(const Workspace& ws) {
    const auto dir=graphPath(ws,"placeholder").parent_path();
    Json out=Json::array();
    if(fs::exists(dir)) for(const auto& e:fs::directory_iterator(dir)) if(e.is_regular_file() && e.path().extension()==".json") out.push(Json::string(e.path().stem().string()));
    return out;
}
}

// What apps/editor/fledge/shader_graph_ops.fdg asks for: "shader.graph" with a name gives a saved graph, "shader.both" the code of one, and so on.
std::optional<Json> shaderAnswer(const Workspace& ws,const std::string& what,const Json& with) {
    if(what=="shader.catalog")return catalog();
    if(what=="shader.names")return names(ws);
    if(what=="shader.graph")return load(ws,with.str());
    if(what=="shader.both")return both(with);
    if(what=="shader.domain")return Json::string(render::graph::compile(with).domain);
    if(what=="shader.default")return render::graph::makeDefault(with.str());
    if(what!="shader.create" && what!="shader.save")return {};
    const auto name=with.getStr("name");
    const auto path=graphPath(ws,name);
    graph_asset::Transaction tx(path,ws.project.dir);
    if(what=="shader.create")createGraphFile(path,with.getStr("text"));
    else {
        tx.checkExpected(with,[&]{return load(ws,name);});
        tx.replace(with.getStr("text"),256*1024);
    }
    return Json();
}
}

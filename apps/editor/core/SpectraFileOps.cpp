// Files beside the effects of a game for apps/editor/fledge/fx_library_ops.fdg: libraries of functions for graphs, and what runs on the
// graphics card. Values, no code. A published graph is never changed here.
#include "FxOps.h"
#include "GraphAssetTransaction.h"
#include "engine/fx/SpectraFX.h"
#include "engine/fx/SpectraFxGpuEmitterLibrary.h"
#include "engine/fx/SpectraFxGpuRoutes.h"
#include <filesystem>
#include <fstream>
#include <iterator>

namespace nemi::editor {
namespace {
namespace fs=std::filesystem;

// ---- functions

fs::path libraryPath(const Workspace& ws,const std::string& name) {
    return fs::path(ws.project.dir)/"fx"/"functions"/(name+".vfxfn.json");
}
fs::path graphPath(const Workspace& ws,const std::string& name) {
    return fs::path(ws.project.dir)/"fx"/"graphs"/(name+".vfx.json");
}
std::string readText(const fs::path& path) {
    std::ifstream in(path,std::ios::binary);
    if(!in)throw std::runtime_error("cannot read "+path.generic_string());
    std::string content((std::istreambuf_iterator<char>(in)),
                         std::istreambuf_iterator<char>());
    if(content.size()>(1u<<20))throw std::runtime_error("function graph exceeds 1 MiB");
    return content;
}
void store(const Workspace& ws,const Json& with) {
    graph_asset::Transaction tx(libraryPath(ws,with.getStr("name")),ws.project.dir);
    if(with.has("expected")){
        const auto& expected=with["expected"];
        const bool exists=fs::exists(tx.target());
        if(!(expected.isNull()&&!exists) &&
           !(expected.isString()&&exists&&readText(tx.target())==expected.str()))
            throw std::runtime_error("Function library changed on disk. Reload before exporting.");
    }
    tx.replace(with.getStr("text"),1u<<20);
}
Json libraries(const Workspace& ws) {
    Json out=Json::array();
    std::error_code ec;
    for(fs::directory_iterator it(fs::path(ws.project.dir)/"fx"/"functions",ec),end;!ec&&it!=end;it.increment(ec))
        if(it->is_regular_file(ec))out.push(Json::string(it->path().filename().string()));
    return out;
}
Json faults(bool valid,const std::vector<std::string>& errors) {
    Json out=Json::object(),list=Json::array();
    for(const auto& error:errors)list.push(Json::string(error));
    out.set("valid",Json::fromBool(valid));
    out.set("errors",std::move(list));
    return out;
}
Json merge(const Workspace& ws,const Json& with) {
    Json graph=with.has("graph")?with["graph"]:Json::parse(readText(graphPath(ws,with.getStr("source"))));
    const Json library=Json::parse(readText(libraryPath(ws,with.getStr("library"))));
    std::vector<std::string> errors;
    const bool ok=spectra::mergeFunctionLibrary(graph,library,errors,with.getBool("overwrite"));
    Json out=faults(ok,errors);
    if(!ok)return out;
    fx::EffectDef compiled;
    std::vector<std::string> wrong;
    const bool valid=spectra::compileGraph(graph,compiled,wrong);
    out.set("validation",faults(valid,wrong));
    out.set("graph",std::move(graph));
    return out;
}

// ---- on the graphics card

void refuseLink(const fs::path& path) {
    if (fs::is_symlink(fs::symlink_status(path)))
        throw std::runtime_error("GPU asset path contains a symbolic link");
}
fs::path gpuFolder(const Workspace& ws) {
    const auto fx = fs::path(ws.project.dir) / "fx";
    refuseLink(fx);
    refuseLink(fx / "gpu");
    return fx / "gpu";
}
fs::path gpuFile(const Workspace& ws, const std::string& name) {
    const auto path = gpuFolder(ws) / name;
    refuseLink(path);
    return path;
}
Json readSource(const fs::path& path) {
    if (!fs::exists(path)) return Json{};
    if (!fs::is_regular_file(path)) throw std::runtime_error("Expected a GPU asset file");
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot open GPU asset");
    std::string text{std::istreambuf_iterator<char>(input), {}};
    return Json::string(text);
}
void validate(bool ofRoutes, const Json& source) {
    if (!source.isString()) throw std::runtime_error("Expected source text");
    const auto doc = Json::parse(source.str());
    std::string error;
    if (ofRoutes) {
        fx::SpectraFxGpuRouteAsset::Routes routes;
        if (!fx::SpectraFxGpuRouteAsset::read(doc, routes, &error)) throw std::runtime_error(error);
    } else {
        fx::SpectraFxHybridEmitter::Config config;
        if (!fx::SpectraFxGpuEmitterAsset::read(doc, config, &error)) throw std::runtime_error(error);
    }
}
struct PendingWrite {
    fs::path directory;
    ~PendingWrite() {
        std::error_code ec;
        fs::remove(directory / "source", ec);
        fs::remove(directory, ec);
    }
};
void save(const fs::path& path, const Json& with) {
    fs::create_directories(path.parent_path());
    auto lock = path;
    lock += ".writing";
    if (!fs::create_directory(lock)) throw std::runtime_error("GPU asset is busy");
    PendingWrite pending{lock};
    const auto current = readSource(path);
    const auto& expected = with["expected"];
    if (!(current.isNull() && expected.isNull()) &&
        !(current.isString() && expected.isString() && current.str() == expected.str()))
        throw std::runtime_error("File changed on disk. Reload before saving.");
    const auto temp = lock / "source";
    std::ofstream output(temp, std::ios::binary);
    output << with["text"].str();
    output.close();
    if (!output) throw std::runtime_error("Cannot write GPU asset");
    if (current.isNull()) fs::create_hard_link(temp, path);
    else fs::rename(temp, path);
}
Json gpuNames(const Workspace& ws) {
    const auto dir = gpuFolder(ws);
    Json out = Json::array();
    if (fs::exists(dir))
        for (const auto& entry : fs::directory_iterator(dir))
            if (fs::is_regular_file(entry.symlink_status())) out.push(Json::string(entry.path().filename().string()));
    return out;
}
} // namespace

std::optional<Json> fxFileAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("fxfile.")) return {};
    const std::string kind = what.substr(7);
    if (kind == "libraries") return libraries(ws);
    if (kind == "library") return Json::string(readText(libraryPath(ws, with.str())));
    if (kind == "graph") return Json::string(readText(graphPath(ws, with.str())));
    if (kind == "merge") return merge(ws, with);
    if (kind == "faults") {
        std::vector<std::string> errors;
        const bool valid = spectra::validateFunctionLibrary(with, errors);
        return faults(valid, errors);
    }
    if (kind == "gpu.names") return gpuNames(ws);
    if (kind == "gpu.source") return readSource(gpuFile(ws, with.str()));
    if (kind == "store") store(ws, with);
    if (kind == "gpu.check" || kind == "gpu.save") {
        const auto path = gpuFile(ws, with.getStr("file"));
        validate(with.getBool("routes"), with["text"]);
        if (kind == "gpu.save") save(path, with);
    }
    return Json();
}
} // namespace nemi::editor

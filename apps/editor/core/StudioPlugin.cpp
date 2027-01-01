#include "engine/core/UserData.h"
#include "StudioPlugin.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/Names.h"
#include "engine/core/ApiVersion.h"
#include "Workspace.h"
#include "PackageTool.h"
#include "engine/platform/EngineDir.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <chrono>
#include <mutex>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
fs::path pluginRoot() {
    // Never resolve a native module relative to the project or current directory.
#ifdef _WIN32
    if (auto path=_wgetenv(L"NEMI_STUDIO_PLUGIN_HOME")) return fs::path(path);
    if (auto path=_wgetenv(L"LOCALAPPDATA")) return nemi::userLocalData(fs::path(path),"StudioPlugins");
#else
    if (auto path=std::getenv("NEMI_STUDIO_PLUGIN_HOME")) return fs::path(path);
    if (auto path=std::getenv("HOME")) return nemi::userData(fs::path(path),"StudioPlugins");
#endif
    return {};
}
std::string readAll(const std::string& path) {
    std::ifstream file(path,std::ios::binary);
    std::string data{std::istreambuf_iterator<char>(file),{}};
    if (!file && !file.eof()) throw std::runtime_error("Package read failed");
    return data;
}
// NEMI_STUDIO_SAFE_MODE=1: no plugin code runs this session (native modules and trusted UI modules).
bool safeMode() {
    const char* v=std::getenv("NEMI_STUDIO_SAFE_MODE");
    return v && std::string(v)=="1";
}
Json call(PluginRequest invoke, const std::string& op, const std::string& project, const std::string& params) {
    struct Response { bool error=true; std::string value; } result;
    invoke(op.c_str(),project.c_str(),params.c_str(),&result,[](void* ctx,int error,const char* text){
        auto& r=*static_cast<Response*>(ctx);
        r.value=text;
        r.error=error!=0;
    });
    if (result.error) throw std::runtime_error(result.value);
    return Json::parse(result.value);
}
// ------------------------------------------------------------------ native packages
// Every installed package with plugin.json loads at start through one generic loader. The ABI, not the plugin id,
// selects the entry points: aiverse-studio-plugin-1 (current) and the legacy aiverse-medical-1 / aiverse-studio-1
// layouts kept for one release. No plugin id is known to the engine.
const char* hostTarget() {
#if defined(__APPLE__)
    const char* os="darwin";
#elif defined(_WIN32)
    const char* os="windows";
#else
    const char* os="linux";
#endif
#if defined(__aarch64__) || defined(_M_ARM64)
    static const std::string target=std::string(os)+"-"+(std::string(os)=="linux" ? "aarch64" : "arm64");
#elif defined(_WIN32)
    static const std::string target=std::string(os)+"-amd64";
#else
    static const std::string target=std::string(os)+"-x86_64";
#endif
    return target.c_str();
}
// What manifests say, and what follows from it, is in apps/editor/fledge/studio_plugins.fdg.
Json decide(const char* what, const Json& with) {
    return fledge::editorStep("studio_plugins",what,with);
}
// The same with the files of the folder: plugin_files.fdg.
Json onDisk(const char* what, const Json& with) {
    return fledge::editorStep("plugin_files",what,with)["result"];
}
// What these want to know of this program; `host()` below adds what became of the native packages.
Json self() {
    auto out=Json::object();
    const auto root=pluginRoot();
    out.set("root",Json::string(root.is_absolute() ? root.string() : std::string()));
    out.set("target",Json::string(hostTarget()));
    out.set("safe",Json::fromBool(safeMode()));
    out.set("engine",Json::string(kApiVersionString));
    auto api=Json::array();
    for (int n:{kApiVersionMajor,kApiVersionMinor}) api.push(Json::number(int64_t(n)));
    api.push(Json::string(kApiVersionString));
    out.set("api",std::move(api));
    return out;
}
struct Package {
    std::string id,abi,version,title,reason;
    bool loaded=false,projectScoped=true;
    PluginRequest invoke=nullptr;
    Json operations=Json::array(), windows=Json::array(), extends=Json::array();
    std::string script,style;
};
void* openModule(const fs::path& path, const char* symbol, void** handleOut) {
    // Process lifetime. A running workspace retains function pointers until restart.
#ifdef _WIN32
    auto handle=LoadLibraryExW(path.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
    *handleOut=handle;
    return handle ? reinterpret_cast<void*>(GetProcAddress(handle,symbol)) : nullptr;
#else
    auto handle=dlopen(path.c_str(),RTLD_NOW|RTLD_LOCAL);
    *handleOut=handle;
    return handle ? dlsym(handle,symbol) : nullptr;
#endif
}
void* moduleSymbol(void* handle, const char* symbol) {
#ifdef _WIN32
    return reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(handle),symbol));
#else
    return dlsym(handle,symbol);
#endif
}
// Verifies and loads one package whose requirements are already loaded.
void loadPackage(Package& p, const Json& info, const std::vector<Package>& ready) {
    const auto& plan=info["plan"];
    p.windows=plan["windows"];p.extends=plan["extends"];p.projectScoped=plan.getBool("projectScoped");
    const auto verified=[&](const char* kind,int64_t limit){
        if (plan[kind][size_t(0)].str().empty()) return std::string();
        auto asked=self();
        asked.set("id",Json::string(p.id));asked.set("file",plan[kind]);asked.set("most",Json::number(limit));
        return onDisk("file",asked).str();
    };
    const auto textOf=[&](const char* kind,int64_t limit){ const auto path=verified(kind,limit); return path.empty() ? path : readAll(path); };
    p.script=textOf("ui",4<<20);
    p.style=textOf("style",1<<20);
    // A native dependency is bound once: the first required package that has a module.
    PluginRequest dependency=nullptr;
    for (const auto& need:info["needs"].items())
        for (const auto& r:ready) if (r.id==need[size_t(0)].str() && r.invoke && !dependency) dependency=r.invoke;
    const auto module=verified("module",256<<20);
    if (!module.empty()) {
        void* handle=nullptr;
        p.invoke=reinterpret_cast<PluginRequest>(openModule(module,plan.getStr("symbol").c_str(),&handle));
        if (!p.invoke) throw std::runtime_error("Cannot load module for this platform");
        auto bind=reinterpret_cast<void(*)(PluginRequest)>(moduleSymbol(handle,"aiverseBindV1"));
        if (p.abi=="aiverse-studio-1" && !bind) throw std::runtime_error("Missing dependency entry point");
        if (p.abi=="aiverse-studio-1" && !dependency) throw std::runtime_error("Missing required native plugin");
        if (bind && dependency) bind(dependency);
        p.operations=call(p.invoke,"","","{}");
        auto given=Json::object();
        given.set("id",Json::string(p.id));given.set("abi",Json::string(p.abi));given.set("operations",p.operations);
        decide("module_operations",given);
    }
    p.loaded=true;
}
Json summary(const std::vector<Package>& list) {
    auto out=Json::array();
    for (const auto& p:list) {
        auto one=Json::object();
        for (const auto& [key,value]:{std::pair{"id",&p.id},{"version",&p.version},{"title",&p.title},{"reason",&p.reason}}) one.set(key,Json::string(*value));
        one.set("loaded",Json::fromBool(p.loaded));one.set("windows",p.windows);one.set("extends",p.extends);
        out.push(std::move(one));
    }
    return out;
}
// Every installed package with plugin.json loads at start through one generic loader, in the order of requirements.
const std::vector<Package>& packages() {
    static const std::vector<Package> list=[]{
        std::vector<Package> out;
        Json pending=onDisk("packages",self());
        const auto take=[&](size_t at){
            const auto& info=pending.items()[at];
            Package p;
            p.id=info.getStr("id");p.abi=info.getStr("abi");p.version=info.getStr("version");p.title=info.getStr("title");p.reason=info.getStr("reason");
            return p;
        };
        for (int64_t from=0;pending.size();) {
            auto asked=Json::object();
            asked.set("pending",pending);asked.set("ready",summary(out));asked.set("from",Json::number(from));
            const auto next=decide("next",asked);
            from=next.getInt("at");
            if (from<0) break;
            Package p=take(size_t(from));
            if (p.reason.empty()) {
                try {
                    if (!next.getStr("reason").empty()) throw std::runtime_error(next.getStr("reason"));
                    loadPackage(p,pending[size_t(from)],out);
                } catch (const std::exception& e) {
                    p.reason=e.what();
                    std::cerr<<"Studio plugin "<<p.id<<" disabled: "<<e.what()<<'\n';
                }
            }
            out.push_back(std::move(p));
            pending.eraseAt(size_t(from));
        }
        for (size_t i=0;i<pending.size();++i) { out.push_back(take(i));out.back().reason="Circular plugin requirement."; }
        return out;
    }();
    return list;
}
const Package* loadedPackage(const std::string& id) {
    for (const auto& p:packages()) if (p.id==id && p.loaded) return &p;
    return nullptr;
}
const Package* packageForOp(const std::string& op) {
    for (const auto& p:packages())
        if (p.loaded) for (const auto& o:p.operations.items()) if (o.getStr("name")==op) return &p;
    return nullptr;
}
// ------------------------------------------------------------------ trusted UI runtime (P2)
// A trusted aiverse-studio-plugin-1 package with entry.ui runs its module in Studio's page through activate(studio).
// Unlike native modules it is read from disk on every request, so installing, updating, enabling or disabling one
// takes effect without a restart. Its native module, if any, still loads at start.
Json host(const char* key={}, const Json& value={}) {
    auto out=self();
    out.set("packages",summary(packages()));
    if (key) out.set(key,value);
    return out;
}
Json windowsOf(const Json& made) {
    for (const auto& why:made["skipped"].items()) std::cerr<<"Plugin window skipped: "<<why.str()<<'\n';
    return made["windows"];
}
}
bool dependentStudioOp(const std::string& op) {
    const auto* p=packageForOp(op);
    return p && p->projectScoped;
}
Json dependentStudioPanel(const std::string& id) {
    const auto* p=loadedPackage(id);
    if(!p || p->script.empty() || !p->windows.size()) throw std::runtime_error("Plugin unavailable");
    auto panel=Json::object();
    panel.set("script",Json::string(p->script));
    panel.set("style",Json::string(p->style));
    return panel;
}
Json studioPluginExtension(const std::string& panel) {
    for (const auto& p:packages())
        if (p.loaded && !p.script.empty() && std::any_of(p.extends.items().begin(),p.extends.items().end(),[&](const Json& x){return x.str()==panel;})) {
            auto web=Json::object();
            web.set("script",Json::string(p.script));
            web.set("style",Json::string(p.style));
            return web;
        }
    return {};
}
// Names registered by registerStudioPlugins for JS plugin operations.
std::vector<std::string>& uiOpNames() { static std::vector<std::string> names; return names; }
bool studioPluginUiOpRegistered(const std::string& name) { return std::find(uiOpNames().begin(),uiOpNames().end(),name)!=uiOpNames().end(); }
std::string studioPluginUiOp(const std::string& name) {
    if (!fledge::isName(fledge::NameKind::Operation,name)) return {};
    const auto list=onDisk("pages",host("operation",Json::string(name)));
    for (const auto& u:list.items()) {
        if (!u.getStr("reason").empty()) continue;
        for (const auto& op:u["ops"].items()) if (op.getStr("name")==name) return u.getStr("id");
    }
    return {};
}
void registerStudioPlugins(Workspace& ws) {
    // JS operations of UI plugins: listed for MCP, answered only through the Studio agent link while the plugin runs.
    const auto list=onDisk("pages",host());
    for (const auto& u:list.items()) {
        if (!u.getStr("reason").empty()) continue;
        for (const auto& op:u["ops"].items()) {
            const auto name=op.getStr("name");
            if (std::any_of(ws.ops().begin(),ws.ops().end(),[&](const auto& o){return o.name==name;})) {
                std::cerr<<"Studio plugin "<<u.getStr("id")<<": operation "<<name<<" already exists\n";
                continue;
            }
            const auto title=u.getStr("title");
            uiOpNames().push_back(name);
            ws.registerOp({name,op.getStr("description"),op["schema"],[name,title](const Json&)->Json{
                auto e=Json::object();
                e.set("error",Json::string(name+" runs in the "+title+" plugin inside Studio: open Studio with the plugin enabled."));
                return e;
            },false,true});
        }
    }
    for (const auto& package:packages()) {
        if (!package.invoke) continue;
        for (const auto& op:package.operations.items()) {
            auto name=op.getStr("name");
            // A plugin never replaces an engine operation or another plugin's.
            if (std::any_of(ws.ops().begin(),ws.ops().end(),[&](const auto& o){return o.name==name;})) {
                std::cerr<<"Studio plugin "<<package.id<<": operation "<<name<<" already exists\n";
                continue;
            }
            const PluginRequest invoke=package.invoke;
            ws.registerOp({name,op.getStr("description"),op["schema"],[&ws,name,invoke](const Json& args){
                return call(invoke,name,ws.project.dir,args.dump());
            }});
        }
    }
}
Json studioPluginWindows() { return windowsOf(onDisk("windows",host())); }

Json studioPluginWindow(const std::string& plugin, const std::string& window) {
    auto asked=self();
    asked.set("plugin",Json::string(plugin));asked.set("window",Json::string(window));
    const auto wanted=onDisk("window",asked);
    auto out=Json::object();
    out.set("html",Json::string(readAll(wanted["path"].str())));
    out.set("version",wanted["version"]);
    return out;
}

Json manageStudioPlugins(const std::string& engineDir, const std::string& action, const std::string& id) {
    auto asked=Json::object();
    if (action=="progress") {
        // Read while an install runs on another worker: the manager writes this file, no Python is started.
        std::error_code ec;
        const auto age=fs::file_time_type::clock::now()-fs::last_write_time(pluginRoot()/".downloads"/"progress.json",ec);
        asked=self();
        asked.set("recent",Json::fromBool(!ec && pluginRoot().is_absolute() && age<std::chrono::seconds(30)));
        return onDisk("progress",asked);
    }
    asked.set("action",Json::string(action));asked.set("id",Json::string(id));
    asked.set("absolute",Json::fromBool(fs::path(id).is_absolute()));
    std::vector<std::string> args;
    const auto accepted=decide("arguments",asked);
    for (const auto& x:accepted.items()) args.push_back(x.str());
    const std::string tool="tools/studio-plugins/manager.py";
    fs::path root(engineDir);
    // Standalone Studio and its MCP have tools next to the executable, or in the app resources on macOS.
    auto bundled=platform::hostExecutablePath(nullptr).parent_path();
#ifdef __APPLE__
    bundled=bundled.parent_path()/"Resources";
#endif
    if (bundled.is_absolute() && fs::is_regular_file(bundled/tool)) root=bundled;
    if (!root.is_absolute()) throw std::runtime_error("Missing Studio installation directory");
    auto result=runPythonJsonTool(root.string(),tool,args);
    // Running versions: native packages stay loaded until restart; HTML panels reload on open.
    return onDisk("status",host("result",result));
}

namespace {
std::mutex pageStatesMutex;
Json pageStates;
}

void setStudioPluginPageStates(const Json& plugins) {
    auto asked=Json::object();
    asked.set("plugins",plugins);
    auto next=decide("page_states",asked);
    std::lock_guard<std::mutex> lock(pageStatesMutex);
    pageStates=std::move(next);
}

Json studioPluginRuntime() {
    Json page;
    { std::lock_guard<std::mutex> lock(pageStatesMutex); page=pageStates; }
    return onDisk("runtime",host("page",page));
}

Json studioPluginModule(const std::string& id) {
    const auto made=onDisk("module",host("only",Json::string(id)));
    const auto& files=made["files"];
    auto out=Json::object();
    out.set("version",made["version"]);
    out.set("revision",made["revision"]);
    out.set("script",Json::string(readAll(files[size_t(0)].str())));
    out.set("style",Json::string(files.size()<2 ? std::string() : readAll(files[size_t(1)].str())));
    return out;
}

}

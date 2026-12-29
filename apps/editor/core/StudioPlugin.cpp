#include "engine/core/UserData.h"
#include "StudioPlugin.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/Names.h"
#include "engine/core/ApiVersion.h"
#include "Workspace.h"
#include "PackageTool.h"
#include "engine/platform/EngineDir.h"
#include "engine/pack/Sha256.h"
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
std::string read(const fs::path& file, size_t limit) {
    if (fs::is_symlink(file)||!fs::is_regular_file(file)) throw std::runtime_error("Missing package file");
    auto size=fs::file_size(file);
    if (!size||size>limit) throw std::runtime_error("Invalid package size");
    std::string data(size,'\0');
    if (!std::ifstream(file,std::ios::binary).read(data.data(),size)) throw std::runtime_error("Package read failed");
    return data;
}
// A file [name, SHA-256] that the manifest of a package names.
std::string verifiedFile(const fs::path& dir, const Json& file, size_t limit) {
    const auto name=file[size_t(0)].str();
    auto bytes=read(dir/name,limit);
    auto digest=pack::sha256(bytes.data(),bytes.size());
    if (file[size_t(1)].str()!=pack::toHex(digest.data(),digest.size()))
        throw std::runtime_error("Damaged package file: "+name+". Reinstall it in Plugin Manager.");
    return bytes;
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
bool pluginId(const std::string& id) { return fledge::isName(fledge::NameKind::Plugin,id); }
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
    return Json::parse(fledge::editorOpStep("studio_plugins",what,with.dump(-1),"{}",{}));
}
Json textOr(const fs::path& file, size_t limit) {
    try { return Json::string(read(file,limit)); }
    catch (const std::exception& e) { auto out=Json::object();out.set("error",Json::string(e.what()));return out; }
}
Json described(const fs::path& dir, const std::string& id, bool link) {
    auto one=Json::object();
    one.set("id",Json::string(id));one.set("link",Json::fromBool(link));
    std::error_code ec;
    for (const char* kind:{"plugin","panel"}) {
        const auto file=dir/(std::string(kind)+".json");
        if (fs::is_regular_file(file,ec)) one.set(kind,textOr(file,64<<10));
    }
    return one;
}
// The plugin folder as studio_plugins.fdg gets it; "found" is missing without a folder.
Json installed() {
    auto out=Json::object();
    out.set("target",Json::string(hostTarget()));
    out.set("safe",Json::fromBool(safeMode()));
    out.set("engine",Json::string(kApiVersionString));
    auto api=Json::array();
    for (int n:{kApiVersionMajor,kApiVersionMinor}) api.push(Json::number(int64_t(n)));
    api.push(Json::string(kApiVersionString));
    out.set("api",std::move(api));
    const auto root=pluginRoot();
    std::error_code ec;
    if (!root.is_absolute() || !fs::is_directory(root,ec)) return out;
    out.set("state",textOr(root/"state.json",256<<10));
    std::vector<std::pair<std::string,bool>> ids;
    for (const auto& entry:fs::directory_iterator(root,ec)) {
        const auto id=entry.path().filename().string();
        if (entry.is_directory(ec) && pluginId(id)) ids.emplace_back(id,entry.is_symlink(ec));
    }
    std::sort(ids.begin(),ids.end());
    auto found=Json::array();
    for (const auto& [id,link]:ids) found.push(described(root/id,id,link));
    out.set("found",std::move(found));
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
void loadPackage(Package& p, const fs::path& dir, const Json& info, const std::vector<Package>& ready) {
    const auto& plan=info["plan"];
    p.windows=plan["windows"];p.extends=plan["extends"];p.projectScoped=plan.getBool("projectScoped");
    const auto verified=[&](const char* kind,size_t limit){
        return plan[kind][size_t(0)].str().empty() ? std::string() : verifiedFile(dir,plan[kind],limit);
    };
    p.script=verified("ui",4<<20);
    p.style=verified("style",1<<20);
    // A native dependency is bound once: the first required package that has a module.
    PluginRequest dependency=nullptr;
    for (const auto& need:info["needs"].items())
        for (const auto& r:ready) if (r.id==need[size_t(0)].str() && r.invoke && !dependency) dependency=r.invoke;
    const auto module=plan["module"][size_t(0)].str();
    if (!module.empty()) {
        verified("module",256<<20);
        void* handle=nullptr;
        p.invoke=reinterpret_cast<PluginRequest>(openModule(dir/module,plan.getStr("symbol").c_str(),&handle));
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
        const auto root=pluginRoot();
        Json pending=decide("packages",installed());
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
                    loadPackage(p,root/p.id,pending[size_t(from)],out);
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
// Every one of them (trusted runs in the page, sandboxed in an isolated frame), see "pages" in studio_plugins.fdg; "reason" is empty
// when it may run.
Json uiPlugins(const Json& found) {
    auto out=decide("pages",found);
    const auto root=pluginRoot();
    for (auto& u:out.itemsMut()) {
        if (!u.getStr("reason").empty()) continue;
        const auto id=u.getStr("id");
        std::string reason;
        try {  // damaged files show up in the list, not only when the module is requested
            for (const auto& file:u["files"].items()) verifiedFile(root/id,file,size_t(std::stoul(file[size_t(2)].str())));
            if (u.getBool("native")) {  // trusted only
                // Native code loads at start: report why it failed then, or ask for a restart after a change.
                const auto at=std::find_if(packages().begin(),packages().end(),[&](const Package& p){return p.id==id;});
                const bool tried=at!=packages().end() && at->version==u.getStr("version") && at->reason!="Disabled in Plugin Manager.";
                if (tried && !at->loaded) reason=at->reason;
                else if (!tried) reason="Restart Studio to load this plugin's native code.";
            }
        } catch (const std::exception& e) { reason=e.what(); }
        if (!reason.empty()) u.set("reason",Json::string(reason));
    }
    return out;
}
Json uiPlugins(const char* key={}, const std::string& value={}) {
    auto found=installed();
    if (key) found.set(key,Json::string(value));
    return uiPlugins(found);
}
Json windowsOf(Json found) {
    found.set("pages",uiPlugins(found));
    found.set("packages",summary(packages()));
    auto out=decide("windows",found);
    for (const auto& why:out["skipped"].items()) std::cerr<<"Plugin window skipped: "<<why.str()<<'\n';
    return out["windows"];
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
    const auto list=uiPlugins("operation",name);
    for (const auto& u:list.items()) {
        if (!u.getStr("reason").empty()) continue;
        for (const auto& op:u["ops"].items()) if (op.getStr("name")==name) return u.getStr("id");
    }
    return {};
}
void registerStudioPlugins(Workspace& ws) {
    // JS operations of UI plugins: listed for MCP, answered only through the Studio agent link while the plugin runs.
    const auto list=uiPlugins();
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
Json studioPluginWindows() { return windowsOf(installed()); }

Json studioPluginWindow(const std::string& plugin, const std::string& window) {
    const auto root=pluginRoot();
    if (!root.is_absolute() || !pluginId(plugin)) throw std::runtime_error("Plugin unavailable");
    const auto dir=root/plugin;
    if (fs::is_symlink(dir) || !fs::is_directory(dir)) throw std::runtime_error("Plugin is not installed");
    auto asked=Json::object();
    asked.set("at",described(dir,plugin,false));asked.set("window",Json::string(window));
    const auto wanted=decide("window",asked);
    const auto file=wanted.getStr("file");
    auto bytes=read(dir/file,64<<20);
    auto digest=pack::sha256(bytes.data(),bytes.size());
    if (pack::toHex(digest.data(),digest.size())!=wanted.getStr("sha256"))
        throw std::runtime_error("Damaged plugin file: "+file+". Reinstall it in Plugin Manager.");
    auto out=Json::object();
    out.set("html",Json::string(std::move(bytes)));
    out.set("version",Json::string(wanted.getStr("version")));
    return out;
}

Json manageStudioPlugins(const std::string& engineDir, const std::string& action, const std::string& id) {
    auto asked=Json::object();
    if (action=="progress") {
        // Read while an install runs on another worker: the manager writes this file, no Python is started.
        const auto root=pluginRoot();
        const auto file=root/".downloads"/"progress.json";
        std::error_code ec;
        const auto age=fs::file_time_type::clock::now()-fs::last_write_time(file,ec);
        if (root.is_absolute() && !ec && age<std::chrono::seconds(30)) asked.set("text",textOr(file,4096));
        return decide("progress",asked);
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
    auto now=installed();
    now.set("windows",windowsOf(now));
    now.set("packages",summary(packages()));
    now.set("result",std::move(result));
    return decide("status",now);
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
    auto found=installed();
    found.set("pages",uiPlugins(found));
    found.set("found",Json());
    { std::lock_guard<std::mutex> lock(pageStatesMutex); found.set("page",pageStates); }
    return decide("runtime",found);
}

Json studioPluginModule(const std::string& id) {
    if (!pluginId(id)) throw std::runtime_error("Invalid plugin id");
    const auto list=uiPlugins("only",id);
    for (const auto& u:list.items()) {
        if (u.getStr("id")!=id) continue;
        if (!u.getStr("reason").empty()) throw std::runtime_error(u.getStr("reason"));
        const auto dir=pluginRoot()/id;
        const auto& files=u["files"].items();
        auto out=Json::object();
        out.set("version",u["version"]);
        out.set("revision",u["revision"]);
        out.set("script",Json::string(verifiedFile(dir,files.front(),4<<20)));
        out.set("style",Json::string(files.size()<2 ? std::string() : verifiedFile(dir,files.back(),1<<20)));
        return out;
    }
    throw std::runtime_error("Not an installed, enabled plugin with a UI module");
}

}

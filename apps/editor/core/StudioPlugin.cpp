#include "StudioPlugin.h"
#include "Workspace.h"
#include "PackageTool.h"
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#include "engine/pack/Sha256.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <array>
#include <charconv>
#include <algorithm>
#include <cctype>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace aiverse::editor {
namespace {
namespace fs = std::filesystem;
fs::path pluginRoot() {
    // Never resolve a native module relative to the project or current directory.
#ifdef _WIN32
    if (auto path=_wgetenv(L"AIVERSE_STUDIO_PLUGIN_HOME")) return fs::path(path);
    if (auto path=_wgetenv(L"LOCALAPPDATA")) return fs::path(path)/"AIVERSE"/"StudioPlugins";
#else
    if (auto path=std::getenv("AIVERSE_STUDIO_PLUGIN_HOME")) return fs::path(path);
    if (auto path=std::getenv("HOME")) return fs::path(path)/".aiverse"/"StudioPlugins";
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
struct Package {
    PluginRequest invoke=nullptr;
    Json operations;
    std::string script,style,version;
};
struct Contract {
    const char *id, *abi, *file, *symbol;
    std::set<std::string> operations;
};
const Contract base{"medical-sdk","aiverse-medical-1","medical.module","aiverseMedicalV1",{"medical_viewer_preview","anatomy_atlas_preview"}};
const Contract addon{"hospital-sdk","aiverse-studio-1","plugin.module","aiverseStudioV1",{"hospital_foundation"}};

bool compatible(std::string_view v) {
    std::array<unsigned,3> parts{};
    for (int i=0;i<3;++i) {
        auto end=v.data()+v.size();
        auto [next,ec]=std::from_chars(v.data(),end,parts[i]);
        if(ec!=std::errc{} || (i==2 ? next!=end : next==end || *next!='.')) return false;
        if(i<2) v.remove_prefix(next-v.data()+1);
    }
    return parts>=std::array<unsigned,3>{1,5,3};
}
Package load(const Contract& spec,PluginRequest dependency=nullptr) {
    auto root=pluginRoot();
    if (!root.is_absolute()) return {};
    const auto dir=root/spec.id;
    if (!fs::exists(dir)) return {};
    if (fs::is_symlink(dir)) throw std::runtime_error("Expected installed package directory");
    const auto info=Json::parse(read(dir/"plugin.json",16384));
    if (info.getStr("id")!=spec.id||info.getStr("abi")!=spec.abi)
        throw std::runtime_error("Incompatible package");
    auto verified=[&](const char* name,size_t limit){
        auto bytes=read(dir/name,limit);
        auto digest=pack::sha256(bytes.data(),bytes.size());
        if (info["files"].getStr(name)!=pack::toHex(digest.data(),digest.size()))
            throw std::runtime_error(std::string("Damaged package file: ")+name);
        return bytes;
    };
    Package p;
    p.version=info.getStr("version");
    p.script=verified("panel.js",4<<20);
    p.style=verified("panel.css",1<<20);
    verified(spec.file,256<<20);
    const auto path=dir/spec.file;
    // Process lifetime. A running workspace retains function pointers until restart.
#ifdef _WIN32
    auto handle=LoadLibraryExW(path.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(handle)
        p.invoke=reinterpret_cast<PluginRequest>(GetProcAddress(handle,spec.symbol));
#else
    auto handle=dlopen(path.c_str(),RTLD_NOW|RTLD_LOCAL);
    if(handle)
        p.invoke=reinterpret_cast<PluginRequest>(dlsym(handle,spec.symbol));
#endif
    if(!p.invoke) throw std::runtime_error("Cannot load module for this platform");
    if(dependency) {
#ifdef _WIN32
        auto bind=reinterpret_cast<void(*)(PluginRequest)>(GetProcAddress(handle,"aiverseBindV1"));
#else
        auto bind=reinterpret_cast<void(*)(PluginRequest)>(dlsym(handle,"aiverseBindV1"));
#endif
        if(!bind) throw std::runtime_error("Missing dependency entry point");
        bind(dependency);
    }
    p.operations=call(p.invoke,"","","{}");
    auto allowed=spec.operations;
    for(const auto& op:p.operations.items())
        if(!allowed.erase(op.getStr("name"))||!op["schema"].isObject()) throw std::runtime_error("Invalid operation");
    if(!allowed.empty()) throw std::runtime_error("Incomplete module");
    return p;
}
const Package& installed() {
    static const Package package=[]{
        try { return load(base); }
        catch(const std::exception& e) { std::cerr<<"Medical SDK disabled: "<<e.what()<<'\n';return Package{}; }
    }();
    return package;
}
const Package& dependent() {
    static const Package package=[]{
        try {
            if(installed().invoke && compatible(installed().version)) return load(addon,installed().invoke);
        } catch(const std::exception& e) {
            std::cerr<<"Studio extension disabled: "<<e.what()<<'\n';
        }
        return Package{};
    }();
    return package;
}
}
bool dependentStudioOp(const std::string& op) {
    return addon.operations.count(op) && dependent().invoke;
}
Json dependentStudioPanel(const std::string& id) {
    if(id!=addon.id || !dependent().invoke) throw std::runtime_error("Plugin unavailable");
    auto panel=Json::object();
    panel.set("script",Json::string(dependent().script));
    panel.set("style",Json::string(dependent().style));
    return panel;
}
void registerStudioPlugins(Workspace& ws) {
    for(const Package* package:{&installed(),&dependent()}) {
    if (!package->invoke) continue;
    for (const auto& op:package->operations.items()) {
        auto name=op.getStr("name");
        ws.registerOp({name,op.getStr("description"),op["schema"],[&ws,name,package](const Json& args){
            return call(package->invoke,name,ws.project.dir,args.dump());
        }});
    }
}
}
namespace {
bool pluginId(const std::string& id) {
    if (id.size()<2 || id.size()>63 || id[0]=='-') return false;
    for (char c:id) if (!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-')) return false;
    return true;
}
bool windowId(const std::string& id) {
    if (id.empty() || id.size()>32 || id[0]=='-' || id[0]=='_') return false;
    for (char c:id) if (!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-'||c=='_')) return false;
    return true;
}
bool htmlFile(const std::string& name) {
    if (name.size()<6 || name.size()>64 || name.find("..")!=std::string::npos || name.substr(name.size()-5)!=".html") return false;
    for (char c:name) if (!(std::isalnum(static_cast<unsigned char>(c))||c=='-'||c=='_'||c=='.')) return false;
    return true;
}
// Windows declared by an aiverse-panel-1 manifest. Without "windows" the package has one: panel.html.
Json panelWindows(const Json& info) {
    auto out=Json::array();
    if (!info.has("windows")) {
        auto w=Json::object();
        w.set("id",Json::string("main"));w.set("title",Json::string(info.getStr("title")));
        w.set("file",Json::string("panel.html"));w.set("sha256",Json::string(info.getStr("sha256")));
        if (info.has("titles")) w.set("titles",info["titles"]);
        out.push(std::move(w));
        return out;
    }
    for (const auto& w:info["windows"].items())
        if (windowId(w.getStr("id")) && htmlFile(w.getStr("file")) && w.getStr("sha256").size()==64) out.push(w);
    return out;
}
Json installedPanel(const std::string& id) {
    auto root=pluginRoot();
    if (!root.is_absolute() || !pluginId(id)) throw std::runtime_error("Plugin unavailable");
    const auto dir=root/id;
    if (fs::is_symlink(dir) || !fs::is_directory(dir)) throw std::runtime_error("Plugin is not installed");
    auto info=Json::parse(read(dir/"panel.json",64<<10));
    if (info.getStr("id")!=id || info.getStr("abi")!="aiverse-panel-1") throw std::runtime_error("Incompatible panel package");
    return info;
}
}

Json studioPluginWindows() {
    auto out=Json::array();
    auto root=pluginRoot();
    std::error_code ec;
    if (!root.is_absolute() || !fs::is_directory(root,ec)) return out;
    std::vector<std::string> ids;
    for (const auto& entry:fs::directory_iterator(root,ec))
        if (entry.is_directory() && !entry.is_symlink() && pluginId(entry.path().filename().string()))
            ids.push_back(entry.path().filename().string());
    std::sort(ids.begin(),ids.end());
    auto add=[&](const std::string& id,const Json& w,const char* kind,bool ready,const std::string& reason){
        auto item=Json::object();
        item.set("panel",Json::string("plugin:"+id+"/"+w.getStr("id")));
        item.set("plugin",Json::string(id));
        item.set("window",Json::string(w.getStr("id")));
        item.set("title",Json::string(w.getStr("title").empty() ? id : w.getStr("title")));
        if (w["titles"].isObject()) item.set("titles",w["titles"]);
        item.set("kind",Json::string(kind));
        item.set("ready",Json::fromBool(ready));
        item.set("reason",Json::string(reason));
        out.push(std::move(item));
    };
    for (const auto& id:ids) {
        try {
            if (fs::is_regular_file(root/id/"panel.json")) {
                const auto windows=panelWindows(installedPanel(id));
                for (const auto& w:windows.items()) add(id,w,"html",true,"");
            } else if (id==addon.id) {
                // Native extensions load at start: a package installed later waits for a restart.
                auto w=Json::object();
                w.set("id",Json::string("main"));w.set("title",Json::string("Hospital SDK"));
                const bool ready=dependent().invoke!=nullptr;
                add(id,w,"extension",ready,ready ? "" : !compatible(installed().version) ?
                    "Install or update Medical SDK and restart Studio." : "Restart Studio to load this plugin.");
            }
        } catch (const std::exception& e) {
            std::cerr<<"Plugin window skipped: "<<e.what()<<'\n';
        }
    }
    return out;
}

Json studioPluginWindow(const std::string& plugin, const std::string& window) {
    const auto info=installedPanel(plugin);
    const auto windows=panelWindows(info);
    for (const auto& w:windows.items()) {
        if (w.getStr("id")!=window) continue;
        auto bytes=read(pluginRoot()/plugin/w.getStr("file"),64<<20);
        auto digest=pack::sha256(bytes.data(),bytes.size());
        if (pack::toHex(digest.data(),digest.size())!=w.getStr("sha256"))
            throw std::runtime_error("Damaged plugin file: "+w.getStr("file")+". Reinstall it in Plugin Manager.");
        auto out=Json::object();
        out.set("html",Json::string(std::move(bytes)));
        out.set("version",Json::string(info.getStr("version")));
        return out;
    }
    throw std::runtime_error("Unknown plugin window");
}

Json manageStudioPlugins(const std::string& engineDir, const std::string& action, const std::string& id) {
    static const std::set<std::string> actions{"status","refresh","install","update","remove"};
    if (!actions.count(action)) throw std::runtime_error("Unknown plugin action");
    const bool targeted=action=="install"||action=="update"||action=="remove";
    if (targeted && !pluginId(id)) throw std::runtime_error("Invalid plugin id");
    const std::string tool="tools/studio-plugins/manager.py";
    fs::path root(engineDir), bundled;
#ifdef __APPLE__
    char path[4096];
    uint32_t size=sizeof(path);
    if (_NSGetExecutablePath(path,&size)==0)
        bundled=fs::canonical(path).parent_path().parent_path()/"Resources";
#elif defined(_WIN32)
    wchar_t path[32768];
    if (GetModuleFileNameW(nullptr,path,32768)) bundled=fs::path(path).parent_path();
#endif
    if (bundled.is_absolute() && fs::is_regular_file(bundled/tool)) root=bundled;
    if (!root.is_absolute()) throw std::runtime_error("Missing Studio installation directory");
    std::vector<std::string> args{action};
    if (targeted) args.push_back(id);
    auto result=runPythonJsonTool(root.string(),tool,args);
    // Running versions: native modules stay mapped until restart; HTML panels reload on open.
    auto plugins=Json::array();
    const auto listed=result["plugins"];
    for (auto plugin:listed.items()) {
        const auto pid=plugin.getStr("id");
        std::string active=plugin.getStr("kind")=="panel" ? plugin.getStr("installed") :
            pid==base.id ? installed().version : pid==addon.id ? dependent().version : "";
        plugin.set("active",Json::string(active));
        plugin.set("restart",Json::fromBool(plugin.getStr("kind")=="native" && active!=plugin.getStr("installed")));
        plugins.push(std::move(plugin));
    }
    result.set("plugins",std::move(plugins));
    result.set("windows",studioPluginWindows());
    return result;
}

const std::string& studioPluginScript(){return installed().script;}
const std::string& studioPluginStyle(){return installed().style;}
}

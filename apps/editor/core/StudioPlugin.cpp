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
Json manageStudioPlugins(const std::string& engineDir, const std::string& action) {
    static const std::set<std::string> actions{"status","refresh","download","install","update","remove","removeDependent"};
    const bool panel = action.rfind("openPanel:",0)==0 && action.size()>10 && action.size()<=74 &&
        action.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-",10)==std::string::npos;
    if (!panel && !actions.count(action)) throw std::runtime_error("Unknown plugin action");
    const std::string tool="tools/medical-sdk/manager.py";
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
    auto home=pluginRoot();
    const bool present=home.is_absolute() && fs::exists(home/addon.id);
    if(action=="remove" && present) throw std::runtime_error("Remove Hospital SDK first. It requires Medical SDK.");
    auto result=runPythonJsonTool(root.string(),tool,{action});
    result.set("active",Json::string(installed().version));
    if(present && action!="removeDependent") {
        auto entry=Json::object();
        entry.set("id",Json::string(addon.id));
        entry.set("name",Json::string("Hospital SDK"));
        entry.set("requires",Json::string("Medical SDK >= 1.5.3"));
        entry.set("active",Json::string(dependent().version));
        entry.set("reason",Json::string(!compatible(installed().version) ? "Install or update Medical SDK and restart Studio." :
            "Restart Studio or check the package files."));
        result.set("dependent",std::move(entry));
    }
    return result;
}

const std::string& studioPluginScript(){return installed().script;}
const std::string& studioPluginStyle(){return installed().style;}
}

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
Package load() {
    auto root=pluginRoot();
    if (!root.is_absolute()) return {};
    const auto dir=root/"medical-sdk";
    if (!fs::exists(dir)) return {};
    if (fs::is_symlink(dir)) throw std::runtime_error("Expected installed package directory");
    const auto info=Json::parse(read(dir/"plugin.json",16384));
    if (info.getStr("id")!="medical-sdk"||info.getStr("abi")!="aiverse-medical-1")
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
    verified("medical.module",256<<20);
    const auto path=dir/"medical.module";
    // Process lifetime. A running workspace retains function pointers until restart.
#ifdef _WIN32
    if(auto handle=LoadLibraryExW(path.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32))
        p.invoke=reinterpret_cast<PluginRequest>(GetProcAddress(handle,"aiverseMedicalV1"));
#else
    if(auto handle=dlopen(path.c_str(),RTLD_NOW|RTLD_LOCAL))
        p.invoke=reinterpret_cast<PluginRequest>(dlsym(handle,"aiverseMedicalV1"));
#endif
    if(!p.invoke) throw std::runtime_error("Cannot load module for this platform");
    p.operations=call(p.invoke,"","","{}");
    std::set<std::string> allowed={"medical_viewer_preview","anatomy_atlas_preview"};
    for(const auto& op:p.operations.items())
        if(!allowed.erase(op.getStr("name"))||!op["schema"].isObject()) throw std::runtime_error("Invalid operation");
    if(!allowed.empty()) throw std::runtime_error("Incomplete module");
    return p;
}
const Package& installed() {
    static const Package package=[]{
        try { return load(); }
        catch(const std::exception& e) { std::cerr<<"Medical SDK disabled: "<<e.what()<<'\n';return Package{}; }
    }();
    return package;
}
}
void registerStudioPlugins(Workspace& ws) {
    const auto& p=installed();
    if (!p.invoke) return;
    for (const auto& op:p.operations.items()) {
        auto name=op.getStr("name");
        ws.registerOp({name,op.getStr("description"),op["schema"],[&ws,name](const Json& args){
            return call(installed().invoke,name,ws.project.dir,args.dump());
        }});
    }
}
Json manageStudioPlugins(const std::string& engineDir, const std::string& action) {
    static const std::set<std::string> actions{"status","refresh","download","install","update","remove"};
    if (!actions.count(action)) throw std::runtime_error("Unknown plugin action");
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
    auto result=runPythonJsonTool(root.string(),tool,{action});
    result.set("active",Json::string(installed().version));
    return result;
}

const std::string& studioPluginScript(){return installed().script;}
const std::string& studioPluginStyle(){return installed().style;}
}

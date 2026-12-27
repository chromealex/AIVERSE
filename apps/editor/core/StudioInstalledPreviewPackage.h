#pragma once
#include "engine/core/UserData.h"
#include "engine/data/Json.h"
#include "engine/pack/Sha256.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <string>

namespace nemi::editor {
namespace fs=std::filesystem;
// Consume the existing installed StudioPlugins layout. No install/update,
// catalog networking, native module loading, or arbitrary entry paths here.
struct StudioInstalledPreviewPackage {
    std::string id,version,manifestDigest,bodyDigest,body;
    bool picking=false;
};
inline fs::path studioInstalledPluginRoot(){
#ifdef _WIN32
    if(auto p=_wgetenv(L"NEMI_STUDIO_PLUGIN_HOME"))return fs::path(p);
    if(auto p=_wgetenv(L"LOCALAPPDATA"))return userLocalData(fs::path(p),"StudioPlugins");
#else
    if(auto p=std::getenv("NEMI_STUDIO_PLUGIN_HOME"))return fs::path(p);
    if(auto p=std::getenv("HOME"))return userData(fs::path(p),"StudioPlugins");
#endif
    return {};
}
inline bool studioPreviewPackageId(const std::string& id){
    if(id.empty()||id.size()>128||id=="."||id==".."||id.front()=='.'||id.back()=='.')return false;
    for(char c:id)if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'))return false;
    // Windows device aliases must not become installation paths.
    const auto stem=id.substr(0,id.find('.'));
    if(stem=="con"||stem=="prn"||stem=="aux"||stem=="nul"||
       (stem.size()==4&&(stem.rfind("com",0)==0||stem.rfind("lpt",0)==0)&&stem[3]>='0'&&stem[3]<='9'))return false;
    return true;
}
inline std::string studioPreviewPackageDigest(const std::string& bytes){
    const auto hash=pack::sha256(bytes.data(),bytes.size());
    return pack::toHex(hash.data(),hash.size());
}
inline std::string readStudioPreviewPackageFile(const fs::path& file,size_t limit){
    const auto status=fs::symlink_status(file);
    if(!fs::is_regular_file(status)||fs::is_symlink(status))throw std::runtime_error("Missing or unsafe installed preview file");
    const auto size=fs::file_size(file);
    if(!size||size>limit)throw std::runtime_error("Installed preview file size invalid");
    std::ifstream in(file,std::ios::binary);
    std::string bytes(static_cast<size_t>(size),'\0');
    if(!in.read(bytes.data(),static_cast<std::streamsize>(size))||in.peek()!=std::char_traits<char>::eof()||in.bad())
        throw std::runtime_error("Installed preview file changed while reading");
    return bytes;
}
inline StudioInstalledPreviewPackage readInstalledStudioPreviewPackage(const fs::path& root,const std::string& id){
    if(!root.is_absolute()||!studioPreviewPackageId(id))throw std::invalid_argument("Invalid installed Studio package identity");
    const auto canonicalRoot=fs::canonical(root),dir=canonicalRoot/id;
    if(!fs::is_directory(fs::symlink_status(dir))||fs::canonical(dir)!=dir)
        throw std::runtime_error("Installed Studio package missing or unsafe");
    const auto manifest=readStudioPreviewPackageFile(dir/"plugin.json",16384);
    const auto info=Json::parse(manifest);
    const auto& preview=info["preview"];
    const auto version=info.getStr("version");
    if(info.getStr("id")!=id||version.empty()||version.size()>64||!preview.isObject()||
       preview.getStr("abi")!="aiverse-studio-preview-1"||preview.getStr("entry")!="preview.html"||
       preview["picking"].type()!=Json::Type::Bool||preview.size()!=3)
        throw std::runtime_error("Installed package does not declare a compatible isolated preview");
    for(char c:version)if(!((c>='0'&&c<='9')||(c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='.'||c=='-'||c=='+'))
        throw std::runtime_error("Invalid installed preview version");
    const auto path=dir/"preview.html";
    if(fs::canonical(path)!=path)throw std::runtime_error("Unsafe installed preview path");
    auto body=readStudioPreviewPackageFile(path,4*1024*1024);
    const auto digest=studioPreviewPackageDigest(body);
    if(!info["files"].isObject()||info["files"].getStr("preview.html")!=digest)
        throw std::runtime_error("Installed preview HTML checksum mismatch");
    return {id,version,studioPreviewPackageDigest(manifest),digest,std::move(body),preview.getBool("picking")};
}
}

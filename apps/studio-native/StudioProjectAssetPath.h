// Project-relative asset resolution shared by every Studio Scene and preview
// session. Models follow the game's content resolver: an authored model path is
// relative to the project root (models/, content/ or any other project folder),
// exactly like platform::readContentFile in the client. Unlike the game reader,
// Studio never follows a path out of the project: absolute paths, drive or root
// names, empty/"."/".." segments, backslashes, colons, NUL and symlinked
// segments are rejected, and only an existing regular file resolves.
#pragma once
#include <filesystem>
#include <string>
#include <system_error>

namespace aiverse::studio {
inline bool studioProjectAssetNameOk(const std::string& name){
    namespace fs=std::filesystem;
    if(name.empty()||name.size()>512||name.find('\\')!=std::string::npos||
       name.find(':')!=std::string::npos||name.find('\0')!=std::string::npos)return false;
    const fs::path rel(name);
    if(rel.is_absolute()||rel.has_root_path())return false;
    for(const auto& part:rel)if(part.empty()||part=="."||part=="..")return false;
    return true;
}
// Empty path: rejected or missing. Never follows a symlinked segment.
inline std::filesystem::path studioProjectAssetPath(const std::filesystem::path& root,const std::string& name){
    namespace fs=std::filesystem;
    if(root.empty()||!studioProjectAssetNameOk(name))return {};
    fs::path file=root;
    for(const auto& part:fs::path(name)){
        file/=part;
        std::error_code ec;
        if(fs::is_symlink(fs::symlink_status(file,ec))||ec)return {};
    }
    std::error_code ec;
    if(!fs::is_regular_file(file,ec)||ec)return {};
    return file;
}
}

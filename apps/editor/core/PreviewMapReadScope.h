#pragma once
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

namespace aiverse::editor {
// Restricted reader for trusted, already opened local projects. Rejects
// symlink components, traversal, absolute paths and non-regular files.
// Not a sandbox against concurrent hostile filesystem mutation.
class PreviewMapReadScope {
public:
    static constexpr size_t maxBytes=64u*1024u*1024u;
    explicit PreviewMapReadScope(const std::filesystem::path& project,size_t budget=maxBytes)
        :root_(std::filesystem::canonical(project)),remaining_(budget){
        if(!std::filesystem::is_directory(root_))throw std::invalid_argument("Invalid preview project");
    }
    static std::filesystem::path relative(const std::string& value){
        namespace fs=std::filesystem;
        if(value.empty()||value.size()>1024||value.find('\\')!=std::string::npos||
           value.find(':')!=std::string::npos||value.find('\0')!=std::string::npos)
            throw std::invalid_argument("Invalid preview relative path");
        fs::path p(value);
        if(p.has_root_path())throw std::invalid_argument("Absolute preview path");
        for(const auto& part:p)
            if(part.empty()||part=="."||part=="..")throw std::invalid_argument("Invalid preview path component");
        return p;
    }
    std::filesystem::path mapPath(const std::string& value)const{
        auto p=relative(value);
        if(*p.begin()!="maps"||p.extension()!=".json"||p.parent_path()==std::filesystem::path{})
            throw std::invalid_argument("Preview map must be a JSON file in maps/");
        return checked(p);
    }
    std::filesystem::path sidecarPath(const std::filesystem::path& map,const std::string& value)const{
        auto p=relative(value);
        // Match MapDoc's established layout; reject ambiguous nested aliases.
        if(p.has_parent_path()){
            if(p.parent_path()!="maps"||map.parent_path()!=root_/"maps")
                throw std::invalid_argument("Invalid preview sidecar path");
        }else p=map.parent_path().lexically_relative(root_)/p;
        if(*p.begin()!="maps")throw std::invalid_argument("Preview sidecar outside maps/");
        return checked(p);
    }
    std::string read(const std::filesystem::path& path){
        namespace fs=std::filesystem;
        const auto verified=checked(path.lexically_relative(root_));
        const auto size=fs::file_size(verified);
        if(size>remaining_)throw std::runtime_error("Preview map input budget exceeded");
        std::ifstream in(verified,std::ios::binary);
        if(!in)throw std::runtime_error("Cannot open preview document");
        std::string bytes;
        char chunk[16384];
        while(in.read(chunk,sizeof(chunk))||in.gcount()){
            const auto count=static_cast<size_t>(in.gcount());
            if(count>remaining_-bytes.size())throw std::runtime_error("Preview map input budget exceeded");
            bytes.append(chunk,count);
        }
        if(!in.eof()||in.bad()||bytes.size()!=size)throw std::runtime_error("Preview document changed while reading");
        remaining_-=bytes.size();
        return bytes;
    }
private:
    std::filesystem::path checked(const std::filesystem::path& rel)const{
        namespace fs=std::filesystem;
        auto p=relative(rel.generic_string());
        if(*p.begin()!="maps")throw std::invalid_argument("Preview document outside maps/");
        auto current=root_;
        for(auto it=p.begin();it!=p.end();++it){
            current/=*it;
            auto next=it;++next;
            const auto status=fs::symlink_status(current);
            if(next==p.end()? !fs::is_regular_file(status):!fs::is_directory(status))
                throw std::runtime_error("Preview document has missing or unsafe component");
        }
        return current;
    }
    std::filesystem::path root_;
    size_t remaining_;
};
}

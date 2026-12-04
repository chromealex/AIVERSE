#pragma once
#include <filesystem>
#include <map>
#include <string>
#include <system_error>

namespace aiverse::studio {
// Metadata generations of actual project asset reads, including absent
// optional dependencies. Owner-thread only; no recursive project scan.
// This detects ordinary edits, deletion and creation, not same-size edits
// with restored timestamps or adversarial concurrent filesystem mutation.
class StudioPreviewAssetVersions {
    enum class Kind { Missing, Regular, Unsafe };
    struct Stamp {
        Kind kind=Kind::Unsafe;
        std::uintmax_t bytes=0;
        std::filesystem::file_time_type modified{};
        bool operator==(const Stamp&)const=default;
    };
public:
    static constexpr size_t maxDependencies=4096;
    bool observe(const std::filesystem::path& project,const std::string& name){
        if(!validName(name)||(!root_.empty()&&root_!=project))return false;
        if(root_.empty())root_=project;
        const auto now=stamp(name);
        if(now.kind==Kind::Unsafe)return false;
        auto found=entries_.find(name);
        if(found!=entries_.end()){
            if(found->second!=now)changed_=true;
            return !changed_;
        }
        if(entries_.size()>=maxDependencies){changed_=true;return false;}
        entries_.emplace(name,now);
        return !changed_;
    }
    bool current()const{
        if(changed_)return false;
        for(const auto& [name,old]:entries_)if(stamp(name)!=old)return false;
        return true;
    }
    size_t size()const{return entries_.size();}
private:
    static bool validName(const std::string& name){
        namespace fs=std::filesystem;
        if(name.empty()||name.size()>512||name.find('\\')!=std::string::npos||
           name.find(':')!=std::string::npos||name.find('\0')!=std::string::npos)return false;
        const fs::path rel(name);
        if(rel.has_root_path())return false;
        for(const auto& part:rel)if(part.empty()||part=="."||part=="..")return false;
        return true;
    }
    Stamp stamp(const std::string& name)const{
        namespace fs=std::filesystem;
        const fs::path rel(name);
        auto file=root_;
        for(auto it=rel.begin();it!=rel.end();++it){
            file/=*it;
            auto next=it;++next;
            std::error_code ec;
            const auto st=fs::symlink_status(file,ec);
            if(ec==std::errc::no_such_file_or_directory||st.type()==fs::file_type::not_found)
                return {Kind::Missing,0,{}};
            if(ec||fs::is_symlink(st))return {};
            if(next!=rel.end()){
                if(!fs::is_directory(st))return {};
            }else if(!fs::is_regular_file(st))return {};
        }
        std::error_code ec;
        const auto bytes=fs::file_size(file,ec);
        if(ec)return {};
        const auto modified=fs::last_write_time(file,ec);
        if(ec)return {};
        return {Kind::Regular,bytes,modified};
    }
    std::filesystem::path root_;
    std::map<std::string,Stamp> entries_;
    bool changed_=false;
};
}

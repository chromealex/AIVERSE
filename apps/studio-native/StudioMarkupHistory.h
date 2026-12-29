#pragma once
// Local reviewed feedback archive, separate from simulation/replay authority.
// No unredacted input, caller paths, automatic export or remote approval. What a record holds: apps/editor/fledge/markup_records.fdg.
#include "apps/editor/fledge/MarkupRecords.h"
#include "engine/pack/Sha256.h"
#include "engine/platform/StagedWrite.h"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::studio {
class StudioMarkupHistory {
public:
    static constexpr std::size_t MaxText=256u*1024u,MaxPng=8u*1024u*1024u,
        MaxRecords=32,MaxBytes=64u*1024u*1024u,HeaderBytes=17,PairHeaderBytes=21;
    static constexpr std::size_t MaxRecordBytes=PairHeaderBytes+MaxText+2*MaxPng;
    struct Record {std::string surface,text,png;std::string finalPng{};};
    struct Entry {std::string id,surface,summary;bool comparison=false;};
    explicit StudioMarkupHistory(std::filesystem::path dir):dir_(std::move(dir)){}
    static std::string digest(std::string_view data) {
        const auto d=pack::sha256(data.data(),data.size());
        return pack::toHex(d.data(),d.size());
    }
    static bool validId(std::string_view id) {return fledge::markupRecordId(id);}
    static std::string encode(const Record& record) {
        return fledge::markupRecord(record.surface,record.text,record.png,record.finalPng);
    }
    static Record decode(std::string_view bytes) {
        const auto p=fledge::markupParts(bytes);
        return {p.game?"game":"scene",std::string(p.text),std::string(p.picture),std::string(p.second)};
    }
    std::string save(const Record& record) {
        const auto bytes=encode(record);
        const auto id=digest(bytes);
        auto files=inventory();
        std::size_t total=0;
        for(const auto& file:files) {
            if(file.id==id){(void)load(id);return id;}
            total+=file.size;
        }
        if(files.size()>=MaxRecords||bytes.size()>MaxBytes-total)
            throw std::runtime_error("MARKUP history is full; delete an older record");
        platform::stagedWrite(dir_,id+".mark",id+".pending",bytes,"MARKUP history");
        return id;
    }
    Record load(const std::string& id)const {
        if(!validId(id)||!platform::plainDirectory(dir_))
            throw std::runtime_error("Invalid MARKUP history ID or folder");
        const auto path=dir_/(id+".mark");
        std::error_code ec;
        const auto status=std::filesystem::symlink_status(path,ec);
        if(ec||!std::filesystem::is_regular_file(status)||std::filesystem::is_symlink(status))
            throw std::runtime_error("MARKUP record unavailable");
        const auto size=std::filesystem::file_size(path,ec);
        if(ec||size<HeaderBytes||size>MaxRecordBytes)
            throw std::runtime_error("Invalid MARKUP record size");
        std::ifstream in(path,std::ios::binary);
        std::string bytes(static_cast<std::size_t>(size),'\0');
        if(!in.read(bytes.data(),static_cast<std::streamsize>(bytes.size()))||
           in.peek()!=std::char_traits<char>::eof()||in.bad()||digest(bytes)!=id)
            throw std::runtime_error("MARKUP record integrity check failed");
        return decode(bytes);
    }
    std::vector<Entry> list()const {
        auto files=inventory();
        std::sort(files.begin(),files.end(),[](const File& a,const File& b){
            return a.time!=b.time?a.time>b.time:a.id<b.id;
        });
        std::vector<Entry> result;
        for(const auto& file:files) {
            // Corrupt records are visible, but never opened as trusted content.
            try {
                auto record=load(file.id);
                result.push_back({file.id,record.surface,fledge::markupSummary(record.text),!record.finalPng.empty()});
            }catch(...){result.push_back({file.id,"invalid","Record unavailable or damaged"});}
        }
        return result;
    }
    void erase(const std::string& id) {
        if(!validId(id)||!platform::plainDirectory(dir_))
            throw std::runtime_error("Invalid MARKUP history ID or folder");
        const auto path=dir_/(id+".mark");
        std::error_code ec;
        const auto status=std::filesystem::symlink_status(path,ec);
        if(ec||!std::filesystem::is_regular_file(status)||std::filesystem::is_symlink(status)||
           !std::filesystem::remove(path,ec)||ec)
            throw std::runtime_error("Cannot delete MARKUP record");
    }
private:
    struct File {std::string id;std::size_t size;std::filesystem::file_time_type time;};
    std::filesystem::path dir_;
    std::vector<File> inventory()const {
        if(!platform::plainDirectory(dir_))throw std::runtime_error("MARKUP history folder unavailable");
        std::vector<File> result;
        std::error_code ec;
        std::filesystem::directory_iterator it(dir_,ec),end;
        std::size_t scanned=0,total=0;
        for(;!ec&&it!=end;it.increment(ec)) {
            if(++scanned>128)throw std::runtime_error("MARKUP history directory limit exceeded");
            const auto path=it->path();
            if(path.extension()!=".mark")continue;
            const auto id=path.stem().string();
            const auto status=it->symlink_status(ec);
            if(ec)break;
            if(!validId(id)||!std::filesystem::is_regular_file(status)||std::filesystem::is_symlink(status))continue;
            const auto size=it->file_size(ec);
            if(ec)break;
            if(size>MaxRecordBytes||size>MaxBytes-total||result.size()>=MaxRecords)
                throw std::runtime_error("MARKUP history exceeds its storage limits");
            const auto time=it->last_write_time(ec);
            if(ec)break;
            total+=static_cast<std::size_t>(size);
            result.push_back({id,static_cast<std::size_t>(size),time});
        }
        if(ec)throw std::runtime_error("Cannot read MARKUP history folder");
        return result;
    }
};
} // namespace nemi::studio

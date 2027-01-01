// Bounded binary-safe glTF repair snapshots. Only the JSON chunk changes;
// every following chunk (header, bytes and padding) is retained verbatim.
#pragma once
#include "engine/data/Json.h"
#include "engine/pack/Sha256.h"
#include "apps/editor/fledge/ResourceRepair.h"
#include <fstream>
#include <functional>
#include <algorithm>
#include "engine/render/Xml.h"
#include "apps/editor/core/ProjectFileEdits.h"
#include <filesystem>
#include <cstdint>
#include <string>
#include <stdexcept>
#include <limits>
#include "engine/view/MaterialLibraryFiles.h"

namespace nemi::studio {
inline constexpr size_t StudioResourceEditBudget=8u*1024u*1024u;
inline bool studioRepairModelExtension(const std::filesystem::path& path){
    return view::materialAssetPath(path.generic_string())||path.extension()==".gltf"||path.extension()==".glb"||path.extension()==".obj"||path.extension()==".mtl"||path.extension()==".dae";
}
inline bool studioRepairGltfExtension(const std::filesystem::path& path){
    return path.extension()==".gltf"||path.extension()==".glb";
}
inline bool studioIsBinaryGlb(const std::string& bytes){
    return bytes.size()>=4&&bytes.compare(0,4,"glTF")==0;
}
inline uint32_t studioGlbU32(const std::string& bytes,size_t at){
    if(at>bytes.size()||bytes.size()-at<4)throw std::runtime_error("Truncated GLB repair header");
    const auto* p=reinterpret_cast<const unsigned char*>(bytes.data()+at);
    return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);
}
struct StudioModelRepairDocument {
    Json json;
    std::string tail;
    bool binary=false;
};
inline StudioModelRepairDocument studioDecodeModelRepair(const std::filesystem::path& path,const std::string& bytes){
    if(!studioRepairGltfExtension(path)||bytes.size()>StudioResourceEditBudget)
        throw std::runtime_error("Unsupported or oversized model repair document");
    StudioModelRepairDocument result;
    result.binary=studioIsBinaryGlb(bytes);
    if(!result.binary){
        result.json=Json::parse(bytes);
    }else{
        if(path.extension()!=".glb")throw std::runtime_error("Invalid GLB repair header");
        const size_t length=fledge::glbJsonLength(bytes);
        result.json=Json::parse(bytes.substr(20,length));
        result.tail=bytes.substr(20+length);
    }
    if(!result.json.isObject())throw std::runtime_error("Invalid model repair JSON");
    return result;
}
inline std::string studioEncodeModelRepair(const StudioModelRepairDocument& doc){
    auto text=doc.json.dump(2)+"\n";
    if(!doc.binary)return text;
    auto result=fledge::glbPrefix(text,doc.tail.size());
    if(result.empty()||doc.tail.size()>StudioResourceEditBudget-result.size())
        throw std::runtime_error("GLB repair history budget exceeded");
    return result+doc.tail;
}
// Compact prefix snapshots: exact 20-byte header + padded JSON; the
// unchanged suffix is identified by SHA-256 and length, never retained in RAM.
inline bool studioStreamingResource(const editor::ProjectFileEdit& edit){return !edit.tailDigest.empty();}
inline Json studioDecodeGlbPrefix(const std::string& prefix,uint64_t tailBytes){
    if(!fledge::glbPrefixFits(prefix,tailBytes))throw std::runtime_error("Invalid compact GLB prefix");
    const auto doc=Json::parse(prefix.substr(20));
    if(!doc.isObject())throw std::runtime_error("Invalid compact GLB JSON");
    return doc;
}
inline std::string studioEncodeGlbPrefix(const Json& doc,uint64_t tailBytes){
    auto out=fledge::glbPrefix(doc.dump(2)+"\n",tailBytes);
    if(out.empty())throw std::runtime_error("GLB prefix exceeds format or history budget");
    return out;
}
struct StudioGlbPrefixSnapshot{std::string prefix,digest;uint64_t tailBytes=0;};
inline StudioGlbPrefixSnapshot studioReadGlbPrefix(const std::filesystem::path& path,
    const std::function<void(const char*,size_t)>& consume={}){
    namespace fs=std::filesystem;
    if(!fs::is_regular_file(fs::symlink_status(path)))throw std::runtime_error("Unsafe GLB stream source");
    const auto size=fs::file_size(path);const auto stamp=fs::last_write_time(path);
    if(size<20||size>0xffffffffull)throw std::runtime_error("Invalid GLB stream length");
    std::ifstream input(path,std::ios::binary);
    const auto read=[&](char* dst,size_t n){
        input.read(dst,static_cast<std::streamsize>(n));
        if(input.gcount()!=static_cast<std::streamsize>(n))throw std::runtime_error("Truncated GLB stream");
    };
    StudioGlbPrefixSnapshot out;out.prefix.resize(20);read(out.prefix.data(),20);
    const auto json=studioGlbU32(out.prefix,12);
    if(json>StudioResourceEditBudget/2-20||uint64_t(json)>size-20)
        throw std::runtime_error("GLB JSON prefix exceeds history budget");
    out.prefix.resize(20+json);read(out.prefix.data()+20,json);
    out.tailBytes=size-out.prefix.size();(void)studioDecodeGlbPrefix(out.prefix,out.tailBytes);
    pack::Sha256 hash;char buffer[65536];uint64_t remaining=out.tailBytes;size_t chunks=0;
    const auto emit=[&](const char* data,size_t count){hash.update(data,count);if(consume)consume(data,count);};
    while(remaining){
        if(++chunks>4096||remaining<8)throw std::runtime_error("Invalid GLB stream chunk table");
        std::string header(8,'\0');read(header.data(),8);remaining-=8;
        uint64_t count=studioGlbU32(header,0);
        if(studioGlbU32(header,4)==0x4e4f534a||count%4||count>remaining)
            throw std::runtime_error("Invalid or duplicate GLB stream chunk");
        emit(header.data(),8);remaining-=count;
        while(count){const auto n=static_cast<size_t>(std::min<uint64_t>(count,sizeof(buffer)));read(buffer,n);emit(buffer,n);count-=n;}
    }
    if(input.peek()!=std::char_traits<char>::eof()||input.bad()||fs::file_size(path)!=size||fs::last_write_time(path)!=stamp)
        throw std::runtime_error("GLB changed while streaming");
    const auto digest=hash.finish();out.digest=pack::toHex(digest.data(),digest.size());return out;
}
inline bool studioGlbMagicFile(const std::filesystem::path& path){
    std::ifstream input(path,std::ios::binary);char magic[4]{};
    input.read(magic,4);return input.gcount()==4&&std::string(magic,4)=="glTF";
}
inline bool studioResourceMatches(const std::filesystem::path& path,const editor::ProjectFileEdit& edit,bool after=false){
    const auto& expected=after?edit.after:edit.before;
    if(!studioStreamingResource(edit)){
        return std::filesystem::is_regular_file(std::filesystem::symlink_status(path))&&
            std::filesystem::file_size(path)==expected.size()&&editor::readProjectFileBytes(path)==expected;
    }
    const auto actual=studioReadGlbPrefix(path);
    return actual.prefix==expected&&actual.tailBytes==edit.tailBytes&&actual.digest==edit.tailDigest;
}
inline uint64_t studioResourceProjectedSize(const editor::ProjectFileEdit& edit){return edit.after.size()+edit.tailBytes;}
inline void studioStreamProjectedResource(const std::filesystem::path& path,const editor::ProjectFileEdit& edit,
    const std::function<void(const char*,size_t)>& consume){
    if(!studioStreamingResource(edit)){
        if(!studioResourceMatches(path,edit))throw std::runtime_error("Resource baseline changed");
        consume(edit.after.data(),edit.after.size());return;
    }
    consume(edit.after.data(),edit.after.size());
    const auto actual=studioReadGlbPrefix(path,consume);
    if(actual.prefix!=edit.before||actual.digest!=edit.tailDigest||actual.tailBytes!=edit.tailBytes)
        throw std::runtime_error("GLB prefix or suffix changed");
}
inline void studioValidateModelRepairBytes(const editor::ProjectFileEdit& edit){
    if(!studioRepairModelExtension(edit.path)||edit.before.size()>StudioResourceEditBudget||
       edit.after.size()>StudioResourceEditBudget-edit.before.size())
        throw std::runtime_error("Invalid resource edit budget or extension");
    if(studioStreamingResource(edit)){
        if(edit.path.extension()!=".glb"||edit.tailDigest.size()!=64||
           edit.tailDigest.find_first_not_of("0123456789abcdef")!=std::string::npos)
            throw std::runtime_error("Invalid compact GLB tail identity");
        (void)studioDecodeGlbPrefix(edit.before,edit.tailBytes);(void)studioDecodeGlbPrefix(edit.after,edit.tailBytes);return;
    }
    if(edit.tailBytes)throw std::runtime_error("Missing GLB tail digest");
    if(!studioRepairGltfExtension(edit.path)){
        if(edit.path.extension()==".dae"){
            for(const auto* bytes:{&edit.before,&edit.after})
                if(render::xml::parse(render::xml::toUtf8(*bytes)).name!="COLLADA")
                    throw std::runtime_error("Invalid DAE repair document");
        }
        return;
    }
    const auto before=studioDecodeModelRepair(edit.path,edit.before),after=studioDecodeModelRepair(edit.path,edit.after);
    if(before.binary!=after.binary||before.tail!=after.tail)
        throw std::runtime_error("Model repair changed non-JSON chunks");
}
// Hex encoding avoids embedding arbitrary NUL/invalid UTF-8 bytes in JSON.
// Legacy plain textual snapshots remain readable.
inline Json studioEncodeResourceEdit(const editor::ProjectFileEdit& edit){
    Json row=Json::object();row.set("path",Json::string(edit.path.generic_string()));
    if(studioStreamingResource(edit)){
        row.set("tailDigest",Json::string(edit.tailDigest));row.set("tailBytes",Json::number(static_cast<int64_t>(edit.tailBytes)));
    }
    if(!studioRepairGltfExtension(edit.path)||studioIsBinaryGlb(edit.before)||studioIsBinaryGlb(edit.after)){
        row.set("encoding",Json::string("hex"));
        row.set("before",Json::string(fledge::toHex(edit.before)));
        row.set("after",Json::string(fledge::toHex(edit.after)));
    }else{
        row.set("before",Json::string(edit.before));row.set("after",Json::string(edit.after));
    }
    return row;
}
inline editor::ProjectFileEdit studioDecodeResourceEdit(const Json& row,bool allowBinary){
    if(!row["path"].isString()||!row["before"].isString()||!row["after"].isString())
        throw std::runtime_error("Invalid resource repair record");
    auto before=row.getStr("before"),after=row.getStr("after");
    if(row.has("encoding")){
        if(!allowBinary||row.getStr("encoding")!="hex")throw std::runtime_error("Invalid resource snapshot encoding");
        before=fledge::fromHex(before);after=fledge::fromHex(after);
    }else if(studioIsBinaryGlb(before)||studioIsBinaryGlb(after)){
        throw std::runtime_error("Binary resource snapshot requires encoding");
    }
    if(before.size()>StudioResourceEditBudget||after.size()>StudioResourceEditBudget-before.size())
        throw std::runtime_error("Resource snapshot exceeds budget");
    editor::ProjectFileEdit edit{std::filesystem::path(row.getStr("path")),std::move(before),std::move(after)};
    if(row.has("tailDigest")||row.has("tailBytes")){
        const auto size=row.getInt("tailBytes",-1);
        if(!allowBinary||!row["tailDigest"].isString()||!row["tailBytes"].isNumber()||
           size<0||uint64_t(size)>0xffffffffull||row["tailBytes"].numberLiteral()!=std::to_string(size))
            throw std::runtime_error("Invalid compact GLB snapshot metadata");
        edit.tailDigest=row.getStr("tailDigest");edit.tailBytes=static_cast<uint64_t>(size);
        if(edit.tailDigest.empty())throw std::runtime_error("Missing compact GLB identity");
    }
    studioValidateModelRepairBytes(edit);return edit;
}
} // namespace nemi::studio

#pragma once
#include "LivePatchSession.h"
#include "engine/render/PrismaLiveTuning.h"
#include "engine/view/LiveAppearanceMaterialTarget.h"
#include <functional>
#include <charconv>
namespace aiverse::livepatch {
inline std::optional<uint64_t> parsePrismaPublication(std::string_view s,std::string_view prefix)noexcept{
    if(!s.starts_with(prefix))return {};
    s.remove_prefix(prefix.size());
    if(s.empty()||s.front()=='0')return {};
    uint64_t id=0;const auto r=std::from_chars(s.data(),s.data()+s.size(),id);
    if(r.ec!=std::errc{}||r.ptr!=s.data()+s.size()||!id)return {};
    return id;
}
inline std::optional<uint64_t> parsePrismaAddress(std::string_view s)noexcept{return parsePrismaPublication(s,"prisma:");}
inline std::optional<uint64_t> parsePrismaOutputAddress(std::string_view s)noexcept{return parsePrismaPublication(s,"prisma-output:");}
inline std::optional<uint64_t> parsePrismaHdrAddress(std::string_view s)noexcept{return parsePrismaPublication(s,"prisma-hdr:");}
struct PrismaHdrCandidate {uint64_t publication=0,version=0;render::HdrMode mode=render::HdrMode::Auto;};
inline std::optional<PrismaHdrCandidate> parsePrismaHdrCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>1024)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=3||!j["mode"].isString())return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto mode=render::parsePrismaLiveHdr(j.getStr("mode"));
        if(!publication||!version||version>UINT64_MAX-2||!mode)return {};
        return PrismaHdrCandidate{publication,version,*mode};
    }catch(...){return {};}
}
struct PrismaOutputCandidate {uint64_t publication=0,version=0;Json values;};
inline std::optional<PrismaOutputCandidate> parsePrismaOutputCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>4096)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=3)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        if(!publication||!version||version>UINT64_MAX-2||!render::validPrismaOutputValues(j["values"]))return {};
        return PrismaOutputCandidate{publication,version,j["values"]};
    }catch(...){return {};}
}
struct PrismaCandidate {
    uint64_t publication=0,version=0;
    render::PrismaType type=render::PrismaType::ColorGrade;
    Json values;
};
inline std::optional<PrismaCandidate> parsePrismaCandidate(std::span<const uint8_t> bytes){
    if(bytes.empty()||bytes.size()>4096)return {};
    try{
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=4||!j["effect"].isString())return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto* type=render::prismaType(j.getStr("effect"));
        if(!publication||!version||version>UINT64_MAX-2||!type||
           !render::validPrismaLiveValues(type->type,j["values"]))return {};
        return PrismaCandidate{publication,version,type->type,j["values"]};
    }catch(...){return {};}
}
class PrismaAdapter final:public Adapter{
public:
    using Begin=std::function<std::unique_ptr<PreparedPatch>(const PrismaCandidate&)>;
    using BeginOutput=std::function<std::unique_ptr<PreparedPatch>(const PrismaOutputCandidate&)>;
    using BeginHdr=std::function<std::unique_ptr<PreparedPatch>(const PrismaHdrCandidate&)>;
    explicit PrismaAdapter(Begin begin,BeginOutput output={},BeginHdr hdr={}):begin_(std::move(begin)),output_(std::move(output)),hdr_(std::move(hdr)){}
    bool supports(Kind kind,std::string_view target)const noexcept override{
        return kind==Kind::PresentationSettings&&((begin_&&parsePrismaAddress(target).has_value())||(output_&&parsePrismaOutputAddress(target).has_value())||(hdr_&&parsePrismaHdrAddress(target).has_value()));
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const uint8_t> bytes)override{
        if(e.kind!=Kind::PresentationSettings)return {};
        if(const auto id=parsePrismaHdrAddress(e.target);id){
            const auto candidate=parsePrismaHdrCandidate(bytes);
            if(!hdr_||!candidate||candidate->publication!=*id)return {};
            return hdr_(*candidate);
        }
        if(const auto id=parsePrismaOutputAddress(e.target);id){
            const auto candidate=parsePrismaOutputCandidate(bytes);
            if(!output_||!candidate||candidate->publication!=*id)return {};
            return output_(*candidate);
        }
        const auto id=parsePrismaAddress(e.target);
        if(e.kind!=Kind::PresentationSettings||!id||!begin_)return {};
        const auto candidate=parsePrismaCandidate(bytes);
        if(!candidate||candidate->publication!=*id)return {};
        return begin_(*candidate);
    }
private:Begin begin_;BeginOutput output_;BeginHdr hdr_;
};
} // namespace aiverse::livepatch

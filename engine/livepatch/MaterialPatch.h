#pragma once
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/view/LiveAppearanceMaterialTarget.h"
#include <charconv>
#include <cmath>
#include <functional>

namespace aiverse::livepatch {
struct PbrValues {
    std::array<float,3> color{};
    float roughness{},metallic{};
};
inline bool validPbr(const PbrValues& v) noexcept {
    const auto unit=[](float f){return std::isfinite(f)&&f>=0.f&&f<=1.f;};
    return std::all_of(v.color.begin(),v.color.end(),unit)&&unit(v.roughness)&&unit(v.metallic);
}
struct MaterialAddress {
    std::size_t type{},choice{},material{};
};
inline std::optional<MaterialAddress> parseMaterialAddress(std::string_view s) noexcept {
    if(!s.starts_with("material:"))return {};
    s.remove_prefix(9);
    std::array<std::size_t,3> values{};
    for(std::size_t i=0;i<3;++i) {
        const auto colon=s.find(':');
        if((i==2)!=(colon==std::string_view::npos))return {};
        const auto part=s.substr(0,colon);
        if(part.empty()||part.size()>5||(part.size()>1&&part.front()=='0'))return {};
        const auto r=std::from_chars(part.data(),part.data()+part.size(),values[i]);
        if(r.ec!=std::errc{}||r.ptr!=part.data()+part.size()||values[i]>65535)return {};
        if(i<2)s.remove_prefix(colon+1);
    }
    return MaterialAddress{values[0],values[1],values[2]};
}
struct MaterialState {
    view::LiveAppearanceMaterialTarget identity;
    PbrValues values;
};
struct MaterialCandidate {
    view::LiveAppearanceMaterialTarget identity;
    PbrValues values;
};
inline std::optional<MaterialCandidate> parseMaterialCandidate(
        std::span<const std::uint8_t> bytes,std::size_t material) {
    if(bytes.empty()||bytes.size()>4096)return {};
    try {
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=5)return {};
        for(const auto& [key,value]:j.members()) {
            (void)value;
            if(key!="publication"&&key!="version"&&key!="baseColor"&&key!="roughness"&&key!="metallic")return {};
        }
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& color=j["baseColor"];
        if(!publication||!version||!color.isArray()||color.size()!=3||
           !j["roughness"].isNumber()||!j["metallic"].isNumber())return {};
        PbrValues v;
        for(std::size_t i=0;i<3;++i) {
            if(!color[i].isNumber())return {};
            const double n=color[i].toDouble(-1);
            if(!std::isfinite(n)||n<0||n>1)return {};
            v.color[i]=float(n);
        }
        const double rough=j["roughness"].toDouble(-1),metal=j["metallic"].toDouble(-1);
        if(!std::isfinite(rough)||!std::isfinite(metal)||rough<0||rough>1||metal<0||metal>1)return {};
        v.roughness=float(rough);v.metallic=float(metal);
        return MaterialCandidate{{publication,version,material},v};
    }catch(...){return {};}
}
// Existing appearance owner is responsible for strong publication and
// monotonic version. No stored Model pointer or graphics handle.
class MaterialAdapter final : public Adapter {
public:
    using Read=std::function<std::optional<MaterialState>(MaterialAddress)>;
    using Write=std::function<Mutation(MaterialAddress,view::LiveAppearanceMaterialTarget,const PbrValues&)>;
    MaterialAdapter(Read read,Write write):read_(std::move(read)),write_(std::move(write)){}
    bool supports(Kind kind,std::string_view target)const noexcept override {
        return kind==Kind::Material&&parseMaterialAddress(target).has_value();
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const std::uint8_t> bytes)override {
        auto address=parseMaterialAddress(e.target);
        if(e.kind!=Kind::Material||!address||!read_||!write_)return {};
        const auto candidate=parseMaterialCandidate(bytes,address->material);
        if(!candidate)return {};
        const auto old=read_(*address);
        if(!old||!validPbr(old->values)||old->identity.publication!=candidate->identity.publication||
           old->identity.version!=candidate->identity.version||
           old->identity.material!=address->material||old->identity.version>UINT64_MAX-2)return {};
        return std::make_unique<Change>(*address,*old,candidate->values,write_);
    }
private:
    class Change final : public PreparedPatch {
    public:
        Change(MaterialAddress a,MaterialState old,PbrValues next,Write write):
            address_(a),old_(old),next_(next),write_(std::move(write)){}
        Mutation publish()noexcept override {
            if(applied_)return Mutation::Unchanged;
            try {
                auto r=write_(address_,old_.identity,next_);
                if(r==Mutation::Done)applied_=true;
                return r;
            }catch(...){return Mutation::Indeterminate;}
        }
        Mutation rollback()noexcept override {
            if(!applied_)return Mutation::Unchanged;
            auto expected=old_.identity;++expected.version;
            try {
                auto r=write_(address_,expected,old_.values);
                if(r==Mutation::Done)applied_=false;
                return r;
            }catch(...){return Mutation::Indeterminate;}
        }
    private:
        MaterialAddress address_;
        MaterialState old_;
        PbrValues next_;
        Write write_;
        bool applied_=false;
    };
    Read read_;
    Write write_;
};
} // namespace aiverse::livepatch

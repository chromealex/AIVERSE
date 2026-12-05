#pragma once
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fx/FxLiveAppearance.h"
#include "engine/view/LiveAppearanceMaterialTarget.h"
#include <charconv>
#include <functional>
namespace aiverse::livepatch {
inline std::optional<int> parseEffectAddress(std::string_view s) noexcept {
    if(!s.starts_with("effect:"))return {};
    s.remove_prefix(7);
    if(s.empty()||s.size()>5||(s.size()>1&&s.front()=='0'))return {};
    unsigned n=0;const auto r=std::from_chars(s.data(),s.data()+s.size(),n);
    if(r.ec!=std::errc{}||r.ptr!=s.data()+s.size()||n>65535)return {};
    return int(n);
}
struct EffectCandidate {
    uint64_t publication=0,version=0;
    fx::LiveFxAppearance appearance;
};
inline std::optional<EffectCandidate> parseEffectCandidate(std::span<const uint8_t> bytes) {
    if(bytes.empty()||bytes.size()>4096)return {};
    try {
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
        if(!j.isObject()||j.size()!=4)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& tint=j["tint"];
        if(!publication||!version||version>UINT64_MAX-2||!tint.isArray()||
           tint.size()!=4||!j["size"].isNumber())return {};
        fx::LiveFxAppearance a;
        for(size_t i=0;i<4;++i){
            if(!tint[i].isNumber())return {};
            const double n=tint[i].toDouble();
            if(!std::isfinite(n)||n<0||n>1)return {};
            a.tint[i]=float(n);
        }
        const double size=j["size"].toDouble();
        if(!std::isfinite(size)||size<.25||size>4)return {};
        a.size=float(size);
        return EffectCandidate{publication,version,a};
    }catch(...){return {};}
}
class EffectAdapter final : public Adapter {
public:
    using Begin=std::function<std::unique_ptr<PreparedPatch>(int,const EffectCandidate&)>;
    explicit EffectAdapter(Begin begin):begin_(std::move(begin)){}
    bool supports(Kind kind,std::string_view target)const noexcept override {
        return kind==Kind::Effect&&parseEffectAddress(target).has_value();
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const uint8_t> bytes)override {
        const auto id=parseEffectAddress(e.target);
        if(e.kind!=Kind::Effect||!id||!begin_)return {};
        const auto candidate=parseEffectCandidate(bytes);
        if(!candidate)return {};
        return begin_(*id,*candidate);
    }
private:
    Begin begin_;
};
} // namespace aiverse::livepatch

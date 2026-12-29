#pragma once
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fledge/PatchPayloads.h"
#include "engine/view/LiveAppearanceMaterialTarget.h"
#include <cmath>
#include <functional>

namespace nemi::livepatch {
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
inline std::optional<MaterialAddress> parseMaterialAddress(std::string_view s) {
    const auto n=fledge::patchNumbers(s,"material:",3,65535);
    return n.empty()?std::nullopt:std::optional(MaterialAddress{std::size_t(n[0]),std::size_t(n[1]),std::size_t(n[2])});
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
    const auto v=fledge::patchValues(fledge::PatchValuesKind::Material,bytes);
    if(!v)return {};
    return MaterialCandidate{{v->publication,v->version,material},{{v->at[0],v->at[1],v->at[2]},v->at[3],v->at[4]}};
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
} // namespace nemi::livepatch

#pragma once
#include "LivePatchSession.h"
#include "libraries/include/aiverselib/runtime/HotReload.h"
#include <type_traits>
#include <functional>

namespace aiverse::livepatch {
// Adapter for the EXISTING presentation settings owner. The host must
// exclusively lease its HotReload slot (including pending state) from
// prepare through accept/rollback, and invoke at a real owner barrier.
// This does not cover ECS state, Lua, code or GPU resource mutation.
template<class T> class SettingsAdapter final : public Adapter {
    static_assert(std::is_nothrow_copy_constructible_v<T> &&
                  std::is_nothrow_move_constructible_v<T> &&
                  std::is_nothrow_move_assignable_v<T>);
    using Store=lib::runtime::HotReload<T>;
    class Change final : public PreparedPatch {
    public:
        Change(Store& store,T old,T next)noexcept
            :store_(store),old_(std::move(old)),next_(std::move(next)),revision_(store.revision()){}
        Mutation publish()noexcept override {
            if(applied_||!replace(next_,revision_))return Mutation::Unchanged;
            applied_=true;return Mutation::Done;
        }
        Mutation rollback()noexcept override {
            if(!applied_||!replace(old_,revision_+1))return Mutation::Unchanged;
            applied_=false;return Mutation::Done;
        }
    private:
        bool replace(const T& value,std::uint64_t revision)noexcept {
            if(store_.revision()!=revision || revision==UINT64_MAX)return false;
            if(!store_.stage(value,[](const T& v)noexcept{return std::optional<T>(v);},
                             [](const T&)noexcept{return true;}))return false;
            if(store_.commit(true,revision))return true;
            store_.cancel();return false;
        }
        Store& store_;
        T old_,next_;
        std::uint64_t revision_;
        bool applied_=false;
    };
public:
    using Parser=std::function<std::optional<T>(std::span<const std::uint8_t>)>;
    using Validator=std::function<bool(const T&)>;
    SettingsAdapter(Store& store,std::string target,Parser parse,Validator validate)
        :store_(store),target_(std::move(target)),parse_(std::move(parse)),validate_(std::move(validate)){}
    bool supports(Kind kind,std::string_view target)const noexcept override {
        return kind==Kind::PresentationSettings&&target==target_&&logicalTarget(target_);
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e,std::span<const std::uint8_t> bytes)override {
        if(!supports(e.kind,e.target)||!parse_||!validate_||
           store_.revision()>UINT64_MAX-2)return {};
        auto next=parse_(bytes);
        if(!next||!validate_(*next))return {};
        return std::make_unique<Change>(store_,store_.current(),std::move(*next));
    }
private:
    Store& store_;
    std::string target_;
    Parser parse_;
    Validator validate_;
};
} // namespace aiverse::livepatch

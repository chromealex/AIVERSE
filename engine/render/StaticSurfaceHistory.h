// CPU-only exact static-surface continuity. No strong GPU leases, previous
// geometry allocation, inferred velocity or hash collision acceptance.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace aiverse::render {
inline constexpr size_t kStaticSurfaceHistoryMaxSources=4;
inline constexpr size_t kStaticSurfaceHistoryMaxWords=262144;

struct StaticSurfaceHistoryKey {
    // Weak control-block identity, NOT a recycled raw address or handle.
    // The source supplies immutable generations; no strong GPU lease lives
    // in the previous-frame history.
    std::array<std::weak_ptr<const void>,3> generations;
    std::vector<uint32_t> words;
    bool valid()const noexcept {
        if(words.empty()||words.size()>kStaticSurfaceHistoryMaxWords)return false;
        for(const auto& g:generations)if(g.expired())return false;
        return true;
    }
    bool operator==(const StaticSurfaceHistoryKey& b)const noexcept {
        for(size_t i=0;i<generations.size();++i)
            if(generations[i].owner_before(b.generations[i])||
               b.generations[i].owner_before(generations[i]))return false;
        return words==b.words;
    }
};

inline bool validStaticSurfaceHistorySet(std::span<const StaticSurfaceHistoryKey> keys)noexcept {
    if(keys.size()>kStaticSurfaceHistoryMaxSources)return false;
    size_t words=0;
    for(size_t i=0;i<keys.size();++i){
        if(!keys[i].valid()||keys[i].words.size()>kStaticSurfaceHistoryMaxWords-words)return false;
        words+=keys[i].words.size();
        for(size_t j=0;j<i;++j)if(keys[i]==keys[j])return false;
    }
    return true;
}

class StaticSurfaceHistoryFrame {
public:
    std::optional<size_t> add(StaticSurfaceHistoryKey key){
        if(!key.valid()||keys_.size()>=kStaticSurfaceHistoryMaxSources||
           key.words.size()>kStaticSurfaceHistoryMaxWords-words_)return {};
        for(const auto& old:keys_)if(old==key)return {};
        const auto i=keys_.size();
        const auto size=key.words.size();
        keys_.push_back(std::move(key));words_+=size;
        return i;
    }
    void encoded(size_t i,bool ok)noexcept{
        if(i>=keys_.size()||seen_[i]||!ok){failed_=true;return;}
        seen_[i]=true;
    }
    bool complete()const noexcept {
        if(failed_)return false;
        for(size_t i=0;i<keys_.size();++i)if(!seen_[i])return false;
        return validStaticSurfaceHistorySet(keys_);
    }
    std::span<const StaticSurfaceHistoryKey> keys()const noexcept{return keys_;}
    void clear()noexcept{keys_.clear();seen_={};words_=0;failed_=false;}
private:
    std::vector<StaticSurfaceHistoryKey> keys_;
    std::array<bool,kStaticSurfaceHistoryMaxSources> seen_{};
    size_t words_=0;
    bool failed_=false;
};

// Owned by the existing post view, not by a global renderer or terrain
// object. Empty after a nonempty frame is a discontinuity too.
class StaticSurfaceHistoryState {
public:
    bool accept(std::span<const StaticSurfaceHistoryKey> current,bool complete){
        if(!complete||!validStaticSurfaceHistorySet(current)){
            previous_.clear();poisoned_=true;return true;
        }
        bool changed=poisoned_||previous_.size()!=current.size();
        if(!changed)for(size_t i=0;i<current.size();++i)
            if(!(previous_[i]==current[i])){changed=true;break;}
        if(changed)previous_.assign(current.begin(),current.end());
        poisoned_=false;return changed;
    }
    void clear()noexcept{previous_.clear();poisoned_=false;}
private:
    std::vector<StaticSurfaceHistoryKey> previous_;
    bool poisoned_=false;
};
} // namespace aiverse::render

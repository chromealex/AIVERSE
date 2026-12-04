#pragma once
#include <aiverselib/BehaviorPersonality.h>
#include <limits>
#include <utility>

namespace aiverse::lib {

// Fictional, authored gameplay practices (e.g. communal repair or trade).
// Not biological traits, factual knowledge, legal permission or real-world
// demographic attributes. Each group maintains a single bounded norm profile.
inline constexpr std::size_t aiCultureLimit=64;
struct AiCulturalNorm {
    std::uint32_t id{};
    std::uint16_t strength{500};
    bool adopted{};
};
struct AiCultureConfig {
    std::uint16_t learningRate{100},exchangeRate{50},teachingRate{500};
    std::uint16_t adoptAt{700},retireAt{300};
};
struct AiCulture {
    AiCultureConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t lastTick{},generation{};
    std::vector<AiCulturalNorm> norms; // sorted authored IDs
};
inline bool validAiCultureConfig(const AiCultureConfig& c){
    return c.learningRate<=1000&&c.exchangeRate<=1000&&c.teachingRate<=1000&&
        c.adoptAt<=1000&&c.retireAt<c.adoptAt;
}
inline bool validAiCulturalNorm(const AiCulturalNorm& n,const AiCultureConfig& c){
    return n.id&&n.strength<=1000&&(n.adopted?n.strength>c.retireAt:n.strength<c.adoptAt);
}
inline bool validAiCulture(const AiCulture& c){
    if(!validAiCultureConfig(c.config)||c.norms.size()>aiCultureLimit||
        (!c.revision&&(c.lastReceipt||c.lastTick||c.generation)))return false;
    std::uint32_t previous=0;
    for(const auto& n:c.norms){
        if(!validAiCulturalNorm(n,c.config)||n.id<=previous)return false;
        previous=n.id;
    }
    return true;
}
inline auto aiCultureNorm(const AiCulture& c,std::uint32_t id){
    return std::lower_bound(c.norms.begin(),c.norms.end(),id,[](const auto& n,auto key){return n.id<key;});
}
inline void updateAiCultureNorm(AiCulturalNorm& n,const AiCultureConfig& cfg,std::uint16_t target,std::uint16_t rate){
    const auto delta=std::int32_t(target)-n.strength;
    const auto step=delta*rate/1000;
    n.strength=static_cast<std::uint16_t>(std::int32_t(n.strength)+step);
    if(n.adopted&&n.strength<=cfg.retireAt)n.adopted=false;
    else if(!n.adopted&&n.strength>=cfg.adoptAt)n.adopted=true;
}
struct AiCultureOutcome {
    std::uint64_t receipt{};
    std::uint32_t norm{};
    std::int16_t reward{}; // actual owner-confirmed gameplay outcome -1000..1000
    std::uint16_t confidence{1000};
};
inline bool aiCultureCanConsume(const AiCulture& c,std::uint64_t revision,std::uint64_t receipt,std::uint32_t now){
    return validAiCulture(c)&&c.revision==revision&&c.revision!=UINT64_MAX&&
        receipt>c.lastReceipt&&now>=c.lastTick;
}
inline void noteAiCultureReceipt(AiCulture& c,std::uint64_t receipt,std::uint32_t now){
    c.lastReceipt=receipt;c.lastTick=now;++c.revision;
}
// A bounded batch uses the same canonical outcome receipt stream as other
// mechanics; repeated or stale receipts fail atomically. No invented outcomes.
inline bool applyAiCultureOutcomes(AiCulture& c,std::uint64_t revision,
    std::span<const AiCultureOutcome> outcomes,std::uint32_t now){
    if(outcomes.empty()||outcomes.size()>aiCultureLimit||
        !aiCultureCanConsume(c,revision,outcomes.front().receipt,now))return false;
    auto previous=c.lastReceipt;
    for(const auto& o:outcomes){
        const auto it=aiCultureNorm(c,o.norm);
        if(o.receipt<=previous||it==c.norms.end()||it->id!=o.norm||
            o.reward< -1000||o.reward>1000||o.confidence>1000||!o.confidence)return false;
        previous=o.receipt;
    }
    for(const auto& o:outcomes){
        const auto it=aiCultureNorm(c,o.norm);
        auto& n=c.norms[static_cast<std::size_t>(it-c.norms.begin())];
        const auto rate=static_cast<std::uint16_t>(std::uint32_t(c.config.learningRate)*o.confidence/1000);
        updateAiCultureNorm(n,c.config,static_cast<std::uint16_t>((std::int32_t(o.reward)+1000)/2),rate);
    }
    noteAiCultureReceipt(c,previous,now);return true;
}
// An authorized social contact can expose only a subset of authored practices.
// The source snapshot is detached, no in-place multi-hop cascade or new contact graph.
inline bool exchangeAiCulture(AiCulture& target,std::uint64_t revision,const AiCulture& source,
    std::uint64_t receipt,std::span<const std::uint32_t> allowed,std::uint16_t trust,std::uint32_t now){
    if(&target==&source||!aiCultureCanConsume(target,revision,receipt,now)||
        !validAiCulture(source)||now<source.lastTick||trust>1000||!trust||
        allowed.empty()||allowed.size()>aiCultureLimit)return false;
    std::uint32_t previous=0;
    for(auto id:allowed){
        const auto a=aiCultureNorm(target,id),b=aiCultureNorm(source,id);
        if(id<=previous||a==target.norms.end()||a->id!=id||b==source.norms.end()||b->id!=id)return false;
        previous=id;
    }
    const auto rate=static_cast<std::uint16_t>(std::uint32_t(target.config.exchangeRate)*trust/1000);
    for(auto id:allowed){
        const auto a=aiCultureNorm(target,id),b=aiCultureNorm(source,id);
        updateAiCultureNorm(target.norms[static_cast<std::size_t>(a-target.norms.begin())],
            target.config,b->strength,rate);
    }
    noteAiCultureReceipt(target,receipt,now);return true;
}
// Individual cultural preferences, not another personality or membership
// owner. A population/lifecycle owner creates the recipient and confirms teaching.
struct AiCulturalLearner {
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t generation{},lastTick{};
    std::vector<AiCulturalNorm> preferences;
};
inline bool validAiCulturalLearner(const AiCulturalLearner& l){
    if(l.preferences.size()>aiCultureLimit||(!l.revision&&(l.lastReceipt||l.generation||l.lastTick||!l.preferences.empty())))return false;
    std::uint32_t previous=0;
    for(const auto& n:l.preferences){
        if(n.id<=previous||n.strength>1000)return false;
        previous=n.id;
    }
    return true;
}
inline bool teachAiCulture(AiCulturalLearner& l,std::uint64_t revision,const AiCulture& source,
    std::uint64_t receipt,std::uint32_t generation,std::span<const std::uint32_t> allowed,
    std::uint32_t now){
    if(!validAiCulturalLearner(l)||revision!=l.revision||l.revision==UINT64_MAX||
        receipt<=l.lastReceipt||now<l.lastTick||!validAiCulture(source)||now<source.lastTick||
        !generation||generation<l.generation||allowed.empty()||allowed.size()>aiCultureLimit)return false;
    auto staged=l;
    std::uint32_t previous=0;
    for(auto id:allowed){
        const auto norm=aiCultureNorm(source,id);
        if(id<=previous||norm==source.norms.end()||norm->id!=id)return false;
        previous=id;
        auto at=std::lower_bound(staged.preferences.begin(),staged.preferences.end(),id,
            [](const auto& n,auto key){return n.id<key;});
        if(at==staged.preferences.end()||at->id!=id){
            if(staged.preferences.size()==aiCultureLimit)return false;
            at=staged.preferences.insert(at,{id,500,false});
        }
        // Keep hysteresis consistent even when a learner changes teachers.
        if(at->strength<=source.config.retireAt)at->adopted=false;
        if(at->strength>=source.config.adoptAt)at->adopted=true;
        updateAiCultureNorm(*at,source.config,norm->strength,source.config.teachingRate);
    }
    staged.lastReceipt=receipt;staged.generation=generation;staged.lastTick=now;++staged.revision;
    l=std::move(staged);return true;
}
inline bool advanceAiCultureGeneration(AiCulture& c,std::uint64_t revision,
    std::uint64_t receipt,std::uint32_t now){
    if(!aiCultureCanConsume(c,revision,receipt,now)||c.generation==UINT32_MAX)return false;
    ++c.generation;noteAiCultureReceipt(c,receipt,now);return true;
}
// Adapt existing motivation goals. This is a soft bounded utility modifier,
// never an eligibility override, task claim or command authorization.
inline std::int32_t aiCulturalUtility(const AiCulturalLearner& l,std::uint32_t norm,std::int16_t weight){
    if(!validAiCulturalLearner(l)||weight< -1000||weight>1000)return 0;
    const auto it=std::lower_bound(l.preferences.begin(),l.preferences.end(),norm,
        [](const auto& n,auto key){return n.id<key;});
    return it!=l.preferences.end()&&it->id==norm?(std::int32_t(it->strength)-500)*weight/500:0;
}
} // namespace aiverse::lib

#pragma once
#include <aiverselib/BehaviorAdaptive.h>
#include <limits>
#include <utility>

namespace aiverse::lib {

// Online contextual bandit: one verified accepted action, then one delayed
// outcome. Frozen model weights remain immutable. No RNG or world access.
inline constexpr std::size_t aiOnlineLearningLimit=128;
inline constexpr std::uint32_t aiOnlineInferenceCredits=512;
inline constexpr std::uint32_t aiLearningContextCount=6561; // 3^8
struct AiOnlineLearningConfig {
    std::uint16_t capacity{64},alphaPermille{250},explorationBonus{200};
    std::uint32_t timeoutTicks{600};
};
struct AiExperienceValue {
    std::uint32_t context{},action{},visits{};
    std::int32_t rewardMilli{};
    std::uint64_t lastReceipt{};
};
struct AiLearningTrial {
    std::uint64_t receipt{};
    std::uint32_t acceptedTick{},context{},action{};
    bool active{};
};
struct AiOnlineLearning {
    AiOnlineLearningConfig config;
    std::uint64_t revision{},lastReceipt{};
    AiLearningTrial pending;
    std::vector<AiExperienceValue> values; // sorted (context,action)
};
inline std::uint32_t aiLearningContext(const AiFeatures& features){
    std::uint32_t key=0;
    for(auto f:features)key=key*3+(f< -333?0u:f>333?2u:1u);
    return key;
}
inline auto aiExperienceKey(const AiExperienceValue& v){return std::pair{v.context,v.action};}
inline bool validAiOnlineLearning(const AiOnlineLearning& s){
    const auto& c=s.config;const auto& p=s.pending;
    if(!c.capacity||c.capacity>aiOnlineLearningLimit||!c.alphaPermille||c.alphaPermille>1000||
        c.explorationBonus>1000||!c.timeoutTicks||s.values.size()>c.capacity||
        (!s.revision&&(s.lastReceipt||p.active||!s.values.empty())))return false;
    if(p.active){
        if(!p.receipt||p.receipt!=s.lastReceipt||!p.action||p.context>=aiLearningContextCount)return false;
    }else if(p.receipt||p.acceptedTick||p.context||p.action)return false;
    for(std::size_t i=0;i<s.values.size();++i){
        const auto& v=s.values[i];
        if(v.context>=aiLearningContextCount||!v.action||!v.visits||
           v.rewardMilli< -1000||v.rewardMilli>1000||!v.lastReceipt||v.lastReceipt>s.lastReceipt||
           (p.active&&v.lastReceipt==p.receipt)||(i&&aiExperienceKey(s.values[i-1])>=aiExperienceKey(v)))return false;
    }
    return true;
}
inline auto findAiExperience(const AiOnlineLearning& s,std::uint32_t context,std::uint32_t action){
    return std::lower_bound(s.values.begin(),s.values.end(),std::pair{context,action},
        [](const auto& v,const auto& key){return aiExperienceKey(v)<key;});
}
template<class Eligible>
std::optional<std::uint32_t> chooseOnlineLearnedAction(const AiFrozenPolicy& seed,
    const AiOnlineLearning& state,const AiFeatures& features,Eligible eligible){
    if(!validFrozenPolicy(seed)||!validAiOnlineLearning(state)||!validFeatures(features)||state.pending.active)return {};
    const auto context=aiLearningContext(features);
    std::uint32_t best=0;std::int64_t bestScore=0;
    for(const auto& a:seed.actions){
        if(!eligible(a.id))continue;
        const auto it=findAiExperience(state,context,a.id);
        const bool known=it!=state.values.end()&&aiExperienceKey(*it)==std::pair{context,a.id};
        // Immutable linear seed provides bounded prior for unseen choices.
        const auto prior=learnedScore(a,features)/8000000;
        // Keep negative scores signed; no unsigned conversion.
        const auto signedScore=(known?std::int64_t(it->rewardMilli):prior)+
            static_cast<std::int64_t>(state.config.explorationBonus/(known?std::uint64_t(it->visits)+1:1));
        if(!best||signedScore>bestScore){best=a.id;bestScore=signedScore;}
    }
    return best?std::optional<std::uint32_t>(best):std::nullopt;
}
inline bool beginAiLearningTrial(AiOnlineLearning& s,std::uint64_t revision,std::uint64_t receipt,
    std::uint32_t tick,std::uint32_t action,const AiFeatures& features){
    if(!validAiOnlineLearning(s)||revision!=s.revision||s.revision==UINT64_MAX||
       s.pending.active||receipt<=s.lastReceipt||!action||!validFeatures(features))return false;
    s.pending={receipt,tick,aiLearningContext(features),action,true};
    s.lastReceipt=receipt;++s.revision;
    return true;
}
inline bool finishAiLearningTrial(AiOnlineLearning& s,std::uint64_t revision,std::uint64_t receipt,
    std::uint32_t tick,std::int32_t reward){
    if(!validAiOnlineLearning(s)||revision!=s.revision||s.revision==UINT64_MAX||
        !s.pending.active||s.pending.receipt!=receipt||tick<=s.pending.acceptedTick||
        tick-s.pending.acceptedTick>=s.config.timeoutTicks||reward< -1000||reward>1000)return false;
    const auto key=std::pair{s.pending.context,s.pending.action};
    const auto locate=[&]{return std::lower_bound(s.values.begin(),s.values.end(),key,
        [](const auto& v,const auto& k){return aiExperienceKey(v)<k;});};
    auto it=locate();
    if(it!=s.values.end()&&aiExperienceKey(*it)==key){
        const auto delta=reward-it->rewardMilli;
        auto update=delta*static_cast<std::int32_t>(s.config.alphaPermille)/1000;
        if(delta&&!update)update=delta>0?1:-1;
        it->rewardMilli+=update;
        if(it->visits!=UINT32_MAX)++it->visits;
        it->lastReceipt=receipt;
    }else{
        if(s.values.size()==s.config.capacity){
            const auto weakest=std::min_element(s.values.begin(),s.values.end(),[](const auto& a,const auto& b){
                return a.lastReceipt!=b.lastReceipt?a.lastReceipt<b.lastReceipt:aiExperienceKey(a)<aiExperienceKey(b);
            });
            s.values.erase(weakest);it=locate();
        }
        s.values.insert(it,{key.first,key.second,1,reward,receipt});
    }
    s.pending={};++s.revision;return true;
}
// Missing outcome is not failure or reward. Explicit owner lifecycle expiry
// clears the pending trial without inventing evidence; receipt stays consumed.
inline bool expireAiLearningTrial(AiOnlineLearning& s,std::uint64_t revision,std::uint32_t tick){
    if(!validAiOnlineLearning(s)||revision!=s.revision||s.revision==UINT64_MAX||
        !s.pending.active||tick<s.pending.acceptedTick||tick-s.pending.acceptedTick<s.config.timeoutTicks)return false;
    s.pending={};++s.revision;return true;
}
} // namespace aiverse::lib

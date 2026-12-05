#pragma once
#include <aiverselib/BehaviorPersonality.h>

namespace aiverse::lib {

// Choice IDs and topic mappings are authored by the existing narrative owner.
// This policy neither stores dialogue graphs nor generates or reveals text.
inline constexpr std::size_t aiDialogueLimit=128;
struct AiDialogueContext {
    std::uint64_t conversation{},turn{},listenerIdentity{},knownTopics{},disclosureTopics{};
    std::uint16_t trust{},affinity{500},fear{};
};
struct AiDialogueOption {
    std::uint64_t choice{},requiredTopics{},disclosedTopics{};
    std::uint32_t memoryTopic{};
    std::uint16_t minimumTrust{},minimumConfidence{};
    std::int32_t priority{};
    std::int16_t trustWeight{},affinityWeight{},fearWeight{},memoryWeight{};
    std::array<std::int16_t,aiTraitCount> traitWeights{};
    std::array<std::int16_t,aiAffectCount> affectWeights{};
    bool eligible{},allowReportedMemory{};
};
enum class AiDialogueStatus:std::uint8_t {Invalid,BudgetExceeded,NoChoice,Chosen};
struct AiDialogueChoice {
    AiDialogueStatus status{AiDialogueStatus::Invalid};
    std::uint64_t choice{},disclosedTopics{};
    std::int64_t score{};
    std::uint32_t work{};
};
inline bool validAiDialogueContext(const AiDialogueContext& c){
    return c.conversation&&c.turn&&c.listenerIdentity&&c.trust<=1000&&c.affinity<=1000&&c.fear<=1000;
}
inline AiDialogueChoice chooseAiDialogue(const AiDialogueContext& context,
    const AiPersonality* personality,const AiMemory* memory,
    std::span<const AiDialogueOption> options,std::uint64_t now,std::uint32_t budget){
    if(!validAiDialogueContext(context)||options.size()>aiDialogueLimit||!budget||budget>131072||
        (memory&&(!validAiMemory(*memory)||now<memory->lastTick)))return {};
    const auto mood=personality?aiAffectAt(*personality,now):
        std::optional<std::array<std::uint16_t,aiAffectCount>>{};
    if(personality&&!mood)return {};
    const std::uint32_t work=1+static_cast<std::uint32_t>(options.size())*
        (1+static_cast<std::uint32_t>(aiTraitCount+aiAffectCount)+(memory?static_cast<std::uint32_t>(memory->episodes.size()):0));
    if(work>budget)return {AiDialogueStatus::BudgetExceeded,0,0,0,work};
    const auto bounded=[](auto x){return x>=-1000&&x<=1000;};
    AiDialogueChoice best{AiDialogueStatus::NoChoice,0,0,0,work};
    std::uint64_t previous=0;
    for(const auto& o:options){
        if(!o.choice||o.choice<=previous||o.choice>INT64_MAX||o.minimumTrust>1000||
            o.minimumConfidence>1000||o.priority< -1000000||o.priority>1000000||
            !bounded(o.trustWeight)||!bounded(o.affinityWeight)||!bounded(o.fearWeight)||
            !bounded(o.memoryWeight)||((o.minimumConfidence||o.memoryWeight)&&!o.memoryTopic)||
            !std::all_of(o.traitWeights.begin(),o.traitWeights.end(),bounded)||
            !std::all_of(o.affectWeights.begin(),o.affectWeights.end(),bounded))return {};
        previous=o.choice;
        // Knowledge is not permission. Even remembered information must pass
        // the canonical owner's disclosure mask; unknown facts never leak.
        if(!o.eligible||context.trust<o.minimumTrust||
            ((o.requiredTopics|o.disclosedTopics)&~context.knownTopics)||
            (o.disclosedTopics&~context.disclosureTopics))continue;
        std::uint16_t confidence=0;
        if(memory&&o.memoryTopic)for(const auto& e:memory->episodes){
            if(e.subject!=context.listenerIdentity||e.topic!=o.memoryTopic||
                (!o.allowReportedMemory&&e.origin==AiEpisodeOrigin::Reported))continue;
            confidence=std::max(confidence,aiMemoryConfidence(e,memory->config,now));
        }
        if((o.memoryTopic&&!confidence)||confidence<o.minimumConfidence)continue;
        std::int64_t score=o.priority+std::int64_t(context.trust)*o.trustWeight/1000+
            std::int64_t(context.affinity)*o.affinityWeight/1000+
            std::int64_t(context.fear)*o.fearWeight/1000+
            std::int64_t(confidence)*o.memoryWeight/1000;
        if(personality)for(std::size_t i=0;i<aiTraitCount;++i)
            score+=std::int64_t(std::int32_t(personality->traits[i])-500)*o.traitWeights[i]/500;
        if(mood)for(std::size_t i=0;i<aiAffectCount;++i)
            score+=std::int64_t((*mood)[i])*o.affectWeights[i]/1000;
        if(!best.choice||score>best.score)
            best={AiDialogueStatus::Chosen,o.choice,o.disclosedTopics,score,work};
    }
    return best;
}
} // namespace aiverse::lib

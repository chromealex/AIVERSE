#pragma once
#include <aiverselib/BehaviorPersonality.h>
#include <limits>
#include <utility>

namespace aiverse::lib {

// Detached semantic evidence, never live Entity handles or a second event bus.
// Each event is projected from the existing trusted owner event stream.
inline constexpr std::size_t aiStoryEventLimit=128,aiStoryRuleLimit=64;
enum class AiStoryTarget:std::uint8_t {Scene,Quest};
struct AiStoryEvent {
    std::uint64_t id{},subject{},object{};
    std::uint32_t tick{},kind{};
    std::uint16_t intensity{}; // owner normalized 0..1000
};
struct AiStoryRule {
    std::uint32_t id{},triggerKind{},precedingKind{},windowTicks{600},cooldownTicks{600};
    std::uint16_t minimumCount{1},minimumIntensity{};
    AiStoryTarget target{AiStoryTarget::Scene};
    std::uint64_t targetId{};
    std::int32_t priority{};
    std::uint32_t memoryTopic{};
    std::int16_t memoryWeight{},relationshipWeight{};
};
struct AiStoryAttempt {std::uint32_t rule{},tick{};std::uint64_t event{};};
struct AiStoryHistory {
    std::uint64_t revision{},lastEvent{};
    std::uint32_t lastTick{};
    std::vector<AiStoryEvent> events;
    std::vector<AiStoryAttempt> attempts; // sorted rule ID; no eviction of replay watermark
};
inline bool validAiStoryHistory(const AiStoryHistory& h){
    if(h.events.size()>aiStoryEventLimit||h.attempts.size()>aiStoryRuleLimit||
        (!h.revision&&(h.lastEvent||h.lastTick||!h.events.empty()||!h.attempts.empty())))return false;
    std::uint64_t id=0;std::uint32_t tick=0;
    for(const auto& e:h.events){
        if(!e.id||e.id<=id||e.id>h.lastEvent||e.tick<tick||e.tick>h.lastTick||
            !e.kind||!e.subject||e.intensity>1000)return false;
        id=e.id;tick=e.tick;
    }
    std::uint32_t rule=0;
    for(const auto& a:h.attempts){
        if(a.rule<=rule||!a.event||a.event>h.lastEvent||a.tick>h.lastTick)return false;
        rule=a.rule;
    }
    return true;
}
inline bool appendAiStoryEvents(AiStoryHistory& h,std::uint64_t revision,
    std::span<const AiStoryEvent> batch,std::uint32_t now){
    if(!validAiStoryHistory(h)||revision!=h.revision||h.revision==UINT64_MAX||
        now<h.lastTick||batch.size()>aiStoryEventLimit)return false;
    auto previous=h.lastEvent;
    for(const auto& e:batch){
        if(e.id<=previous||e.tick!=now||!e.subject||!e.kind||e.intensity>1000)return false;
        previous=e.id;
    }
    if(batch.empty())return true;
    const auto overflow=h.events.size()+batch.size()>aiStoryEventLimit?
        h.events.size()+batch.size()-aiStoryEventLimit:0;
    h.events.erase(h.events.begin(),h.events.begin()+static_cast<std::ptrdiff_t>(overflow));
    h.events.insert(h.events.end(),batch.begin(),batch.end());
    h.lastEvent=previous;h.lastTick=now;++h.revision;return true;
}
inline bool validAiStoryRule(const AiStoryRule& r){
    return r.id&&r.triggerKind&&r.windowTicks&&r.windowTicks<=10000000&&r.cooldownTicks<=10000000&&
        r.minimumCount&&r.minimumCount<=aiStoryEventLimit&&r.minimumIntensity<=1000&&
        static_cast<unsigned>(r.target)<=static_cast<unsigned>(AiStoryTarget::Quest)&&
        r.targetId&&r.targetId<=INT64_MAX&&r.priority>=-1000000&&r.priority<=1000000&&
        r.memoryWeight>=-1000&&r.memoryWeight<=1000&&(!r.memoryWeight||r.memoryTopic)&&
        r.relationshipWeight>=-1000&&r.relationshipWeight<=1000;
}
enum class AiStoryStatus:std::uint8_t {Invalid,BudgetExceeded,NoOpportunity,Chosen};
struct AiStoryOpportunity {
    AiStoryStatus status{AiStoryStatus::Invalid};
    std::uint32_t rule{},work{};
    std::uint64_t event{},subject{},object{},targetId{};
    AiStoryTarget target{AiStoryTarget::Scene};
    std::int64_t score{};
};
inline auto aiStoryAttempt(const AiStoryHistory& h,std::uint32_t rule){
    return std::lower_bound(h.attempts.begin(),h.attempts.end(),rule,
        [](const auto& a,auto id){return a.rule<id;});
}
// The owner supplies a read-only optional normalized relationship observation
// (-1000..1000) for admitted subject/object/target. Nullopt denies eligibility.
// Conditions, actual quest availability and actor authority remain owner policy.
template<class Admit>
AiStoryOpportunity chooseAiStory(const AiStoryHistory& h,std::span<const AiStoryRule> rules,
    const AiMemory* memory,std::uint32_t now,std::uint32_t budget,Admit admit){
    if(!validAiStoryHistory(h)||now<h.lastTick||rules.size()>aiStoryRuleLimit||
        !budget||budget>131072||(memory&&(!validAiMemory(*memory)||now<memory->lastTick)))return {};
    std::uint32_t previous=0;
    for(const auto& r:rules){
        if(!validAiStoryRule(r)||r.id<=previous)return {};
        previous=r.id;
    }
    // Per matching anchor: bounded scan for causal evidence and memory.
    // Charge worst-case even if many candidates are denied; no partial ranking.
    const std::uint64_t n=h.events.size();
    const auto work=1+std::uint64_t(rules.size())*(1+n*(1+n+(memory?memory->episodes.size():0)));
    if(work>budget)return {AiStoryStatus::BudgetExceeded,0,static_cast<std::uint32_t>(work)};
    AiStoryOpportunity best{AiStoryStatus::NoOpportunity,0,static_cast<std::uint32_t>(work)};
    for(const auto& r:rules){
        const auto attempted=aiStoryAttempt(h,r.id);
        const bool seen=attempted!=h.attempts.end()&&attempted->rule==r.id;
        if((!seen&&h.attempts.size()==aiStoryRuleLimit)||
            (seen&&now-attempted->tick<r.cooldownTicks))continue;
        for(const auto& e:h.events){
            if(e.kind!=r.triggerKind||e.intensity<r.minimumIntensity||now-e.tick>r.windowTicks||
                (seen&&e.id<=attempted->event))continue;
            std::uint32_t count=0;bool preceded=!r.precedingKind;
            for(const auto& old:h.events){
                if(old.id>e.id||old.subject!=e.subject||e.tick-old.tick>r.windowTicks)continue;
                if(old.kind==r.triggerKind&&old.intensity>=r.minimumIntensity)++count;
                if(old.id<e.id&&old.kind==r.precedingKind)preceded=true;
            }
            if(count<r.minimumCount||!preceded)continue;
            const auto relation=admit(r,e);
            if(!relation)continue;
            if(*relation< -1000||*relation>1000)return {};
            std::uint16_t confidence=0;
            if(memory&&r.memoryTopic)for(const auto& episode:memory->episodes)
                if(episode.subject==e.subject&&episode.topic==r.memoryTopic&&episode.origin!=AiEpisodeOrigin::Reported)
                    confidence=std::max(confidence,aiMemoryConfidence(episode,memory->config,now));
            const auto score=std::int64_t(r.priority)+e.intensity+
                std::int64_t(*relation)*r.relationshipWeight/1000+
                std::int64_t(confidence)*r.memoryWeight/1000;
            if(!best.rule||score>best.score||(score==best.score&&r.id==best.rule&&e.id>best.event)){
                best={AiStoryStatus::Chosen,r.id,static_cast<std::uint32_t>(work),e.id,e.subject,e.object,r.targetId,r.target,score};
            }
        }
    }
    return best;
}
// Consume the anchor on an authorized dispatch attempt, even if the existing
// narrative/quest owner refuses. A new qualifying event is needed to retry.
inline bool noteAiStoryAttempt(AiStoryHistory& h,std::uint64_t revision,
    const AiStoryOpportunity& proposal,std::uint32_t now){
    if(!validAiStoryHistory(h)||revision!=h.revision||h.revision==UINT64_MAX||now<h.lastTick||
        proposal.status!=AiStoryStatus::Chosen||!proposal.rule||!proposal.event||
        !proposal.targetId||proposal.targetId>INT64_MAX)return false;
    const auto event=std::find_if(h.events.begin(),h.events.end(),[&](const auto& e){
        return e.id==proposal.event&&e.subject==proposal.subject&&e.object==proposal.object;
    });
    if(event==h.events.end())return false;
    auto it=std::lower_bound(h.attempts.begin(),h.attempts.end(),proposal.rule,
        [](const auto& a,auto rule){return a.rule<rule;});
    if(it!=h.attempts.end()&&it->rule==proposal.rule){
        if(it->event>=proposal.event)return false;
        *it={proposal.rule,now,proposal.event};
    }else{
        if(h.attempts.size()==aiStoryRuleLimit)return false;
        h.attempts.insert(it,{proposal.rule,now,proposal.event});
    }
    h.lastTick=now;++h.revision;return true;
}
} // namespace aiverse::lib

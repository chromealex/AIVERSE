#pragma once
#include <aiverselib/BehaviorPlanning.h>
#include <aiverselib/BehaviorMemory.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace aiverse::lib {

// Prediction uses only the actor's authorized historical evidence. Topic
// mappings are project-defined observed response labels, not hidden actions.
// Unknown is an explicit probability bucket; no evidence implies 100% unknown.
inline constexpr std::size_t aiResponseLimit=32;
struct AiResponseTopic {std::uint32_t topic{},response{};};
struct AiResponseChance {std::uint32_t response{},permille{};};
struct AiResponseForecast {
    bool valid{};
    std::uint32_t unknownPermille{1000},samples{};
    std::vector<AiResponseChance> responses;
};
inline AiResponseForecast estimateAiResponses(const AiMemory& memory,std::uint64_t subject,
    std::span<const AiResponseTopic> topics,std::uint64_t now,std::uint32_t unknownWeight=1000,
    bool allowReports=false) {
    if(!subject||!validAiMemory(memory)||now<memory.lastTick||topics.empty()||
        topics.size()>aiResponseLimit||!unknownWeight||unknownWeight>1000000)return {};
    std::array<std::uint32_t,aiResponseLimit> weights{};
    for(std::size_t i=0;i<topics.size();++i){
        if(!topics[i].topic||!topics[i].response||(i&&topics[i-1].topic>=topics[i].topic))return {};
        for(std::size_t k=0;k<i;++k)if(topics[k].response==topics[i].response)return {};
    }
    AiResponseForecast out;out.valid=true;
    std::uint64_t total=unknownWeight;
    for(const auto& e:memory.episodes){
        if(e.subject!=subject||(!allowReports&&e.origin==AiEpisodeOrigin::Reported))continue;
        const auto it=std::lower_bound(topics.begin(),topics.end(),e.topic,
            [](const auto& t,auto topic){return t.topic<topic;});
        if(it==topics.end()||it->topic!=e.topic)continue;
        const auto confidence=aiMemoryConfidence(e,memory.config,now);
        if(!confidence)continue;
        weights[static_cast<std::size_t>(it-topics.begin())]+=confidence;
        total+=confidence;++out.samples;
    }
    for(std::size_t i=0;i<topics.size();++i){
        const auto p=static_cast<std::uint32_t>(std::uint64_t(weights[i])*1000/total);
        out.responses.push_back({topics[i].response,p});
        out.unknownPermille-=p; // conservative rounding remainder goes to unknown
    }
    std::sort(out.responses.begin(),out.responses.end(),[](auto a,auto b){return a.response<b.response;});
    return out;
}

// Conditional, project-authored future transitions over the existing Boolean
// fact vocabulary. They never run a real command or mutate the live world.
// Each candidate supplies an explicit complete probability distribution;
// an unknown branch must be included if uncertainty is not otherwise modeled.
inline constexpr std::size_t aiForecastCandidateLimit=32,aiForecastScenarioLimit=16,
    aiForecastHorizonLimit=8,aiForecastUtilityLimit=64;
struct AiForecastStep {
    AiCondition requiresFacts{};
    AiFacts set{},clear{};
    std::int32_t utilityDelta{};
};
struct AiForecastScenario {
    std::uint32_t id{},permille{};
    std::vector<AiForecastStep> steps;
    std::int32_t terminalAdjustment{};
};
struct AiForecastCandidate {
    AiAction action;
    std::vector<AiForecastScenario> scenarios;
    bool eligible{};
};
struct AiForecastUtility {AiCondition condition;std::int32_t utility{};};
enum class AiForecastStatus : std::uint8_t { Invalid, BudgetExceeded, Complete };
struct AiForecastRank {
    std::uint32_t action{};
    std::int64_t expectedMilli{},worstUtility{},riskAdjustedMilli{};
    std::uint32_t downsidePermille{};
};
struct AiForecastResult {
    AiForecastStatus status{AiForecastStatus::Invalid};
    std::vector<AiForecastRank> ranked;
    std::uint32_t work{};
};
inline bool validAiForecastValue(std::int32_t x){return x>=-1000000&&x<=1000000;}
inline AiForecastResult forecastAiActions(AiFacts initial,std::span<const AiForecastCandidate> candidates,
    std::span<const AiForecastUtility> utilities,std::uint16_t riskAversion,
    std::int32_t downsideThreshold,std::uint32_t budget){
    if(candidates.size()>aiForecastCandidateLimit||utilities.size()>aiForecastUtilityLimit||
        riskAversion>1000||!validAiForecastValue(downsideThreshold)||!budget||budget>131072)return {};
    for(const auto& u:utilities)if(!u.condition.valid()||!validAiForecastValue(u.utility))return {};
    // All candidate/scenario IDs sorted and unique; no hidden ordering tie.
    // Charge bounded validation plus evaluation in a preflight pass.
    std::uint32_t work=static_cast<std::uint32_t>(utilities.size());
    std::uint32_t previous=0;
    for(const auto& c:candidates){
        const auto& a=c.action;
        if(a.id<=previous||!a.cost||!a.requiresFacts.valid()||(a.set&a.clear)||
            c.scenarios.empty()||c.scenarios.size()>aiForecastScenarioLimit)return {};
        previous=a.id;++work;
        std::uint32_t probability=0,scenarioId=0;
        for(const auto& scenario:c.scenarios){
            if(scenario.id<=scenarioId||!scenario.permille||scenario.permille>1000||
                scenario.steps.size()>aiForecastHorizonLimit||!validAiForecastValue(scenario.terminalAdjustment))return {};
            scenarioId=scenario.id;probability+=scenario.permille;
            work+=static_cast<std::uint32_t>(2+2*scenario.steps.size()+utilities.size());
            for(const auto& step:scenario.steps)
                if(!step.requiresFacts.valid()||(step.set&step.clear)||!validAiForecastValue(step.utilityDelta))return {};
        }
        if(probability!=1000)return {};
    }
    if(work>budget)return {AiForecastStatus::BudgetExceeded,{},work};
    AiForecastResult out{AiForecastStatus::Complete,{},work};
    for(const auto& c:candidates){
        if(!c.eligible||!c.action.requiresFacts.matches(initial))continue;
        AiForecastRank rank{};rank.action=c.action.id;
        rank.worstUtility=std::numeric_limits<std::int64_t>::max();
        const auto start=(initial|c.action.set)&~c.action.clear;
        for(const auto& scenario:c.scenarios){
            auto facts=start;
            std::int64_t score=scenario.terminalAdjustment-std::int64_t(c.action.cost);
            for(const auto& step:scenario.steps){
                // A contradictory scenario is invalid, not silently discarded
                // or renormalized into a more optimistic distribution.
                if(!step.requiresFacts.matches(facts))return {};
                facts=(facts|step.set)&~step.clear;score+=step.utilityDelta;
            }
            for(const auto& u:utilities)if(u.condition.matches(facts))score+=u.utility;
            rank.expectedMilli+=score*scenario.permille;
            rank.worstUtility=std::min(rank.worstUtility,score);
            if(score<downsideThreshold)rank.downsidePermille+=scenario.permille;
        }
        rank.riskAdjustedMilli=(rank.expectedMilli*(1000-riskAversion)+
            rank.worstUtility*1000*riskAversion)/1000;
        out.ranked.push_back(rank);
    }
    std::sort(out.ranked.begin(),out.ranked.end(),[](const auto& a,const auto& b){
        return a.riskAdjustedMilli!=b.riskAdjustedMilli?a.riskAdjustedMilli>b.riskAdjustedMilli:a.action<b.action;
    });
    return out;
}
} // namespace aiverse::lib

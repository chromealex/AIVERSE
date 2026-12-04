#pragma once
#include <aiverselib/BehaviorRuntime.h>
#include <aiverselib/BehaviorPrediction.h>

namespace aiverse::lib {

// Reuse GOAP, not a second executable planner. Each variant removes one
// action from the baseline vocabulary. This explores alternatives, not all
// possible plans, and never creates new action IDs or world facts.
inline constexpr std::size_t aiCreativePlanLimit=8,aiCreativeStepLimit=16,aiCreativeHistoryLimit=16,aiCreativeActionLimit=64;
struct AiCreativeUsage {
    std::uint64_t context{},model{},lastReceipt{};
    std::uint32_t visits{};
    std::vector<std::uint32_t> actions;
};
struct AiCreativeHistory {
    std::uint64_t revision{},lastReceipt{};
    std::vector<AiCreativeUsage> rows;
};
inline bool validAiCreativeSequence(std::span<const std::uint32_t> actions){
    return !actions.empty()&&actions.size()<=aiCreativeStepLimit&&
        std::all_of(actions.begin(),actions.end(),[](auto id){return id!=0;});
}
inline bool validAiCreativeHistory(const AiCreativeHistory& h){
    if(h.rows.size()>aiCreativeHistoryLimit||(!h.revision&&(h.lastReceipt||!h.rows.empty())))return false;
    for(std::size_t i=0;i<h.rows.size();++i){
        const auto& r=h.rows[i];
        if(!r.context||!r.model||!r.lastReceipt||r.lastReceipt>h.lastReceipt||!r.visits||
            !validAiCreativeSequence(r.actions)||(i&&h.rows[i-1].lastReceipt>=r.lastReceipt))return false;
        for(std::size_t k=0;k<i;++k)
            if(h.rows[k].context==r.context&&h.rows[k].model==r.model&&h.rows[k].actions==r.actions)return false;
    }
    return true;
}
// Only verified completion of an exact sequence counts as experience.
// An emitted proposal or accepted first action does not count.
inline bool recordAiCreativeUse(AiCreativeHistory& h,std::uint64_t revision,std::uint64_t receipt,
    std::uint64_t context,std::uint64_t model,std::span<const std::uint32_t> actions){
    if(!validAiCreativeHistory(h)||h.revision!=revision||h.revision==UINT64_MAX||
        receipt<=h.lastReceipt||!context||!model||!validAiCreativeSequence(actions))return false;
    const auto it=std::find_if(h.rows.begin(),h.rows.end(),[&](const auto& r){
        return r.context==context&&r.model==model&&std::equal(r.actions.begin(),r.actions.end(),actions.begin(),actions.end());
    });
    std::uint32_t visits=1;
    if(it!=h.rows.end()){
        visits=it->visits==UINT32_MAX?UINT32_MAX:it->visits+1;
        h.rows.erase(it);
    }else if(h.rows.size()==aiCreativeHistoryLimit)h.rows.erase(h.rows.begin());
    h.rows.push_back({context,model,receipt,visits,{actions.begin(),actions.end()}});
    h.lastReceipt=receipt;++h.revision;return true;
}
struct AiCreativityConfig {
    std::uint32_t stateBudget{256},workPerSearch{1024};
    std::uint16_t variants{4},costWeight{100},noveltyWeight{100},predictionWeight{};
    std::uint32_t predictionScale{1000};
};
inline bool validAiCreativityConfig(const AiCreativityConfig& c){
    return c.stateBudget&&c.stateBudget<=4096&&c.workPerSearch&&c.workPerSearch<=65536&&
        c.variants&&c.variants<=aiCreativePlanLimit&&c.costWeight<=1000&&
        c.noveltyWeight<=1000&&c.predictionWeight<=1000&&c.predictionScale;
}
struct AiCreativePlan {
    std::vector<std::uint32_t> actions;
    std::uint64_t cost{};
    std::uint32_t visits{};
    std::int64_t score{};
};
enum class AiCreativityStatus:std::uint8_t {Invalid,BudgetExceeded,NoPlan,Complete};
struct AiCreativityResult {
    AiCreativityStatus status{AiCreativityStatus::Invalid};
    std::uint32_t reservedWork{};
    bool limited{};
    std::vector<AiCreativePlan> plans;
};
inline bool aiCreativePlanBefore(const AiCreativePlan& a,const AiCreativePlan& b){
    if(a.score!=b.score)return a.score>b.score;
    if(a.cost!=b.cost)return a.cost<b.cost;
    return a.actions<b.actions;
}
// Validate a complete sequence against the exact admitted vocabulary.
inline bool validateAiCreativePlan(AiFacts facts,AiCondition goal,std::span<const AiAction> actions,
    const AiCreativePlan& plan){
    if(!goal.valid()||!validAiCreativeSequence(plan.actions))return false;
    std::uint64_t cost=0;
    for(auto id:plan.actions){
        const auto it=std::find_if(actions.begin(),actions.end(),[&](const auto& a){return a.id==id;});
        if(it==actions.end()||!it->cost||!it->requiresFacts.matches(facts)||(it->set&it->clear))return false;
        const auto next=(facts|it->set)&~it->clear;
        if(next==facts)return false;
        facts=next;cost+=it->cost;
    }
    return goal.matches(facts)&&cost==plan.cost;
}
inline AiCreativityResult exploreAiCreativePlans(AiFacts facts,AiCondition goal,
    std::span<const AiAction> actions,std::span<const AiFeedback> feedback,
    const AiCreativeHistory& history,std::uint64_t context,std::uint64_t model,
    const AiCreativityConfig& config,std::span<const AiForecastRank> prediction,std::uint32_t budget){
    if(!goal.valid()||!context||!model||!validAiCreativeHistory(history)||!validAiCreativityConfig(config)||
        actions.empty()||actions.size()>aiCreativeActionLimit||feedback.size()>aiCreativeActionLimit||
        !validAiFeedback(feedback)||prediction.size()>aiForecastCandidateLimit||
        !budget||budget>131072)return {};
    // Reserve all search allowances and conservative bounded sequence/usage
    // scans before doing any search. No wall-clock cost claim.
    const std::uint64_t overhead=64+actions.size()*8+history.rows.size()*aiCreativeStepLimit+
        std::uint64_t(config.variants)*(64+actions.size()*aiCreativeStepLimit+
            aiCreativeHistoryLimit*aiCreativeStepLimit+prediction.size());
    const auto reserve=overhead+std::uint64_t(config.variants)*config.workPerSearch;
    if(reserve>budget)return {AiCreativityStatus::BudgetExceeded,0,false,{}};
    AiCreativityResult out{AiCreativityStatus::NoPlan,static_cast<std::uint32_t>(reserve),false,{}};
    std::vector<AiAction> admitted;
    std::uint32_t previous=0;
    for(const auto& a:actions){
        if(a.id<=previous||!a.cost||!a.requiresFacts.valid()||(a.set&a.clear))return {};
        previous=a.id;
        const auto f=aiFeedback(feedback,a.id);
        if(f==AiActionFeedback::Active)return out;
        if(f!=AiActionFeedback::Failure)admitted.push_back(a);
    }
    for(std::size_t i=0;i<prediction.size();++i){
        const auto& p=prediction[i];
        if(!p.action||p.riskAdjustedMilli< -4400000000000LL||p.riskAdjustedMilli>4400000000000LL)return {};
        for(std::size_t k=0;k<i;++k)if(prediction[k].action==p.action)return {};
    }
    if(goal.matches(facts)||admitted.empty())return out;
    const auto search=[&](std::span<const AiAction> allowed){
        return planActions(facts,goal,allowed,config.stateBudget,config.workPerSearch);
    };
    const auto add=[&](const AiPlan& p){
        if(p.actions.size()>aiCreativeStepLimit){out.limited=true;return true;}
        AiCreativePlan row{p.actions,p.cost,0,0};
        if(!validateAiCreativePlan(facts,goal,admitted,row))return false;
        if(std::any_of(out.plans.begin(),out.plans.end(),[&](const auto& old){return old.actions==row.actions;}))return true;
        for(const auto& old:history.rows)
            if(old.context==context&&old.model==model&&old.actions==row.actions)row.visits=old.visits;
        // Keep novelty arithmetic signed; compare first action only.
        row.score=-static_cast<std::int64_t>(row.cost)*config.costWeight+
            static_cast<std::int64_t>(std::uint64_t(config.noveltyWeight)*1000/(std::uint64_t(row.visits)+1));
        if(config.predictionWeight){
            const auto it=std::find_if(prediction.begin(),prediction.end(),[&](const auto& r){return r.action==row.actions.front();});
            if(it==prediction.end())return true; // no invented score
            row.score+=std::clamp(it->riskAdjustedMilli/static_cast<std::int64_t>(config.predictionScale),
                std::int64_t{-1000},std::int64_t{1000})*config.predictionWeight;
        }
        out.plans.push_back(std::move(row));return true;
    };
    const auto baseline=search(admitted);
    if(baseline.status==AiPlanStatus::Invalid)return {};
    if(baseline.status==AiPlanStatus::BudgetExceeded){out.status=AiCreativityStatus::BudgetExceeded;return out;}
    if(baseline.status!=AiPlanStatus::Found)return out;
    if(!add(baseline))return {};
    std::vector<std::uint32_t> exclusions=baseline.actions;
    std::sort(exclusions.begin(),exclusions.end());
    exclusions.erase(std::unique(exclusions.begin(),exclusions.end()),exclusions.end());
    if(exclusions.size()>=config.variants)out.limited=true;
    for(std::size_t i=0;i<exclusions.size()&&i+1<config.variants;++i){
        std::vector<AiAction> allowed;
        for(const auto& a:admitted)if(a.id!=exclusions[i])allowed.push_back(a);
        const auto variant=search(allowed);
        if(variant.status==AiPlanStatus::Invalid)return {};
        if(variant.status==AiPlanStatus::BudgetExceeded){out.limited=true;continue;}
        if(variant.status==AiPlanStatus::Found&&!add(variant))return {};
    }
    std::sort(out.plans.begin(),out.plans.end(),aiCreativePlanBefore);
    if(!out.plans.empty())out.status=AiCreativityStatus::Complete;
    return out;
}
} // namespace aiverse::lib

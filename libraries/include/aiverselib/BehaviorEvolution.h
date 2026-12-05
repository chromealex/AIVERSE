#pragma once
#include <aiverselib/BehaviorPersonality.h>
#include <aiverselib/algorithms/Random.h>
#include <limits>
#include <utility>

namespace aiverse::lib {

// Evolution of abstract strategy coefficients, not entities or biological
// traits. The existing game owner defines their meaning and verifies fitness.
inline constexpr std::size_t aiEvolutionPopulationLimit=32,aiEvolutionGeneCount=8;
inline constexpr std::uint32_t aiEvolutionSampleLimit=1024,aiEvolutionCredits=4096;
using AiStrategyGenes=std::array<std::int16_t,aiEvolutionGeneCount>;
struct AiEvolutionConfig {
    std::uint16_t eliteCount{2},parentCount{4},mutationPermille{200},mutationAmplitude{100};
    std::uint32_t trialsPerGenome{8};
    std::uint64_t seed{1};
};
struct AiStrategyGenome {
    std::uint32_t id{}; // stable slot, interpreted only within this generation
    AiStrategyGenes genes{};
    std::uint32_t samples{};
    std::int64_t fitnessSum{};
};
struct AiEvolutionState {
    AiEvolutionConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t generation{},lastTick{};
    std::vector<AiStrategyGenome> population; // ascending contiguous IDs
    bool hasPrevious{};
    std::int64_t previousBestMilli{},previousMeanMilli{};
};
inline bool validAiStrategyGenes(const AiStrategyGenes& g){
    return std::all_of(g.begin(),g.end(),[](auto n){return n>=-1000&&n<=1000;});
}
inline bool validAiEvolution(const AiEvolutionState& s){
    const auto& c=s.config;const auto n=s.population.size();
    if(n<2||n>aiEvolutionPopulationLimit||!c.eliteCount||c.eliteCount>=n||
        c.parentCount<c.eliteCount||c.parentCount>n||c.mutationPermille>1000||
        c.mutationAmplitude>1000||!c.trialsPerGenome||c.trialsPerGenome>aiEvolutionSampleLimit||
        (!s.revision&&(s.lastReceipt||s.generation||s.lastTick||s.hasPrevious))||
        s.hasPrevious!=(s.generation!=0)||(!s.hasPrevious&&(s.previousBestMilli||s.previousMeanMilli))||
        s.previousBestMilli< -1000||s.previousBestMilli>1000||
        s.previousMeanMilli< -1000||s.previousMeanMilli>s.previousBestMilli)return false;
    for(std::size_t i=0;i<n;++i){
        const auto& g=s.population[i];
        if(g.id!=i+1||!validAiStrategyGenes(g.genes)||g.samples>c.trialsPerGenome||
            g.fitnessSum< -std::int64_t(g.samples)*1000||g.fitnessSum>std::int64_t(g.samples)*1000||
            (!s.revision&&g.samples))return false;
    }
    return true;
}
inline const AiStrategyGenome* findAiGenome(const AiEvolutionState& s,std::uint32_t id){
    return id&&id<=s.population.size()&&s.population[id-1].id==id?&s.population[id-1]:nullptr;
}
struct AiEvolutionFitness {
    std::uint64_t receipt{};
    std::uint32_t generation{},genome{};
    std::int16_t reward{}; // normalized, comparable owner-confirmed trial
};
inline bool recordAiEvolutionFitness(AiEvolutionState& s,std::uint64_t revision,
    const AiEvolutionFitness& f,std::uint32_t now){
    if(!validAiEvolution(s)||s.revision!=revision||s.revision==UINT64_MAX||
        f.receipt<=s.lastReceipt||now<s.lastTick||f.generation!=s.generation||
        f.reward< -1000||f.reward>1000)return false;
    const auto* g=findAiGenome(s,f.genome);
    if(!g||g->samples>=s.config.trialsPerGenome)return false;
    auto& out=s.population[f.genome-1];++out.samples;out.fitnessSum+=f.reward;
    s.lastReceipt=f.receipt;s.lastTick=now;++s.revision;return true;
}
inline bool aiEvolutionReady(const AiEvolutionState& s){
    return validAiEvolution(s)&&std::all_of(s.population.begin(),s.population.end(),
        [&](const auto& g){return g.samples==s.config.trialsPerGenome;});
}
// Fixed number of PCG draws per child; bounded multiply-high range mapping
// (no rejection loop). Separate derived seed means no shared simulation RNG
// consumption and stable output across platforms and evaluation order.
inline std::uint32_t aiEvolutionDraw(algorithms::Pcg32& rng,std::uint32_t range){
    return static_cast<std::uint32_t>((std::uint64_t(rng.next())*range)>>32);
}
inline bool advanceAiEvolution(AiEvolutionState& s,std::uint64_t revision,std::uint32_t now,
    std::uint32_t budget){
    if(!aiEvolutionReady(s)||revision!=s.revision||s.revision==UINT64_MAX||
        s.generation==UINT32_MAX||now<s.lastTick||budget<aiEvolutionCredits||budget>131072)return false;
    const auto n=s.population.size();const auto& cfg=s.config;
    std::array<std::size_t,aiEvolutionPopulationLimit> order{};
    for(std::size_t i=0;i<n;++i)order[i]=i;
    std::sort(order.begin(),order.begin()+n,[&](auto a,auto b){
        const auto& x=s.population[a];const auto& y=s.population[b];
        return x.fitnessSum!=y.fitnessSum?x.fitnessSum>y.fitnessSum:x.id<y.id;
    });
    std::int64_t total=0;for(const auto& g:s.population)total+=g.fitnessSum;
    const auto best=s.population[order[0]].fitnessSum/cfg.trialsPerGenome;
    const auto mean=total/static_cast<std::int64_t>(n*cfg.trialsPerGenome);
    auto next=s.population;
    for(std::size_t i=0;i<n;++i){
        auto& g=next[i];g.samples=0;g.fitnessSum=0;
        if(i<cfg.eliteCount){g.genes=s.population[order[i]].genes;continue;}
        algorithms::Pcg32 rng(algorithms::deriveSeed(cfg.seed,0x414945564f4c5631ULL,
            (std::uint64_t(s.generation+1)<<32)|g.id),g.id);
        const auto& a=s.population[order[aiEvolutionDraw(rng,cfg.parentCount)]];
        const auto& b=s.population[order[aiEvolutionDraw(rng,cfg.parentCount)]];
        for(std::size_t k=0;k<aiEvolutionGeneCount;++k){
            const auto parent=aiEvolutionDraw(rng,2);
            const auto mutate=aiEvolutionDraw(rng,1000);
            const auto delta=static_cast<std::int32_t>(aiEvolutionDraw(rng,2u*cfg.mutationAmplitude+1))-cfg.mutationAmplitude;
            const auto value=std::int32_t(parent?b.genes[k]:a.genes[k])+(mutate<cfg.mutationPermille?delta:0);
            g.genes[k]=static_cast<std::int16_t>(std::clamp(value,-1000,1000));
        }
    }
    s.population=std::move(next);++s.generation;++s.revision;s.lastTick=now;
    s.hasPrevious=true;s.previousBestMilli=best;s.previousMeanMilli=mean;return true;
}
struct AiEvolutionGoalMapping {std::uint32_t goal{};std::uint8_t gene{};std::int16_t weight{1000};};
// Only bias existing utility. No new goals, immutable model mutation,
// eligibility changes or command authority.
inline std::optional<std::vector<AiMotivationGoal>> applyAiEvolutionGenes(
    const AiStrategyGenes& genes,std::span<const AiMotivationGoal> goals,
    std::span<const AiEvolutionGoalMapping> mapping){
    if(!validAiStrategyGenes(genes)||goals.size()>aiMotivationLimit||mapping.size()>aiMotivationLimit)return {};
    std::vector<AiMotivationGoal> out(goals.begin(),goals.end());
    std::uint32_t previous=0;
    for(const auto& g:out){
        if(g.id<=previous||g.baseUtility< -1000000||g.baseUtility>1000000)return {};
        previous=g.id;
    }
    previous=0;
    for(const auto& m:mapping){
        if(m.goal<=previous||m.gene>=aiEvolutionGeneCount||m.weight< -1000||m.weight>1000)return {};
        previous=m.goal;
        auto at=std::lower_bound(out.begin(),out.end(),m.goal,[](const auto& g,auto id){return g.id<id;});
        if(at==out.end()||at->id!=m.goal)return {};
        at->baseUtility=std::clamp(at->baseUtility+std::int32_t(genes[m.gene])*m.weight/1000,-1000000,1000000);
    }
    return out;
}
} // namespace aiverse::lib

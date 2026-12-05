#pragma once
#include <aiverselib/BehaviorMemory.h>
#include <array>
#include <span>

namespace aiverse::lib {

// Authored traits are not needs, skills, relationships or permissions.
// The project maps its own goals and event receipts onto these dimensions.
enum class AiTrait : std::uint8_t { Caution, Sociability, Ambition, Curiosity, Compassion, Discipline, Count };
inline constexpr std::size_t aiTraitCount=static_cast<std::size_t>(AiTrait::Count);
enum class AiAffect : std::uint8_t { Fear, Anger, Joy, Sadness, Count };
inline constexpr std::size_t aiAffectCount=static_cast<std::size_t>(AiAffect::Count);
struct AiPersonality {
    std::array<std::uint16_t,aiTraitCount> traits{500,500,500,500,500,500};
    std::uint16_t recoveryPerTick=1;
    std::uint64_t revision{},lastEvent{},lastTick{};
    std::array<std::uint16_t,aiAffectCount> affect{};
};
inline bool validAiPersonality(const AiPersonality& p) {
    const auto bounded=[](auto value){return value<=1000;};
    return p.recoveryPerTick<=1000 &&
        std::all_of(p.traits.begin(),p.traits.end(),bounded) &&
        std::all_of(p.affect.begin(),p.affect.end(),bounded) &&
        (p.revision || (!p.lastEvent && !p.lastTick &&
            std::none_of(p.affect.begin(),p.affect.end(),[](auto v){return v!=0;})));
}
// Lazy integer recovery is independent of the number of times queried.
inline std::optional<std::array<std::uint16_t,aiAffectCount>> aiAffectAt(
    const AiPersonality& p,std::uint64_t now) {
    if (!validAiPersonality(p) || now<p.lastTick) return {};
    auto out=p.affect;
    const auto elapsed=std::min<std::uint64_t>(now-p.lastTick,1000);
    const auto recovery=elapsed*p.recoveryPerTick;
    for (auto& v:out) v=static_cast<std::uint16_t>(recovery>=v?0:v-recovery);
    return out;
}
struct AiAffectEvent {
    std::uint64_t id{}; // same monotonically increasing owner receipt ID as memory when linked
    std::array<std::int16_t,aiAffectCount> impulse{}; // signed milli-units
    std::uint16_t confidence=1000;
};
inline bool applyAiAffect(AiPersonality& p,std::uint64_t expectedRevision,
                          const AiAffectEvent& event,std::uint64_t now) {
    if (expectedRevision!=p.revision || p.revision==std::numeric_limits<std::uint64_t>::max() ||
        event.id<=p.lastEvent || !event.confidence || event.confidence>1000 ||
        std::any_of(event.impulse.begin(),event.impulse.end(),[](auto v){return v< -1000 || v>1000;}))
        return false;
    auto values=aiAffectAt(p,now);
    if (!values) return false;
    for (std::size_t i=0;i<aiAffectCount;++i) {
        const auto delta=std::int32_t(event.impulse[i])*event.confidence/1000;
        (*values)[i]=static_cast<std::uint16_t>(std::clamp(std::int32_t((*values)[i])+delta,0,1000));
    }
    p.affect=*values;p.lastTick=now;p.lastEvent=event.id;++p.revision;
    return true;
}
struct AiMotivationGoal {
    std::uint32_t id{}; // existing host goal/definition ID, not an action
    std::int32_t baseUtility{}; // includes owner sampled needs and feasibility
    std::array<std::int16_t,aiTraitCount> traitWeights{};
    std::array<std::int16_t,aiAffectCount> affectWeights{};
    std::uint64_t memorySubject{};
    std::uint32_t memoryTopic{};
    std::int16_t memoryWeight{}; // authored sign: attraction or aversion
    bool eligible{};
};
struct AiMotivationChoice {
    bool valid{};
    std::uint32_t goal{}; // 0 = no eligible goal
    std::int64_t score{};
};
inline constexpr std::size_t aiMotivationLimit=128;
// Caller supplies sorted unique admitted goals and a bounded work allowance.
// No second planner or goal lifecycle: winner is advisory to the existing owner.
// Strongest matching episode contributes once, confidence decays without writes.
inline AiMotivationChoice chooseAiMotivation(const AiPersonality& p,const AiMemory* memory,
    std::span<const AiMotivationGoal> goals,std::uint64_t now,std::size_t workBudget) {
    auto mood=aiAffectAt(p,now);
    if (!mood || goals.size()>aiMotivationLimit || !workBudget || workBudget>65536 ||
        (memory && (!validAiMemory(*memory) || now<memory->lastTick))) return {};
    const std::size_t costPerGoal=1+(memory?memory->episodes.size():0);
    if (goals.size()>workBudget/costPerGoal) return {};
    const auto weight=[](auto v){return v>=-1000 && v<=1000;};
    AiMotivationChoice result{true,0,0};
    std::uint32_t previous=0;
    for (const auto& g:goals) {
        if (g.id<=previous || g.baseUtility< -1000000 || g.baseUtility>1000000 ||
            !std::all_of(g.traitWeights.begin(),g.traitWeights.end(),weight) ||
            !std::all_of(g.affectWeights.begin(),g.affectWeights.end(),weight) ||
            !weight(g.memoryWeight) || (g.memoryWeight && !g.memoryTopic)) return {};
        previous=g.id;
        if (!g.eligible) continue;
        std::int64_t score=g.baseUtility;
        for (std::size_t i=0;i<aiTraitCount;++i)
            score+=std::int64_t(std::int32_t(p.traits[i])-500)*g.traitWeights[i]/500;
        for (std::size_t i=0;i<aiAffectCount;++i)
            score+=std::int64_t((*mood)[i])*g.affectWeights[i]/1000;
        if (memory && g.memoryWeight) {
            std::uint32_t strongest=0;
            for (const auto& e:memory->episodes)
                if (e.topic==g.memoryTopic && (!g.memorySubject || e.subject==g.memorySubject))
                    strongest=std::max(strongest,aiMemoryRetention(e,memory->config,now));
            score+=std::int64_t(strongest)*g.memoryWeight/1001000;
        }
        if (!result.goal || score>result.score) result={true,g.id,score};
    }
    return result;
}
} // namespace aiverse::lib

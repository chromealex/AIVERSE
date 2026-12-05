#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace aiverse::lib {

// Integer milli-units; observations are supplied by existing gameplay owners.
struct AiDirectorConfig {
    std::int32_t minimum{0}, maximum{1000}, target{500}, deadband{50}, slew{25};
    std::int32_t restAt{800}, challengeAt{200};
    std::uint32_t interval{10}, cooldown{60};
};
enum class AiDirectorCue : std::uint8_t { None, Rest, Challenge };
struct AiDirectorState {
    std::uint32_t lastTick{}, lastCueTick{};
    std::int32_t difficulty{500};
    bool initialized{}, issuedCue{};
};
struct AiDirectorSample {std::int32_t performance{}, pressure{};};
struct AiDirectorDecision {std::int32_t difficulty{};AiDirectorCue cue{};};
inline bool validDirectorConfig(const AiDirectorConfig& c) {
    return c.minimum>=0 && c.maximum<=1000 && c.minimum<=c.maximum &&
        c.target>=0 && c.target<=1000 && c.deadband>=0 && c.deadband<=1000 &&
        c.slew>0 && c.slew<=1000 && c.challengeAt>=0 && c.restAt<=1000 &&
        c.challengeAt<c.restAt && c.interval && c.cooldown;
}
inline bool validDirectorState(const AiDirectorState& s) {
    return s.difficulty>=0 && s.difficulty<=1000 &&
        (s.initialized || (!s.lastTick && !s.issuedCue)) &&
        (s.issuedCue ? s.lastCueTick<=s.lastTick : s.lastCueTick==0);
}
// Rest/challenge are suggestions, never direct spawning, damage or economy edits.
inline std::optional<AiDirectorDecision> stepAiDirector(const AiDirectorConfig& c,
    AiDirectorState& s,AiDirectorSample sample,std::uint32_t tick) {
    if (!validDirectorConfig(c) || !validDirectorState(s) ||
        s.difficulty<c.minimum || s.difficulty>c.maximum ||
        sample.performance<0 || sample.performance>1000 ||
        sample.pressure<0 || sample.pressure>1000 ||
        (s.initialized && tick<=s.lastTick)) return {};
    if (s.initialized && tick-s.lastTick<c.interval)
        return AiDirectorDecision{s.difficulty,AiDirectorCue::None};
    s.initialized=true;s.lastTick=tick;
    const auto error=sample.performance-c.target;
    if (error>c.deadband) s.difficulty=std::min(c.maximum,s.difficulty+c.slew);
    else if (error < -c.deadband) s.difficulty=std::max(c.minimum,s.difficulty-c.slew);
    AiDirectorCue cue=AiDirectorCue::None;
    if (!s.issuedCue || tick-s.lastCueTick>=c.cooldown) {
        if (sample.pressure>=c.restAt) cue=AiDirectorCue::Rest;
        else if (sample.pressure<=c.challengeAt) cue=AiDirectorCue::Challenge;
        if (cue!=AiDirectorCue::None) {s.issuedCue=true;s.lastCueTick=tick;}
    }
    return AiDirectorDecision{s.difficulty,cue};
}

// Frozen integer linear policy, trained offline by bounded imitation learning.
// A simulation reads a pinned model; never updates weights in gameplay ticks.
inline constexpr std::size_t aiFeatureCount=8;
using AiFeatures=std::array<std::int32_t,aiFeatureCount>;
struct AiLearnedAction {
    std::uint32_t id{};
    AiFeatures weights{};
};
struct AiFrozenPolicy {
    std::uint32_t version{1};
    std::vector<AiLearnedAction> actions;
};
struct AiTrainingSample {
    std::uint64_t id{};
    AiFeatures features{};
    std::uint32_t demonstrated{};
};
inline bool validFeatures(const AiFeatures& f) {
    return std::all_of(f.begin(),f.end(),[](auto n){return n>=-1000 && n<=1000;});
}
inline bool validFrozenPolicy(const AiFrozenPolicy& p) {
    if (p.version!=1 || p.actions.empty() || p.actions.size()>32) return false;
    std::uint32_t previous=0;
    for (const auto& a:p.actions) {
        if (a.id<=previous) return false;
        previous=a.id;
        for (auto w:a.weights) if (w < -1000000 || w > 1000000) return false;
    }
    return true;
}
inline std::int64_t learnedScore(const AiLearnedAction& a,const AiFeatures& f) {
    std::int64_t score=0;
    for (std::size_t i=0;i<f.size();++i) score+=std::int64_t(a.weights[i])*f[i];
    return score;
}
// Eligibility is provided by the command owner; no legal action means no intent.
template<class Eligible>
std::optional<std::uint32_t> chooseLearnedAction(const AiFrozenPolicy& p,
    const AiFeatures& features,Eligible eligible) {
    if (!validFrozenPolicy(p) || !validFeatures(features)) return {};
    const AiLearnedAction* best=nullptr;
    std::int64_t bestScore=0;
    for (const auto& a:p.actions) {
        if (!eligible(a.id)) continue;
        const auto score=learnedScore(a,features);
        if (!best || score>bestScore) {best=&a;bestScore=score;}
    }
    if (!best) return {};
    return best->id;
}
// Offline multiclass perceptron, stable sample IDs and integer clamping.
// Samples are demonstrations, not guarantees of successful play or convergence.
inline std::optional<AiFrozenPolicy> trainAiImitation(AiFrozenPolicy p,
    std::span<const AiTrainingSample> samples,std::uint32_t epochs,std::int32_t rate) {
    if (!validFrozenPolicy(p) || samples.empty() || samples.size()>4096 ||
        !epochs || epochs>16 || rate<=0 || rate>100) return {};
    std::vector<AiTrainingSample> rows(samples.begin(),samples.end());
    std::sort(rows.begin(),rows.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    const auto find=[&](std::uint32_t id) {
        return std::lower_bound(p.actions.begin(),p.actions.end(),id,
            [](const auto& a,std::uint32_t key){return a.id<key;});
    };
    std::uint64_t previous=0;
    for (const auto& row:rows) {
        const auto it=find(row.demonstrated);
        if (row.id<=previous || !validFeatures(row.features) ||
            it==p.actions.end() || it->id!=row.demonstrated) return {};
        previous=row.id;
    }
    for (std::uint32_t epoch=0;epoch<epochs;++epoch) for (const auto& row:rows) {
        const auto predicted=chooseLearnedAction(p,row.features,[](auto){return true;});
        if (!predicted) return {};
        if (*predicted==row.demonstrated) continue;
        auto good=find(row.demonstrated),bad=find(*predicted);
        for (std::size_t i=0;i<row.features.size();++i) {
            const auto delta=rate*row.features[i];
            good->weights[i]=std::clamp(good->weights[i]+delta,-1000000,1000000);
            bad->weights[i]=std::clamp(bad->weights[i]-delta,-1000000,1000000);
        }
    }
    return p;
}

} // namespace aiverse::lib

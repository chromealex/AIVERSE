#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace aiverse::lib {

// Explicitly shared decision memory, not a second perception or inventory owner.
// One revision per accepted mutation; zero is the initial board revision.
struct AiBlackboardValue {
    std::int64_t value{};
    std::uint64_t expiresAt{}; // zero = permanent; exclusive expiry
};
struct AiBlackboard {
    std::uint64_t revision{};
    std::map<std::uint32_t,AiBlackboardValue> values;
};
inline constexpr std::size_t aiBlackboardCapacity=128;
inline bool validBlackboard(const AiBlackboard& b) {
    return b.values.size()<=aiBlackboardCapacity &&
        (b.values.empty() || (b.revision && b.values.begin()->first!=0));
}
inline std::optional<std::int64_t> readBlackboard(const AiBlackboard& b,
                                                 std::uint32_t key,std::uint64_t now) {
    const auto it=b.values.find(key);
    if (!key || it==b.values.end() ||
        (it->second.expiresAt && now>=it->second.expiresAt)) return {};
    return it->second.value;
}
inline bool writeBlackboard(AiBlackboard& b,std::uint64_t expectedRevision,
                            std::uint32_t key,AiBlackboardValue value,std::uint64_t now) {
    if (!key || !validBlackboard(b) || expectedRevision!=b.revision ||
        b.revision==std::numeric_limits<std::uint64_t>::max() ||
        (value.expiresAt && value.expiresAt<=now) ||
        (b.values.size()==aiBlackboardCapacity && !b.values.contains(key))) return false;
    b.values.insert_or_assign(key,value);
    ++b.revision;
    return true;
}
inline bool eraseBlackboard(AiBlackboard& b,std::uint64_t expectedRevision,std::uint32_t key) {
    if (!key || !validBlackboard(b) || expectedRevision!=b.revision ||
        b.revision==std::numeric_limits<std::uint64_t>::max() || !b.values.erase(key)) return false;
    ++b.revision;
    return true;
}
inline bool expireBlackboard(AiBlackboard& b,std::uint64_t now) {
    if (!validBlackboard(b)) return false;
    const auto expired=[&](const auto& pair) {
        return pair.second.expiresAt && now>=pair.second.expiresAt;
    };
    if (std::none_of(b.values.begin(),b.values.end(),expired)) return true;
    if (b.revision==std::numeric_limits<std::uint64_t>::max()) return false;
    std::erase_if(b.values,expired);
    ++b.revision;
    return true;
}

enum class AiQueryStatus : std::uint8_t { Complete, Invalid, BudgetExceeded };
// Candidates and measurements are owner-produced, visibility-filtered snapshots.
// No new spatial index, LOS or path solver lives here.
struct AiQueryCandidate {
    std::uint64_t id{}, tags{};
    std::int32_t pathCost{}, exposure{}, utility{};
    bool reachable{};
};
struct AiQueryConfig {
    std::uint64_t requiredTags{}, excludedTags{};
    std::int32_t maxPathCost{1000000}, maxExposure{1000000};
    std::int32_t pathWeight{1}, exposureWeight{1}, utilityWeight{1};
};
struct AiRankedCandidate {
    std::uint64_t id{};
    std::int64_t score{};
    bool operator==(const AiRankedCandidate&) const=default;
};
struct AiQueryResult {
    AiQueryStatus status{AiQueryStatus::Invalid};
    std::vector<AiRankedCandidate> ranked;
};
inline AiQueryResult rankEnvironment(std::span<const AiQueryCandidate> candidates,
                                     const AiQueryConfig& c,std::size_t budget,std::size_t top) {
    constexpr std::int32_t limit=1000000;
    const auto bounded=[](std::int32_t v){return v>=0 && v<=limit;};
    if ((c.requiredTags&c.excludedTags) || !bounded(c.maxPathCost) ||
        !bounded(c.maxExposure) || !bounded(c.pathWeight) ||
        !bounded(c.exposureWeight) || !bounded(c.utilityWeight) ||
        !budget || budget>65536 || !top || top>1024) return {};
    if (candidates.size()>budget) return {AiQueryStatus::BudgetExceeded,{}};
    std::vector<AiQueryCandidate> sorted(candidates.begin(),candidates.end());
    std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a.id<b.id;});
    AiQueryResult out{AiQueryStatus::Complete,{}};
    std::uint64_t previous=0;
    for (const auto& v:sorted) {
        if (!v.id || v.id==previous || !bounded(v.pathCost) || !bounded(v.exposure) ||
            v.utility < -limit || v.utility > limit) return {};
        previous=v.id;
        if (!v.reachable || (v.tags&c.requiredTags)!=c.requiredTags ||
            (v.tags&c.excludedTags) || v.pathCost>c.maxPathCost || v.exposure>c.maxExposure)
            continue;
        out.ranked.push_back({v.id,std::int64_t(v.utility)*c.utilityWeight-
            std::int64_t(v.pathCost)*c.pathWeight-std::int64_t(v.exposure)*c.exposureWeight});
    }
    std::sort(out.ranked.begin(),out.ranked.end(),[](auto a,auto b){
        return a.score!=b.score?a.score>b.score:a.id<b.id;
    });
    if (out.ranked.size()>top) out.ranked.resize(top);
    return out;
}

// Influence is a derived snapshot over the owner's arbitrary graph/grid cells.
// A link is a measured distance/cost from a visible source to a cell. Missing
// links contribute zero. Supply zero-cost self links explicitly if needed.
struct AiInfluenceSource {std::uint64_t id{};std::int32_t strength{};std::uint32_t falloff{};};
struct AiInfluenceLink {std::uint64_t source{}, cell{};std::uint32_t cost{};};
struct AiInfluenceResult {
    AiQueryStatus status{AiQueryStatus::Invalid};
    std::map<std::uint64_t,std::int64_t> values;
};
inline AiInfluenceResult buildInfluence(std::span<const AiInfluenceSource> sources,
                                       std::span<const AiInfluenceLink> links,std::size_t budget) {
    if (!budget || budget>65536 || sources.size()>4096) return {};
    if (links.size()>budget) return {AiQueryStatus::BudgetExceeded,{}};
    std::map<std::uint64_t,AiInfluenceSource> byId;
    for (const auto& s:sources)
        if (!s.id || s.strength < -1000000 || s.strength > 1000000 ||
            s.falloff>1000000 || !byId.emplace(s.id,s).second) return {};
    std::vector<AiInfluenceLink> sorted(links.begin(),links.end());
    std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){
        return a.source!=b.source?a.source<b.source:a.cell<b.cell;
    });
    AiInfluenceResult out{AiQueryStatus::Complete,{}};
    std::uint64_t previousSource=0,previousCell=0;
    for (const auto& l:sorted) {
        const auto found=byId.find(l.source);
        if (!l.cell || found==byId.end() ||
            (l.source==previousSource && l.cell==previousCell)) return {};
        previousSource=l.source;previousCell=l.cell;
        const auto& s=found->second;
        const auto magnitude=std::int64_t(s.strength<0?-s.strength:s.strength);
        const auto remaining=std::max<std::int64_t>(0,magnitude-std::int64_t(l.cost)*s.falloff);
        out.values[l.cell]+=s.strength<0?-remaining:remaining;
    }
    return out;
}

} // namespace aiverse::lib

#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace aiverse::lib {

// Personal episodic history, not current perception, shared knowledge or relationship state.
// An authorized observation/receipt owner supplies monotonically ordered event IDs per observer.
// Subject/source are stable historical IDs, never live Entity handles or authority to act.
inline constexpr std::size_t aiEpisodeLimit=64;
enum class AiEpisodeOrigin : std::uint8_t { Experienced, Witnessed, Reported };
struct AiEpisode {
    std::uint64_t id{}, subject{}, source{}, occurredAt{}, learnedAt{};
    std::uint32_t topic{};
    std::uint16_t importance{}, confidence{}; // 0..1000
    AiEpisodeOrigin origin{};
    bool operator==(const AiEpisode&) const=default;
};
struct AiMemoryConfig {
    std::uint32_t capacity=32, decayInterval=1000;
    std::uint16_t decayPerInterval=1;
};
struct AiMemory {
    AiMemoryConfig config;
    std::uint64_t revision{}, lastEvent{}, lastTick{};
    std::vector<AiEpisode> episodes; // ascending event ID
};
inline bool validAiEpisode(const AiEpisode& e) {
    return e.id && e.topic && e.occurredAt<=e.learnedAt &&
        e.importance<=1000 && e.confidence>0 && e.confidence<=1000 &&
        static_cast<unsigned>(e.origin)<=static_cast<unsigned>(AiEpisodeOrigin::Reported) &&
        (e.origin!=AiEpisodeOrigin::Reported || e.source!=0);
}
inline bool validAiMemory(const AiMemory& m) {
    const auto& c=m.config;
    if (!c.capacity || c.capacity>aiEpisodeLimit || !c.decayInterval ||
        c.decayPerInterval>1000 || m.episodes.size()>c.capacity ||
        (!m.revision && (m.lastEvent || m.lastTick || !m.episodes.empty())) ||
        (m.lastEvent && !m.revision)) return false;
    std::uint64_t previous=0;
    for (const auto& e:m.episodes) {
        if (!validAiEpisode(e) || e.id<=previous || e.id>m.lastEvent ||
            e.learnedAt>m.lastTick) return false;
        previous=e.id;
    }
    return true;
}
inline std::uint16_t aiMemoryConfidence(const AiEpisode& e,const AiMemoryConfig& c,std::uint64_t now) {
    if (!c.decayInterval || now<e.learnedAt || !e.confidence) return 0;
    if (!c.decayPerInterval) return e.confidence;
    const auto periods=(now-e.learnedAt)/c.decayInterval;
    if (periods>= (std::uint64_t(e.confidence)+c.decayPerInterval-1)/c.decayPerInterval) return 0;
    return static_cast<std::uint16_t>(e.confidence-periods*c.decayPerInterval);
}
inline std::uint32_t aiMemoryRetention(const AiEpisode& e,const AiMemoryConfig& c,std::uint64_t now) {
    return std::uint32_t(e.importance+1)*aiMemoryConfidence(e,c,now);
}
enum class AiRememberResult { Invalid, Retained, Forgotten };
// A valid consumed event advances the replay watermark even if too weak to retain.
// All mutations are CAS guarded and never read live hidden world state.
inline AiRememberResult rememberAiEpisode(AiMemory& m,std::uint64_t expectedRevision,
                                         AiEpisode e,std::uint64_t now) {
    if (!validAiMemory(m) || expectedRevision!=m.revision ||
        m.revision==std::numeric_limits<std::uint64_t>::max() ||
        now<m.lastTick || e.learnedAt!=now || e.id<=m.lastEvent || !validAiEpisode(e))
        return AiRememberResult::Invalid;
    std::erase_if(m.episodes,[&](const auto& old){return !aiMemoryConfidence(old,m.config,now);});
    if (m.episodes.size()==m.config.capacity) {
        // Lowest retention, then oldest ID, loses; recent ties win.
        const auto weakest=std::min_element(m.episodes.begin(),m.episodes.end(),[&](const auto& a,const auto& b){
            const auto x=aiMemoryRetention(a,m.config,now),y=aiMemoryRetention(b,m.config,now);
            return x!=y?x<y:a.id<b.id;
        });
        if (aiMemoryRetention(e,m.config,now)<aiMemoryRetention(*weakest,m.config,now)) {
            m.lastEvent=e.id;m.lastTick=now;++m.revision;
            return AiRememberResult::Forgotten;
        }
        m.episodes.erase(weakest);
    }
    m.episodes.push_back(e);
    m.lastEvent=e.id;m.lastTick=now;++m.revision;
    return AiRememberResult::Retained;
}
struct AiMemoryRecall {
    AiEpisode episode;
    std::uint16_t effectiveConfidence{};
};
// Zero subject/topic are wildcards. Pure read; no hidden refresh or simulated truth check.
inline std::optional<std::vector<AiMemoryRecall>> recallAiEpisodes(const AiMemory& m,
    std::uint64_t now,std::uint64_t subject,std::uint32_t topic,std::size_t top) {
    if (!validAiMemory(m) || now<m.lastTick || !top || top>aiEpisodeLimit) return {};
    std::vector<AiMemoryRecall> result;
    for (const auto& e:m.episodes) {
        if ((subject && e.subject!=subject) || (topic && e.topic!=topic)) continue;
        const auto confidence=aiMemoryConfidence(e,m.config,now);
        if (confidence) result.push_back({e,confidence});
    }
    std::sort(result.begin(),result.end(),[](const auto& a,const auto& b){
        const auto x=std::uint32_t(a.episode.importance+1)*a.effectiveConfidence;
        const auto y=std::uint32_t(b.episode.importance+1)*b.effectiveConfidence;
        return x!=y?x>y:a.episode.id>b.episode.id;
    });
    if (result.size()>top) result.resize(top);
    return result;
}
} // namespace aiverse::lib

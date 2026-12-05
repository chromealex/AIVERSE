#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>

namespace aiverse::lib {

// One admission per channel on each scheduled actor. Blackboard expiry and
// SOCIETY propagation are mandatory lifecycle stages, not decision channels.
enum class AiChannel : std::uint8_t { Planning, Environment, Influence, Director, Learned, Social, Negotiation, Motivation, Group, Prediction, Dialogue, Story, Intelligence, Organization, Culture, Counterfactual, Creativity, LlmBridge, Evolution, Count };
inline constexpr std::size_t aiChannelCount=static_cast<std::size_t>(AiChannel::Count);
inline constexpr std::size_t aiLegacyChannelCount=7;
inline constexpr std::uint32_t aiLegacyChannels=(std::uint32_t{1}<<aiLegacyChannelCount)-1;
inline constexpr std::uint32_t aiAllChannels=(std::uint32_t{1}<<aiChannelCount)-1;
inline constexpr std::uint32_t aiChannelBit(AiChannel channel) {
    const auto i=static_cast<std::uint8_t>(channel);
    return i<aiChannelCount?std::uint32_t{1}<<i:0;
}
inline constexpr bool aiExecutableChannel(AiChannel channel) {
    return aiChannelBit(channel) && channel!=AiChannel::Environment && channel!=AiChannel::Influence &&
        channel!=AiChannel::Motivation && channel!=AiChannel::Group && channel!=AiChannel::Prediction && channel!=AiChannel::Intelligence && channel!=AiChannel::Culture && channel!=AiChannel::Counterfactual && channel!=AiChannel::Creativity && channel!=AiChannel::LlmBridge && channel!=AiChannel::Evolution;
}
struct AiSharedBudgetConfig {
    std::uint32_t tickCredits{65536},desiredPeriod{1};
    std::array<std::uint32_t,aiChannelCount> caps{4096,256,4352,1,32,128,256,0,0,0,0,0,0,0,0,0,0,0,0};
    bool operator==(const AiSharedBudgetConfig&) const=default;
};
// Uniform worst-case reservation: independent of which channels an actor
// currently uses. This preserves fair turns under membership churn.
inline std::optional<std::uint32_t> aiVisitCredits(const AiSharedBudgetConfig& c) {
    if (!c.tickCredits || !c.desiredPeriod || c.desiredPeriod>65536) return {};
    std::uint64_t total=0;
    for (auto cap:c.caps) {
        if (cap>131072) return {};
        total+=cap;
    }
    if (!total || total>c.tickCredits) return {};
    return static_cast<std::uint32_t>(total);
}
struct AiChannelGrant {
    std::uint64_t entity{};
    std::uint32_t allowed{},used{};
};
inline bool validAiGrant(const AiChannelGrant& g) {
    return g.allowed && !(g.allowed&~aiAllChannels) && !(g.used&~g.allowed);
}
inline bool consumeAiGrant(AiChannelGrant& grant,const AiSharedBudgetConfig& c,
                           AiChannel channel,std::uint32_t credits) {
    const auto bit=aiChannelBit(channel);
    if (!aiVisitCredits(c) || !validAiGrant(grant) || !bit || !credits || !(grant.allowed&bit) ||
        (grant.used&bit) || credits>c.caps[static_cast<std::size_t>(channel)])
        return false;
    grant.used|=bit;
    return true;
}

// The same action gate handles proposals of any channel without narrowing
// stable 64-bit offer/action IDs. One attempted commit per actor/revision/tick.
struct AiActionRevision {std::uint32_t tick{};std::uint64_t revision{};};
struct AiDispatchStamp {std::uint32_t tick{};std::uint64_t revision{};bool consumed{};};
struct AiChannelProposal {
    AiChannel channel{AiChannel::Planning};
    std::uint64_t action{};
    AiActionRevision observed{};
};
enum class AiChannelAdmission : std::uint8_t { Accepted, Stale, Duplicate, Refused };
template<class Commit>
AiChannelAdmission admitAiChannelProposal(AiDispatchStamp& stamp,
    const AiChannelProposal& p,AiActionRevision current,Commit commit) {
    if (!aiExecutableChannel(p.channel) || !p.action || p.observed.tick!=current.tick ||
        p.observed.revision!=current.revision) return AiChannelAdmission::Stale;
    if (stamp.consumed && (current.tick<=stamp.tick || current.revision<=stamp.revision))
        return AiChannelAdmission::Duplicate;
    stamp={current.tick,current.revision,true};
    return commit(p.channel,p.action)?AiChannelAdmission::Accepted:AiChannelAdmission::Refused;
}

} // namespace aiverse::lib

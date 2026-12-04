#pragma once
#include <aiverselib/BehaviorMemory.h>
#include <array>
#include <span>
#include <utility>

namespace aiverse::lib {

// Fictional game reports about an authored binary proposition. Root is the
// original evidence identity assigned by the trusted game owner, not a relay.
// A forwarded report never creates another independent source of evidence.
inline constexpr std::size_t aiIntelLimit=64;
enum class AiIntelPolarity:std::uint8_t {Supports,Contradicts};
struct AiIntelEvidence {
    std::uint64_t receipt{},claim{},root{},source{};
    std::uint32_t observedTick{},receivedTick{};
    std::uint16_t confidence{},credibility{}; // owner-authorized 0..1000
    std::uint8_t topic{}; // existing SOCIETY bit index
    AiIntelPolarity polarity{};
};
struct AiIntelConfig {
    std::uint16_t capacity{32},decayPerInterval{25},unknownWeight{1000};
    std::uint32_t decayInterval{60};
};
struct AiIntelState {
    AiIntelConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t lastTick{};
    std::vector<AiIntelEvidence> evidence; // sorted (claim,root)
};
inline auto aiIntelKey(const AiIntelEvidence& e){return std::pair{e.claim,e.root};}
inline bool validAiIntelEvidence(const AiIntelEvidence& e){
    return e.receipt&&e.claim&&e.root&&e.source&&e.observedTick<=e.receivedTick&&
        e.confidence&&e.confidence<=1000&&e.credibility<=1000&&e.topic<64&&
        static_cast<unsigned>(e.polarity)<=1;
}
inline bool validAiIntel(const AiIntelState& s){
    const auto& c=s.config;
    if(!c.capacity||c.capacity>aiIntelLimit||!c.decayInterval||c.decayPerInterval>1000||
        !c.unknownWeight||c.unknownWeight>1000||s.evidence.size()>c.capacity||
        (!s.revision&&(s.lastReceipt||s.lastTick||!s.evidence.empty())))return false;
    for(std::size_t i=0;i<s.evidence.size();++i){
        const auto& e=s.evidence[i];
        if(!validAiIntelEvidence(e)||e.receipt>s.lastReceipt||e.receivedTick>s.lastTick||
            (i&&aiIntelKey(s.evidence[i-1])>=aiIntelKey(e)))return false;
        if(i&&s.evidence[i-1].claim==e.claim&&s.evidence[i-1].topic!=e.topic)return false;
    }
    return true;
}
inline std::uint16_t aiIntelWeight(const AiIntelEvidence& e,const AiIntelConfig& c,std::uint32_t now){
    if(now<e.observedTick||!c.decayInterval)return 0;
    const auto age=(now-e.observedTick)/c.decayInterval;
    const auto loss=std::uint64_t(age)*c.decayPerInterval;
    if(loss>=e.confidence)return 0;
    return static_cast<std::uint16_t>((e.confidence-loss)*e.credibility/1000);
}
enum class AiIntelIntake:std::uint8_t {Invalid,Stored,DuplicateRoot,Forgotten};
// Root identity and polarity are assigned by the authoritative report owner.
// Repeated relays cannot refresh evidence age or flip its sign. The receipt
// watermark advances on a valid duplicate or capacity rejection.
inline AiIntelIntake recordAiIntel(AiIntelState& s,std::uint64_t revision,AiIntelEvidence e,std::uint32_t now){
    if(!validAiIntel(s)||revision!=s.revision||s.revision==UINT64_MAX||now<s.lastTick||
        !validAiIntelEvidence(e)||e.receipt<=s.lastReceipt||e.receivedTick!=now)return AiIntelIntake::Invalid;
    for(const auto& old:s.evidence)if(old.claim==e.claim&&old.topic!=e.topic)return AiIntelIntake::Invalid;
    const auto key=aiIntelKey(e);
    const auto locate=[&]{return std::lower_bound(s.evidence.begin(),s.evidence.end(),key,
        [](const auto& a,const auto& k){return aiIntelKey(a)<k;});};
    auto it=locate();
    if(it!=s.evidence.end()&&aiIntelKey(*it)==key){
        if(it->polarity!=e.polarity||it->observedTick!=e.observedTick)return AiIntelIntake::Invalid;
        s.lastReceipt=e.receipt;s.lastTick=now;++s.revision;return AiIntelIntake::DuplicateRoot;
    }
    const auto weight=aiIntelWeight(e,s.config,now);
    if(!weight){s.lastReceipt=e.receipt;s.lastTick=now;++s.revision;return AiIntelIntake::Forgotten;}
    if(s.evidence.size()==s.config.capacity){
        const auto weak=std::min_element(s.evidence.begin(),s.evidence.end(),[&](const auto& a,const auto& b){
            const auto x=aiIntelWeight(a,s.config,now),y=aiIntelWeight(b,s.config,now);
            return x!=y?x<y:a.receipt<b.receipt;
        });
        if(weight<aiIntelWeight(*weak,s.config,now)){
            s.lastReceipt=e.receipt;s.lastTick=now;++s.revision;return AiIntelIntake::Forgotten;
        }
        s.evidence.erase(weak);it=locate();
    }
    s.evidence.insert(it,e);s.lastReceipt=e.receipt;s.lastTick=now;++s.revision;return AiIntelIntake::Stored;
}
enum class AiIntelStatus:std::uint8_t {Invalid,Unknown,Supported,Contradicted,Disputed};
struct AiIntelAssessment {
    AiIntelStatus status{AiIntelStatus::Invalid};
    std::uint16_t supports{},contradicts{},unknown{1000},independentRoots{};
    std::uint32_t work{};
};
// Estimates beliefs, not truth. No live-world query, access grant, or
// automatic conversion of uncertain evidence to SOCIETY knowledge.
inline AiIntelAssessment assessAiIntel(const AiIntelState& s,std::uint64_t claim,std::uint8_t topic,
    std::uint64_t authorizedTopics,std::uint32_t now,std::uint16_t threshold=600){
    if(!validAiIntel(s)||!claim||topic>=64||!(authorizedTopics&(std::uint64_t{1}<<topic))||
        now<s.lastTick||threshold<501||threshold>1000)return {};
    std::uint64_t yes=0,no=0;
    AiIntelAssessment out;out.work=static_cast<std::uint32_t>(s.evidence.size()+1);
    for(const auto& e:s.evidence){
        if(e.claim!=claim||e.topic!=topic)continue;
        const auto w=aiIntelWeight(e,s.config,now);if(!w)continue;
        ++out.independentRoots;
        if(e.polarity==AiIntelPolarity::Supports)yes+=w;else no+=w;
    }
    const auto total=yes+no+s.config.unknownWeight;
    out.supports=static_cast<std::uint16_t>(yes*1000/total);
    out.contradicts=static_cast<std::uint16_t>(no*1000/total);
    out.unknown=static_cast<std::uint16_t>(1000-out.supports-out.contradicts);
    out.status=out.supports>=threshold?AiIntelStatus::Supported:
        out.contradicts>=threshold?AiIntelStatus::Contradicted:
        yes&&no?AiIntelStatus::Disputed:AiIntelStatus::Unknown;
    return out;
}
// Request further verification through an existing authorized perception
// action owner; no claim is automatically accepted as objective truth.
inline bool aiIntelNeedsVerification(const AiIntelAssessment& a){
    return a.status==AiIntelStatus::Unknown||a.status==AiIntelStatus::Disputed;
}
} // namespace aiverse::lib

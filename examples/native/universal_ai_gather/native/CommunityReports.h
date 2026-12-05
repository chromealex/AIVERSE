#pragma once
#include "Community.h"

namespace ai_gather_demo {
// The fixed three-member demonstration has one historical root stream per
// authored worker. Watermarks survive evidence eviction, save and rollback.
// They are not another evidence store and never reset on loss of contact.
struct CommunityReportCursor {
    std::array<std::uint64_t,3> roots{};
};
inline void io(Archive& ar,CommunityReportCursor& c){
    for(std::size_t i=0;i<c.roots.size();++i){
        ar(c.roots[i]);
        if(c.roots[i]&&(c.roots[i]<256||c.roots[i]%256!=i||
           c.roots[i]/256>std::uint64_t(UINT32_MAX)+1))ar.fail();
    }
}
template<class Agents>
void setupCommunityReports(Simulation& sim,const Agents& agents){
    sim.registerPersistentComponent<CommunityReportCursor>("demo.ai.community.report-cursor",1);
    for(const auto& a:agents)sim.world().template add<CommunityReportCursor>(a.actor);
    sim.addPersistentLoadValidator("demo.ai.community.reports",[agents](const World& w,std::string& reason){
        for(std::size_t i=0;i<agents.size();++i){
            if(!w.alive(agents[i].actor))continue;
            const auto* c=w.tryGetConst<CommunityReportCursor>(agents[i].actor);
            const auto* intel=w.tryGetConst<AiIntelligenceComponent>(agents[i].actor);
            if(!c||!intel||!validAiIntelligence(*intel)||c->roots[i]){
                reason="Community report cursor missing or invalid";return false;
            }
            for(const auto& e:intel->state.evidence){
                const auto source=std::find_if(agents.begin(),agents.end(),[&](const auto& a){
                    return a.actor.packed()==e.source;
                });
                if(source==agents.end()||e.root!=(std::uint64_t(e.observedTick)+1)*256+
                    static_cast<std::size_t>(source-agents.begin())||
                    e.claim<1||e.claim>16||e.topic!=e.claim-1||e.polarity!=AiIntelPolarity::Supports||
                    (source!=agents.begin()+static_cast<std::ptrdiff_t>(i)&&
                     e.root>c->roots[static_cast<std::size_t>(source-agents.begin())])){
                    reason="Community report provenance invalid";return false;
                }
            }
        }
        return true;
    });
}
// Owner-side communication intake after SOCIETY's fresh knowledge barrier.
// The snapshot prevents newly received reports from crossing a second contact
// in the same tick. The original source, root and observed tick never change.
// Receipt is recipient-local; credibility only decreases along a path.
template<class Agents>
void relayCommunityReports(g::GameCore& game,Simulation& sim,Entity base,const Agents& agents){
    if(agents.size()!=3)return;
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    if(read.countExisting<society::Contact>()>society::kMaxContacts)
        throw std::runtime_error("Community contact budget exceeded");
    struct Snapshot {
        bool eligible{};
        society::Person person;
        society::DisclosureScope scope;
        std::vector<AiIntelEvidence> evidence;
    };
    std::array<Snapshot,3> people{};
    for(std::size_t i=0;i<3;++i){
        const auto actor=agents[i].actor;
        const auto* p=read.tryGetConst<society::Person>(actor);
        const auto* scope=read.tryGetConst<society::DisclosureScope>(actor);
        const auto* intel=read.tryGetConst<AiIntelligenceComponent>(actor);
        if(!communityWorker(game,sim,base,actor)||!p||!p->enabled||!society::valid(*p)||
           p->sampledTick!=tick||!scope||!intel||!validAiIntelligence(*intel))continue;
        people[i]={true,*p,*scope,intel->state.evidence};
    }
    std::array<std::array<std::uint16_t,3>,3> trust{};
    read.eachExistingConst<society::Contact>([&](Entity e,const auto& c){
        if(!read.alive(e)||!c.enabled||!society::valid(c))return;
        for(std::size_t i=0;i<3;++i)for(std::size_t j=0;j<3;++j)
            if(i!=j&&c.source==agents[i].actor&&c.target==agents[j].actor)
                trust[i][j]=std::max(trust[i][j],c.trust);
    });
    for(std::size_t j=0;j<3;++j){
        if(!people[j].eligible)continue;
        const auto actor=agents[j].actor;
        const auto* cursor=read.tryGetConst<CommunityReportCursor>(actor);
        if(!cursor)throw std::runtime_error("Community report cursor missing");
        auto next=*cursor;
        struct Candidate {AiIntelEvidence evidence;std::size_t origin{},sender{};};
        std::vector<Candidate> candidates;
        for(std::size_t i=0;i<3;++i){
            if(i==j||!people[i].eligible||!trust[i][j]||
               std::uint32_t(trust[i][j])*people[i].person.credibility<people[j].person.acceptance)continue;
            const auto allowed=people[i].person.knowledge&people[j].person.knowledge&
                people[i].scope.shareTopics&people[j].scope.receiveTopics;
            for(auto e:people[i].evidence){
                if(!validAiIntelEvidence(e)||e.receivedTick>tick||!(allowed&(std::uint64_t{1}<<e.topic)))continue;
                const auto source=std::find_if(agents.begin(),agents.end(),[&](const auto& a){
                    return a.actor.packed()==e.source;
                });
                if(source==agents.end())continue;
                const auto origin=static_cast<std::size_t>(source-agents.begin());
                if(origin==j||e.root<=next.roots[origin]||
                   e.root!=(std::uint64_t(e.observedTick)+1)*256+origin||
                   e.claim<1||e.claim>16||e.topic!=e.claim-1||e.polarity!=AiIntelPolarity::Supports)continue;
                e.credibility=static_cast<std::uint16_t>(std::uint32_t(std::min(e.credibility,people[i].person.credibility))*
                    trust[i][j]/1000);
                if(e.credibility)candidates.push_back({e,origin,i});
            }
        }
        // Oldest root first, strongest available path for a duplicate root.
        // Stable sender ordinal breaks ties; a later path cannot refresh it.
        std::sort(candidates.begin(),candidates.end(),[](const auto& a,const auto& b){
            if(a.evidence.root!=b.evidence.root)return a.evidence.root<b.evidence.root;
            if(a.evidence.credibility!=b.evidence.credibility)return a.evidence.credibility>b.evidence.credibility;
            return a.sender<b.sender;
        });
        if(candidates.size()>2*aiIntelLimit)throw std::runtime_error("Community report budget exceeded");
        std::uint64_t ordinal=16; // firsthand receipts occupy ordinals 0..2
        for(const auto& c:candidates){
            auto e=c.evidence;
            if(e.root<=next.roots[c.origin])continue;
            const auto* intel=read.tryGetConst<AiIntelligenceComponent>(actor);
            if(!intel)throw std::runtime_error("Community intelligence missing");
            e.receipt=(std::uint64_t(tick)+1)*256+ordinal++;
            e.receivedTick=tick;
            const auto status=recordAiIntelligence(sim,actor,intel->state.revision,e,
                [&](const World& snapshot,Entity observer,const AiIntelEvidence& report){
                    const auto* src=snapshot.tryGetConst<society::DisclosureScope>(agents[c.sender].actor);
                    const auto* dst=snapshot.tryGetConst<society::DisclosureScope>(observer);
                    const auto bit=std::uint64_t{1}<<report.topic;
                    return observer==actor&&src&&dst&&(src->shareTopics&dst->receiveTopics&bit)&&
                        communityWorker(game,sim,base,observer)&&
                        communityWorker(game,sim,base,agents[c.sender].actor)&&
                        report.root==c.evidence.root&&report.source==c.evidence.source&&
                        report.observedTick==c.evidence.observedTick&&report.credibility==c.evidence.credibility;
                });
            if(status==AiIntelIntake::Invalid)throw std::runtime_error("Community relay receipt rejected");
            // Even forgotten/rejected-by-capacity evidence is not reinjected.
            next.roots[c.origin]=e.root;
        }
        auto* out=w.tryGet<CommunityReportCursor>(actor);
        if(out)*out=next;
    }
}
// Existing owner-side slot utility: bounded historical belief bonus, not
// current perception, stock, reachability, reservation or task authority.
// Slot observation precedes this tick's SOCIETY step; require the immediately
// previous sample and current receive scope. At most 64 retained roots/slot.
inline std::int32_t communityReportUtility(const World& w,Entity actor,std::int64_t key,std::uint32_t tick){
    if(!tick||key<=0||key>16)return 0;
    const auto* person=w.tryGetConst<society::Person>(actor);
    const auto* scope=w.tryGetConst<society::DisclosureScope>(actor);
    const auto* intel=w.tryGetConst<AiIntelligenceComponent>(actor);
    if(!person||!person->enabled||!society::valid(*person)||person->sampledTick!=tick-1||!scope||
       !intel||!validAiIntelligence(*intel))return 0;
    const auto topic=static_cast<std::uint8_t>(key-1);
    const auto allowed=person->knowledge&scope->receiveTopics;
    const auto belief=assessAiIntel(intel->state,static_cast<std::uint64_t>(key),topic,allowed,tick,600);
    return belief.status==AiIntelStatus::Supported?
        static_cast<std::int32_t>((belief.supports-600)*20/400):0;
}
} // namespace ai_gather_demo

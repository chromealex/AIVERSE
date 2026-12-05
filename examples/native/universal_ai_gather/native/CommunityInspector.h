#pragma once
// Local developer inspection of actual native ECS components. No new state,
// no provider calls, no world mutation, no network/remote player visibility.
#include "CommunityLlmStrategy.h"
#include "CommunityReports.h"

namespace ai_gather_demo {
namespace community_inspect {
inline Json num(std::int64_t n){return Json::number(n);}
inline Json flag(bool v){return Json::fromBool(v);}
inline Json exact(std::uint64_t v){return Json::string(std::to_string(v));}
inline Json ref(const World& w,Entity e){
    // Historical packed IDs are not necessarily live; never link dead handles.
    if(!w.alive(e))return Json::string(std::to_string(e.packed()));
    // Existing WorldInspect convention: runtime reference = packed + 1.
    Json v=Json::object();v.set("$entityRef",exact(e.packed()+1));return v;
}
inline void publish(Json& components,Json& schemas,const char* id,const char* title,Json value){
    auto fields=Json::object();
    for(const auto& [key,v]:value.members()){
        (void)v;auto f=Json::object();f.set("title",Json::string(key));f.set("editable",flag(false));
        fields.set(key,std::move(f));
    }
    auto schema=Json::object();schema.set("title",Json::string(title));schema.set("fields",std::move(fields));
    components.set(id,std::move(value));schemas.set(id,std::move(schema));
}
inline Json topics(std::uint64_t mask){
    auto rows=Json::array();
    for(std::uint32_t i=0;i<64;++i)if(mask&(std::uint64_t{1}<<i))rows.push(num(i+1));
    return rows;
}
inline void append(const World& w,Entity e,Json& components,Json& schemas){
    if(!w.alive(e))return;
    if(const auto* p=w.tryGetConst<GatherProgress>(e)){
        auto v=Json::object();
        v.set("accepted",num(p->accepted));v.set("delivered",num(p->delivered));
        v.set("inFlight",flag(p->inFlight));v.set("revision",exact(p->revision));
        v.set("retryAt",num(p->retryAt));
        if(p->candidateTick!=UINT32_MAX)v.set("candidateTick",num(p->candidateTick));
        if(p->object.valid()){v.set("node",num(p->key));v.set("target",ref(w,p->object));}
        if(const auto* b=w.tryGetConst<AiBlackboardRefComponent>(e);b&&aiGroupMember(w,b->board,e))
            v.set("depot",ref(w,b->board));
        if(const auto* scope=w.resourceConst<AiInteractionLeaseScope>();scope&&validAiInteractionScope(*scope)){
            auto leases=Json::array();
            for(const auto& l:scope->leases)if(l.ref.actor==e){
                auto row=Json::object();row.set("ticket",Json::string(std::to_string(l.ref.ticket)));
                row.set("node",num(l.ref.capacityKey));row.set("expiresAt",num(l.expiresAt));leases.push(std::move(row));
            }
            v.set("leases",std::move(leases));
        }
        publish(components,schemas,"GatherProgress","Gather progress (owner state)",std::move(v));
    }
    if(const auto* person=w.tryGetConst<society::Person>(e)){
        auto v=Json::object();v.set("enabled",flag(person->enabled));v.set("valid",flag(society::valid(*person)));
        v.set("credibility",num(person->credibility));v.set("acceptance",num(person->acceptance));
        if(person->sampledTick!=UINT32_MAX)v.set("sampledTick",num(person->sampledTick));
        v.set("knownTopics",topics(person->knowledge));
        if(const auto* s=w.tryGetConst<society::DisclosureScope>(e)){
            v.set("shareTopics",topics(s->shareTopics));v.set("receiveTopics",topics(s->receiveTopics));
        }
        auto contacts=Json::array();
        if(w.countExisting<society::Contact>()<=society::kMaxContacts){
            std::vector<std::pair<Entity,society::Contact>> rows;
            w.eachExistingConst<society::Contact>([&](Entity id,const auto& c){
                if(w.alive(id)&&(c.source==e||c.target==e))rows.push_back({id,c});
            });
            std::sort(rows.begin(),rows.end(),[](const auto& a,const auto& b){return a.first.packed()<b.first.packed();});
            v.set("contactCount",num(rows.size()));
            for(std::size_t i=0;i<std::min<std::size_t>(rows.size(),64);++i){
                const auto& c=rows[i].second;auto row=Json::object();
                row.set("source",ref(w,c.source));row.set("target",ref(w,c.target));
                row.set("outgoing",flag(c.source==e));row.set("trust",num(c.trust));
                row.set("enabled",flag(c.enabled));row.set("valid",flag(society::valid(c)));
                row.set("endpointsAlive",flag(w.alive(c.source)&&w.alive(c.target)));
                contacts.push(std::move(row));
            }
        }else v.set("contactsUnavailable",flag(true));
        v.set("contacts",std::move(contacts));
        publish(components,schemas,"CommunitySociety","SOCIETY knowledge and contacts",std::move(v));
    }
    if(const auto* c=w.tryGetConst<AiIntelligenceComponent>(e)){
        auto v=Json::object();v.set("valid",flag(validAiIntelligence(*c)));
        auto rows=Json::array();
        if(validAiIntelligence(*c))for(const auto& x:c->state.evidence){
            auto row=Json::object();row.set("root",exact(x.root));row.set("receipt",exact(x.receipt));
            row.set("sourceHistorical",exact(x.source));row.set("claim",exact(x.claim));
            row.set("observedTick",num(x.observedTick));row.set("receivedTick",num(x.receivedTick));
            row.set("confidence",num(x.confidence));row.set("credibility",num(x.credibility));
            row.set("firsthand",flag(x.source==e.packed()));row.set("polarity",num(static_cast<unsigned>(x.polarity)));
            rows.push(std::move(row));
        }
        v.set("evidence",std::move(rows));
        publish(components,schemas,"CommunityEvidence","Intelligence evidence provenance",std::move(v));
    }
    if(const auto* c=w.tryGetConst<AiCreativityComponent>(e)){
        auto v=Json::object();v.set("valid",flag(validAiCreativityComponent(*c)));
        auto rows=Json::array();
        if(validAiCreativityComponent(*c))for(const auto& h:c->history.rows){
            auto row=Json::object();row.set("receipt",exact(h.lastReceipt));row.set("visits",num(h.visits));
            auto actions=Json::array();for(auto a:h.actions)actions.push(num(a));
            row.set("actions",std::move(actions));rows.push(std::move(row));
        }
        v.set("completedSequences",std::move(rows));
        if(const auto* t=w.tryGetConst<CommunityCreativeTrip>(e);t&&validCommunityCreativeTrip(*t)&&t->active){
            v.set("acceptedAction",num(t->action));v.set("acceptedTick",num(t->acceptedTick));
            v.set("acceptedTarget",ref(w,t->target));
        }
        publish(components,schemas,"CommunityCreativeHistory","Confirmed creative sequence history",std::move(v));
    }
    if(const auto* c=w.tryGetConst<CommunityLlmStrategy>(e)){
        auto v=Json::object();v.set("valid",flag(validCommunityLlmStrategy(*c)));
        v.set("lastTrip",num(c->lastTrip));v.set("cached",flag(c->choice!=0));
        if(c->choice){v.set("preferredNode",num(c->choice));v.set("expiresTick",num(c->expires));}
        publish(components,schemas,"CommunityLlmStrategy","Cached strategy advice (not an order)",std::move(v));
    }
    if(const auto* c=w.tryGetConst<CommunityStory>(e)){
        auto v=Json::object();v.set("valid",flag(m::valid(c->quests)&&m::valid(c->narrative)));
        auto quests=Json::array(),journal=Json::array(),lines=Json::array();
        auto members=Json::array();
        if(w.countExisting<AiBlackboardRefComponent>()<=4096){
            std::vector<Entity> ids;
            w.eachExistingConst<AiBlackboardRefComponent>([&](Entity actor,const auto& r){
                if(r.board==e&&aiGroupMember(w,e,actor)&&w.tryGetConst<GatherProgress>(actor))ids.push_back(actor);
            });
            std::sort(ids.begin(),ids.end(),[](Entity a,Entity b){return a.packed()<b.packed();});
            v.set("memberCount",num(ids.size()));
            for(std::size_t i=0;i<std::min<std::size_t>(ids.size(),16);++i){
                const auto actor=ids[i];const auto* p=w.tryGetConst<GatherProgress>(actor);
                auto row=Json::object();row.set("actor",ref(w,actor));row.set("accepted",num(p->accepted));
                row.set("delivered",num(p->delivered));row.set("inFlight",flag(p->inFlight));
                members.push(std::move(row));
            }
        }else v.set("membersUnavailable",flag(true));
        v.set("members",std::move(members));
        if(m::valid(c->quests)&&m::valid(c->narrative)){
            const auto defs=communityQuestDefs();const auto narrative=communityNarrativeWorld();
            for(const auto& [id,p]:c->quests.quests){
                const auto d=defs.find(id);if(d==defs.end())continue;
                auto row=Json::object();row.set("id",num(id));row.set("status",num(static_cast<unsigned>(p.status)));
                row.set("stage",num(p.stage));row.set("stageStart",num(p.stageStart));
                auto objectives=Json::array();
                if(const auto* stage=m::findStage(d->second,p.stage))for(const auto& o:stage->objectives){
                    auto objective=Json::object();objective.set("id",num(o.id));objective.set("target",num(o.target));
                    const auto it=p.counters.find(o.id);objective.set("count",num(it==p.counters.end()?0:it->second));
                    objectives.push(std::move(objective));
                }
                row.set("objectives",std::move(objectives));quests.push(std::move(row));
            }
            v.set("journalCount",num(c->quests.journal.size()));
            const auto first=c->quests.journal.size()>64?c->quests.journal.size()-64:0;
            for(std::size_t i=first;i<c->quests.journal.size();++i){
                const auto& j=c->quests.journal[i];auto row=Json::object();
                row.set("tick",num(j.tick));row.set("quest",num(j.quest));row.set("stage",num(j.stage));
                row.set("kind",num(static_cast<unsigned>(j.kind)));row.set("objective",num(j.objective));
                row.set("value",num(j.value));journal.push(std::move(row));
            }
            v.set("inScene",flag(c->narrative.inScene));v.set("scene",num(c->narrative.scene));
            v.set("node",num(c->narrative.node));v.set("scenesStarted",num(c->narrative.scenesStarted));
            v.set("lastCommand",exact(c->narrative.lastCommand));v.set("lastTick",num(c->narrative.lastTick));
            v.set("lineCount",num(c->narrative.backlog.size()));
            const auto start=c->narrative.backlog.size()>64?c->narrative.backlog.size()-64:0;
            for(std::size_t i=start;i<c->narrative.backlog.size();++i){
                const auto& b=c->narrative.backlog[i];auto row=Json::object();
                row.set("tick",num(b.tick));row.set("speaker",num(b.speaker));row.set("scene",num(b.scene));
                row.set("node",num(b.node));row.set("choice",num(b.choice));
                const auto n=narrative.nodes.find(b.node);
                if(n!=narrative.nodes.end()){
                    row.set("lineKey",Json::string(n->second.textKey));
                    for(const auto& opt:n->second.choices)if(opt.id==b.choice)row.set("choiceKey",Json::string(opt.textKey));
                }
                lines.push(std::move(row));
            }
            // Choice ticks come from the canonical taken map, not the earlier
            // line entry tick. Historical scene/character IDs are authored.
            auto taken=Json::array();
            v.set("takenCount",num(c->narrative.taken.size()));
            for(const auto& [key,tick]:c->narrative.taken){
                if(taken.size()>=64)break;
                auto row=Json::object();row.set("node",num(key.first));row.set("choice",num(key.second));
                row.set("tick",num(tick));taken.push(std::move(row));
            }
            v.set("taken",std::move(taken));
        }
        v.set("quests",std::move(quests));v.set("journal",std::move(journal));v.set("lines",std::move(lines));
        publish(components,schemas,"CommunityStory","Committed quest and narrative state",std::move(v));
    }
}
} // namespace community_inspect
} // namespace ai_gather_demo

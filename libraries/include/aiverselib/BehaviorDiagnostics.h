#pragma once
#include <aiverselib/BehaviorDecisionEcs.h>
#include <aiverselib/BehaviorBlackboardEcs.h>
#include <aiverselib/BehaviorCaptureEcs.h>
#include <aiverselib/BehaviorInteractionEcs.h>
#include <aiverselib/BehaviorModelBinding.h>
#include <aiverselib/BehaviorLivingWorldEcs.h>
#include <aiverselib/BehaviorPredictionEcs.h>
#include <aiverselib/BehaviorDialogueEcs.h>
#include <aiverselib/BehaviorEmergentStoryEcs.h>
#include <aiverselib/BehaviorIntelligenceEcs.h>
#include <aiverselib/BehaviorOrganizationEcs.h>
#include <aiverselib/BehaviorCultureEcs.h>
#include <aiverselib/BehaviorCounterfactualEcs.h>
#include <aiverselib/BehaviorCreativityEcs.h>
#include <aiverselib/BehaviorLlmBridgeEcs.h>
#include <aiverselib/BehaviorEvolutionEcs.h>
#include "engine/data/Json.h"

namespace aiverse::lib {

// Detached, read-only projection of existing owner state. At a completed-step
// barrier Simulation::tick() is the next tick, not the last evaluated tick.
// Never evaluate a planner or allocate ECS state for inspection.
inline Json inspectAiRuntime(const Simulation& sim,Entity e) {
    const World& w=sim.world();
    if (!w.alive(e)) throw std::invalid_argument("AI entity no longer exists");
    const auto number=[](auto value){return Json::number(static_cast<std::int64_t>(value));};
    const auto exact=[](auto value){return Json::string(std::to_string(value));};
    const auto flag=[](bool value){return Json::fromBool(value);};
    Json out=Json::object();
    const auto tick=sim.tick();
    out.set("nextTick",number(tick));
    if (tick) out.set("completedTick",number(tick-1));
    bool present=false;
    const auto stamp=[&](Json& row,std::uint32_t at) {
        row.set("tick",number(at));
        row.set("lastCompletedTick",flag(tick && at==tick-1));
    };
    const auto* participant=w.tryGetConst<AiBudgetParticipant>(e);
    const auto* shared=w.resourceConst<AiSharedBudget>();
    if (participant) {
        present=true;
        Json row=Json::object();
        row.set("channels",number(participant->channels));
        row.set("sampleTick",number(participant->sampleTick));
        row.set("revision",exact(participant->revision));
        if (shared && shared->initialized) {
            stamp(row,shared->tick);
            if (const auto* grant=findAiGrant(*shared,e)) {
                row.set("grantedMask",number(grant->value.allowed));
                row.set("consumedMask",number(grant->value.used));
                row.set("grantRevision",exact(grant->revision));
                row.set("revisionMatches",flag(grant->revision==participant->revision));
            }
        }
        out.set("participant",std::move(row));
    }
    if (const auto* lod=w.tryGetConst<AiDecisionLodComponent>(e)) {
        present=true;Json row=Json::object();const auto& c=lod->cadence;
        row.set("tier",number(static_cast<std::uint8_t>(c.tier)));
        row.set("period",number(c.period));row.set("sampled",flag(c.sampled));
        row.set("promotionPending",flag(c.promoted));
        if (c.sampled) stamp(row,c.sampleTick);
        if (c.granted) row.set("lastGrantTick",number(c.lastGrantTick));
        row.set("valid",flag(validAiDecisionLod(c)));
        out.set("decisionLod",std::move(row));
    }
    if (shared) {
        Json row=Json::object();
        row.set("tickCredits",number(shared->config.tickCredits));
        row.set("reservedCredits",number(shared->reservedCredits));
        row.set("grants",number(shared->grants.size()));
        row.set("initialized",flag(shared->initialized));
        if (shared->initialized) stamp(row,shared->tick);
        out.set("sharedBudget",std::move(row));
    }
    if (const auto* c=w.tryGetConst<AiMemoryComponent>(e)) {
        present=true;Json row=Json::object();const auto& m=c->memory;
        row.set("valid",flag(validAiMemory(m)));
        row.set("revision",exact(m.revision));row.set("lastEvent",exact(m.lastEvent));
        row.set("capacity",number(m.config.capacity));row.set("stored",number(m.episodes.size()));
        auto episodes=Json::array();
        if(validAiMemory(m))for(const auto& v:m.episodes){
            Json item=Json::object();item.set("id",exact(v.id));item.set("subject",exact(v.subject));
            item.set("source",exact(v.source));item.set("topic",number(v.topic));
            item.set("occurredAt",exact(v.occurredAt));item.set("learnedAt",exact(v.learnedAt));
            item.set("importance",number(v.importance));item.set("confidence",number(v.confidence));
            item.set("effectiveConfidence",number(aiMemoryConfidence(v,m.config,tick)));
            item.set("origin",number(static_cast<std::uint8_t>(v.origin)));
            episodes.push(std::move(item));
        }
        row.set("episodes",std::move(episodes));out.set("episodicMemory",std::move(row));
    }
    if (const auto* c=w.tryGetConst<AiPersonalityComponent>(e)) {
        present=true;Json row=Json::object();const auto& p=c->personality;
        row.set("valid",flag(validAiPersonality(p)));row.set("revision",exact(p.revision));
        row.set("lastEvent",exact(p.lastEvent));auto traits=Json::array(),affect=Json::array();
        for(auto v:p.traits)traits.push(number(v));
        if(const auto mood=aiAffectAt(p,tick))for(auto v:*mood)affect.push(number(v));
        row.set("traits",std::move(traits));row.set("affect",std::move(affect));
        out.set("personality",std::move(row));
    }
    if (const auto* ref=w.tryGetConst<AiBlackboardRefComponent>(e)) {
        if (const auto* c=w.tryGetConst<AiGroupPlanComponent>(ref->board)) {
            present=true;Json row=Json::object();const auto& p=c->plan;
            row.set("revision",exact(p.revision));row.set("groupPacked",exact(ref->board.packed()));
            const auto plan=readAiGroupPlan(sim,e);
            row.set("current",flag(bool(plan)));
            if(plan){
                row.set("goal",exact(p.goal));row.set("leader",exact(p.leader));
                row.set("expiresAt",exact(p.expiresAt));auto roles=Json::array();
                for(const auto& v:p.assignments){
                    Json item=Json::object();item.set("task",exact(v.task));item.set("member",exact(v.member));
                    roles.push(std::move(item));
                }
                row.set("assignments",std::move(roles));
            }
            out.set("groupPlan",std::move(row));
        }
    }
    if(const auto* c=w.tryGetConst<AiPredictionComponent>(e)){
        present=true;Json row=Json::object();row.set("valid",flag(validAiPrediction(*c)));
        row.set("sampled",flag(c->sampled));row.set("status",number(static_cast<std::uint8_t>(c->status)));
        row.set("work",number(c->work));row.set("revision",exact(c->revision));
        if(c->sampled)stamp(row,c->tick);
        row.set("revisionMatches",flag(participant&&participant->revision==c->revision));
        auto ranked=Json::array();
        if(validAiPrediction(*c))for(const auto& v:c->ranked){
            Json item=Json::object();item.set("action",number(v.action));item.set("expectedMilli",exact(v.expectedMilli));
            item.set("worstUtility",exact(v.worstUtility));item.set("riskAdjustedMilli",exact(v.riskAdjustedMilli));
            item.set("downsidePermille",number(v.downsidePermille));ranked.push(std::move(item));
        }
        row.set("ranked",std::move(ranked));out.set("prediction",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiDialogueComponent>(e)){
        present=true;Json row=Json::object();row.set("valid",flag(validAiDialogue(*c)));
        row.set("sampled",flag(c->sampled));row.set("status",number(static_cast<std::uint8_t>(c->result.status)));
        row.set("work",number(c->result.work));row.set("revision",exact(c->revision));
        if(c->sampled){
            stamp(row,c->tick);row.set("conversation",exact(c->conversation));row.set("turn",exact(c->turn));
            row.set("listenerPacked",exact(c->listener.packed()));row.set("listenerAlive",flag(w.alive(c->listener)));
        }
        row.set("revisionMatches",flag(participant&&participant->revision==c->revision));
        // Trusted local diagnostics expose only choice ID and score, not
        // actual dialogue text or the speaker's disclosure mask.
        if(validAiDialogue(*c)&&c->result.status==AiDialogueStatus::Chosen){
            row.set("choice",exact(c->result.choice));row.set("score",exact(c->result.score));
        }
        out.set("dialogue",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiEmergentStoryComponent>(e)){
        present=true;Json row=Json::object();row.set("valid",flag(validAiEmergentStory(*c)));
        row.set("sampled",flag(c->sampled));row.set("status",number(static_cast<std::uint8_t>(c->proposal.status)));
        row.set("work",number(c->proposal.work));row.set("storedEvents",number(c->history.events.size()));
        row.set("attemptedRules",number(c->history.attempts.size()));row.set("lastEvent",exact(c->history.lastEvent));
        row.set("historyRevision",exact(c->history.revision));
        if(c->sampled)stamp(row,c->tick);
        row.set("revisionMatches",flag(participant&&participant->revision==c->observedRevision&&c->historyRevision==c->history.revision));
        if(validAiEmergentStory(*c)&&c->proposal.status==AiStoryStatus::Chosen){
            row.set("rule",number(c->proposal.rule));row.set("event",exact(c->proposal.event));
            row.set("targetKind",number(static_cast<std::uint8_t>(c->proposal.target)));
            row.set("targetId",exact(c->proposal.targetId));row.set("score",exact(c->proposal.score));
        }
        out.set("emergentStory",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiIntelligenceComponent>(e)){
        present=true;Json row=Json::object();row.set("valid",flag(validAiIntelligence(*c)));
        row.set("sampled",flag(c->sampled));row.set("evidenceCount",number(c->state.evidence.size()));
        row.set("revision",exact(c->state.revision));
        if(c->sampled)stamp(row,c->tick);
        row.set("revisionMatches",flag(participant&&participant->revision==c->observedRevision&&c->evidenceRevision==c->state.revision));
        if(validAiIntelligence(*c)&&c->sampled){
            row.set("status",number(static_cast<std::uint8_t>(c->assessment.status)));
            row.set("supports",number(c->assessment.supports));row.set("contradicts",number(c->assessment.contradicts));
            row.set("unknown",number(c->assessment.unknown));row.set("independentRoots",number(c->assessment.independentRoots));
            row.set("needsVerification",flag(aiIntelNeedsVerification(c->assessment)));
        }
        // No claim, source identity or secret topic contents in this projection.
        out.set("intelligence",std::move(row));
    }
    // Governance belongs to the existing shared blackboard entity. Inspect
    // either that entity or one of its members without copying membership.
    Entity org=e;
    if(const auto* ref=w.tryGetConst<AiBlackboardRefComponent>(e);
        ref&&aiGroupMember(w,ref->board,e)&&w.tryGetConst<AiOrganizationComponent>(ref->board))org=ref->board;
    if(const auto* c=w.tryGetConst<AiOrganizationComponent>(org)){
        present=true;Json row=Json::object();const auto& o=c->organization;
        row.set("valid",flag(validAiOrganizationComponent(*c)));row.set("organizationPacked",exact(org.packed()));
        row.set("revision",exact(o.revision));row.set("sampled",flag(c->sampled));
        if(c->sampled)stamp(row,c->tick);
        const auto* part=w.tryGetConst<AiBudgetParticipant>(org);
        row.set("revisionMatches",flag(part&&part->revision==c->observedRevision&&c->organizationRevision==o.revision));
        row.set("status",number(static_cast<std::uint8_t>(c->proposal.status)));
        auto offices=Json::array(),delegations=Json::array();
        if(validAiOrganizationComponent(*c)){
            for(const auto& office:o.offices){
                Json item=Json::object();item.set("id",number(office.id));item.set("parent",number(office.parent));
                item.set("filled",flag(office.filled));
                item.set("permissions",exact(office.permissions));item.set("delegable",exact(office.delegable));
                const bool live=liveAiOfficeChain(w,org,o,office);
                item.set("liveChain",flag(live));item.set("effectiveAuthority",exact(live?aiOfficeAuthority(o,office.id,tick):0));
                if(office.filled)item.set("occupant",exact(office.occupant));
                offices.push(std::move(item));
            }
            for(const auto& d:o.delegations){
                Json item=Json::object();item.set("from",number(d.from));item.set("to",number(d.to));
                item.set("permissions",exact(d.permissions));item.set("expiresAt",exact(d.expiresAt));
                item.set("expired",flag(tick>=d.expiresAt));delegations.push(std::move(item));
            }
            if(c->proposal.status==AiGroupStatus::Complete){
                row.set("proposedOffice",number(c->proposal.office));row.set("proposedMember",exact(c->proposal.member));
            }
        }
        row.set("offices",std::move(offices));row.set("delegations",std::move(delegations));
        out.set("organization",std::move(row));
    }
    Entity cultureGroup=e;
    if(const auto* ref=w.tryGetConst<AiBlackboardRefComponent>(e);
        ref&&aiGroupMember(w,ref->board,e)&&w.tryGetConst<AiCultureComponent>(ref->board))cultureGroup=ref->board;
    if(const auto* c=w.tryGetConst<AiCultureComponent>(cultureGroup)){
        present=true;Json row=Json::object();const auto& s=c->culture;
        row.set("valid",flag(validAiCulture(s)));row.set("groupPacked",exact(cultureGroup.packed()));
        row.set("revision",exact(s.revision));row.set("generation",number(s.generation));
        row.set("lastReceipt",exact(s.lastReceipt));row.set("lastTick",number(s.lastTick));
        row.set("learningRate",number(s.config.learningRate));row.set("exchangeRate",number(s.config.exchangeRate));
        row.set("teachingRate",number(s.config.teachingRate));row.set("adoptAt",number(s.config.adoptAt));row.set("retireAt",number(s.config.retireAt));
        auto norms=Json::array();
        if(validAiCulture(s))for(const auto& n:s.norms){
            Json item=Json::object();item.set("id",number(n.id));item.set("strength",number(n.strength));
            item.set("adopted",flag(n.adopted));norms.push(std::move(item));
        }
        row.set("norms",std::move(norms));out.set("culture",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiCulturalLearnerComponent>(e)){
        present=true;Json row=Json::object();const auto& l=c->learner;
        row.set("valid",flag(validAiCulturalLearner(l)));row.set("revision",exact(l.revision));
        row.set("generation",number(l.generation));row.set("lastReceipt",exact(l.lastReceipt));
        auto prefs=Json::array();
        if(validAiCulturalLearner(l))for(const auto& n:l.preferences){
            Json item=Json::object();item.set("id",number(n.id));item.set("strength",number(n.strength));
            item.set("adopted",flag(n.adopted));prefs.push(std::move(item));
        }
        row.set("preferences",std::move(prefs));out.set("culturalLearner",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiCounterfactualComponent>(e)){
        present=true;Json row=Json::object();const auto& s=c->state;
        row.set("valid",flag(validAiCounterfactual(*c)));row.set("revision",exact(s.revision));
        row.set("historySize",number(s.history.size()));row.set("capacity",number(s.config.capacity));
        row.set("pending",flag(s.pending.has_value()));row.set("sampled",flag(c->sampled));
        if(c->sampled)stamp(row,c->tick);
        row.set("revisionMatches",flag(participant&&participant->revision==c->observedRevision&&c->historyRevision==s.revision));
        row.set("context",exact(c->context));row.set("model",exact(c->model));
        const auto rank=[&](const AiForecastRank& r){
            Json item=Json::object();item.set("action",number(r.action));item.set("expectedMilli",exact(r.expectedMilli));
            item.set("riskAdjustedMilli",exact(r.riskAdjustedMilli));item.set("worstUtility",exact(r.worstUtility));
            item.set("downsidePermille",number(r.downsidePermille));return item;
        };
        auto summaries=Json::array(),history=Json::array();
        if(validAiCounterfactual(*c)){
            for(const auto& a:c->summaries){
                Json item=Json::object();item.set("action",number(a.action));item.set("samples",number(a.samples));
                item.set("comparisons",number(a.comparisons));item.set("meanActualMilli",exact(a.meanActualMilli));
                item.set("meanForecastErrorMilli",exact(a.meanForecastErrorMilli));item.set("meanAbsForecastErrorMilli",exact(a.meanAbsForecastErrorMilli));
                item.set("meanModeledRiskRegretMilli",exact(a.meanModeledRiskRegretMilli));summaries.push(std::move(item));
            }
            for(const auto& a:s.history){
                const auto& d=a.decision;Json item=Json::object();item.set("receipt",exact(d.receipt));
                item.set("decisionTick",number(d.tick));item.set("outcomeTick",number(a.tick));
                item.set("context",exact(d.context));item.set("model",exact(d.model));
                item.set("chosen",rank(d.chosen));if(d.alternative.action)item.set("alternative",rank(d.alternative));
                item.set("actualMilli",exact(a.actualMilli));history.push(std::move(item));
            }
            if(s.pending){row.set("pendingReceipt",exact(s.pending->receipt));row.set("pendingAction",number(s.pending->chosen.action));}
        }
        row.set("summaries",std::move(summaries));row.set("history",std::move(history));out.set("counterfactual",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiCreativityComponent>(e)){
        present=true;Json row=Json::object();const auto& result=c->result;
        row.set("valid",flag(validAiCreativityComponent(*c)));row.set("sampled",flag(c->sampled));
        row.set("status",number(static_cast<std::uint8_t>(result.status)));
        row.set("reservedWork",number(result.reservedWork));row.set("limited",flag(result.limited));
        row.set("historySize",number(c->history.rows.size()));row.set("historyRevision",exact(c->history.revision));
        row.set("context",exact(c->context));row.set("model",exact(c->model));row.set("definition",number(c->definition));
        if(c->sampled)stamp(row,c->tick);
        row.set("revisionMatches",flag(participant&&participant->revision==c->observedRevision&&c->historyRevision==c->history.revision));
        auto plans=Json::array();
        if(validAiCreativityComponent(*c))for(const auto& p:result.plans){
            Json item=Json::object();auto actions=Json::array();for(auto id:p.actions)actions.push(number(id));
            item.set("actions",std::move(actions));item.set("cost",exact(p.cost));
            item.set("visits",number(p.visits));item.set("score",exact(p.score));plans.push(std::move(item));
        }
        row.set("plans",std::move(plans));out.set("creativity",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiLlmBridgeComponent>(e)){
        present=true;Json row=Json::object();const auto& s=c->bridge;
        row.set("valid",flag(validAiLlmBridge(s)));row.set("phase",number(static_cast<std::uint8_t>(s.phase)));
        row.set("lastRequest",exact(s.lastRequest));row.set("nextRequestTick",number(s.nextRequestTick));
        row.set("lastTick",number(s.lastTick));
        if(validAiLlmBridge(s)&&(s.phase==AiLlmPhase::Waiting||s.phase==AiLlmPhase::Ready)){
            row.set("purpose",number(static_cast<std::uint8_t>(s.request.purpose)));
            row.set("issuedTick",number(s.request.issuedTick));row.set("expiresTick",number(s.request.expiresTick));
            row.set("factCount",number(s.request.facts.size()));row.set("optionCount",number(s.request.options.size()));
            row.set("revisionMatches",flag(participant&&participant->revision==s.request.revision));
            if(s.phase==AiLlmPhase::Ready)row.set("replyTick",number(s.replyTick));
        }
        // Diagnostic projection deliberately omits payload, labels, facts,
        // choices, provider configuration, credentials and response text.
        out.set("llmBridge",std::move(row));
    }
    Entity evolutionGroup=e;
    if(const auto* ref=w.tryGetConst<AiBlackboardRefComponent>(e);
        ref&&aiGroupMember(w,ref->board,e)&&w.tryGetConst<AiEvolutionComponent>(ref->board))evolutionGroup=ref->board;
    if(const auto* c=w.tryGetConst<AiEvolutionComponent>(evolutionGroup)){
        present=true;Json row=Json::object();const auto& s=c->state;
        row.set("valid",flag(validAiEvolution(s)));row.set("groupPacked",exact(evolutionGroup.packed()));
        row.set("revision",exact(s.revision));row.set("generation",number(s.generation));
        row.set("lastReceipt",exact(s.lastReceipt));row.set("lastTick",number(s.lastTick));
        row.set("ready",flag(aiEvolutionReady(s)));row.set("trialsPerGenome",number(s.config.trialsPerGenome));
        row.set("eliteCount",number(s.config.eliteCount));row.set("parentCount",number(s.config.parentCount));
        row.set("mutationPermille",number(s.config.mutationPermille));row.set("mutationAmplitude",number(s.config.mutationAmplitude));
        if(s.hasPrevious){
            row.set("previousBestMilli",number(s.previousBestMilli));row.set("previousMeanMilli",number(s.previousMeanMilli));
        }
        auto population=Json::array();
        if(validAiEvolution(s))for(const auto& g:s.population){
            Json item=Json::object();item.set("id",number(g.id));item.set("samples",number(g.samples));
            if(g.samples)item.set("meanFitnessMilli",number(g.fitnessSum/g.samples));
            auto genes=Json::array();for(auto v:g.genes)genes.push(number(v));item.set("genes",std::move(genes));
            population.push(std::move(item));
        }
        row.set("population",std::move(population));out.set("evolution",std::move(row));
    }
    if(const auto* t=w.tryGetConst<AiEvolutionTrialComponent>(e)){
        present=true;Json row=Json::object();row.set("valid",flag(validAiEvolutionTrial(*t)));
        row.set("active",flag(t->active));row.set("assignment",exact(t->lastAssignment));
        if(t->active){
            row.set("groupPacked",exact(t->group.packed()));row.set("generation",number(t->generation));
            row.set("genome",number(t->genome));row.set("startedTick",number(t->startedTick));
            row.set("current",flag(currentAiEvolutionGenome(sim,e)!=nullptr));
        }
        out.set("evolutionTrial",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiPlanningInputComponent>(e)) {
        present=true;Json row=Json::object();
        row.set("definition",number(p->definition));row.set("facts",exact(p->facts));
        row.set("goalYes",exact(p->goal.yes));row.set("goalNo",exact(p->goal.no));
        row.set("revision",exact(p->revision));row.set("sampleTick",number(p->sampleTick));
        auto feedback=Json::array();
        for (std::size_t i=0;i<p->feedback.size() && i<1024;++i) {
            const auto& f=p->feedback[i];auto item=Json::object();
            item.set("action",number(f.action));item.set("status",number(static_cast<std::uint8_t>(f.status)));
            feedback.push(std::move(item));
        }
        row.set("feedback",std::move(feedback));
        if (p->feedback.size()>1024) row.set("feedbackTruncated",flag(true));
        out.set("planningInput",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiPlanningIntentComponent>(e)) {
        present=true;Json row=Json::object();stamp(row,p->tick);
        row.set("definition",number(p->definition));row.set("revision",exact(p->revision));
        row.set("action",number(p->action));row.set("cost",exact(p->cost));row.set("waiting",flag(p->waiting));
        const char* status="invalid";
        switch(p->status) {
        case AiPlanStatus::Found:status="found";break;
        case AiPlanStatus::Unreachable:status="unreachable";break;
        case AiPlanStatus::BudgetExceeded:status="budget-exceeded";break;
        default:break;
        }
        row.set("status",Json::string(status));out.set("planningProposal",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiDispatchComponent>(e)) {
        present=true;Json row=Json::object();row.set("consumed",flag(p->stamp.consumed));
        if (p->stamp.consumed) {stamp(row,p->stamp.tick);row.set("revision",exact(p->stamp.revision));}
        out.set("dispatchAttempt",std::move(row));
    }
    if (const auto* board=resolveBlackboard(w,e)) {
        present=true;Json row=Json::object(),values=Json::array();
        row.set("revision",exact(board->revision));
        for (const auto& [key,v]:board->values) {
            if (values.size()>=aiBlackboardCapacity) break;
            auto item=Json::object();item.set("key",number(key));item.set("value",exact(v.value));
            item.set("expiresAt",exact(v.expiresAt));values.push(std::move(item));
        }
        row.set("values",std::move(values));out.set("blackboard",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiEnvironmentResultComponent>(e)) {
        present=true;auto row=Json::object();stamp(row,p->tick);
        row.set("status",number(static_cast<std::uint8_t>(p->status)));
        row.set("candidate",exact(p->best));row.set("score",exact(p->score));out.set("environment",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiInfluenceResultComponent>(e)) {
        present=true;auto row=Json::object();stamp(row,p->tick);
        row.set("status",number(static_cast<std::uint8_t>(p->status)));
        row.set("value",exact(p->value));out.set("influence",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiDirectorIntentComponent>(e)) {
        present=true;auto row=Json::object();stamp(row,p->tick);
        row.set("accepted",flag(p->accepted));row.set("difficulty",number(p->decision.difficulty));
        row.set("cue",number(static_cast<std::uint8_t>(p->decision.cue)));out.set("directorProposal",std::move(row));
    }
    if(const auto* c=w.tryGetConst<AiOnlineLearningComponent>(e)){
        present=true;Json row=Json::object();const auto& s=c->learning;
        row.set("valid",flag(validAiOnlineLearning(s)));row.set("revision",exact(s.revision));
        row.set("modelPacked",exact(c->model.packed()));row.set("lastReceipt",exact(s.lastReceipt));
        row.set("capacity",number(s.config.capacity));row.set("alphaPermille",number(s.config.alphaPermille));
        row.set("explorationBonus",number(s.config.explorationBonus));row.set("timeoutTicks",number(s.config.timeoutTicks));
        row.set("pending",flag(s.pending.active));
        if(s.pending.active){row.set("pendingAction",number(s.pending.action));row.set("acceptedTick",number(s.pending.acceptedTick));}
        auto rows=Json::array();
        if(validAiOnlineLearning(s))for(const auto& v:s.values){
            Json item=Json::object();item.set("context",number(v.context));item.set("action",number(v.action));
            item.set("visits",number(v.visits));item.set("rewardMilli",number(v.rewardMilli));
            item.set("lastReceipt",exact(v.lastReceipt));rows.push(std::move(item));
        }
        row.set("values",std::move(rows));out.set("onlineLearning",std::move(row));
    }
    if(const auto* input=w.tryGetConst<AiLearnedInputComponent>(e)){
        present=true;Json row=Json::object();stamp(row,input->tick);
        row.set("ready",flag(input->ready));row.set("eligibleMask",number(input->eligibleMask));
        row.set("modelPacked",exact(input->model.packed()));
        auto features=Json::array();for(auto f:input->features)features.push(number(f));
        row.set("features",std::move(features));
        if(const auto* model=w.tryGetConst<AiFrozenPolicyComponent>(input->model);
           model&&validFrozenPolicy(model->policy))row.set("modelHash",exact(aiFrozenModelHash(model->policy)));
        out.set("learnedInput",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiLearnedIntentComponent>(e)) {
        present=true;auto row=Json::object();stamp(row,p->tick);
        row.set("accepted",flag(p->accepted));row.set("action",number(p->action));out.set("learnedProposal",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiSocialIntentComponent>(e)) {
        present=true;auto row=Json::object();stamp(row,p->tick);
        row.set("accepted",flag(p->accepted));row.set("action",exact(p->action));out.set("socialProposal",std::move(row));
    }
    if (const auto* p=w.tryGetConst<AiNegotiationIntentComponent>(e)) {
        present=true;auto row=Json::object();stamp(row,p->tick);
        row.set("valid",flag(p->choice.valid));row.set("offer",exact(p->choice.offer));
        row.set("minimumSurplus",exact(p->choice.minimumSurplus));row.set("totalSurplus",exact(p->choice.totalSurplus));
        out.set("negotiationProposal",std::move(row));
    }
    // Optional project-owned resource, not created by inspection.
    if(const auto* scope=w.resourceConst<AiInteractionLeaseScope>()){
        for(const auto& l:scope->leases)if(l.ref.actor==e){
            Json row=Json::object();row.set("ticket",exact(l.ref.ticket));row.set("capacityKey",exact(l.ref.capacityKey));
            row.set("slotPacked",exact(l.ref.slot.packed()));row.set("objectPacked",exact(l.object.packed()));
            row.set("action",exact(l.action));row.set("revision",exact(l.revision));
            row.set("acquiredTick",number(l.acquiredTick));row.set("expiresAt",number(l.expiresAt));
            row.set("objectAlive",flag(w.alive(l.object)));row.set("slotAlive",flag(w.alive(l.ref.slot)));
            out.set("interactionLease",std::move(row));present=true;break;
        }
    }
    if(const auto* capture=w.resourceConst<AiTrainingCapture>()){
        Json row=Json::object();row.set("capacity",number(capture->capacity));
        row.set("samples",number(capture->samples.size()));
        row.set("full",flag(capture->samples.size()==capture->capacity));
        auto labels=Json::array();for(auto id:capture->labels)labels.push(number(id));
        row.set("labels",std::move(labels));out.set("trainingCapture",std::move(row));
    }
    out.set("available",flag(present));
    out.set("scope",Json::string("Stored owner outputs and dispatch attempts; not a commit receipt or execution trace."));
    return out;
}

} // namespace aiverse::lib

#pragma once
#include <aiverselib/BehaviorRuntime.h>
#include "engine/sim/Simulation.h"
#include <array>
#include <memory>
#include <charconv>
#include <cmath>
#include <optional>

namespace aiverse::lib {

// Detached owner-thread one-shot capture. Not part of World, checksum,
// archives or rollback snapshots. Only a diagnostic reader owns the buffer.
class AiPlanningTraceCapture {
public:
    static constexpr std::size_t capacity=512;
    struct Breakpoint {std::uint32_t definition{};std::uint64_t hash{};AiTraceMatch match;};
    explicit AiPlanningTraceCapture(std::optional<Breakpoint> breakpoint={}):breakpoint_(std::move(breakpoint)){}
    Json read(std::uint64_t actor) {
        if(!selected_ && !invalidated_) {selected_=true;actor_=actor;}
        Json out=Json::object();
        out.set("available",Json::fromBool(true));
        if(invalidated_ || actor!=actor_) {
            out.set("status",Json::string("invalidated"));return out;
        }
        out.set("status",Json::string(captured_?"captured":(expired_?"expired":"armed")));
        if(breakpoint_){
            Json bp=Json::object();bp.set("definition",Json::number(static_cast<std::int64_t>(breakpoint_->definition)));
            bp.set("definitionHash",Json::string(std::to_string(breakpoint_->hash)));
            bp.set("kind",Json::string(kindName(breakpoint_->match.kind)));
            bp.set("id",Json::number(static_cast<std::int64_t>(breakpoint_->match.id)));
            bp.set("hit",Json::fromBool(captured_&&breakpoint_->match.hit));
            out.set("breakpoint",std::move(bp));
        }
        if(!captured_) return out;
        const auto n=[](auto value){return Json::number(static_cast<std::int64_t>(value));};
        const auto exact=[](auto value){return Json::string(std::to_string(value));};
        out.set("entityPacked",exact(actor_));
        out.set("tick",n(tick_));out.set("revision",exact(revision_));
        out.set("definition",n(definition_));out.set("definitionHash",exact(definitionHash_));
        out.set("catalogHash",exact(catalogHash_));out.set("plannerKind",n(kind_));
        out.set("facts",exact(facts_));out.set("goalYes",exact(goal_.yes));out.set("goalNo",exact(goal_.no));
        Json decision=Json::object();
        decision.set("status",n(result_.status));decision.set("action",n(result_.action));
        decision.set("cost",exact(result_.cost));decision.set("waiting",Json::fromBool(result_.waiting));
        out.set("decision",std::move(decision));
        out.set("truncated",Json::fromBool(truncated_));
        Json events=Json::array();
        for(std::size_t i=0;i<count_;++i) {
            const auto& e=storage_[i];Json row=Json::object();
            row.set("kind",Json::string(kindName(e.kind)));row.set("id",n(e.id));
            row.set("related",n(e.related));row.set("status",n(e.status));
            row.set("facts",exact(e.facts));row.set("cost",exact(e.cost));
            events.push(std::move(row));
        }
        out.set("events",std::move(events));return out;
    }
    void invalidate() noexcept {invalidated_=true;captured_=false;count_=0;}
    void beginTick(const Simulation& sim) {
        if(!selected_ || invalidated_ || captured_ || expired_)return;
        if(!sim.world().alive(Entity::fromPacked(actor_)) || remaining_==0)expired_=true;
        else --remaining_;
    }
    bool wants(std::uint64_t actor) const noexcept {
        return selected_ && !captured_ && !invalidated_ && !expired_ && actor_==actor;
    }
    AiRuntimeDecision evaluate(const AiPlanningDefinition& definition,AiFacts facts,AiCondition goal,
        std::span<const AiFeedback> feedback,std::uint32_t tick,std::uint64_t revision,
        std::uint64_t catalogHash,std::uint64_t definitionHash,Simulation& sim) {
        if(breakpoint_&&(breakpoint_->definition!=definition.id||breakpoint_->hash!=definitionHash||
                         !validBreakpoint(definition,breakpoint_->match))){
            invalidate();
            return evaluateAiDefinition(definition,facts,goal,feedback);
        }
        AiTraceBuffer buffer{storage_,breakpoint_?&breakpoint_->match:nullptr};
        const auto result=evaluateAiDefinition(definition,facts,goal,feedback,&buffer);
        if(breakpoint_&&!breakpoint_->match.hit)return result;
        tick_=tick;revision_=revision;definition_=definition.id;kind_=definition.kind;
        catalogHash_=catalogHash;definitionHash_=definitionHash;facts_=facts;goal_=goal;
        result_=result;count_=buffer.events().size();truncated_=buffer.truncated();captured_=true;
        if(breakpoint_)sim.requestDiagnosticPause();
        return result;
    }
private:
    static bool validBreakpoint(const AiPlanningDefinition& d,const AiTraceMatch& m) {
        switch(m.kind){
        case AiTraceKind::TreeEnter:return d.kind==AiPlannerKind::Tree&&m.id<d.nodes.size();
        case AiTraceKind::GoapActionQueued:return d.kind==AiPlannerKind::Goap&&
            std::any_of(d.actions.begin(),d.actions.end(),[&](const auto& a){return a.id==m.id;});
        case AiTraceKind::HtnTask:return d.kind==AiPlannerKind::Htn&&
            (std::any_of(d.actions.begin(),d.actions.end(),[&](const auto& a){return a.id==m.id;})||
             std::any_of(d.methods.begin(),d.methods.end(),[&](const auto& a){return a.task==m.id;}));
        case AiTraceKind::HtnMethodChosen:return d.kind==AiPlannerKind::Htn&&
            std::any_of(d.methods.begin(),d.methods.end(),[&](const auto& a){return a.id==m.id;});
        default:return false;
        }
    }
    static const char* kindName(AiTraceKind kind) noexcept {
        switch(kind){
        case AiTraceKind::Definition:return "definition";
        case AiTraceKind::Decision:return "decision";
        case AiTraceKind::GoapState:return "goap-state";
        case AiTraceKind::GoapActionRejected:return "goap-action-rejected";
        case AiTraceKind::GoapActionQueued:return "goap-action-queued";
        case AiTraceKind::HtnTask:return "htn-task";
        case AiTraceKind::HtnPrimitiveRejected:return "htn-primitive-rejected";
        case AiTraceKind::HtnPrimitiveChosen:return "htn-primitive-chosen";
        case AiTraceKind::HtnMethodRejected:return "htn-method-rejected";
        case AiTraceKind::HtnMethodChosen:return "htn-method-chosen";
        case AiTraceKind::HtnMethodReturned:return "htn-method-returned";
        case AiTraceKind::TreeEnter:return "tree-enter";
        case AiTraceKind::TreeExit:return "tree-exit";
        }
        return "unknown";
    }
    std::optional<Breakpoint> breakpoint_;
    std::array<AiTraceEvent,capacity> storage_{};
    std::size_t count_{};
    std::uint64_t actor_{},revision_{},catalogHash_{},definitionHash_{};
    std::uint32_t tick_{},definition_{},remaining_{120};
    AiPlannerKind kind_{};
    AiFacts facts_{};
    AiCondition goal_{};
    AiRuntimeDecision result_{};
    bool selected_{},captured_{},truncated_{},invalidated_{},expired_{};
};
struct AiPlanningTraceSlot {std::weak_ptr<AiPlanningTraceCapture> active;};
inline std::shared_ptr<AiPlanningTraceSlot> registerAiPlanningTrace(Simulation& sim) {
    auto slot=std::make_shared<AiPlanningTraceSlot>();
    if(!sim.registerConfiguredDiagnosticSource("ai.planning.trace",[slot](const Json& config) -> Simulation::DiagnosticReader {
        std::optional<AiPlanningTraceCapture::Breakpoint> breakpoint;
        if(!config.isNull()){
            if(!config.isObject()||config.members().size()!=4||!config["definition"].isNumber()||
               !config["id"].isNumber()||!config["definitionHash"].isString()||!config["kind"].isString())
                throw std::invalid_argument("Invalid AI breakpoint configuration");
            const auto u32=[&](const char* key,bool allowZero){
                const auto number=config[key].toDouble();
                if(!(number>=(allowZero?0:1)&&number<=4294967295.0)||std::floor(number)!=number)
                    throw std::invalid_argument("Invalid AI breakpoint ID");
                return static_cast<std::uint32_t>(number);
            };
            const auto hashText=config.getStr("definitionHash");
            std::uint64_t hash{};
            const auto parsed=std::from_chars(hashText.data(),hashText.data()+hashText.size(),hash);
            if(hashText.empty()||hashText.size()>20||parsed.ec!=std::errc{}||parsed.ptr!=hashText.data()+hashText.size()||
               std::to_string(hash)!=hashText)throw std::invalid_argument("Invalid AI breakpoint definition hash");
            const auto kind=config.getStr("kind");
            AiTraceKind event;
            if(kind=="tree-enter")event=AiTraceKind::TreeEnter;
            else if(kind=="goap-action-queued")event=AiTraceKind::GoapActionQueued;
            else if(kind=="htn-task")event=AiTraceKind::HtnTask;
            else if(kind=="htn-method-chosen")event=AiTraceKind::HtnMethodChosen;
            else throw std::invalid_argument("Unsupported AI breakpoint kind");
            breakpoint=AiPlanningTraceCapture::Breakpoint{u32("definition",false),hash,{event,u32("id",event==AiTraceKind::TreeEnter)}};
        }
        auto next=std::make_shared<AiPlanningTraceCapture>(std::move(breakpoint));
        if(auto previous=slot->active.lock())previous->invalidate();
        slot->active=next;
        return [next](std::uint64_t actor){return next->read(actor);};
    })) return {};
    sim.addStateRestoredHook([slot](Simulation&){
        if(auto capture=slot->active.lock())capture->invalidate();
        slot->active.reset();
    });
    return slot;
}
} // namespace aiverse::lib

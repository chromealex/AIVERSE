#pragma once
// Existing ECS/world-owner fixed-phase integration for interactive building
// apertures. No transport, graphics device, or second graph/physics owner.
// The host calls advance() only on its authoritative fixed tick.
#include "engine/buildings/BuildingApertureOwner.h"
#include "engine/core/ECS.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

struct BuildingApertureCommand {
    uint64_t sceneId=0;
    Entity actor{};
    uint64_t sequence=0;
    std::string socketId;
    bool open=false;
    uint32_t graphDomains=0;
    uint8_t authenticatedPlayer=0; // trusted host slot; legacy callers leave zero
    // Functional module extensions (append-only, default = legacy behaviour).
    // toggle: the world owner resolves the direction from the committed
    // physical state when it consumes the command (ignores `open`).
    // stepPermille: per-tick travel for this motion (1..250), 0 = scene default.
    bool toggle=false;
    uint16_t stepPermille=0;
};
struct BuildingApertureCommandOutcome {
    Entity actor{};
    uint64_t sequence=0;
    bool accepted=false;
    bool physicsCommitted=false;
    bool graphAccepted=false;
    std::string reason;
};
struct BuildingApertureFixedTickFrame {
    uint64_t tick=0;
    uint64_t revision=0;
    bool complete=false;
    std::vector<BuildingApertureCommandOutcome> commands;
    // Committed CPU states for the game render/network snapshot owner.
    // Must not be sent to clients as authoritative commands.
    std::vector<BuildingAperturePose> committedPoses;
    std::string error;
};

class BuildingApertureFixedTickOwner {
public:
    // Existing connection owner supplies the authenticated actor identity;
    // this interface does not parse client IDs from untrusted packets.
    using Authorize=std::function<bool(Entity,const std::string&,bool)>;
    using InteractionRange=std::function<bool(Entity,const world::Bounds&)>;
    bool attach(uint64_t sceneId,Authorize authorize,InteractionRange reachable,
                std::string* error=nullptr){
        if(sceneId==0||!authorize||!reachable||sceneId_!=0){
            if(error)*error="Aperture tick requires a unique scene and both authorization guards";
            return false;
        }
        sceneId_=sceneId;
        authorize_=std::move(authorize);
        reachable_=std::move(reachable);
        if(error)error->clear();
        return true;
    }
    // Opt in before accepting commands. Legacy binary commit remains the
    // default until the host provides real swept collision and graph owners.
    void setSteppedMotion(bool enabled,uint16_t stepPermille=100){
        steppedMotion_=enabled;
        stepPermille_=uint16_t(std::clamp<int>(stepPermille,1,250));
    }
    // Queue only; never mutate collision in a network handler or on the
    // renderer thread. ECS World owns actor generation and its lifetime.
    bool enqueue(const World& ecs,const BuildingApertureCommand& command,
                 std::string* error=nullptr){
        const bool good=sceneId_!=0&&command.sceneId==sceneId_&&command.actor.valid()&&ecs.alive(command.actor)&&
            command.sequence&&!command.socketId.empty()&&command.graphDomains&&!(command.graphDomains&~kBuildingGraphAll);
        const auto last=lastAccepted_.find(command.actor.packed());
        std::vector<uint64_t> waiting;
        for(const auto& queued:queue_){waiting.push_back(queued.actor.packed());waiting.push_back(queued.sequence);}
        static constexpr const char* text[]={"","Invalid authenticated aperture command envelope","Replayed aperture command sequence",
            "Duplicate queued aperture command","Aperture command queue budget exceeded"};
        if(const auto wrong=rules::mayEnqueue(good,last==lastAccepted_.end()?0:last->second,command.actor.packed(),command.sequence,waiting,kMaximumCommands)){
            if(error)*error=text[wrong];
            return false;
        }
        queue_.push_back(command);
        if(error)error->clear();
        return true;
    }

    BuildingApertureFixedTickFrame advance(
        World& ecs,BuildingApertureOwner& apertures,
        world::SpatialWorld& spatial,BuildingGraphChangeRouter& router,
        uint64_t tick){
        BuildingApertureFixedTickFrame frame;
        frame.tick=tick;
        if(sceneId_==0||tick<=lastTick_||!apertures.attached()){
            frame.error="Aperture fixed tick is stale or scene detached";
            return frame;
        }
        lastTick_=tick;
        // A failed graph consumer never rolls back committed physics: that revision is told
        // again before new commands. No command starts while a physical leaf moves, and
        // each is checked again here. The order is that of engine/fledge/house_orders.fdg.
        BuildingApertureCommand cmd;
        std::optional<BuildingAperturePose> pose;
        std::string said;
        bool committed=false,told=false;
        const auto answers=[&](int32_t what,int32_t a,int32_t)->int64_t{
            switch(what){
                case rules::OrderWaiting:return apertures.hasPendingGraphs();
                case rules::OrderRetry:{
                    const auto retry=apertures.retryGraphPublication(router);
                    said=retry.error;return retry.graphsAcknowledged;
                }
                case rules::OrderMoving:return apertures.motionActive();
                case rules::OrderAdvance:{
                    const auto move=apertures.advanceMotion(spatial,router,stepPermille_);
                    said=move.error;return move.collisionCommitted&&move.graphsAcknowledged;
                }
                case rules::OrderNext:
                    if(queue_.empty())return 0;
                    cmd=std::move(queue_.front());queue_.erase(queue_.begin());
                    said.clear();committed=told=false;return 1;
                case rules::OrderAlive:return cmd.sceneId==sceneId_&&ecs.alive(cmd.actor);
                case rules::OrderLate:{
                    const auto it=lastAccepted_.find(cmd.actor.packed());
                    return it!=lastAccepted_.end()&&cmd.sequence<=it->second;
                }
                case rules::OrderKnown:{
                    pose.reset();
                    for(auto& p:apertures.poses())if(p.socketId==cmd.socketId){pose=std::move(p);break;}
                    return pose?int64_t(pose->physicalPermille):-1;
                }
                case rules::OrderOpens:return cmd.open;
                case rules::OrderMay:return authorize_(cmd.actor,cmd.socketId,cmd.open)&&reachable_(cmd.actor,pose->bounds);
                case rules::OrderBegin:return apertures.beginMotion(cmd.socketId,cmd.open,cmd.graphDomains,&said);
                case rules::OrderSet:{
                    const auto result=apertures.setOpen(cmd.socketId,cmd.open,spatial,router,cmd.graphDomains);
                    committed=result.collisionCommitted;told=result.graphsAcknowledged;said=result.error;
                    return (committed?1:0)|(told?2:0);
                }
                case rules::OrderSay:{
                    static constexpr const char* text[]={"","","Actor retired or scene identity changed","",
                        "Out-of-order authenticated actor command","Unknown aperture socket","",
                        "Actor not authorized or not at the physical interaction zone"};
                    BuildingApertureCommandOutcome outcome;
                    outcome.actor=cmd.actor;outcome.sequence=cmd.sequence;
                    outcome.physicsCommitted=committed;outcome.graphAccepted=told;
                    // Once physics is committed it must never be replayed by a
                    // duplicate command, even if a graph callback was unavailable.
                    outcome.accepted=committed||a==rules::AnswerGood;
                    outcome.reason=a==rules::AnswerOwn?said:text[a];
                    if(outcome.accepted)lastAccepted_[cmd.actor.packed()]=cmd.sequence;
                    frame.commands.push_back(std::move(outcome));
                    return 0;
                }
                default:return 0;
            }
        };
        static constexpr const char* text[]={"","Graph publication remains pending","Moving aperture awaiting physics or graph commit",
            "Physical aperture traversal is still in progress","Physical aperture motion queued for subsequent ticks",
            "Committed collision; graph owners pending","Graph consumers have not acknowledged latest physical state"};
        const auto wrong=rules::slabsTick(steppedMotion_,rules::asker(answers));
        const bool own=wrong==rules::OrderPending||wrong==rules::OrderStuck||wrong==rules::OrderUntold;
        if(wrong)frame.error=own&&!said.empty()?said:text[wrong];
        frame.revision=apertures.revision();
        if(!wrong){
            frame.committedPoses=apertures.poses();
            frame.complete=true;
        }
        return frame;
    }

    // Game ECS logout/despawn owner calls before generation reuse. This is
    // not a network-transport revocation: that remains externally owned.
    void retireActor(Entity actor){
        if(!actor.valid())return;
        lastAccepted_.erase(actor.packed());
        queue_.erase(std::remove_if(queue_.begin(),queue_.end(),
            [&](const auto& command){return command.actor==actor;}),
            queue_.end());
    }
    void detach(){
        queue_.clear();lastAccepted_.clear();
        authorize_={};reachable_={};sceneId_=0;lastTick_=0;
    }
    static constexpr size_t kMaximumCommands=1024;
    static constexpr size_t kMaximumPerTick=64;
    size_t queued()const noexcept{return queue_.size();}
private:
    uint64_t sceneId_=0,lastTick_=0;
    Authorize authorize_;
    InteractionRange reachable_;
    std::map<uint64_t,uint64_t> lastAccepted_;
    std::vector<BuildingApertureCommand> queue_;
    bool steppedMotion_=false;
    uint16_t stepPermille_=100;
};

} // namespace nemi::building

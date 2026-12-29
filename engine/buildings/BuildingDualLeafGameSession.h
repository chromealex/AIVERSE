#pragma once
// Game-independent world-owned dual leaf scene session. This is the FIXED TICK
// entry point for a game application's existing scheduler; it does not
// create a second ECS, network transport, physics world or render device.
#include "engine/buildings/BuildingDualLeafOwner.h"
#include "engine/buildings/BuildingAperturePresentation.h"
#include "engine/buildings/BuildingApertureFixedTick.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

struct BuildingDualLeafSessionCheckpoint {
    uint64_t lastTick=0;
    std::map<uint64_t,uint64_t> accepted;
    std::vector<BuildingApertureCommand> queue;
    uint16_t activeStep=0; // per-command speed of the motion in progress (0 = scene default)
};
struct BuildingDualLeafCommandResult {
    Entity actor{};
    uint64_t sequence=0;
    bool accepted=false;
    std::string error;
};
struct BuildingDualLeafTickFrame {
    uint64_t tick=0,revision=0;
    bool graphAcknowledged=false;
    bool presentationAccepted=false;
    bool moving=false;
    bool fullyOpen=false; // only true for a non-moving, fully open socket
    std::vector<BuildingDualLeafCommandResult> commands;
    std::string error;
};

// Host supplies the EXISTING world and owns its lifetime. All mutating
// operations run on the authoritative game thread only. Render code reads
// immutable CPU model pointers and pose snapshots through callback.
class BuildingDualLeafGameSession {
public:
    using Authorize=BuildingApertureFixedTickOwner::Authorize;
    using InteractionRange=BuildingApertureFixedTickOwner::InteractionRange;
    using QueuedActorGuard=std::function<bool(const World&,uint8_t,Entity)>;
    void setQueuedActorGuard(QueuedActorGuard guard){queuedActorGuard_=std::move(guard);}
    using SubmitLeaf=std::function<bool(
        const render::Model&,const BuildingApertureLeafPose&)>;

    bool attach(uint64_t sceneId,const BuildingDualLeafOwner& physics,
                const BuildingStyle& style,Authorize authorize,
                InteractionRange range,std::string* error=nullptr){
        if(sceneId_||!sceneId||!physics.attached()||
           physics.sceneId()!=sceneId||physics.faulted()||
           !authorize||!range){
            if(error)*error="Invalid dual leaf scene or missing authoritative guards";
            return false;
        }
        {
            std::lock_guard<std::mutex> lock(presentationMutex_);
            if(!presentation_.initialize(physics.poses(),style,error))return false;
        }
        sceneId_=sceneId;
        authorize_=std::move(authorize);
        range_=std::move(range);
        if(error)error->clear();
        return true;
    }

    // Called after the existing authenticated transport has resolved the
    // requester's real ECS Entity. Enqueuing never mutates physics.
    bool enqueue(const World& ecs,const BuildingApertureCommand& command,
                 std::string* error=nullptr){
        const bool good=sceneId_&&command.sceneId==sceneId_&&command.actor.valid()&&ecs.alive(command.actor)&&
            !command.socketId.empty()&&command.sequence&&command.stepPermille<=250&&
            command.graphDomains&&!(command.graphDomains&~kBuildingGraphAll)&&
            (!queuedActorGuard_||queuedActorGuard_(ecs,command.authenticatedPlayer,command.actor));
        const auto last=accepted_.find(command.actor.packed());
        std::vector<uint64_t> waiting;
        for(const auto& queued:queue_){waiting.push_back(queued.actor.packed());waiting.push_back(queued.sequence);}
        static constexpr const char* text[]={"","Invalid dual leaf command envelope","Replayed actor command",
            "Duplicate queued actor sequence","Dual leaf command queue full"};
        if(const auto wrong=rules::mayEnqueue(good,last==accepted_.end()?0:last->second,command.actor.packed(),command.sequence,waiting,1024)){
            if(error)*error=text[wrong];
            return false;
        }
        queue_.push_back(command);
        if(error)error->clear();
        return true;
    }

    // Motion is bounded to ONE physical substep per server tick, ensuring
    // NavSource receives the same paired real collider AABBs that drive
    // the visual instances. No fresh command is consumed during motion.
    BuildingDualLeafTickFrame fixedTick(
        World& ecs,BuildingDualLeafOwner& physics,
        world::SpatialWorld& spatial,BuildingGraphChangeRouter& router,
        uint64_t tick,uint16_t stepPermille=100){
        BuildingDualLeafTickFrame frame;
        frame.tick=tick;
        if(!sceneId_||tick<=lastTick_||!physics.attached()||
           physics.sceneId()!=sceneId_||
           physics.faulted()||stepPermille==0||stepPermille>250){
            frame.error="Dual leaf fixed tick invalid or physics faulted";
            return frame;
        }
        lastTick_=tick;
        // At most one motion starts per tick; lifetime, ownership and range are checked
        // again here. The order is that of engine/fledge/house_orders.fdg.
        BuildingApertureCommand cmd;
        std::optional<BuildingAperturePose> pose;
        std::string said;
        const auto answers=[&](int32_t what,int32_t a,int32_t)->int64_t{
            switch(what){
                case rules::OrderWaiting:return physics.pendingGraphs();
                case rules::OrderRetry:{
                    const auto ack=physics.retry(router);
                    said=ack.error;return ack.graphsAcknowledged;
                }
                case rules::OrderMoving:return physics.moving();
                case rules::OrderAdvance:{
                    const auto step=physics.advance(spatial,router,activeStep_?activeStep_:stepPermille);
                    said=step.error.empty()?"Dual leaf motion blocked or graph owner unavailable":step.error;
                    return step.committed&&step.graphsAcknowledged;
                }
                case rules::OrderNext:
                    if(queue_.empty())return 0;
                    cmd=std::move(queue_.front());queue_.erase(queue_.begin());said.clear();return 1;
                case rules::OrderAlive:return ecs.alive(cmd.actor)&&cmd.sceneId==sceneId_;
                case rules::OrderGuard:return !queuedActorGuard_||queuedActorGuard_(ecs,cmd.authenticatedPlayer,cmd.actor);
                case rules::OrderLate:{
                    const auto it=accepted_.find(cmd.actor.packed());
                    return it!=accepted_.end()&&cmd.sequence<=it->second;
                }
                case rules::OrderKnown:{
                    pose.reset();
                    for(auto& p:physics.poses())if(p.socketId==cmd.socketId){pose=std::move(p);break;}
                    return pose?int64_t(pose->physicalPermille):-1;
                }
                case rules::OrderToggles:return cmd.toggle;
                case rules::OrderOpens:return cmd.open;
                case rules::OrderQuick:return cmd.stepPermille>250;
                case rules::OrderMay:return authorize_(cmd.actor,cmd.socketId,a!=0)&&range_(cmd.actor,pose->bounds);
                case rules::OrderBegin:
                    if(!physics.begin(cmd.socketId,a!=0,cmd.graphDomains,&said))return 0;
                    accepted_[cmd.actor.packed()]=cmd.sequence;
                    activeStep_=cmd.stepPermille;
                    return 1;
                case rules::OrderSay:{
                    static constexpr const char* text[]={"","","Actor retired or scene changed","Authenticated actor ownership changed",
                        "Actor command reordered","Unknown aperture socket","Invalid aperture speed",
                        "Actor not authorized or outside interaction range"};
                    frame.commands.push_back({cmd.actor,cmd.sequence,a==rules::AnswerGood,a==rules::AnswerOwn?said:text[a]});
                    return 0;
                }
                case rules::OrderSettle:
                    frame.moving=physics.moving();
                    if(!frame.moving)activeStep_=0; // speed belongs to one motion only
                    return 0;
                default:return 0;
            }
        };
        const auto wrong=rules::leavesTick(rules::asker(answers));
        frame.revision=physics.revision();
        if(wrong){
            frame.error=wrong==rules::OrderUnheard?"Dual leaf graph publication still pending":said;
            return frame;
        }
        frame.graphAcknowledged=true;
        // This is a committed physics + graph snapshot. Presentation uses
        // exactly the authoritative physical permille, not a client clock.
        {
            std::lock_guard<std::mutex> lock(presentationMutex_);
            frame.presentationAccepted=presentation_.acceptPhysicalStep(
                physics.poses(),tick,frame.revision,&frame.error);
        }
        if(frame.presentationAccepted){
            const auto poses=physics.poses();
            frame.fullyOpen=!frame.moving&&!poses.empty()&&
                std::all_of(poses.begin(),poses.end(),
                    [](const BuildingAperturePose& pose){return pose.open;});
        }
        return frame;
    }

    // Called from the existing render owner, never the ECS simulation
    // thread. The submitted Model is a borrowed CPU pointer: renderer
    // manages actual GPU upload, cache leases and retirement fences.
    bool submit(uint32_t dtMs,const SubmitLeaf& render,
                std::string* error=nullptr){
        if(!sceneId_||!render){
            if(error)*error="Dual leaf renderer owner unavailable";
            return false;
        }
        // CPU visual state may be accepted on a distinct world thread.
        // Keep its immutable Model pointers and mutable pose interpolation
        // stable until the existing Renderer3D has copied this draw batch.
        std::lock_guard<std::mutex> lock(presentationMutex_);
        const auto frame=presentation_.interpolate(dtMs);
        if(!frame.valid){
            if(error)*error=frame.error;
            return false;
        }
        for(const auto& leaf:frame.leaves){
            const auto* model=presentation_.model(leaf.socketId);
            if(!model||!render(*model,leaf)){
                if(error)*error="Renderer rejected committed dual leaf pose";
                return false;
            }
        }
        if(error)error->clear();
        return true;
    }

    // Exclusive renderer owner calls at resource preparation and retirement,
    // after the owning Device has completed all relevant frames.
    template<class Callback>
    bool forEachCpuModel(Callback&& callback){
        std::lock_guard<std::mutex> lock(presentationMutex_);
        return presentation_.forEachCpuModel(std::forward<Callback>(callback));
    }

    // One combined authored material+texture assignment BEFORE GPU upload.
    bool bindMaterial(const std::string& socketId,
                      const StyleMaterial& style,
                      const BuildingImageByGuid& resolve,
                      std::string* error=nullptr){
        std::lock_guard<std::mutex> lock(presentationMutex_);
        return presentation_.bindStyleMaterial(socketId,style,resolve,error);
    }

    bool captureCheckpoint(BuildingDualLeafSessionCheckpoint& out)const{
        if(!sceneId_||accepted_.size()>65536||queue_.size()>1024)return false;
        out={lastTick_,accepted_,queue_,activeStep_};return true;
    }
    // Preserve CPU Models and their GPU leases. Restore the exact
    // simulation queue and reset only the presentation time line.
    bool restoreCheckpoint(const BuildingDualLeafSessionCheckpoint& saved,
                        const BuildingDualLeafOwner& physics){
        if(!sceneId_||physics.sceneId()!=sceneId_||!physics.attached()||
           physics.pendingGraphs()||saved.accepted.size()>65536||saved.queue.size()>1024||
           saved.activeStep>250||(saved.activeStep&&!physics.moving()))
            return false;
        const auto poses=physics.poses();
        std::set<std::pair<uint64_t,uint64_t>> seen;
        for(const auto& [actor,seq]:saved.accepted)if(!seq||!Entity::fromPacked(actor).valid())return false;
        for(const auto& c:saved.queue){
            if(c.sceneId!=sceneId_||!c.actor.valid()||!c.sequence||c.stepPermille>250||
               !c.graphDomains||(c.graphDomains&~kBuildingGraphAll)||
               !seen.emplace(c.actor.packed(),c.sequence).second||
               std::none_of(poses.begin(),poses.end(),[&](const auto& p){return p.socketId==c.socketId;}))
                return false;
        }
        {
            std::lock_guard<std::mutex> lock(presentationMutex_);
            if(!presentation_.resetPhysicalTimeline(poses,saved.lastTick,physics.revision()))return false;
        }
        lastTick_=saved.lastTick;accepted_=saved.accepted;queue_=saved.queue;
        activeStep_=saved.activeStep;
        return true;
    }
    void retireActor(Entity actor){
        if(!actor.valid())return;
        accepted_.erase(actor.packed());
        queue_.erase(std::remove_if(queue_.begin(),queue_.end(),
            [&](const auto& cmd){return cmd.actor==actor;}),
            queue_.end());
    }
    void detach(){
        // Caller retires GPU leases FIRST, then detaches physical owner.
        {
            std::lock_guard<std::mutex> lock(presentationMutex_);
            presentation_.clear();
        }
        accepted_.clear();queue_.clear();activeStep_=0;
        authorize_={};range_={};queuedActorGuard_={};
        sceneId_=lastTick_=0;
    }
    bool attached()const noexcept{return sceneId_!=0;}
    size_t queued()const noexcept{return queue_.size();}
    // Per-command travel of the motion in progress; 0 = scene default.
    uint16_t activeStep()const noexcept{return activeStep_;}
private:
    BuildingAperturePresentation presentation_;
    mutable std::mutex presentationMutex_;
    QueuedActorGuard queuedActorGuard_;
    Authorize authorize_;
    InteractionRange range_;
    uint64_t sceneId_=0,lastTick_=0;
    uint16_t activeStep_=0;
    std::map<uint64_t,uint64_t> accepted_;
    std::vector<BuildingApertureCommand> queue_;
};

} // namespace nemi::building

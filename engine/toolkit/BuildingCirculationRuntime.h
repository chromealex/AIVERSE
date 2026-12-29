#pragma once
// Game-independent room routing and authoritative integer-time lift state.
// Consumes BuildingStructureGraph room/connection/socket data; does NOT own
// gameplay ECS, PHYSIS, NavMesh GPU state, or platform collider handles.
// The rules are in Fledge: engine/fledge/building_lift.fdg, building_route.fdg.
// Publish output transitions on the existing physics/navigation owner phase.
#include "BuildingStructureGraph.h"
#include "engine/core/ECS.h"
#include <stdexcept>
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::lib::systems {

enum class BuildingRouteAction : uint8_t {
    WalkThrough, ClimbStairs, RequestLift
};
struct BuildingRouteStep {
    std::string edgeId,fromRoom,toRoom;
    BuildingRouteAction action=BuildingRouteAction::WalkThrough;
};
struct BuildingRoomRoute {
    std::vector<BuildingRouteStep> steps;
    bool reachable=false;
    std::string error;
};

enum class BuildingLiftPhase : uint8_t {
    Open, Closing, Traveling, Opening, Offline
};
// Fields largest first, as Fledge keeps its LiftNow: lists of them cross as they lie.
struct BuildingLiftSnapshot {
    int64_t platformYmm=0;
    uint64_t revision=1;
    uint32_t featureIndex=0;
    uint32_t currentFloor=0,targetFloor=0;
    uint32_t phaseElapsedMs=0;
    uint32_t passengerCount=0;
    BuildingLiftPhase phase=BuildingLiftPhase::Open;
    bool doorsOpen()const{return phase==BuildingLiftPhase::Open;}
    bool operator==(const BuildingLiftSnapshot&)const=default;
};
// Authoritative checkpoint, distinct from a network replica snapshot.
// Captured only after the physics owner consumed the pending movement.
struct BuildingLiftCheckpoint {
    BuildingLiftSnapshot state;
    int64_t travelRemainder=0;
    bool operator==(const BuildingLiftCheckpoint&)const=default;
};
struct BuildingLiftEvent {
    enum class Kind : uint8_t { DoorsClosed, Departed, Arrived, DoorsOpened };
    Kind kind=Kind::Arrived;
    uint32_t featureIndex=0,floor=0;
    uint64_t revision=0;
};
struct BuildingLiftPlatformMotion {
    uint32_t featureIndex=0;
    int64_t oldYmm=0,newYmm=0;
    float x0=0,z0=0,x1=0,z1=0,thickness=0.18f;
    uint64_t revision=0;
};
struct BuildingLiftPlatformPose {
    uint32_t featureIndex=0;
    int64_t yMm=0;
    float x0=0,z0=0,x1=0,z1=0;
    float thickness=0.18f;
    uint64_t revision=0;
};

// Only the identity needs a separate archive entry. The existing scene
// checkpoint supplies the integer state, authored geometry supplies the pose.
struct BuildingLiftCabin {
    uint64_t sceneId=0;
    BuildingLiftSnapshot state{};
    BuildingLiftPlatformPose pose{};
    int64_t travelRemainder=0;
    std::optional<BuildingLiftPlatformMotion> pendingMotion;
};

class BuildingLiftController;
namespace liftRules {
enum class LiftOrder { Board, Leave, Call, Go, StopDoors, TurnDoors, Offline, Online };
bool orderLift(BuildingLiftCabin&,const std::vector<int64_t>& floors,LiftOrder,uint32_t floor=0,uint32_t count=0);
bool advanceLift(BuildingLiftCabin&,const std::vector<int64_t>& floors,uint32_t ms,std::vector<BuildingLiftEvent>*);
bool liftFits(const BuildingLiftCabin&,const std::vector<int64_t>& floors,const BuildingLiftSnapshot&);
// A state of the server (live), or a saved one.
bool takeLift(BuildingLiftCabin&,const std::vector<int64_t>& floors,const BuildingLiftSnapshot&,int64_t rest,bool live);
std::vector<int64_t> liftLandings(const BuildingStructureGraph&,uint32_t feature,std::string& error);
std::string liftWrong(const std::vector<int64_t>& floors,const BuildingLiftPlatformPose&);
}

// Immutable initialization from generated static graph. Movement progresses
// in integer millimetres + milliseconds; the game replicates snapshots to
// clients, never relies on per-platform float animation as authoritative.
class BuildingLiftController {
public:
    BuildingLiftController()=default;
    // Preflight copies must never mutate a live cabin.
    BuildingLiftController(const BuildingLiftController& other)
        :floorsMm_(other.floorsMm_),detached_(other.cabin()){}
    BuildingLiftController& operator=(const BuildingLiftController& other){
        if(this!=&other){
            floorsMm_=other.floorsMm_;
            cabin()=other.cabin();
            cabin().sceneId=sceneId_;
        }
        return *this;
    }
    Entity entity()const{return entity_;}
    void bind(World& world,Entity e,uint64_t sceneId){
        if(!detached_)throw std::logic_error("Lift already bound");
        detached_->sceneId=sceneId;
        if(auto* c=world.tryGet<BuildingLiftCabin>(e))*c=*detached_;
        else world.add<BuildingLiftCabin>(e,*detached_);
        detached_.reset();
        world_=&world;entity_=e;sceneId_=sceneId;
    }
    static constexpr int64_t kSpeedMmPerSecond=1400;
    static constexpr uint32_t kDoorTimeMs=650;
    static constexpr uint32_t kMaxPassengers=8;

    bool initialize(const BuildingStructureGraph& graph,
                    uint32_t featureIndex,std::string* error=nullptr) {
        auto fail=[&](const std::string& message){
            if(error)*error=message;
            return false;
        };
        std::string why;
        std::vector<int64_t> heights=liftRules::liftLandings(graph,featureIndex,why);
        if(!why.empty())return fail(why);
        bool platform=false;
        BuildingLiftPlatformPose pose;
        for(const auto& solid:graph.solids){
            if(solid.part!=BuildingGraphPart::ElevatorPlatform||
               solid.featureIndex!=featureIndex)continue;
            if(platform)return fail("More than one lift cabin platform");
            platform=true;
            pose={featureIndex,heights[0],solid.x0,solid.z0,
                  solid.x1,solid.z1,solid.y1-solid.y0,1};
        }
        if(!platform)return fail("Lift platform is missing");
        installInitialState(std::move(heights),pose);
        if(error)error->clear();
        return true;
    }

    // Explicit, reviewed authored geometry. The same controller owns all
    // phases and checkpoints; no generated graph or invented landing.
    // Heights are platform BOTTOM millimetres, not finished-floor elevations.
    // Initial registration only; live replacement requires host teardown.
    bool initializeAuthored(const std::vector<int64_t>& heights,
                            BuildingLiftPlatformPose pose,std::string* error=nullptr){
        const std::string why=liftRules::liftWrong(floorsMm_.empty()?heights:std::vector<int64_t>{},pose);
        if(!why.empty()){if(error)*error=why;return false;}
        pose.yMm=heights.front();pose.revision=1;
        installInitialState(heights,pose);
        if(error)error->clear();
        return true;
    }

    const BuildingLiftSnapshot& snapshot()const{return cabin().state;}
    const BuildingLiftPlatformPose& platformPose()const{return cabin().pose;}
    uint32_t floorCount()const{return uint32_t(floorsMm_.size());}
    std::optional<int64_t> floorHeightMm(uint32_t floor)const{
        if(floor>=floorsMm_.size())return {};
        return floorsMm_[floor];
    }
    // Consumed by the existing ECS/physics owner, after one or more ticks.
    // A continuous series of movements coalesces to old -> newest pose.
    std::optional<BuildingLiftPlatformMotion> takePlatformMotion(){
        auto movement=std::move(cabin().pendingMotion);
        cabin().pendingMotion.reset();
        return movement;
    }
    bool captureCheckpoint(BuildingLiftCheckpoint& out)const{
        if(floorsMm_.empty()||cabin().pendingMotion)return false;
        out={cabin().state,cabin().travelRemainder};return true;
    }
    // Restore into an initialized controller before registering its collider.
    // No synthetic motion or actor delta: the ECS checkpoint already contains
    // the actors at the saved physical height.
    bool restoreCheckpoint(const BuildingLiftCheckpoint& saved){
        return liftRules::takeLift(cabin(),floorsMm_,saved.state,saved.travelRemainder,false);
    }
    // Client-side replication accepts only a validated newer snapshot.
    // Authoritative simulation must never use remote snapshots.
    bool canApplyReplicatedSnapshot(const BuildingLiftSnapshot& snapshot)const{
        return liftRules::liftFits(cabin(),floorsMm_,snapshot);
    }
    bool applyReplicatedSnapshot(const BuildingLiftSnapshot& snapshot){
        return liftRules::takeLift(cabin(),floorsMm_,snapshot,0,true);
    }
    bool online()const{
        return !floorsMm_.empty()&&cabin().state.phase!=BuildingLiftPhase::Offline;
    }
    bool readyAt(uint32_t floor)const{
        return online()&&cabin().state.phase==BuildingLiftPhase::Open&&
               cabin().state.currentFloor==floor;
    }
    // Station call moves an EMPTY cabin to the pickup floor. Once boarded,
    // the rider calls a destination using requestDestination().
    bool board(uint32_t floor,uint32_t passengerCount=1){
        return liftRules::orderLift(cabin(),floorsMm_,liftRules::LiftOrder::Board,floor,passengerCount);
    }
    bool disembark(uint32_t floor,uint32_t passengerCount=1){
        return liftRules::orderLift(cabin(),floorsMm_,liftRules::LiftOrder::Leave,floor,passengerCount);
    }
    bool requestDestination(uint32_t destination){
        return liftRules::orderLift(cabin(),floorsMm_,liftRules::LiftOrder::Go,destination);
    }
    // Authoritative door safety sensor: if a landing or cabin doorway
    // becomes obstructed while Closing, return to Open. The physics owner
    // must provide the actual occupant/proximity check; no geometry
    // generator can infer a live actor from the static StructureGraph.
    bool interruptClosing(){
        return liftRules::orderLift(cabin(),floorsMm_,liftRules::LiftOrder::StopDoors);
    }
    // Authored physical doors reverse from their current opening fraction.
    // Keep legacy interruptClosing() semantics for existing generated callers.
    bool reverseClosing(){
        return liftRules::orderLift(cabin(),floorsMm_,liftRules::LiftOrder::TurnDoors);
    }
    bool call(uint32_t floor){
        // A building actor may summon the empty lift to a pickup floor,
        // but cannot redirect a cabin currently occupied by other actors.
        return liftRules::orderLift(cabin(),floorsMm_,liftRules::LiftOrder::Call,floor);
    }
    void setOffline(bool value){
        if(floorsMm_.empty())return;
        // A resumed lift goes to the nearest floor first: its doors must not open between floors.
        liftRules::orderLift(cabin(),floorsMm_,value?liftRules::LiftOrder::Offline:liftRules::LiftOrder::Online);
    }

    // One owner tick; max 1000ms per call prevents accidental time-jumps.
    // Events emitted at the exact state changes. No direct physics mutation.
    bool advance(uint32_t elapsedMs,std::vector<BuildingLiftEvent>* events=nullptr){
        if(cabin().state.phase==BuildingLiftPhase::Open)return false;
        return liftRules::advanceLift(cabin(),floorsMm_,elapsedMs,events);
    }
private:
    void installInitialState(std::vector<int64_t> heights,BuildingLiftPlatformPose pose){
        floorsMm_=std::move(heights);
        cabin().pendingMotion.reset();
        cabin().travelRemainder=0;
        cabin().state={.platformYmm=floorsMm_[0],.featureIndex=pose.featureIndex};
        cabin().pose=pose;
    }
    std::vector<int64_t> floorsMm_;
    std::optional<BuildingLiftCabin> detached_{std::in_place};
    World* world_=nullptr;
    Entity entity_{};
    uint64_t sceneId_=0;
    const BuildingLiftCabin& cabin()const{
        if(detached_)return *detached_;
        const auto* c=world_->tryGetConst<BuildingLiftCabin>(entity_);
        if(!c||c->sceneId!=sceneId_)throw std::logic_error("Stale lift entity");
        return *c;
    }
    BuildingLiftCabin& cabin(){
        if(detached_)return *detached_;
        (void)std::as_const(*this).cabin();
        return world_->get<BuildingLiftCabin>(entity_);
    }
};

// Presentation-only fraction shared by generated and authored models.
float buildingLiftOpenFraction(const BuildingLiftSnapshot& state);

struct BuildingRoutePolicy {
    bool allowStairs=true,allowElevators=true;
    // The graph only describes authored connections. A live navmesh may still
    // veto a corridor on collision/actor clearance grounds.
    bool requireAvailableLift=true;
};

// Room-level graph route (not a NavMesh movement path): preserves edge kind
// and correct action so clients cannot teleport up a staircase/elevator.
// Elevator requests are permitted only if its registered controller is online.
BuildingRoomRoute planBuildingRoomRoute(
    const BuildingStructureGraph& graph,
    const std::string& start,const std::string& goal,
    const BuildingRoutePolicy& policy={},
    const std::map<uint32_t,BuildingLiftController>* lifts=nullptr);
} // namespace nemi::lib::systems
